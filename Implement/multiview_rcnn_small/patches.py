"""Physical raw-ROI sampling and TRAIN-only original-quadric supervision."""
from __future__ import annotations
import numpy as np
import torch
from .geometry import Grid,ellipsoid
from .model import MultiViewRCNN


def sample_world_rois(statistics,grid,boxes_mm,output_size=17):
    """N3DHW samples at exact world ROI bin centers, with no annotations."""
    values=torch.as_tensor(statistics,dtype=torch.float32)
    if values.ndim==4:values=values[None]
    if values.ndim!=5 or values.shape[0]!=1 or values.shape[1]!=3:
        raise ValueError('Raw statistics must be 3xDxHxW or1x3xDxHxW')
    boxes=torch.as_tensor(boxes_mm,device=values.device,dtype=values.dtype).reshape(-1,6)
    edge=values.new_tensor(grid.origin-grid.spacing/2);spacing=values.new_tensor(grid.spacing)
    voxel_boxes=torch.cat(((boxes[:,:3]-edge)/spacing,(boxes[:,3:]-edge)/spacing),dim=1)
    return MultiViewRCNN._roi_align(values,voxel_boxes,output_size)


def context_boxes(centers_mm,size_mm=8.):
    centers=np.asarray(centers_mm,dtype=np.float32).reshape(-1,3)
    if not np.isfinite(centers).all() or size_mm<=0:raise ValueError('Finite centers and positive context size required')
    return np.concatenate((centers-size_mm/2,centers+size_mm/2),axis=1)


def original_quadric_targets(centers_mm,defects,ignore_shell_mm=1.):
    """Inside ORIGINAL solids=positive; ambiguous quantized surface=ignore.

    The shell excludes uncertain TRAIN negatives only. Validation/test truth
    stays unchanged and positive centers never use an expanded ellipsoid.
    """
    centers=np.asarray(centers_mm,dtype=np.float64).reshape(-1,3)
    labels=np.zeros(len(centers),np.int8);assigned=np.full(len(centers),-1,np.int64)
    if not defects:return labels,assigned
    geometry=[ellipsoid(d) for d in defects]
    truth_centers=np.array([g[0] for g in geometry]);inverse=np.array([g[1] for g in geometry])
    delta=centers[:,None,:]-truth_centers[None]
    q=np.einsum('nki,kij,nkj->nk',delta,inverse,delta)
    positive=q<=1;has_positive=positive.any(axis=1)
    assigned[has_positive]=np.where(positive,q,np.inf).argmin(axis=1)[has_positive]
    labels[has_positive]=1
    distance=np.linalg.norm(delta,axis=-1)
    radial_surface_distance=distance*(1-1/np.sqrt(np.maximum(q,1.)))
    near=(radial_surface_distance<=ignore_shell_mm).any(axis=1)&~has_positive
    labels[near]=-1
    return labels,assigned


def truth_boxes_mm(defects):
    geometry=[ellipsoid(d) for d in defects]
    return np.array([np.r_[center-extent,center+extent] for center,_,extent in geometry],np.float32).reshape(-1,6)


def jittered_positive_centers(defects,count_per_object=12,seed=1729,fraction=.8):
    rng=np.random.default_rng(seed);points=[];assignments=[]
    for index,defect in enumerate(defects):
        center,inverse,_=ellipsoid(defect)
        eigenvalues,eigenvectors=np.linalg.eigh(inverse)
        transform=eigenvectors@np.diag(1/np.sqrt(eigenvalues))
        unit=rng.normal(size=(count_per_object,3));unit/=np.linalg.norm(unit,axis=1,keepdims=True)
        unit*=rng.random((count_per_object,1))**(1/3)*fraction
        samples=center+unit@transform.T;samples[0]=center
        points.extend(samples);assignments.extend([index]*count_per_object)
    return np.asarray(points,np.float32).reshape(-1,3),np.asarray(assignments,np.int64)


def augment_patch_batch(context,deltas=None,mask_patches=None,mask_targets=None,*,rotation=0,flips=(False,False,False)):
    """Rigid xy quarter-turns / XYZ reflections with paired RCNN targets.

    Arrays use ZYX, box deltas use XYZ translations followed by XYZ log-size.
    Absolute centers are irrelevant because all contexts are proposal-centered.
    """
    rotation=int(rotation)%4
    tensors=[]
    for value in (context,mask_patches,mask_targets):
        if value is None:tensors.append(None);continue
        result=torch.rot90(value,rotation,dims=(-2,-1))
        for axis,enabled in enumerate(flips):
            if enabled:result=torch.flip(result,dims=(-1-axis,))
        tensors.append(result.contiguous())
    transformed=None if deltas is None else deltas.clone()
    if transformed is not None:
        for _ in range(rotation):
            x=transformed[:,0].clone();y=transformed[:,1].clone()
            transformed[:,0]=y;transformed[:,1]=-x
            sx=transformed[:,3].clone();transformed[:,3]=transformed[:,4];transformed[:,4]=sx
        for axis,enabled in enumerate(flips):
            if enabled:transformed[:,axis]=-transformed[:,axis]
    return tensors[0],transformed,tensors[1],tensors[2]
