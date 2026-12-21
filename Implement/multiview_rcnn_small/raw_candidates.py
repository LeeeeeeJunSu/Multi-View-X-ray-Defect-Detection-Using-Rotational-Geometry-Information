"""Prediction-only native-z candidates for a learned small-object ROI stream.

These are proposal locations, not final detections. A learned head must score
background, regress boxes/centers and (for M4) predict masks. No target, label,
annotation path or defect count is an input to this module.
"""
import numpy as np
from scipy import ndimage


CHANNELS=("mean_z","dog_z","view_std_z","max_z","coverage_fraction")


def feature_fields(statistics,coverage,grid,view_count,dog=None):
    statistics=np.asarray(statistics,dtype=np.float32);coverage=np.asarray(coverage,dtype=np.float32)
    if statistics.shape!=(3,*grid.size[::-1]) or coverage.shape!=grid.size[::-1]:
        raise ValueError("Raw statistics must be3xDHW and coverageDHW on the world Grid")
    if (not np.isfinite(statistics).all() or not np.isfinite(coverage).all() or view_count<1
            or (coverage<0).any() or (coverage>view_count).any() or (statistics[1]<0).any()):
        raise ValueError("Finite mean/variance/max and calibrated view counts are required")
    if dog is None:
        mean=statistics[0]
        dog=ndimage.gaussian_filter(mean,.335/grid.spacing[::-1],mode="nearest")-ndimage.gaussian_filter(mean,1.5/grid.spacing[::-1],mode="nearest")
    dog=np.asarray(dog,dtype=np.float32)
    if dog.shape!=coverage.shape or not np.isfinite(dog).all():raise ValueError("DoG must be a finite world-grid field")
    return np.stack((statistics[0],dog,np.sqrt(statistics[1]),statistics[2],coverage/view_count))


def find_candidates(statistics,coverage,grid,view_count,thresholds,source="combined",top_k=128,
                    minimum_distance_mm=1.5,local_maximum_radius_mm=.8,dog=None):
    """Return deterministic world centers/raw strengths without any GT input.

    ``thresholds`` contains TRAIN-normal-derived positive mean_z/dog_z levels.
    Combined ranking uses the larger threshold-normalized native signal.
    Only fully observed centers are eligible; context retains coverage values.
    """
    fields=feature_fields(statistics,coverage,grid,view_count,dog)
    if (source not in ("mean","dog","combined") or isinstance(top_k,bool) or int(top_k)!=top_k or top_k<1
            or not np.isfinite([minimum_distance_mm,local_maximum_radius_mm]).all()
            or minimum_distance_mm<0 or local_maximum_radius_mm<=0):raise ValueError("Invalid proposal configuration")
    mean_level,dog_level=float(thresholds["mean_z"]),float(thresholds["dog_z"])
    if not np.isfinite([mean_level,dog_level]).all() or min(mean_level,dog_level)<=0:raise ValueError("Positive TRAIN noise levels are required")
    score=(fields[0]/mean_level if source=="mean" else fields[1]/dog_level if source=="dog"
           else np.maximum(fields[0]/mean_level,fields[1]/dog_level))
    radius=np.ceil(local_maximum_radius_mm/grid.spacing[::-1]).astype(int)
    z,y,x=np.meshgrid(*(np.arange(-value,value+1) for value in radius),indexing="ij")
    offsets=np.stack((x,y,z),axis=-1)*grid.spacing
    footprint=(offsets**2).sum(axis=-1)<=local_maximum_radius_mm**2
    valid=np.asarray(coverage)>=view_count
    maxima=(score>=ndimage.maximum_filter(score,footprint=footprint,mode="constant",cval=-np.inf))&(score>1)&valid
    locations=np.argwhere(maxima);values=score[tuple(locations.T)] if len(locations) else np.empty(0)
    order=np.lexsort((locations[:,2],locations[:,1],locations[:,0],-values)) if len(locations) else []
    retained=[];centers=[]
    for index in order:
        center=locations[index,::-1]*grid.spacing+grid.origin
        if centers and np.min(np.linalg.norm(np.asarray(centers)-center,axis=1))<minimum_distance_mm:continue
        centers.append(center);retained.append(index)
        if len(retained)>=top_k:break
    indices=locations[retained].reshape(-1,3)
    strengths=fields[:,indices[:,0],indices[:,1],indices[:,2]].T if len(indices) else np.empty((0,5),np.float32)
    return dict(centers_world_mm=np.asarray(centers,dtype=np.float32).reshape(-1,3),
                voxel_indices_zyx=indices.astype(np.int32),scores=np.asarray(values[retained],dtype=np.float32),
                raw_strengths=np.asarray(strengths,dtype=np.float32),feature_channels=CHANNELS,
                source=source,thresholds=dict(mean_z=mean_level,dog_z=dog_level))


