"""Select RCNN checkpoint/thresholds on native validation minus frozen test IDs.

Inference never receives GT targets. GT is used only for independent geometric
evaluation. Historical native train/test IDs are never added to calibration.
The older checkpoints overlap the new common test in training, so this script
is diagnostic evidence, not the final four-method generalization benchmark.
"""
import argparse
import gc
import copy
import hashlib
import itertools
import json
from pathlib import Path
import shutil
import sys
import time
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import group_tensors,load_groups,read_json,write_json
from multiview_rcnn.geometry import (projected_truth,project_instances,targets_on_grid,
                                    detector_rays,box_world,project_points,ray_box,rotation,ellipsoid)
from multiview_rcnn.continuous_masks import REPRESENTATION,project_roi_instances,roi_world_boxes

DEFAULT_RUNS={3:ROOT/'Data/output/method_3/run_20261109_144947_931154',
              4:ROOT/'Data/output/method_4/run_20261112_113558_782905'}


def box_iou_nd(truth_boxes,predicted_boxes):
    first,second=np.asarray(truth_boxes,dtype=float),np.asarray(predicted_boxes,dtype=float)
    dimensions=first.shape[1]//2
    intersection=np.maximum(0,np.minimum(first[:,None,dimensions:],second[None,:,dimensions:])-
                            np.maximum(first[:,None,:dimensions],second[None,:,:dimensions])).prod(-1)
    first_area=np.maximum(0,first[:,dimensions:]-first[:,:dimensions]).prod(-1)
    second_area=np.maximum(0,second[:,dimensions:]-second[:,:dimensions]).prod(-1)
    return intersection/np.maximum(1e-12,first_area[:,None]+second_area[None,:]-intersection)


def boxes_from_masks(masks):
    boxes=[]
    for mask in masks:
        yy,xx=np.where(mask)
        boxes.append([xx.min(),yy.min(),xx.max()+1,yy.max()+1] if len(xx) else [0,0,0,0])
    return np.asarray(boxes,dtype=float).reshape(-1,4)


def matches_for_matrix(matrix,threshold):
    result=[(float(matrix[i,j]),int(i),int(j)) for i,j in zip(*np.where(matrix>=threshold))]
    result.sort(key=lambda value:(-value[0],value[1],value[2]))
    return result


def iou_record(truth_masks,predicted_masks,scores):
    truth=[np.asarray(mask,dtype=bool) for mask in truth_masks if np.asarray(mask).any()]
    visible=np.asarray([np.asarray(mask).any() for mask in predicted_masks],dtype=bool)
    overlaps=np.zeros((len(truth),len(predicted_masks)),dtype=np.float64)
    truth_boxes,predicted_boxes=boxes_from_masks(truth),boxes_from_masks(predicted_masks)
    truth_areas=[int(np.count_nonzero(mask)) for mask in truth]
    predicted_areas=[int(np.count_nonzero(mask)) for mask in predicted_masks]
    for left,first in enumerate(truth):
        for right,second in enumerate(predicted_masks):
            if not visible[right]:continue
            low=np.maximum(truth_boxes[left,:2],predicted_boxes[right,:2]).astype(int)
            high=np.minimum(truth_boxes[left,2:],predicted_boxes[right,2:]).astype(int)
            if (high<=low).any():continue
            x0,y0=low;x1,y1=high
            intersection=int(np.count_nonzero(first[y0:y1,x0:x1] & second[y0:y1,x0:x1]))
            overlaps[left,right]=intersection/(truth_areas[left]+predicted_areas[right]-intersection)
    candidates=matches_for_matrix(overlaps,.7)
    bbox_iou=box_iou_nd(truth_boxes,predicted_boxes)
    return {'truth_count':len(truth),'scores':np.asarray(scores,dtype=float),'visible':visible,
            'iou':overlaps,'matches_at_0_7':candidates,'bbox_iou':bbox_iou,
            'bbox_matches_at_0_5':matches_for_matrix(bbox_iou,.5)}


