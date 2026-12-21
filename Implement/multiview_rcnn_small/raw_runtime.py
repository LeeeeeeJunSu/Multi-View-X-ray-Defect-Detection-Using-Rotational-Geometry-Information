"""Target-free fresh acquisition -> the exact raw-cache small-head inputs.

Native signed TRAIN-normal z is fused in float32, stored as float16, then the
DoG is computed from that stored precision, exactly as cache preparation.
Neither target annotations nor inferred defect counts are inputs.
"""
from collections import OrderedDict
import json
import numpy as np
from PIL import Image
from scipy import ndimage
import torch

from .dataset import cached_sampling_grids
from .geometry import feature_grid
from .signals import raw_view_statistics
from .raw_candidates import find_candidates,refine_centers


DEFAULT_THRESHOLDS={"mean_z":.630760837346316,"dog_z":.6180912375450166}
_DEVICE_SAMPLING=OrderedDict()


def _inputs(group):
    """Whitelist calibrated image/geometry fields, dropping target metadata."""
    camera={key:group["camera"][key] for key in ("size","pitch","sod","entrance_sdd","axis")}
    metadata={key:group["metadata"][key] for key in ("size","spacing_mm","origin_mm","direction_vectors") if key in group["metadata"]}
    views=[{key:view[key] for key in ("view_index","gantry_angle_deg","scan_z_mm","image")} for view in group["views"]]
    if not views or len(views)>255:raise ValueError("Raw runtime requires1..255 complete calibrated views")
    return dict(volume_id=group.get("volume_id",""),photons=group["photons"],camera=camera,metadata=metadata,views=views)


def raw_group_statistics(group,reference,device="cpu",grid_size=160):
    """Return (float16[3,DHW] statistics, uint8[DHW] coverage, world Grid)."""
    selected=_inputs(group);device=torch.device(device)
    size=(grid_size,)*3 if np.isscalar(grid_size) else tuple(grid_size)
    grid=feature_grid(selected,size,"detector_fov")
    key=json.dumps(dict(device=str(device),camera=selected["camera"],grid=grid.metadata(),
                        views=[(view["gantry_angle_deg"],view["scan_z_mm"]) for view in selected["views"]]),sort_keys=True)
    if key not in _DEVICE_SAMPLING:
        samples,valid=cached_sampling_grids({**selected,"feature_grid":grid})
        _DEVICE_SAMPLING[key]=(torch.from_numpy(samples).to(device),torch.from_numpy(valid.astype(bool)).to(device))
        while len(_DEVICE_SAMPLING)>2:_DEVICE_SAMPLING.popitem(last=False)
    _DEVICE_SAMPLING.move_to_end(key);samples,valid=_DEVICE_SAMPLING[key]
    images=[]
    for view in selected["views"]:
        with Image.open(view["image"]) as image:pixels=np.array(image,dtype=np.float32)
        images.append(reference.standardize(pixels,selected,view))
    # An outer AMP context for a learned head must not alter the raw contract.
    with torch.no_grad(),torch.amp.autocast(device.type,enabled=False):
        statistics,coverage=raw_view_statistics(torch.from_numpy(np.asarray(images,dtype=np.float32)[:,None]).to(device),samples,valid)
    return statistics[0].cpu().numpy().astype(np.float16),coverage.cpu().numpy().astype(np.uint8),grid


def propose_group(group,reference,device="cpu",grid_size=160,config=None):
    """Return reproducible raw fields and fixed refined proposal world centers.

    Config may be the immutable centroid cache's ``contract`` object. Raw
    strengths and ranking remain those at the original, unrefined peaks.
    Learned ROI input patches are sampled at ``centers_world_mm`` from these
    returned fields, using raw_candidates.context_patches.
    """
    config={} if config is None else config
    statistics,coverage,grid=raw_group_statistics(group,reference,device,grid_size)
    mean=statistics[0].astype(np.float32)
    dog=(ndimage.gaussian_filter(mean,.335/grid.spacing[::-1],mode="nearest")-
         ndimage.gaussian_filter(mean,1.5/grid.spacing[::-1],mode="nearest")).astype(np.float16)
    candidates=find_candidates(statistics,coverage,grid,len(group["views"]),
        config.get("candidate_thresholds",DEFAULT_THRESHOLDS),source=config.get("candidate_source","combined"),
        top_k=config.get("candidate_top_k",128),minimum_distance_mm=config.get("candidate_minimum_distance_mm",1.5),
        local_maximum_radius_mm=config.get("candidate_local_maximum_radius_mm",.8),dog=dog)
    refinement=config.get("candidate_refinement",{})
    if refinement.get("gaussian_sigma_mm",.335)!=.335 or refinement.get("peak_fraction",.5)!=.5:
        raise ValueError("Raw centroid runtime must retain fixed sigma.335/peakfraction.5")
    original=candidates["centers_world_mm"].copy()
    centers=refine_centers(statistics,coverage,grid,len(group["views"]),original,
        noise_floor=refinement.get("noise_floor",DEFAULT_THRESHOLDS["mean_z"]),
        radius_mm=refinement.get("radius_mm",2.),maximum_shift_mm=refinement.get("maximum_shift_mm",1.))
    return dict(statistics=statistics,stats=statistics,coverage=coverage,grid=grid,dog=dog,
                centers_world_mm=centers,centers=centers,seed_centers_world_mm=original,
                scores=candidates["scores"],raw_strengths=candidates["raw_strengths"],strengths=candidates["raw_strengths"],
                seed_voxel_indices_zyx=candidates["voxel_indices_zyx"],view_count=len(group["views"]),
                input_contract="native float32 mean/variance/max ->float16 ->float16 DoG ->canonical raw peaks ->fixed local centroid; no targets")


def clear_sampling_cache():
    _DEVICE_SAMPLING.clear()
