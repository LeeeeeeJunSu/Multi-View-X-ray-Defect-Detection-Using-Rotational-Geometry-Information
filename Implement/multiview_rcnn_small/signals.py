"""Differentiable native detector statistics on the calibrated 3D lattice."""
from __future__ import annotations
import torch
from torch.nn import functional as F


def raw_view_statistics(images, sampling_grid, valid):
    """Return N=1 mean/variance/maximum channels and per-cell view coverage.

    ``images`` contains Vx1xHxW signed, normally standardized intensities.
    Grid coordinates refer directly to native image pixels, without the CNN
    feature stride or frozen feature extractor. Unobserved cells are zero and
    invalid views contribute neither values nor gradients. No target is read.
    """
    if images.ndim != 4 or images.shape[1] != 1 or images.shape[0] < 1:
        raise ValueError("Raw detector statistics require Vx1xHxW images")
    if sampling_grid.ndim != 5 or sampling_grid.shape[0] != images.shape[0] or sampling_grid.shape[-1] != 2:
        raise ValueError("Sampling grid must be VxDxHxWx2")
    if valid.shape != sampling_grid.shape[:-1] or valid.dtype != torch.bool:
        raise ValueError("Valid-view mask must be boolean VxDxHxW")
    if not torch.isfinite(images).all() or not torch.isfinite(sampling_grid).all():
        raise ValueError("Detector images and sampling coordinates must be finite")
    views, depth, height, width, _ = sampling_grid.shape
    sampled = F.grid_sample(images, sampling_grid.reshape(views,depth,height*width,2),
                            mode="bilinear",padding_mode="border",align_corners=True)
    sampled = sampled.reshape(views,depth,height,width)
    weights = valid.to(sampled.dtype)
    coverage = weights.sum(dim=0)
    observed = coverage > 0
    denominator = coverage.clamp(min=1)
    mean = (sampled*weights).sum(dim=0)/denominator
    variance = ((sampled-mean[None]).square()*weights).sum(dim=0)/denominator
    maximum = sampled.masked_fill(~valid,float("-inf")).amax(dim=0)
    maximum = torch.where(observed,maximum,torch.zeros_like(maximum))
    return torch.stack((mean,variance,maximum),dim=0)[None],coverage