def project_instances_roi(boxes,masks,grid,camera,view,threshold=.5,rays_pair=None,mask_active=None):
    """Exact geometry.py projection with conservative detector ROI pruning.

    For a box wholly between source/detector, perspective coordinate extrema
    occur at its corners. A two-pixel pad is conservative; source-plane boxes
    use the complete detector. The same per-pixel slab intersection, ray steps
    and nearest-voxel rule are retained, so this does not approximate contours.
    """
    source,rays=detector_rays(camera,view) if rays_pair is None else rays_pair
    width,height=camera['size'];result=[]
    for index,box in enumerate(boxes):
        low,high=box_world(box,grid)
        corners=np.asarray(list(itertools.product(*zip(low,high))),dtype=float)
        local=corners.copy();local[:,2]-=view['scan_z_mm']
        depth=(local@rotation(camera['axis'],-view['gantry_angle_deg']).T)[:,1]+camera['sod']
        if depth.min()>0 and depth.max()<camera['entrance_sdd']:
            u,v,_=project_points(corners,camera,view)
            x0=max(0,int(np.floor(u.min()))-2);x1=min(width,int(np.ceil(u.max()))+3)
            y0=max(0,int(np.floor(v.min()))-2);y1=min(height,int(np.ceil(v.max()))+3)
        else:x0,y0,x1,y1=0,0,width,height
        output=np.zeros((height,width),dtype=bool)
        if x1<=x0 or y1<=y0:
            result.append(output);continue
        local_rays=rays[y0:y1,x0:x1]
        near,far,hit=ray_box(source,local_rays,low,high)
        if masks is None:
            output[y0:y1,x0:x1]=hit;result.append(output);continue
        mask=masks[index] if masks.dtype==np.bool_ else masks[index]>=threshold
        active=bool(mask_active[index]) if mask_active is not None else bool(mask.any())
        if not active or not hit.any():result.append(output);continue
        yy,xx=np.where(hit);selected=local_rays[yy,xx]
        start,end=near[yy,xx],far[yy,xx]
        lengths=(end-start)*np.linalg.norm(selected,axis=-1)
        steps=max(1,int(np.ceil(lengths.max()/(grid.spacing.min()/2))))
        found=np.zeros(len(yy),dtype=bool);edge=grid.origin-grid.spacing/2
        for step in range(steps+1):
            t=start+(end-start)*step/steps
            voxel=np.floor((source+selected*t[:,None]-edge)/grid.spacing).astype(int)
            inside=((voxel>=0)&(voxel<np.asarray(grid.size))).all(-1);vx=voxel[inside]
            found[inside]|=mask[vx[:,2],vx[:,1],vx[:,0]]
        output[yy+y0,xx+x0]=found;result.append(output)
    return result


def save_prediction_cache(path,boxes,scores,masks,model,checkpoint_digest,input_digest,
                          roi_masks=None,world_boxes=None):
    payload={'boxes':boxes,'scores':scores,'checkpoint_sha256':np.asarray(checkpoint_digest),
             'input_contract_sha256':np.asarray(input_digest)}
    if masks is None:payload['masks']=np.empty(0,dtype=np.float32)
    else:
        bounds=np.asarray([model._bounds(torch_box,tuple(masks.shape[-3:]))
                           for torch_box in __import__('torch').as_tensor(boxes)],dtype=int).reshape(-1,6)
        payload['mask_shape']=np.asarray(masks.shape[-3:]);payload['mask_bounds']=bounds
        for index,(x0,y0,z0,x1,y1,z1) in enumerate(bounds):
            payload[f'mask_{index}']=masks[index,z0:z1,y0:y1,x0:x1]
    if roi_masks is not None:
        payload.update(roi_masks=roi_masks,roi_world_boxes=world_boxes,mask_representation=np.asarray(REPRESENTATION))
    np.savez_compressed(path,**payload)


