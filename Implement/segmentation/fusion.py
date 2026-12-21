"""Soft detector-probability fusion and validation-only volume calibration.

The nominal GT remains an independent geometric input. Detector-sized soft
probabilities are lifted directly, without a CNN-stride transform or a 2D
threshold, and normalized by the number of valid camera observations.
"""
import numpy as np

from multiview_rcnn.dataset import cached_sampling_grids
from multiview_rcnn.geometry import feature_grid


def fuse_probabilities(group, probabilities, grid_size=(80,80,80), device="cpu"):
    """Return float32 DHW score, valid-view coverage, and its world-mm Grid."""
    import torch
    from torch.nn import functional as F
    values=np.asarray(probabilities,dtype=np.float32)
    width,height=group["camera"]["size"]
    expected=(len(group["views"]),int(height),int(width))
    if values.shape!=expected or not expected[0]:
        raise ValueError("Probabilities must be VxHxW and match every detector-sized source view")
    if not np.isfinite(values).all() or (values<0).any() or (values>1).any():
        raise ValueError("Soft probabilities must be finite and lie in [0,1]")
    grid=feature_grid(group,grid_size,"detector_fov")
    # Never mutate another method's chosen grid or camera-only cached arrays.
    selected={**group,"feature_grid":grid}
    samples,valid=cached_sampling_grids(selected)
    depth,rows,columns=grid.size[::-1]
    with torch.no_grad():
        images=torch.from_numpy(np.ascontiguousarray(values)).unsqueeze(1).to(device)
        camera_samples=torch.from_numpy(samples).to(device)
        weights=torch.from_numpy(valid).to(device)
        sampled=F.grid_sample(images,camera_samples.reshape(len(values),depth,rows*columns,2),
            mode="bilinear",padding_mode="border",align_corners=True).reshape(len(values),depth,rows,columns)
        coverage=weights.sum(dim=0)
        score=(sampled*weights).sum(dim=0)/coverage.clamp(min=1)
        # Bilinear/mean roundoff can stray a float32 ULP outside the
        # mathematical probability bounds; this is not a detection threshold.
        score.clamp_(0,1)
        return score.cpu().numpy().copy(),coverage.cpu().numpy().copy(),grid


def _candidates(values):
    result=np.asarray(np.linspace(0,1,1001) if values is None else values,dtype=np.float32)
    if result.ndim!=1 or not result.size or not np.isfinite(result).all() or (result<0).any() or (result>1).any():
        raise ValueError("Threshold candidates must be a nonempty finite 1D array in [0,1]")
    return np.unique(result)


def _validated_records(records):
    records=list(records)
    if not records:
        raise ValueError("Validation calibration requires records")
    seen=set();result=[]
    for record in records:
        identifier=record.get("volume_id")
        if not isinstance(identifier,str) or not identifier or identifier in seen:
            raise ValueError("Validation records require unique nonempty volume IDs")
        seen.add(identifier)
        if record.get("split","validation") not in ("validation","valid","calibration"):
            raise ValueError("Threshold calibration accepts validation records only; never train/test")
        score=np.asarray(record.get("score"),dtype=np.float32)
        truth=np.asarray(record.get("truth"))
        if score.ndim!=3 or 0 in score.shape or truth.shape!=score.shape or truth.dtype!=np.bool_:
            raise ValueError("Calibration score and boolean truth must share nonempty DHW shape")
        if not np.isfinite(score).all() or (score<0).any() or (score>1).any():
            raise ValueError("Calibration scores must be finite probabilities in [0,1]")
        has_defect=record.get("has_defect")
        if not isinstance(has_defect,(bool,np.bool_)) or (not has_defect and truth.any()):
            raise ValueError("Explicit volume defect presence must agree with positive GT voxels")
        result.append({"volume_id":identifier,"score":score,"truth":truth,"has_defect":bool(has_defect)})
    if not any(r["has_defect"] for r in result) or all(r["has_defect"] for r in result):
        raise ValueError("Presence calibration requires both normal and defective validation volumes")
    if not any(r["truth"].any() for r in result):
        raise ValueError("Localization calibration requires positive GT voxels")
    return result


def _component_filter(score,threshold,profile):
    from scipy import ndimage
    foreground=score>np.float32(threshold)
    labels,_=ndimage.label(foreground,structure=ndimage.generate_binary_structure(3,profile["connectivity"]))
    sizes=np.bincount(labels.ravel())
    retained=sizes>=profile["minimum_component_voxels"]
    retained[0]=False
    return retained[labels]


def _counts_for_record(record,thresholds,component_profile):
    score,truth=record["score"].ravel(),record["truth"].ravel()
    total_truth=int(np.count_nonzero(truth))
    if component_profile is None:
        # Sort once. searchsorted(right) reproduces score > float32(threshold)
        # for every threshold, including ties and exact 0/1 endpoints.
        order=np.argsort(score,kind="stable")
        sorted_scores=score[order]
        prefix=np.empty(len(truth)+1,dtype=np.int64);prefix[0]=0
        np.cumsum(truth[order],dtype=np.int64,out=prefix[1:])
        cut=np.searchsorted(sorted_scores,thresholds,side="right")
        predicted=len(score)-cut
        tp=total_truth-prefix[cut]
        fp=predicted-tp
    else:
        tp=[];fp=[]
        for threshold in thresholds:
            predicted=_component_filter(record["score"],threshold,component_profile).ravel()
            tp.append(int(np.count_nonzero(predicted&truth)))
            fp.append(int(np.count_nonzero(predicted&~truth)))
        tp,fp=np.asarray(tp,dtype=np.int64),np.asarray(fp,dtype=np.int64)
        predicted=tp+fp
    return {"volume_id":record["volume_id"],"has_defect":record["has_defect"],"tp":tp,"fp":fp,
            "fn":total_truth-tp,"tn":len(score)-total_truth-fp,"predicted_voxels":predicted}


