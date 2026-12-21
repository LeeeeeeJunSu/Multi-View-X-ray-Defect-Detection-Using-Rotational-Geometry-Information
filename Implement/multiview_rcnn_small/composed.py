"""GT-free small inference and additive composition with immutable base boxes."""
from __future__ import annotations
import numpy as np
import torch
from .patches import context_boxes,sample_world_rois


def _boxes(value,name):
    array=np.asarray(value)
    if array.size==0:array=np.empty((0,6),dtype=array.dtype if array.dtype.kind=='f' else np.float32)
    if array.dtype.kind!='f':array=array.astype(np.float64)
    if array.ndim!=2 or array.shape[1]!=6 or not np.isfinite(array).all() or (array[:,3:]<=array[:,:3]).any():
        raise ValueError(f'{name} must be finite positive Nx6 world-mm boxes')
    return array


def _scores(value,count,name):
    array=np.asarray(value)
    if array.dtype.kind!='f':array=array.astype(np.float64)
    if array.shape!=(count,) or not np.isfinite(array).all() or ((array<0)|(array>1)).any():
        raise ValueError(f'{name} must contain one finite 0..1 score per box')
    return array


def _device_for_head(head,requested):
    requested=torch.device(requested);actual=next(head.parameters()).device
    if actual.type!=requested.type or (requested.index is not None and actual.index!=requested.index):
        raise ValueError('Head and requested prediction device must agree')
    return actual


def suppress_small(boxes,scores,iou=.3):
    """Return original indices in stable score-descending 3D NMS order."""
    boxes=_boxes(boxes,'small boxes');scores=_scores(scores,len(boxes),'small scores')
    if not np.isfinite(iou) or not 0<=iou<=1:raise ValueError('NMS IoU must be finite 0..1')
    # Calibration JSON uses Python/float64 values while direct head inference
    # uses float32 arrays. Compute IoUs identically for the same stored values.
    geometry=boxes.astype(np.float64,copy=False)
    order=np.lexsort((np.arange(len(scores)),-scores));kept=[]
    sizes=(geometry[:,3:]-geometry[:,:3]).prod(axis=1)
    while len(order):
        current=int(order[0]);kept.append(current);rest=order[1:]
        intersection=np.maximum(0,np.minimum(geometry[current,3:],geometry[rest,3:])-
                                np.maximum(geometry[current,:3],geometry[rest,:3])).prod(axis=1)
        overlap=intersection/np.maximum(1e-12,sizes[current]+sizes[rest]-intersection)
        order=rest[overlap<=iou]
    return np.asarray(kept,dtype=np.int64)


def predict_small_path(head,statistics,grid,centers_world_mm,device,refine_boxes=True,batch_size=64):
    """Infer signal-only 8mm contexts, NMS, then masks in ACTUAL output ROIs.

    Native channels are mean/VARIANCE/maximum normal-z, never the five-channel
    proposal-analysis representation. Proposal boxes are 2mm cubes. Contexts
    use17 bin centers; mask probabilities use the configured actual ROI bins.
    The head's prior train/eval mode is restored and no parameter is updated.
    """
    if isinstance(batch_size,bool) or not isinstance(batch_size,int) or batch_size<1:
        raise ValueError('batch_size must be a positive integer')
    if not isinstance(refine_boxes,bool):raise ValueError('refine_boxes must be boolean')
    centers=np.asarray(centers_world_mm,dtype=np.float32)
    if centers.size==0:centers=np.empty((0,3),np.float32)
    if centers.ndim!=2 or centers.shape[1]!=3 or not np.isfinite(centers).all():
        raise ValueError('Candidate centers must be finite Nx3 world-mm coordinates')
    device=_device_for_head(head,device)
    values=torch.as_tensor(statistics,dtype=torch.float32,device=device)
    if values.shape!=(3,*grid.size[::-1]) or not torch.isfinite(values).all() or (values[1]<0).any():
        raise ValueError('Statistics must be finite mean/variance/max3xDHW on the calibrated Grid')
    method=int(head.method);mask_size=int(head.mask_size)
    if not len(centers):
        return {'boxes_mm':np.empty((0,6),np.float32),'scores':np.empty(0,np.float32),
            'roi_masks':np.empty((0,mask_size,mask_size,mask_size),np.float32) if method==4 else None,
            'candidate_indices':np.empty(0,np.int64),'refine_boxes':refine_boxes,'nms_iou':.3}
    previous_training=head.training;head.eval();all_boxes=[];all_scores=[]
    try:
        with torch.no_grad():
            for start in range(0,len(centers),batch_size):
                local=centers[start:start+batch_size]
                context=sample_world_rois(values,grid,context_boxes(local,head.context_size_mm),17)
                proposals=torch.as_tensor(context_boxes(local,2.),device=device,dtype=torch.float32)
                prediction=head.classify(context,proposals)
                all_boxes.append((prediction['boxes'] if refine_boxes else proposals).cpu().numpy())
                all_scores.append(prediction['logits'].sigmoid().cpu().numpy())
            boxes=np.concatenate(all_boxes);scores=np.concatenate(all_scores)
            retained=suppress_small(boxes,scores,.3);boxes=boxes[retained];scores=scores[retained]
            masks=[]
            if method==4:
                for start in range(0,len(boxes),batch_size):
                    actual_boxes=torch.as_tensor(boxes[start:start+batch_size],device=device,dtype=torch.float32)
                    patches=sample_world_rois(values,grid,actual_boxes,mask_size)
                    masks.append(head.mask_logits(patches).sigmoid()[:,0].cpu().numpy())
            return {'boxes_mm':boxes,'scores':scores,'roi_masks':np.concatenate(masks) if method==4 else None,
                'candidate_indices':retained,'refine_boxes':refine_boxes,'nms_iou':.3,
                'mask_representation':'probability bins span each actual output world box' if method==4 else None}
    finally:head.train(previous_training)