def load_prediction_cache(path,checkpoint_digest,input_digest,allow_legacy=False,include_roi=False):
    with np.load(path,allow_pickle=False) as stored:
        if 'checkpoint_sha256' in stored:
            if str(stored['checkpoint_sha256'])!=checkpoint_digest or str(stored['input_contract_sha256'])!=input_digest:
                raise ValueError('Raw prediction cache differs from frozen checkpoint/input')
        elif not allow_legacy:raise ValueError('Raw prediction cache has no source identity')
        boxes,scores=stored['boxes'],stored['scores']
        if 'masks' in stored:masks=stored['masks'];masks=None if masks.size==0 else masks
        else:
            masks=np.zeros((len(boxes),*stored['mask_shape'].tolist()),dtype=np.float32)
            for index,(x0,y0,z0,x1,y1,z1) in enumerate(stored['mask_bounds']):
                masks[index,z0:z1,y0:y1,x0:x1]=stored[f'mask_{index}']
        roi_masks=stored['roi_masks'] if 'roi_masks' in stored else None
    return (boxes,scores,masks,roi_masks) if include_roi else (boxes,scores,masks)


def identical_model_weights(first,second):
    """Serialization bytes differ for embedded-best/latest; compare tensors."""
    import torch
    return (first['model_config']==second['model_config']
            and first['state_dict'].keys()==second['state_dict'].keys()
            and all(torch.equal(value,second['state_dict'][key]) for key,value in first['state_dict'].items()))


def size_bucket_diagnostics(records,groups,score_threshold):
    """GT-size recall keeps false positives aggregate and never changes matching."""
    groups_by_id={(group['volume_id'],group['photons']):group for group in groups}
    result={name:{} for name in ('strict_contour_iou_0_7','bbox_iou_0_5')}
    for record in records:
        group=groups_by_id[(record['volume_id'],record['photons'])]
        defects=group['defects']
        if len(defects)!=record['truth_count']:
            view=next(view for view in group['views'] if view['view_index']==record['view_index'])
            defects=[defect for defect,mask in zip(defects,projected_truth(defects,group['camera'],view)) if mask.any()]
        assert len(defects)==record['truth_count']
        sizes=[float(defect['diameter_mm']) if defect['shape']=='sphere'
               else float(max(defect['axis_diameters_mm'])) for defect in defects]
        active=np.asarray(record['visible']) & (np.asarray(record['scores'])>=score_threshold)
        for name,key in (('strict_contour_iou_0_7','matches_at_0_7'),('bbox_iou_0_5','bbox_matches_at_0_5')):
            used_truth,used_predictions=set(),set()
            for _,truth,prediction in record[key]:
                if not active[prediction] or truth in used_truth or prediction in used_predictions:continue
                used_truth.add(truth);used_predictions.add(prediction)
            for index,size in enumerate(sizes):
                bucket=result[name].setdefault(f'{size:g}',{'max_axis_diameter_mm':size,'truth_instances':0,'tp':0,'fn':0})
                bucket['truth_instances']+=1;bucket['tp']+=int(index in used_truth);bucket['fn']+=int(index not in used_truth)
    for buckets in result.values():
        for bucket in buckets.values():bucket['recall']=bucket['tp']/bucket['truth_instances']
    return {'size_definition':'sphere diameter; ellipsoid maximum axis diameter in mm',
            'false_positives':'Aggregate FP retained in selected metrics; no arbitrary GT-size assignment.',
            'score_threshold':score_threshold,'buckets':result}


def physical_center_record(group,boxes,scores):
    """Fixed original GT ellipsoids, with one-to-one nearest-quadric matches."""
    grid=group['feature_grid'];edge=grid.origin-grid.spacing/2
    predicted_centers=edge+(np.asarray(boxes)[:,:3]+np.asarray(boxes)[:,3:])/2*grid.spacing
    centers,inverses,sizes=[],[],[]
    for defect in group['defects']:
        center,inverse,extent=ellipsoid(defect)
        low=np.maximum(0,(center-extent-edge)/grid.spacing)
        high=np.minimum(grid.size,(center+extent-edge)/grid.spacing)
        if (high<=low).any():continue
        centers.append(center);inverses.append(inverse)
        sizes.append(float(defect['diameter_mm']) if defect['shape']=='sphere'
                     else float(max(defect['axis_diameters_mm'])))
    centers=np.asarray(centers).reshape(-1,3);inverses=np.asarray(inverses).reshape(-1,3,3)
    delta=predicted_centers[None]-centers[:,None]
    distance=np.sqrt(np.maximum(0,np.einsum('npi,nij,npj->np',delta,inverses,delta)))
    return {'truth_count':len(centers),'scores':np.asarray(scores,dtype=float),
        'visible':np.ones(len(boxes),dtype=bool),'normalized_ellipsoid_radius':distance,
        'center_matches':matches_for_matrix(1-distance,0.),'truth_sizes_mm':sizes,
        'volume_id':group['volume_id'],'photons':group['photons']}


