"""Audit composed small-head checkpoints on frozen VALIDATION20 native views.

Base predictions/masks come only from their immutable accepted caches. Only
the new learned head is inferred. No TEST data, base inference, GT proposals,
probability rescaling or change to original matching metrics is permitted.
"""
from __future__ import annotations
import argparse
import hashlib
import importlib.util
import io
from pathlib import Path
import sys
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.dataset import read_json,write_json
from multiview_rcnn_small.geometry import Grid,source_grid,projected_truth,detector_rays
from multiview_rcnn_small.continuous_masks import project_roi_instances
from multiview_rcnn_small.composed import predict_small_path,combine_paths
from multiview_rcnn_small.small_head import SmallRawROIHead
from multiview_rcnn_small.evaluation_small import calibrate_small_path,selection_key
from segmentation.evaluation import load_inference_groups

spec=importlib.util.spec_from_file_location('small_native_geometry_metrics',ROOT/'Tools/develop-rcnn-validation.py')
helpers=importlib.util.module_from_spec(spec);spec.loader.exec_module(helpers)
WORLD_GRID=Grid((1,1,1),np.ones(3),np.full(3,.5))


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def project_world_instances(method,boxes,masks,camera,view,mask_threshold=.7,rays_pair=None):
    boxes=np.asarray(boxes,dtype=float).reshape(-1,6)
    if not len(boxes):return []
    if method==3:return helpers.project_instances_roi(boxes,None,WORLD_GRID,camera,view,rays_pair=rays_pair)
    probabilities=np.asarray(masks,dtype=np.float32)
    return project_roi_instances(boxes,probabilities,WORLD_GRID,camera,view,mask_threshold,rays_pair=rays_pair)


def native_summary(rows,groups):
    strict=helpers.evaluate_iou_records(rows,0.)
    bbox=helpers.evaluate_iou_records(rows,0.,match_key='bbox_matches_at_0_5')
    sizes=helpers.size_bucket_diagnostics(rows,groups,0.)['buckets']
    return {'strict_contour_iou07':strict,'bbox_iou05':bbox,'size_buckets':sizes}


def native_measure(method,compositions,base,base_masks,groups,truth_cache,base_projection_cache,mask_threshold,base_summary,folder):
    rows=[];volume_assets=[]
    for group in groups:
        identifier=group['volume_id'];composition=compositions[identifier];original=base[identifier]
        boxes=composition['boxes_mm'];scores=composition['scores'];count=composition['base_count']
        np.testing.assert_array_equal(boxes[:count],np.asarray(original['base_boxes_mm']).reshape(-1,6))
        np.testing.assert_array_equal(scores[:count],np.asarray(original['base_scores']))
        small_masks=composition['roi_masks'][count:] if method==4 else None
        for view in group['views']:
            key=(identifier,view['view_index']);truth=truth_cache[key]
            rays=detector_rays(group['camera'],view) if len(boxes)>count else None
            extra=project_world_instances(method,boxes[count:],small_masks,group['camera'],view,mask_threshold,rays)
            predicted=base_projection_cache[key]+extra
            record=helpers.iou_record(truth,predicted,scores)
            record.update(volume_id=identifier,photons=group['photons'],view_index=view['view_index'])
            rows.append(record)
        record_path=folder/f'{identifier}_composed_instances.npz'
        np.savez_compressed(record_path,boxes_mm=boxes,scores=scores,sources=np.asarray(composition['sources']),
            source_indices=composition['source_indices'],base_count=np.asarray(count),
            roi_masks=np.asarray(composition['roi_masks'],dtype=np.float32) if method==4 else np.empty(0,np.float32))
        volume_assets.append({'volume_id':identifier,'path':str(record_path),'sha256':sha(record_path)})
    measured=native_summary(rows,groups)
    preservation={}
    for size in ('4','6'):
        preservation[size]={}
        for representation in ('strict_contour_iou_0_7','bbox_iou_0_5'):
            old=base_summary['size_buckets'][representation].get(size,{'tp':0,'fn':0})
            new=measured['size_buckets'][representation].get(size,{'tp':0,'fn':0})
            preservation[size][representation]={'base_tp':old['tp'],'composed_tp':new['tp'],
                'tp_delta':new['tp']-old['tp'],'base_fn':old['fn'],'composed_fn':new['fn']}
    measured.update(base_only=base_summary,preservation_4_6mm=preservation,
                    base_prefix_preserved_exactly=True,mask_threshold_base=mask_threshold,mask_threshold_small=mask_threshold,
                    composed_instance_assets=volume_assets)
    write_json(folder/'native_iou_records.json',{'rows':[helpers.serialize_record(row) for row in rows]})
    return measured


def candidate_rank(candidate):
    metrics=candidate['center_metrics']
    return (candidate['accepted'],metrics['f1'],candidate['recall_2mm'] or 0.,metrics['precision'],
            candidate['volumeBA'] or 0.,-metrics['fp'])