def _metrics(counts,index):
    tp=sum(int(r["tp"][index]) for r in counts);fp=sum(int(r["fp"][index]) for r in counts)
    fn=sum(int(r["fn"][index]) for r in counts);tn=sum(int(r["tn"][index]) for r in counts)
    presence_tp=presence_fp=presence_fn=presence_tn=0
    for record in counts:
        predicted=record["predicted_voxels"][index]>0
        if record["has_defect"]:
            if predicted:presence_tp+=1
            else:presence_fn+=1
        elif predicted:presence_fp+=1
        else:presence_tn+=1
    recall=presence_tp/(presence_tp+presence_fn);specificity=presence_tn/(presence_tn+presence_fp)
    return {"volume_count":len(counts),"presence_tp":presence_tp,"presence_fp":presence_fp,
        "presence_fn":presence_fn,"presence_tn":presence_tn,"recall":recall,"specificity":specificity,
        "precision":presence_tp/(presence_tp+presence_fp) if presence_tp+presence_fp else None,
        "f1":2*presence_tp/(2*presence_tp+presence_fp+presence_fn),
        "balanced_accuracy":(recall+specificity)/2,"presence_accuracy":(presence_tp+presence_tn)/len(counts),
        "voxel_tp":tp,"voxel_fp":fp,"voxel_fn":fn,"voxel_tn":tn,
        "micro_dice":2*tp/(2*tp+fp+fn),"micro_iou":tp/(tp+fp+fn),
        "voxel_precision":tp/(tp+fp) if tp+fp else None,"voxel_recall":tp/(tp+fn)}


def calibrate_volume_thresholds(records,candidates=None,component_profile=None):
    """Select independent presence-BA and localization-micro-Dice profiles.

    Use validation volumes only. Default sweeps sort each volume once rather
    than building a full binary volume for every threshold. An explicitly
    requested component profile requires SciPy and an explicit candidate list
    of at most64 thresholds because connected components use a slower path.
    ``component_profile`` is {minimum_component_voxels: >=2, connectivity:1..3}.
    """
    thresholds=_candidates(candidates)
    if component_profile is not None:
        if not isinstance(component_profile,dict) or candidates is None or len(thresholds)>64:
            raise ValueError("Component calibration requires an explicit profile and <=64 explicit candidates")
        minimum=component_profile.get("minimum_component_voxels")
        connectivity=component_profile.get("connectivity",1)
        if (isinstance(minimum,bool) or not isinstance(minimum,int) or minimum<2
                or isinstance(connectivity,bool) or not isinstance(connectivity,int) or not 1<=connectivity<=3):
            raise ValueError("Component minimum must be >=2 voxels and connectivity in [1,3]")
        try:
            from scipy import ndimage  # noqa: F401 -- optional dependency check
        except ImportError as error:
            raise RuntimeError("Explicit component calibration requires SciPy") from error
        component_profile={"minimum_component_voxels":minimum,"connectivity":connectivity}
    source=_validated_records(records)
    counts=[_counts_for_record(record,thresholds,component_profile) for record in source]
    curve=[{"threshold":float(threshold),**_metrics(counts,index)} for index,threshold in enumerate(thresholds)]
    presence=max(range(len(curve)),key=lambda i:(curve[i]["balanced_accuracy"],
        min(curve[i]["recall"],curve[i]["specificity"]),curve[i]["f1"],-curve[i]["presence_fp"],curve[i]["threshold"]))
    localization=max(range(len(curve)),key=lambda i:(curve[i]["micro_dice"],-curve[i]["voxel_fp"],curve[i]["threshold"]))
    global_min=min(float(r["score"].min()) for r in source)
    global_max=max(float(r["score"].max()) for r in source)
    status=("degenerate_all_scores_zero" if global_max==0 else
            "uninformative_constant_scores" if global_min==global_max else "selected_on_validation")
    profiles={}
    for name,index,objective in (("presence",presence,"balanced_accuracy"),("localization",localization,"micro_voxel_dice")):
        threshold=float(thresholds[index])
        per_volume=[]
        for record in counts:
            tp,fp,fn,tn=(int(record[key][index]) for key in ("tp","fp","fn","tn"))
            per_volume.append({"volume_id":record["volume_id"],"has_defect":record["has_defect"],
                "predicted_present":bool(record["predicted_voxels"][index]>0),"voxel_tp":tp,"voxel_fp":fp,
                "voxel_fn":fn,"voxel_tn":tn,"predicted_voxels":tp+fp,
                "dice":2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 1.})
        profiles[name]={"threshold":threshold,"objective":objective,"metrics":dict(curve[index]),
            "per_volume":per_volume,"recommendation_threshold":threshold if status=="selected_on_validation" else None,
            "component_profile":component_profile}
    return {"selection_scope":"validation_only","comparison":"score > float32(threshold)",
        "selection_status":status,"validation_volume_ids":[r["volume_id"] for r in source],
        "candidate_count":len(thresholds),"profiles":profiles,"curve":curve,
        "normal_empty_truth_dice_convention":"per-volume empty/empty=1; primary localization uses global positive GT micro Dice"}