def physical_center_diagnostics(records,score_threshold):
    aggregate=evaluate_iou_records(records,score_threshold,match_key='center_matches');buckets={}
    for record in records:
        active=record['visible'] & (record['scores']>=score_threshold)
        used_truth,used_predictions=set(),set()
        for _,truth,prediction in record['center_matches']:
            if not active[prediction] or truth in used_truth or prediction in used_predictions:continue
            used_truth.add(truth);used_predictions.add(prediction)
        for index,size in enumerate(record['truth_sizes_mm']):
            bucket=buckets.setdefault(f'{size:g}',{'max_axis_diameter_mm':size,'tp':0,'fn':0})
            bucket['tp']+=int(index in used_truth);bucket['fn']+=int(index not in used_truth)
    for bucket in buckets.values():bucket['recall']=bucket['tp']/(bucket['tp']+bucket['fn'])
    return {'criterion':'predicted 3D center inside ORIGINAL analytic GT ellipsoid (quadric <=1), one-to-one ascending normalized ellipsoid radius',
            'not_used_for_checkpoint_or_threshold_selection':True,'score_threshold':score_threshold,
            'metrics':aggregate,'size_buckets':buckets}


def evaluate_iou_records(records,score_threshold,match_key='matches_at_0_7'):
    """Exact global descending-IoU>=.7 matching after filtering fixed scores."""
    counts={key:0 for key in ('tp','fp','fn','presence_tp','presence_fp','presence_tn','presence_fn',
                             'image_count','truth_instances','predicted_instances')}
    for record in records:
        active=record['visible'] & (record['scores']>=score_threshold)
        used_truth,used_predictions=set(),set()
        for _,truth,prediction in record[match_key]:
            if not active[prediction] or truth in used_truth or prediction in used_predictions:continue
            used_truth.add(truth);used_predictions.add(prediction)
        truth_count,predicted_count=record['truth_count'],int(active.sum())
        counts['tp']+=len(used_truth);counts['fp']+=predicted_count-len(used_truth)
        counts['fn']+=truth_count-len(used_truth);counts['truth_instances']+=truth_count
        counts['predicted_instances']+=predicted_count;counts['image_count']+=1
        key=('presence_tp' if predicted_count else 'presence_fn') if truth_count else ('presence_fp' if predicted_count else 'presence_tn')
        counts[key]+=1
    tp,fp,fn=counts['tp'],counts['fp'],counts['fn']
    positive=counts['presence_tp']+counts['presence_fn'];negative=counts['presence_tn']+counts['presence_fp']
    sensitivity=counts['presence_tp']/positive if positive else None
    specificity=counts['presence_tn']/negative if negative else None
    return {**counts,'precision':tp/(tp+fp) if tp+fp else None,'recall':tp/(tp+fn) if tp+fn else None,
            'f1':2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.,
            'presence_accuracy':(counts['presence_tp']+counts['presence_tn'])/counts['image_count'] if counts['image_count'] else None,
            'presence_recall':sensitivity,'presence_specificity':specificity,
            'presence_balanced_accuracy':(sensitivity+specificity)/2 if sensitivity is not None and specificity is not None else None}


def threshold_candidates(scores):
    # All observed float32 confidence events plus explicit baseline/endpoints.
    return sorted({0.,.01,.05,.1,.2,.3,.5,.7,.8,.9,.95,.975,.99,.995,1.,
                   *(float(score) for score in scores if np.isfinite(score))})


def rank_candidate(candidate):
    metric=candidate['metrics']
    if candidate.get('method')==3:
        return (metric['bbox_f1'],metric['presence_balanced_accuracy'] or 0.,metric['bbox_recall'] or 0.,
                metric['bbox_precision'] or 0.,-metric['bbox_fp'],candidate['score_threshold'])
    return (metric['f1'],metric['presence_balanced_accuracy'] or 0.,metric['recall'] or 0.,
            metric['precision'] or 0.,-metric['fp'],candidate['score_threshold'],
            -abs(candidate['mask_threshold']-.5))