def _mask_list(masks,count,name):
    if masks is None:return [None]*count
    if len(masks)!=count:raise ValueError(f'{name} count differs from boxes')
    result=[]
    for mask in masks:
        if mask is None:result.append(None);continue
        array=np.asarray(mask)
        if array.ndim!=3 or min(array.shape)<1 or not np.isfinite(array).all() or ((array<0)|(array>1)).any():
            raise ValueError(f'{name} must contain finite3D probability arrays')
        result.append(array.copy())
    return result


def combine_paths(base_boxes_mm,base_scores,small_boxes_mm,small_scores,threshold,
                  base_roi_masks=None,small_roi_masks=None):
    """Preserve base values/order; threshold+NMS small, then containment reject.

    ``source_indices`` identify original entries in each input path; masks are
    returned as a list so existing/future local ROI resolutions can differ.
    No base NMS, score filtering, geometry adjustment or reordering occurs.
    """
    base=_boxes(base_boxes_mm,'base boxes');small=_boxes(small_boxes_mm,'small boxes')
    base_scores=_scores(base_scores,len(base),'base scores');small_scores=_scores(small_scores,len(small),'small scores')
    if not np.isfinite(threshold) or not 0<=threshold<=1:raise ValueError('Small score threshold must be finite 0..1')
    base_masks=_mask_list(base_roi_masks,len(base),'base ROI masks')
    small_masks=_mask_list(small_roi_masks,len(small),'small ROI masks')
    nms=suppress_small(small,small_scores,.3)
    centers=(small[:,:3]+small[:,3:])/2
    contained=((centers[:,None]>=base[None,:,:3])&(centers[:,None]<=base[None,:,3:])).all(-1).any(-1)
    retained=nms[(small_scores[nms]>=threshold)&~contained[nms]]
    box_dtype=base.dtype if len(base) else small.dtype;score_dtype=base_scores.dtype if len(base) else small_scores.dtype
    boxes=np.concatenate((base.astype(box_dtype,copy=False),small[retained].astype(box_dtype,copy=False)))
    scores=np.concatenate((base_scores.astype(score_dtype,copy=False),small_scores[retained].astype(score_dtype,copy=False)))
    masks=None if base_roi_masks is None and small_roi_masks is None else base_masks+[small_masks[index] for index in retained]
    return {'boxes_mm':boxes,'scores':scores,'roi_masks':masks,'base_count':len(base),
        'sources':['base']*len(base)+['small']*len(retained),
        'instance_ids':np.arange(len(boxes),dtype=np.int64),
        'source_indices':np.concatenate((np.arange(len(base),dtype=np.int64),retained)),
        'retained_small_indices':retained,'small_candidates_rejected_inside_base_boxes':int(contained.sum()),
        'base_boxes_mm':base.copy(),'base_scores':base_scores.copy(),'small_threshold':float(threshold),'nms_iou':.3}