def evaluate(checkpoints,base_path,cache_path,output,device='cuda',refine_choices=(False,True)):
    output=Path(output).resolve()
    if output.exists() and any(output.iterdir()):raise ValueError('Native-validation output must be new or empty')
    output.mkdir(parents=True,exist_ok=True);(output/'snapshots').mkdir(exist_ok=True)
    base_data=read_json(base_path);cache=read_json(cache_path);protocol_path=Path(base_data['protocol']);protocol=read_json(protocol_path)
    if (base_data['partition']!='validation' or base_data['protocol_sha256']!=sha(protocol_path)
            or cache['protocol_sha256']!=sha(protocol_path) or cache['status']!='complete'):
        raise ValueError('Complete shared TRAIN/VAL cache and frozen BASE VAL contract required')
    method=int(base_data['method']);base={row['volume_id']:row for row in base_data['records']}
    if set(base)!=set(protocol['validation_volume_ids']):raise ValueError('BASE must cover exact validation IDs')
    cached={row['volume_id']:row for row in cache['groups'] if row['split']=='validation'}
    if set(cached)!=set(base) or set(cached)&set(protocol['test_volume_ids']):raise ValueError('Cached inference scope differs from VAL20')
    groups=load_inference_groups(protocol_path,protocol['validation_volume_ids'])
    base_masks={};assets=[]
    for group in groups:
        identifier=group['volume_id'];metadata=cached[identifier]
        group['defects']=metadata['defects']
        record=base[identifier]
        if sha(record['base_raw_cache'])!=record['base_raw_cache_sha256']:raise ValueError('BASE raw prediction cache changed')
        with np.load(record['base_raw_cache'],allow_pickle=False) as raw:
            base_masks[identifier]=(raw['roi_masks'][record['base_prediction_indices_in_raw_cache']]
                                    if method==4 else None)
        assets.extend([{'path':metadata['stats_npy'],'sha256':sha(metadata['stats_npy'])},
                       {'path':metadata['candidates_npz'],'sha256':sha(metadata['candidates_npz'])},
                       {'path':record['base_raw_cache'],'sha256':record['base_raw_cache_sha256']}])
    mask_threshold=float(base_data['base_thresholds']['mask'])
    truth_cache={};base_projection_cache={};base_rows=[]
    for group in groups:
        identifier=group['volume_id'];record=base[identifier];boxes=np.asarray(record['base_boxes_mm']).reshape(-1,6)
        for view in group['views']:
            key=(identifier,view['view_index'])
            truth=projected_truth(group['defects'],group['camera'],view) if group['defects'] else []
            predicted=project_world_instances(method,boxes,base_masks[identifier],group['camera'],view,mask_threshold)
            truth_cache[key]=truth;base_projection_cache[key]=predicted
            row=helpers.iou_record(truth,predicted,np.asarray(record['base_scores']))
            row.update(volume_id=identifier,photons=group['photons'],view_index=view['view_index']);base_rows.append(row)
    base_native=native_summary(base_rows,groups)
    frozen=read_json(base_data['frozen_profile']);expected=frozen['validation_selection']['metrics']
    source=base_native['bbox_iou05'] if method==3 else base_native['strict_contour_iou07']
    for key in ('tp','fp','fn'):assert source[key]==expected['bbox_'+key if method==3 else key],f'Frozen BASE native {key} changed'
    implementation={str(path.relative_to(ROOT)):sha(path) for path in [Path(__file__),ROOT/'Tools/develop-rcnn-validation.py',
        *(ROOT/'Implement/multiview_rcnn_small'/name for name in ('composed.py','small_head.py','patches.py','geometry.py','continuous_masks.py','sparse_projection.py','evaluation_small.py'))]}
    report={'status':'running','scope':'validation_only','method':method,'protocol':str(protocol_path.resolve()),
        'protocol_sha256':sha(protocol_path),'validation_volume_ids':protocol['validation_volume_ids'],
        'base_records':str(Path(base_path).resolve()),'base_records_sha256':sha(base_path),
        'patch_cache':str(Path(cache_path).resolve()),'patch_cache_sha256':sha(cache_path),
        'frozen_base_profile':base_data['frozen_profile'],'frozen_base_profile_sha256':base_data['frozen_profile_sha256'],
        'base_native_metrics':base_native,'mask_threshold_base':mask_threshold,'mask_threshold_small':mask_threshold,
        'probability_rescaling_performed':False,'test_used_for_selection':False,'base_inference_performed':False,
        'implementation_sha256':implementation,'source_assets':assets,'candidates':[],'selected':None}
    write_json(output/'native_validation.json',report);device=torch.device(device);torch.set_num_threads(4)
    for checkpoint_index,checkpoint in enumerate(checkpoints):
        payload=Path(checkpoint).read_bytes();snapshot=output/'snapshots'/f'{checkpoint_index:02d}_{Path(checkpoint).name}'
        snapshot.write_bytes(payload);saved=torch.load(io.BytesIO(payload),map_location='cpu',weights_only=True)
        if saved.get('schema')!='small_raw_roi_rcnn_v1' or saved['method']!=method:raise ValueError('Head checkpoint schema/method differs')
        contract=saved['contract']
        if contract['cache_sha256']!=sha(cache_path) or contract['base_records_sha256']!=sha(base_path):
            raise ValueError('Head training cache or frozen BASE records differ')
        head=SmallRawROIHead(**saved['model_config']).to(device);head.load_state_dict(saved['state_dict'],strict=True);head.eval()
        for refine in refine_choices:
            folder=output/f'candidate_{checkpoint_index:02d}_epoch_{saved["epoch"]:03d}_refine_{int(refine)}';folder.mkdir()
            predictions={};records=[]
            for group in groups:
                identifier=group['volume_id'];metadata=cached[identifier]
                statistics=np.load(metadata['stats_npy'],mmap_mode='r')
                with np.load(metadata['candidates_npz'],allow_pickle=False) as raw:centers=raw['centers_world_mm']
                prediction=predict_small_path(head,np.array(statistics,dtype=np.float32),source_grid(metadata['grid']),centers,device,refine)
                predictions[identifier]=prediction
                records.append({**base[identifier],'small_boxes_mm':prediction['boxes_mm'],'small_scores':prediction['scores']})
            calibration=calibrate_small_path(records,protocol['validation_volume_ids'],protocol['train_volume_ids']+protocol['test_volume_ids'])
            write_json(folder/'score_calibration.json',calibration)
            chosen=calibration['selected'] or calibration['diagnostic_best'];thresholds=chosen['thresholds']
            if set(thresholds)!={'2mm'}:raise ValueError('This controlled composed runtime expects one2mm small score threshold')
            threshold=float(thresholds['2mm']);compositions={}
            for group in groups:
                identifier=group['volume_id'];prediction=predictions[identifier];record=base[identifier]
                compositions[identifier]=combine_paths(record['base_boxes_mm'],record['base_scores'],prediction['boxes_mm'],prediction['scores'],threshold,
                    base_masks[identifier],prediction['roi_masks'])
            native=native_measure(method,compositions,base,base_masks,groups,truth_cache,base_projection_cache,mask_threshold,base_native,folder)
            metrics=chosen['metrics']
            candidate={'checkpoint':str(snapshot),'checkpoint_sha256':hashlib.sha256(payload).hexdigest(),
                'source_checkpoint':str(Path(checkpoint).resolve()),'epoch':saved['epoch'],'refine_boxes':refine,
                'small_threshold':threshold,'small_thresholds':thresholds,'center_metrics':metrics['physical_center'],
                'recall_2mm':metrics['recall_2mm'],'volumeBA':metrics['volume_balanced_accuracy'],
                'metrics':metrics,'native_metrics':native,'accepted':calibration['accepted'],
                'score_calibration':str(folder/'score_calibration.json')}
            report['candidates'].append(candidate);write_json(output/'native_validation.json',report)
            print('CANDIDATE',{'method':method,'epoch':saved['epoch'],'refine':refine,'accepted':candidate['accepted'],
                'small_threshold':threshold,'center':candidate['center_metrics'],'recall2mm':candidate['recall_2mm'],
                'native_contour':native['strict_contour_iou07']['f1'],'native_bbox':native['bbox_iou05']['f1']},flush=True)
        del head,saved
        if device.type=='cuda':torch.cuda.empty_cache()
    feasible=[candidate for candidate in report['candidates'] if candidate['accepted']]
    report.update(status='complete',accepted=bool(feasible),selected=max(feasible,key=candidate_rank) if feasible else None,
        diagnostic_best=max(report['candidates'],key=candidate_rank),
        gates={'minimum_recall_2mm':.7,'minimum_overall_center_precision':.8,'minimum_volumeBA':.8},
        selection_policy='Among gated candidates maximize original-ellipsoid centerF1; then2mmrecall/precision/BA/fewerFP. Native masks/boxes retained as separate measurements.')
    if any(sha(ROOT/path)!=value for path,value in implementation.items()):raise ValueError('Inference runtime changed during audit')
    write_json(output/'native_validation.json',report);return output/'native_validation.json'


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--checkpoints',type=Path,nargs='+',required=True);parser.add_argument('--base-records',type=Path,required=True)
    parser.add_argument('--patch-cache',type=Path,required=True);parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--device',choices=('cuda','cpu'),default='cuda');parser.add_argument('--refine',choices=('both','true','false'),default='both')
    args=parser.parse_args();choices=(False,True) if args.refine=='both' else (args.refine=='true',)
    print(evaluate(args.checkpoints,args.base_records,args.patch_cache,args.output,args.device,choices))


if __name__=='__main__':main()
