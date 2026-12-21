"""Validation-only selection of an additive small-defect detector.

Accepted base boxes are immutable inputs. Small centers inside ANY base box
are rejected before score calibration. GT quadrics, box IoUs and optional 2D
IoU matrices stay fixed across every threshold candidate.
"""
from __future__ import annotations
import itertools
import numpy as np


def _array(value,columns,name):
    result=np.asarray(value,dtype=np.float64)
    if result.size==0:result=np.empty((0,columns),dtype=np.float64)
    if result.ndim!=2 or result.shape[1]!=columns or not np.isfinite(result).all():
        raise ValueError(f'{name} must be finite Nx{columns}')
    return result.copy()


def _pairs(matrix,threshold):
    pairs=[(float(matrix[left,right]),int(left),int(right)) for left,right in zip(*np.where(matrix>=threshold))]
    return sorted(pairs,key=lambda pair:(-pair[0],pair[1],pair[2]))


def _match(pairs,active):
    truth,predicted=set(),set()
    for _,left,right in pairs:
        if not active[right] or left in truth or right in predicted:continue
        truth.add(left);predicted.add(right)
    return truth,predicted


def _box_iou(truth,predicted):
    intersection=np.maximum(0,np.minimum(truth[:,None,3:],predicted[None,:,3:])-
                            np.maximum(truth[:,None,:3],predicted[None,:,:3])).prod(-1)
    volume=(truth[:,3:]-truth[:,:3]).prod(-1);other=(predicted[:,3:]-predicted[:,:3]).prod(-1)
    return intersection/np.maximum(1e-12,volume[:,None]+other[None]-intersection)


def prepare_validation_records(records,validation_ids,forbidden_ids=()):
    """Validate full VAL scope and precompute all immutable matching geometry.

    Record fields: volume_id, partition='validation', truth_centers_mm[N,3],
    truth_inverses_mm[N,3,3], truth_boxes_mm[N,6], truth_sizes_mm[N],
    base_boxes_mm[B,6] (already accepted at frozen base threshold),
    small_boxes_mm[K,6], small_scores[K], optional small_scales[K] strings.
    Optional views contain contour_iou[T,B+K], bbox_iou[T,B+K],
    prediction_visible[B+K], truth_sizes_mm[T]. Invisible GT must be omitted
    consistently from those per-view matrices; original 3D GT stays intact.
    """
    expected=set(validation_ids)
    if not expected or expected&set(forbidden_ids):raise ValueError('Validation IDs overlap forbidden partitions')
    if {record['volume_id'] for record in records}!=expected:raise ValueError('Records must cover exact full validation IDs')
    prepared=[];seen=set()
    for record in records:
        if record.get('partition')!='validation':raise ValueError('Small-head selection accepts validation records only')
        identity=(record['volume_id'],record.get('photons',0))
        if identity in seen:raise ValueError('Duplicate validation group')
        seen.add(identity)
        centers=_array(record['truth_centers_mm'],3,'truth centers')
        truth=_array(record['truth_boxes_mm'],6,'truth boxes');base=_array(record['base_boxes_mm'],6,'base boxes')
        small=_array(record['small_boxes_mm'],6,'small boxes')
        inverse=np.asarray(record['truth_inverses_mm'],dtype=float).reshape(-1,3,3).copy()
        sizes=np.asarray(record['truth_sizes_mm'],dtype=float).reshape(-1).copy()
        scores=np.asarray(record['small_scores'],dtype=float).reshape(-1).copy()
        scale_values=record.get('small_scales')
        if scale_values is None or (not len(scale_values) and len(small)):scale_values=['2mm']*len(small)
        scales=np.asarray(scale_values,dtype=str).reshape(-1).copy()
        if (len(centers)!=len(truth) or inverse.shape!=(len(truth),3,3) or len(sizes)!=len(truth)
                or len(scores)!=len(small) or len(scales)!=len(small)):
            raise ValueError('Truth or prediction array counts differ')
        if (not np.isfinite(inverse).all() or not np.isfinite(sizes).all() or (sizes<=0).any()
                or not np.isfinite(scores).all() or ((scores<0)|(scores>1)).any()):
            raise ValueError('Invalid original GT quadrics, sizes or prediction scores')
        if len(truth) and ((np.linalg.eigvalsh(inverse)<=0).any() or not np.allclose(inverse,inverse.transpose(0,2,1))):
            raise ValueError('Original GT quadrics must be symmetric positive definite')
        if any((boxes[:,3:]<=boxes[:,:3]).any() for boxes in (truth,base,small)):
            raise ValueError('Boxes must have positive physical extents')
        small_centers=(small[:,:3]+small[:,3:])/2
        contained=((small_centers[:,None]>=base[None,:,:3])&(small_centers[:,None]<=base[None,:,3:])).all(-1).any(-1)
        boxes=np.concatenate((base,small));predicted_centers=(boxes[:,:3]+boxes[:,3:])/2
        delta=predicted_centers[None]-centers[:,None]
        radius=np.sqrt(np.maximum(0,np.einsum('npi,nij,npj->np',delta,inverse,delta)))
        row={'volume_id':identity[0],'photons':identity[1],'truth_sizes':sizes,'base_count':len(base),
            'small_scores':scores,'small_scales':scales,'small_eligible':~contained,
            'center_pairs':_pairs(1-radius,0.),'bbox_pairs':_pairs(_box_iou(truth,boxes),.5),'views':[]}
        for view in record.get('views',[]):
            visible=np.asarray(view['prediction_visible'],dtype=bool).reshape(-1).copy()
            view_sizes=np.asarray(view['truth_sizes_mm'],dtype=float).reshape(-1).copy()
            contour=np.asarray(view['contour_iou'],dtype=float)
            bbox=np.asarray(view['bbox_iou'],dtype=float)
            if (visible.shape!=(len(boxes),) or contour.shape!=(len(view_sizes),len(boxes))
                    or bbox.shape!=contour.shape or not np.isfinite(contour).all() or not np.isfinite(bbox).all()
                    or ((contour<0)|(contour>1)).any() or ((bbox<0)|(bbox>1)).any()):
                raise ValueError('Cached native-view IoU/visibility shape or values differ')
            row['views'].append({'visible':visible,'truth_sizes':view_sizes,
                'contour_pairs':_pairs(contour,.7),'bbox_pairs':_pairs(bbox,.5)})
        prepared.append(row)
    return prepared


