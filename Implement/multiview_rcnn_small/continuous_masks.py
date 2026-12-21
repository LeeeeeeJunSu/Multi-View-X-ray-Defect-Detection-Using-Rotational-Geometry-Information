"""Continuous ROI mask bins with unchanged analytic ellipsoid supervision.

An MxMxM probability represents M cubical-bin indices per predicted physical
box axis. Thresholded bins occupy their complete world-space cells. Native
detector projections use exact ray/cell intersections, never a coarse-grid
paste or interpolation of GT labels.
"""
import numpy as np
from .geometry import Grid,ellipsoid,box_world,detector_rays
from .sparse_projection import project_sparse_mask


REPRESENTATION='continuous predicted-box ROI bins; exact occupied-cell detector projection'


def analytic_ellipsoids_on_grid(defects,grid):
    """Original world quadrics expressed in feature voxel-edge coordinates.

    Retain precisely the same in-grid defects/order as targets_on_grid.
    A positive analytic box need not contain a coarse-grid foreground center.
    """
    edge=grid.origin-grid.spacing/2;centers=[];inverses=[]
    for defect in defects:
        center,inverse,extent=ellipsoid(defect)
        low=np.maximum(0,(center-extent-edge)/grid.spacing)
        high=np.minimum(grid.size,(center+extent-edge)/grid.spacing)
        if (high<=low).any():continue
        centers.append((center-edge)/grid.spacing)
        inverses.append(grid.spacing[:,None]*inverse*grid.spacing[None,:])
    return (np.asarray(centers,dtype=np.float32).reshape(-1,3),
            np.asarray(inverses,dtype=np.float32).reshape(-1,3,3))


def analytic_roi_targets(boxes,centers,inverses,output_size):
    """Evaluate the matched ORIGINAL ellipsoid at continuous ROI bin centers."""
    import torch
    if (boxes.ndim!=2 or boxes.shape[1]!=6 or centers.shape!=(len(boxes),3)
            or inverses.shape!=(len(boxes),3,3)):
        raise ValueError('Analytic mask targets require aligned Nx6 boxes/Nx3 centers/Nx3x3 quadrics')
    if not all(torch.isfinite(value).all() for value in (boxes,centers,inverses)):
        raise ValueError('Analytic mask target coordinates must be finite')
    if boxes.numel() and (boxes[:,3:]<=boxes[:,:3]).any():
        raise ValueError('Analytic mask ROI boxes must have positive extents')
    if isinstance(output_size,bool) or not isinstance(output_size,int) or output_size<1:
        raise ValueError('Analytic mask ROI output_size must be a positive integer')
    fractions=(torch.arange(output_size,device=boxes.device,dtype=boxes.dtype)+.5)/output_size
    z,y,x=torch.meshgrid(fractions,fractions,fractions,indexing='ij')
    points=torch.stack((x,y,z),dim=-1)[None]
    points=boxes[:,None,None,None,:3]+points*(boxes[:,None,None,None,3:]-boxes[:,None,None,None,:3])
    delta=points-centers[:,None,None,None]
    values=torch.einsum('n...i,nij,n...j->n...',delta,inverses,delta)
    return (values<=1).to(dtype=boxes.dtype)


def roi_mask_grid(box,feature_grid,shape_zyx):
    """Local centers and full occupied-cell edges exactly span the ROI box."""
    box=np.asarray(box,dtype=float)
    if box.shape!=(6,) or not np.isfinite(box).all() or (box[3:]<=box[:3]).any():
        raise ValueError('ROI mask box must contain finite positive XYZ edge extents')
    shape=np.asarray(shape_zyx)
    if shape.shape!=(3,) or (shape<1).any() or (shape!=np.floor(shape)).any():
        raise ValueError('ROI mask shape must contain positive integer ZYX sizes')
    low,high=box_world(box,feature_grid);size=tuple(int(value) for value in shape[::-1])
    spacing=(high-low)/np.asarray(size)
    return Grid(size,spacing,low+spacing/2)


def roi_world_boxes(boxes,feature_grid):
    boxes=np.asarray(boxes,dtype=float).reshape(-1,6)
    edge=feature_grid.origin-feature_grid.spacing/2
    return np.concatenate((edge+boxes[:,:3]*feature_grid.spacing,
                           edge+boxes[:,3:]*feature_grid.spacing),axis=1)


def project_roi_instances(boxes,probabilities,feature_grid,camera,view,threshold=.5,*,rays_pair=None):
    probabilities=np.asarray(probabilities)
    if probabilities.ndim!=4 or len(probabilities)!=len(boxes) or not np.isfinite(probabilities).all():
        raise ValueError('ROI probabilities must be finite NxDxHxW arrays matching boxes')
    if not len(boxes):return []
    rays_pair=detector_rays(camera,view) if rays_pair is None else rays_pair
    return [project_sparse_mask(probability>=threshold,roi_mask_grid(box,feature_grid,probability.shape),camera,view,rays_pair=rays_pair)
            for box,probability in zip(boxes,probabilities)]