def serialize_record(record):
    return {key:value.tolist() if isinstance(value,np.ndarray) else value for key,value in record.items()}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--protocol',type=Path,default=ROOT/'Data/output/development_20261112/protocol.json')
    parser.add_argument('--output-directory',type=Path,default=ROOT/'Data/output/development_20261112/method3_4_native_validation')
    parser.add_argument('--methods',nargs='+',type=int,choices=(3,4),default=[3,4])
    parser.add_argument('--device',default='cuda',choices=('cuda','cpu'))
    parser.add_argument('--scope',choices=('native_validation','common_validation'),default='native_validation')
    parser.add_argument('--run3',type=Path)
    parser.add_argument('--run4',type=Path)
    parser.add_argument('--config3',type=Path)
    parser.add_argument('--config4',type=Path)
    parser.add_argument('--minimum-completed-epoch',type=int,default=0)
    parser.add_argument('--reuse-snapshots',action='store_true',
                        help='Reuse previously frozen checkpoints/cache instead of copying current training weights')
    args=parser.parse_args()
    import torch
    from multiview_rcnn.model import MultiViewRCNN
    torch.set_num_threads(4)
    device=torch.device(args.device)
    protocol=read_json(args.protocol)
    frozen_test=set(protocol['test_volume_ids'])
    output=args.output_directory.resolve();output.mkdir(parents=True,exist_ok=True)
    overall={'status':'running','protocol':str(args.protocol.resolve()),'protocol_sha256':hashlib.sha256(args.protocol.read_bytes()).hexdigest(),
             'scope':('common validation only; frozen test untouched' if args.scope=='common_validation'
                      else 'native validation minus all frozen common test IDs; diagnostic only'),
             'no_final_test_predictions_or_metric_tuning':True,'methods':{},
             'checkpoint_candidates':['saved best model.pt (training selection contract retained)','latest completed resume.pt weights'],
             'object_iou_threshold':.7,'mask_threshold_candidates':[.3,.5,.7],
             'additional_metrics':{'2d_bbox_iou':.5,'3d_bbox_iou':.5},
             'selection':'Method3 maximize validation2DbboxF1 (3Dbbox/strictcontour also retained); Method4 maximize strictcontourF1. Ties presence balanced accuracy, recall, precision, fewer FP, higher score; mask nearer .5'}
    write_json(output/'selection.json',overall)
    for method in args.methods:
        started=time.perf_counter();run=(getattr(args,f'run{method}') or DEFAULT_RUNS[method]).resolve()
        configured=getattr(args,f'config{method}')
        config_path=configured or (run/'configuration.json' if args.scope=='common_validation'
                                   else ROOT/f'Data/input/method_{method}/config.json')
        settings,all_groups=load_groups(config_path)
        # Atomic training writers replace complete files. A private copy keeps
        # best/latest candidate identities stable while training continues.
        snapshots={}
        names=('resume.pt',) if args.scope=='common_validation' else ('model.pt','resume.pt')
        for name in names:
            source=run/'training'/name
            target=output/'checkpoint_snapshots'/f'method_{method}_{name}'
            target.parent.mkdir(parents=True,exist_ok=True)
            if not (args.reuse_snapshots and target.exists()):shutil.copyfile(source,target)
            snapshots[name]=target
        latest_metadata=torch.load(snapshots['resume.pt'],map_location='cpu',weights_only=True)
        assert latest_metadata['completed_epoch']>=args.minimum_completed_epoch,'Training has not reached requested snapshot epoch'
        latest_completed_epoch=int(latest_metadata['completed_epoch'])
        if args.scope=='common_validation':
            # Resume embeds the matching best checkpoint, avoiding a race where
            # a newly replaced model.pt is one epoch ahead of resume.pt.
            target=output/'checkpoint_snapshots'/f'method_{method}_model.pt'
            torch.save(latest_metadata['best_checkpoint'],target)
            snapshots['model.pt']=target
        del latest_metadata
        reference=torch.load(snapshots['model.pt'],map_location='cpu',weights_only=True)
        assert settings['source_data_generation_directory']==protocol['source_data_generation_directory']
        assert settings['source_data_generation_directory']==reference['source_data_generation_directory']
        for key,value in reference['input_contract'].items():
            actual=(hashlib.sha256(Path(settings['normal_reference_path']).read_bytes()).hexdigest()
                    if key=='normal_reference_sha256' else settings.get(key))
            assert actual==value,f'Input contract changed: {key}'
        native_validation=set(reference['splits']['validation'])
        if args.scope=='common_validation':
            assert native_validation==set(protocol['validation_volume_ids'])
            assert set(reference['splits']['train'])==set(protocol['train_volume_ids'])
            assert not (set(reference['splits']['train']) & frozen_test)
            allowed=set(protocol['validation_volume_ids'])
        else:
            allowed=native_validation-frozen_test
        selected=[g for g in all_groups if g['volume_id'] in allowed]
        assert allowed and set(g['volume_id'] for g in selected)==allowed and not (allowed & frozen_test)
        method_report={'native_validation_ids':sorted(native_validation),'calibration_volume_ids':sorted(allowed),
            'excluded_frozen_test_ids':sorted(native_validation & frozen_test),'calibration_groups':len(selected),
            'normal_volumes':sum(not bool(g['defects']) for g in selected),
            'defective_volumes':sum(bool(g['defects']) for g in selected),'source_run':str(run),
            'test_overlap_in_historical_model_training':sorted(set(reference['splits']['train']) & frozen_test),
            'input_contract':reference['input_contract'],
            'latest_snapshot_completed_epoch':latest_completed_epoch,
            'candidates':[]}
        input_digest=hashlib.sha256(json.dumps({'input_contract':reference['input_contract'],
            'source':reference['source_data_generation_directory']},sort_keys=True).encode()).hexdigest()
        evaluation_digest=hashlib.sha256(json.dumps({'protocol_sha256':overall['protocol_sha256'],
            'scope':args.scope,'calibration_volume_ids':sorted(allowed),'contour_iou':.7,
            'bbox_iou':.5,'physical_center_criterion':'original_ellipsoid','mask_thresholds':[.5] if method==3 else [.3,.5,.7]},sort_keys=True).encode()).hexdigest()
        truth_cache={(g['volume_id'],v['view_index']):projected_truth(g['defects'],g['camera'],v) for g in selected for v in g['views']}
        prior_saved=None;prior_candidate=None
        for checkpoint_name in ('model.pt','resume.pt'):
            checkpoint=snapshots[checkpoint_name]
            saved=torch.load(checkpoint,map_location='cpu',weights_only=True)
            checkpoint_digest=hashlib.sha256(checkpoint.read_bytes()).hexdigest()
            epoch=int(saved.get('best_epoch',saved.get('completed_epoch')))
            folder=output/f'method_{method}'/f'{checkpoint_name.replace(".","_")}_epoch_{epoch:03d}'
            folder.mkdir(parents=True,exist_ok=True)
            source_checkpoint=(str(run/'training/resume.pt')+'::best_checkpoint'
                               if args.scope=='common_validation' and checkpoint_name=='model.pt'
                               else str(run/'training'/checkpoint_name))
            existing=read_json(folder/'candidate.json') if (folder/'candidate.json').exists() else None
            if existing and existing['checkpoint_sha256']==checkpoint_digest and existing.get('evaluation_contract_sha256')==evaluation_digest:
                candidate=existing
                print(f'REUSED Method{method} {checkpoint_name} epoch{epoch}: immutable completed candidate',flush=True)
            elif prior_saved is not None and identical_model_weights(prior_saved,saved):
                candidate=copy.deepcopy(prior_candidate)
                candidate.update(checkpoint=str(checkpoint),checkpoint_sha256=checkpoint_digest,
                    source_checkpoint=source_checkpoint,epoch=epoch,
                    evaluation_contract_sha256=evaluation_digest,
                    reused_identical_predictions_from=prior_candidate['checkpoint'],
                    identical_state_tensor_count=len(saved['state_dict']))
                for key in ('selected','baseline_score0_5_mask0_5'):
                    candidate[key].update(checkpoint=str(checkpoint),checkpoint_name=checkpoint_name,epoch=epoch)
                candidate['curve_file']=str(folder/'curves.json')
                reused_curves=read_json(prior_candidate['curve_file'])
                for row in reused_curves['rows']:row.update(checkpoint=str(checkpoint),checkpoint_name=checkpoint_name,epoch=epoch)
                write_json(folder/'curves.json',reused_curves);write_json(folder/'candidate.json',candidate)
                print(f'REUSED Method{method} {checkpoint_name} epoch{epoch}: all {len(saved["state_dict"])} state tensors identical',flush=True)
            else:candidate=None
            if candidate is not None:
                method_report['candidates'].append(candidate);prior_saved=saved;prior_candidate=candidate
                overall['methods'][str(method)]=method_report;write_json(output/'selection.json',overall)
                continue
            model_config=dict(saved['model_config']);model_config['pretrained']=False;model_config['score_threshold']=0.
            model=MultiViewRCNN(**model_config).to(device);model.load_state_dict(saved['state_dict']);model.eval()
            mask_thresholds=[.5] if method==3 else [.3,.5,.7]
            records={value:[] for value in mask_thresholds};records_3d=[];center_records=[];all_scores=[];cached_rows=[]
            for index,group in enumerate(selected):
                cache=folder/f'{group["volume_id"]}_photons_{group["photons"]}.npz'
                allow_legacy=bool(existing and existing['checkpoint_sha256']==checkpoint_digest)
                if cache.exists():
                    try:boxes,scores,masks,roi_masks=load_prediction_cache(cache,checkpoint_digest,input_digest,allow_legacy,include_roi=True)
                    except ValueError:cache.unlink()
                if not cache.exists():
                    images,samples,valid,targets,_=group_tensors(group,settings,device)
                    with torch.no_grad():prediction=model(images,samples,valid)
                    boxes=prediction['boxes'].cpu().numpy();scores=prediction['scores'].cpu().numpy()
                    masks=prediction['masks'].cpu().numpy() if method==4 else None
                    roi_masks=prediction['roi_masks'].cpu().numpy() if 'roi_masks' in prediction else None
                    save_prediction_cache(cache,boxes,scores,masks,model,checkpoint_digest,input_digest,
                        roi_masks=roi_masks,world_boxes=roi_world_boxes(boxes,group['feature_grid']) if roi_masks is not None else None)
                    del images,samples,valid,prediction,targets
                truth_boxes,_,_=targets_on_grid(group['defects'],group['feature_grid'])
                overlap3d=box_iou_nd(truth_boxes,boxes)
                record3d={'truth_count':len(truth_boxes),'scores':scores.astype(float),
                    'visible':np.ones(len(boxes),dtype=bool),'iou':overlap3d,
                    'matches_at_0_7':matches_for_matrix(overlap3d,.5),
                    'volume_id':group['volume_id'],'photons':group['photons'],'metric':'3d_bbox_iou_0_5'}
                records_3d.append(record3d)
                center_record=physical_center_record(group,boxes,scores)
                assert center_record['truth_count']==len(truth_boxes)
                center_records.append(center_record)
                all_scores.extend(scores.tolist());cached_rows.append({'volume_id':group['volume_id'],'photons':group['photons'],'raw_cache':str(cache),'raw_detections':len(boxes)})
                projection_masks=roi_masks if roi_masks is not None else masks
                binary_masks={cutoff:projection_masks>=cutoff for cutoff in mask_thresholds} if projection_masks is not None else {cutoff:None for cutoff in mask_thresholds}
                mask_active={cutoff:binary.reshape(len(boxes),-1).any(-1) if len(boxes) else np.zeros(0,bool)
                             for cutoff,binary in binary_masks.items()} if projection_masks is not None else {}
                for view in group['views']:
                    truth=truth_cache[(group['volume_id'],view['view_index'])]
                    rays_pair=detector_rays(group['camera'],view)
                    for mask_threshold in mask_thresholds:
                        projected=(project_roi_instances(boxes,binary_masks[mask_threshold],group['feature_grid'],group['camera'],view,mask_threshold,rays_pair=rays_pair)
                            if roi_masks is not None else project_instances_roi(boxes,binary_masks[mask_threshold],group['feature_grid'],group['camera'],view,
                            mask_threshold,rays_pair=rays_pair,mask_active=mask_active.get(mask_threshold)))
                        record=iou_record(truth,projected,scores);record.update(volume_id=group['volume_id'],photons=group['photons'],view_index=view['view_index'])
                        records[mask_threshold].append(record)
                print(f'Method{method} {checkpoint_name} epoch{epoch} calibration {index+1}/{len(selected)} {group["volume_id"]}: raw detections{len(boxes)}',flush=True)
                del masks,roi_masks,binary_masks,mask_active,projection_masks
            curves=[]
            for mask_threshold,rows in records.items():
                assert len(rows)==sum(len(g['views']) for g in selected)
                for score_threshold in threshold_candidates(all_scores):
                    metrics=evaluate_iou_records(rows,score_threshold)
                    bbox_metrics=evaluate_iou_records(rows,score_threshold,match_key='bbox_matches_at_0_5')
                    volume_metrics=evaluate_iou_records(records_3d,score_threshold)
                    center_metrics=evaluate_iou_records(center_records,score_threshold,match_key='center_matches')
                    metrics.update({f'bbox_{key}':bbox_metrics[key] for key in ('tp','fp','fn','precision','recall','f1')})
                    metrics.update({f'volume_bbox_{key}':volume_metrics[key] for key in ('tp','fp','fn','precision','recall','f1')})
                    metrics.update({f'physical_center_{key}':center_metrics[key] for key in ('tp','fp','fn','precision','recall','f1')})
                    curves.append({'method':method,'checkpoint':str(checkpoint),'checkpoint_name':checkpoint_name,'epoch':epoch,
                        'score_threshold':score_threshold,'mask_threshold':mask_threshold,
                        'metrics':metrics})
                write_json(folder/f'per_view_iou_mask_{mask_threshold:.1f}.json',{'rows':[serialize_record(row) for row in rows]})
            write_json(folder/'per_volume_3d_iou.json',{'rows':[serialize_record(row) for row in records_3d]})
            write_json(folder/'per_volume_physical_centers.json',{'rows':[serialize_record(row) for row in center_records]})
            chosen=max(curves,key=rank_candidate)
            baseline=next(row for row in curves if row['score_threshold']==.5 and row['mask_threshold']==.5)
            size_diagnostics=size_bucket_diagnostics(records[chosen['mask_threshold']],selected,chosen['score_threshold'])
            write_json(folder/'size_bucket_diagnostics.json',size_diagnostics)
            candidate={'checkpoint':str(checkpoint),'checkpoint_sha256':checkpoint_digest,
                'source_checkpoint':source_checkpoint,'evaluation_contract_sha256':evaluation_digest,
                'epoch':epoch,'raw_caches':cached_rows,'baseline_score0_5_mask0_5':baseline,'selected':chosen,'curve_file':str(folder/'curves.json'),
                'size_bucket_diagnostics':size_diagnostics,
                'physical_center_diagnostics':physical_center_diagnostics(center_records,chosen['score_threshold']),
                'mask_representation':REPRESENTATION if model.mask_roi_align else 'legacy feature-grid mask/box projection'}
            write_json(folder/'curves.json',{'rows':curves})
            write_json(folder/'candidate.json',candidate)
            method_report['candidates'].append(candidate)
            prior_saved=saved;prior_candidate=candidate
            print('CANDIDATE',json.dumps({'method':method,'epoch':epoch,'selected':chosen,'baseline':baseline},ensure_ascii=False),flush=True)
            overall['methods'][str(method)]=method_report;write_json(output/'selection.json',overall)
            del model,reference
            reference=None;gc.collect()
            if device.type=='cuda':torch.cuda.empty_cache()
        method_report['selected']=max((row['selected'] for row in method_report['candidates']),key=rank_candidate)
        method_report['elapsed_seconds']=time.perf_counter()-started
        overall['methods'][str(method)]=method_report;write_json(output/'selection.json',overall)
    overall['status']='complete';write_json(output/'selection.json',overall)
    print('SAVED',output/'selection.json',flush=True)


if __name__=='__main__':main()