def _metrics(tp,fp,fn):
    return {'tp':int(tp),'fp':int(fp),'fn':int(fn),'precision':tp/(tp+fp) if tp+fp else 0.,
            'recall':tp/(tp+fn) if tp+fn else 0.,'f1':2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.}


def evaluate_thresholds(prepared,thresholds,base_only=False):
    counts={name:[0,0,0] for name in ('physical_center','bbox3d','contour2d','bbox2d')}
    buckets={};presence={'tp':0,'fp':0,'fn':0,'tn':0};normal_fp=0;accepted_small=0;rejected=0;view_count=0
    for row in prepared:
        if base_only:small_active=np.zeros(len(row['small_scores']),bool)
        else:
            try:cutoffs=np.asarray([thresholds[scale] for scale in row['small_scales']])
            except KeyError as error:raise ValueError('Missing declared small scale threshold') from error
            small_active=row['small_eligible']&(row['small_scores']>=cutoffs)
        active=np.concatenate((np.ones(row['base_count'],bool),small_active))
        accepted_small+=int(small_active.sum());rejected+=int((~row['small_eligible']).sum())
        truth_present=bool(len(row['truth_sizes']));predicted_present=bool(active.any())
        key=('tp' if predicted_present else 'fn') if truth_present else ('fp' if predicted_present else 'tn')
        presence[key]+=1
        for name,pairs in (('physical_center',row['center_pairs']),('bbox3d',row['bbox_pairs'])):
            matched,_=_match(pairs,active);tp=len(matched)
            counts[name]=[left+right for left,right in zip(counts[name],(tp,int(active.sum())-tp,len(row['truth_sizes'])-tp))]
            if name=='physical_center':
                if not truth_present:normal_fp+=int(active.sum())
                for index,size in enumerate(row['truth_sizes']):
                    bucket=buckets.setdefault(f'{size:g}',{'diameter_mm':float(size),'tp':0,'fn':0})
                    bucket['tp']+=int(index in matched);bucket['fn']+=int(index not in matched)
        for view in row['views']:
            view_count+=1;visible_active=active&view['visible']
            for name,pairs in (('contour2d',view['contour_pairs']),('bbox2d',view['bbox_pairs'])):
                matched,_=_match(pairs,visible_active);tp=len(matched)
                counts[name]=[left+right for left,right in zip(counts[name],(tp,int(visible_active.sum())-tp,len(view['truth_sizes'])-tp))]
    for bucket in buckets.values():bucket['recall']=bucket['tp']/(bucket['tp']+bucket['fn'])
    positive=presence['tp']+presence['fn'];negative=presence['tn']+presence['fp']
    ba=(presence['tp']/positive+presence['tn']/negative)/2 if positive and negative else None
    small=buckets.get('2',{'recall':None,'tp':0,'fn':0})
    return {'physical_center':_metrics(*counts['physical_center']),'bbox3d_iou05':_metrics(*counts['bbox3d']),
        'native_contour_iou07':_metrics(*counts['contour2d']) if view_count else None,
        'native_bbox_iou05':_metrics(*counts['bbox2d']) if view_count else None,
        'size_buckets':buckets,'recall_2mm':small['recall'],'tp_2mm':small['tp'],'fn_2mm':small['fn'],
        'volume_presence':presence,'volume_balanced_accuracy':ba,'volume_count':len(prepared),'view_count':view_count,
        'accepted_small_count':accepted_small,'small_candidates_rejected_inside_base_boxes':rejected,
        'false_positive_instances_on_normal_volumes':normal_fp}


