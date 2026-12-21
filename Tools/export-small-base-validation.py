"""Export immutable accepted v3 BASE VAL records from existing prediction caches."""
import argparse
import hashlib
from pathlib import Path
import sys
import numpy as np

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.dataset import read_json,write_json
from multiview_rcnn_small.geometry import feature_grid,ellipsoid
from multiview_rcnn_small.continuous_masks import roi_world_boxes
from multiview_rcnn_small.evaluation_small import prepare_validation_records,evaluate_thresholds
from segmentation.evaluation import load_inference_groups


def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def export(method,development,output,protocol_path):
    protocol=read_json(protocol_path);profile=development/f'method{method}_final/frozen_selection.json'
    selection=read_json(profile);report_path=Path(selection['validation_report']);report=read_json(report_path)
    if digest(report_path)!=selection['validation_report_sha256']:raise ValueError('Frozen base validation report changed')
    if digest(protocol_path)!=selection['protocol_sha256']:raise ValueError('Frozen protocol changed')
    chosen=report['methods'][str(method)]['selected']
    candidate=next(row for row in report['methods'][str(method)]['candidates'] if row['selected']==chosen)
    if chosen['score_threshold']!=selection['inference_score_threshold'] or chosen['mask_threshold']!=selection['mask_threshold']:
        raise ValueError('Accepted base thresholds differ from cached validation selection')
    settings=read_json(selection['configuration'])
    # This image/camera loader never opens GT. Original quadrics are read
    # explicitly for VALIDATION IDs only below, without touching TEST labels.
    groups=load_inference_groups(protocol_path,protocol['validation_volume_ids'])
    assert {group['volume_id'] for group in groups}==set(protocol['validation_volume_ids'])
    source=Path(protocol['source_data_generation_directory']);source_manifest=read_json(source/'dataset.json')
    volumes={volume['id']:volume for volume in source_manifest['volumes']}
    caches={(row['volume_id'],row['photons']):row['raw_cache'] for row in candidate['raw_caches']}
    records=[];assets=[]
    for group in groups:
        volume=volumes[group['volume_id']];annotation=Path(volume['defects_path'])
        annotation=annotation if annotation.is_absolute() else source/annotation
        defects=read_json(annotation)['defects'];cache=Path(caches[(group['volume_id'],group['photons'])])
        grid=feature_grid(group,settings.get('feature_grid_size',[80]*3),settings.get('feature_grid','detector_fov'))
        with np.load(cache,allow_pickle=False) as stored:
            if str(stored['checkpoint_sha256'])!=candidate['checkpoint_sha256']:
                raise ValueError('Prediction cache checkpoint identity differs')
            active=np.flatnonzero(stored['scores']>=selection['inference_score_threshold'])
            boxes=stored['boxes'][active];scores=stored['scores'][active]
            world=roi_world_boxes(boxes,grid)
            if 'roi_world_boxes' in stored:np.testing.assert_allclose(stored['roi_world_boxes'][active],world,rtol=0,atol=1e-10)
        centers=[];inverses=[];truth_boxes=[];sizes=[]
        for defect in defects:
            center,inverse,extent=ellipsoid(defect)
            centers.append(center.tolist());inverses.append(inverse.tolist());truth_boxes.append(np.concatenate((center-extent,center+extent)).tolist())
            sizes.append(float(defect['diameter_mm']) if defect['shape']=='sphere' else float(max(defect['axis_diameters_mm'])))
        records.append({'volume_id':group['volume_id'],'photons':group['photons'],'partition':'validation',
            'truth_centers_mm':centers,'truth_inverses_mm':inverses,'truth_boxes_mm':truth_boxes,'truth_sizes_mm':sizes,
            'truth_defect_ids':[defect.get('id') for defect in defects],
            'base_boxes_mm':world.tolist(),'base_scores':scores.tolist(),'base_feature_boxes':boxes.tolist(),
            'base_prediction_indices_in_raw_cache':active.tolist(),'base_raw_cache':str(cache),
            'base_raw_cache_sha256':digest(cache),'base_score_threshold':selection['inference_score_threshold'],
            'base_mask_threshold':selection['mask_threshold'],'feature_grid':grid.metadata(),
            'small_boxes_mm':[],'small_scores':[],'small_scales':[]})
        assets.extend([{'path':str(annotation),'sha256':digest(annotation)},{'path':str(cache),'sha256':digest(cache)}])
    prepared=prepare_validation_records(records,protocol['validation_volume_ids'],protocol['train_volume_ids']+protocol['test_volume_ids'])
    baseline=evaluate_thresholds(prepared,{},base_only=True)
    for target,prefix in (('physical_center','physical_center'),('bbox3d_iou05','volume_bbox')):
        for key in ('tp','fp','fn'):
            assert baseline[target][key]==chosen['metrics'][f'{prefix}_{key}'],f'Base {target} {key} differs'
    path=output/f'base_validation_records_method{method}.json'
    write_json(path,{'status':'complete','partition':'validation','method':method,
        'protocol':str(protocol_path.resolve()),'protocol_sha256':digest(protocol_path),
        'frozen_profile':str(profile),'frozen_profile_sha256':digest(profile),
        'base_checkpoint':selection['checkpoint'],'base_checkpoint_sha256':selection['checkpoint_sha256'],
        'cached_prediction_checkpoint_sha256':candidate['checkpoint_sha256'],
        'validation_report':str(report_path),'validation_report_sha256':digest(report_path),
        'base_thresholds':{'score':selection['inference_score_threshold'],'mask':selection['mask_threshold']},
        'base_only_metrics':baseline,'test_inference_or_annotation_access':False,
        'prediction_inference_performed':False,'source_assets':assets,'records':records})
    print({'method':method,'volume_groups':len(records),'base_count':sum(len(row['base_boxes_mm']) for row in records),
           'center':baseline['physical_center'],'bbox':baseline['bbox3d_iou05'],'path':str(path)},flush=True)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--development',type=Path,default=ROOT/'Data/output/development_20261112')
    parser.add_argument('--output',type=Path,default=ROOT/'Data/output/small_defect_20261112')
    args=parser.parse_args();args.output.mkdir(parents=True,exist_ok=True)
    for method in (3,4):export(method,args.development,args.output,args.development/'protocol.json')


if __name__=='__main__':main()