def context_patches(statistics,coverage,grid,view_count,centers_world_mm,context_mm=8.,patch_size=17,dog=None):
    """Sample fixed physical bin centers around predicted proposals, N5DHW."""
    centers=np.asarray(centers_world_mm,dtype=float).reshape(-1,3)
    if (not np.isfinite(centers).all() or not np.isfinite(context_mm) or context_mm<=0
            or isinstance(patch_size,bool) or int(patch_size)!=patch_size or patch_size<3):raise ValueError("Finite centers and positive physical ROI bins required")
    fields=feature_fields(statistics,coverage,grid,view_count,dog)
    fractions=(np.arange(patch_size)+.5)/patch_size-.5
    z,y,x=np.meshgrid(fractions,fractions,fractions,indexing="ij")
    offset=np.stack((x,y,z),axis=-1)*context_mm
    points=centers[:,None,None,None,:]+offset
    indices=((points-grid.origin)/grid.spacing)[...,::-1]
    coords=np.moveaxis(indices,-1,0)
    patches=np.stack([ndimage.map_coordinates(field,coords,order=1,mode="constant",cval=0,prefilter=False) for field in fields],axis=1)
    return np.asarray(patches,dtype=np.float32)


def refine_centers(statistics,coverage,grid,view_count,centers,noise_floor=.630760837346316,
                   radius_mm=2.,maximum_shift_mm=1.):
    """Refine existing peaks using only their local calibrated native signal.

    Smooth by .335mm, search within1mm, then use the connected mean-z region
    above max(TRAIN noise floor, half peak) in a2mm-radius neighborhood.
    The final centroid displacement is capped at1mm. Ordering is retained;
    no target location, crop, object count, or label can enter this API.
    """
    statistics=np.asarray(statistics);coverage=np.asarray(coverage)
    if statistics.shape!=(3,*grid.size[::-1]) or coverage.shape!=grid.size[::-1]:raise ValueError("Statistics/coverage/Grid dimensions differ")
    if not np.isfinite(statistics).all() or not np.isfinite(coverage).all() or view_count<1:raise ValueError("Finite raw fields and calibrated view count required")
    if not np.isfinite([noise_floor,radius_mm,maximum_shift_mm]).all() or noise_floor<=0 or radius_mm<=0 or maximum_shift_mm<=0:
        raise ValueError("Positive TRAIN floor and physical refinement bounds required")
    centers=np.asarray(centers,dtype=float).reshape(-1,3)
    if not np.isfinite(centers).all():raise ValueError("Proposal centers must be finite world XYZ")
    field=ndimage.gaussian_filter(np.asarray(statistics[0],np.float32),.335/grid.spacing[::-1],mode="nearest")
    output=[]
    for center in centers:
        low=np.maximum(0,np.floor((center-radius_mm-grid.origin)/grid.spacing).astype(int))
        high=np.minimum(grid.size,np.ceil((center+radius_mm-grid.origin)/grid.spacing).astype(int)+1)
        if np.any(high<=low):output.append(center);continue
        part=tuple(slice(int(a),int(b)) for a,b in zip(low[::-1],high[::-1]))
        local=field[part];observed=np.asarray(coverage[part])>=view_count
        z,y,x=np.meshgrid(np.arange(low[2],high[2]),np.arange(low[1],high[1]),np.arange(low[0],high[0]),indexing="ij")
        points=np.stack((x,y,z),axis=-1)*grid.spacing+grid.origin
        search=observed&(((points-center)**2).sum(axis=-1)<=maximum_shift_mm**2)
        if not search.any():output.append(center);continue
        peak=np.unravel_index(np.argmax(np.where(search,local,-np.inf)),local.shape)
        level=max(noise_floor,.5*float(local[peak]))
        labels,_=ndimage.label((local>level)&observed,structure=np.ones((3,3,3),np.uint8));label=labels[peak]
        if not label:output.append(center);continue
        inside=labels==label;refined=np.average(points[inside],axis=0,weights=np.maximum(local[inside]-level,1e-6))
        delta=refined-center;length=np.linalg.norm(delta)
        if length>maximum_shift_mm:refined=center+delta*maximum_shift_mm/length
        output.append(refined)
    return np.asarray(output,dtype=np.float32).reshape(-1,3)