def selection_key(candidate):
    metrics=candidate['metrics'];center=metrics['physical_center']
    return (center['f1'],metrics['recall_2mm'] or 0.,center['precision'],metrics['volume_balanced_accuracy'] or 0.,
            -center['fp'],tuple(candidate['thresholds'][key] for key in sorted(candidate['thresholds'])))


def calibrate_small_path(records,validation_ids,forbidden_ids=(),threshold_grid=None,
                         minimum_small_recall=.7,minimum_precision=.8,minimum_volume_ba=.8):
    if any(not np.isfinite(value) or not 0<=value<=1 for value in
           (minimum_small_recall,minimum_precision,minimum_volume_ba)):
        raise ValueError('Validation gates must be finite 0..1 values')
    prepared=prepare_validation_records(records,validation_ids,forbidden_ids)
    scales=sorted({scale for row in prepared for scale in row['small_scales']})
    if not scales:scales=['2mm']
    if threshold_grid is None:
        declared=[.05,.1,.2,.3,.4,.5,.6,.7,.8,.9,.95,.975,.99,.995,1.]
        grids={scale:(sorted(set(declared+[float(score) for row in prepared
            for score,s,eligible in zip(row['small_scores'],row['small_scales'],row['small_eligible']) if s==scale and eligible]))
            if len(scales)==1 else declared) for scale in scales}
    elif isinstance(threshold_grid,dict):
        if set(threshold_grid)!=set(scales):raise ValueError('Threshold-grid scales differ from candidate scales')
        grids={scale:sorted(set(threshold_grid[scale])) for scale in scales}
    else:grids={scale:sorted(set(threshold_grid)) for scale in scales}
    if any(not values or any(not np.isfinite(value) or not 0<=value<=1 for value in values) for values in grids.values()):
        raise ValueError('Declared score thresholds must be finite 0..1 values')
    if np.prod([len(values) for values in grids.values()])>50000:raise ValueError('Declare a smaller per-scale validation threshold grid')
    candidates=[]
    for values in itertools.product(*(grids[scale] for scale in scales)):
        thresholds={scale:float(value) for scale,value in zip(scales,values)}
        candidates.append({'thresholds':thresholds,'metrics':evaluate_thresholds(prepared,thresholds)})
    feasible=[candidate for candidate in candidates
        if candidate['metrics']['recall_2mm'] is not None and candidate['metrics']['recall_2mm']>=minimum_small_recall
        and candidate['metrics']['physical_center']['precision']>=minimum_precision
        and candidate['metrics']['volume_balanced_accuracy'] is not None
        and candidate['metrics']['volume_balanced_accuracy']>=minimum_volume_ba]
    return {'status':'validation_gate_passed' if feasible else 'validation_gate_failed','accepted':bool(feasible),
        'scope':'exact full validation volumes only; no TEST inference or threshold selection',
        'validation_volume_ids':sorted(set(validation_ids)),'base_path_recalibrated':False,
        'duplicate_rule':'reject any small predicted center contained in an accepted frozen base box, inclusive edges',
        'center_matching':'original GT ellipsoid quadric<=1; one-to-one ascending normalized radius',
        'selection':'maximize physical-center F1 among candidates meeting all declared gates; ties small recall, precision, BA, fewer FP',
        'gates':{'minimum_recall_2mm':minimum_small_recall,'minimum_overall_center_precision':minimum_precision,
                 'minimum_volume_balanced_accuracy':minimum_volume_ba},
        'threshold_grid':grids,'base_only_metrics':evaluate_thresholds(prepared,{},base_only=True),
        'selected':max(feasible,key=selection_key) if feasible else None,
        'diagnostic_best':max(candidates,key=selection_key),'candidates':candidates}
