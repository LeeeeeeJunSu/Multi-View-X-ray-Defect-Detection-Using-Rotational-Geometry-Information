"""Low-capacity learned raw ROI head, isolated from accepted/frozen models.

Context tensors contain native mean/variance/maximum normal-z statistics in
an 8 mm cube centered on each proposal. All boxes use world-mm XYZ edges.
Mask inputs are separately sampled at the actual teacher/detection ROI bins;
the mask head never interprets an 8 mm context as the object's mask grid.
"""
from __future__ import annotations
import math
import torch
from torch import Tensor,nn
from torch.nn import functional as F


def _boxes(boxes:Tensor,name:str)->None:
    if boxes.ndim!=2 or boxes.shape[1]!=6 or not boxes.is_floating_point() or not torch.isfinite(boxes).all():
        raise ValueError(f"{name} must be finite floating Nx6 XYZ edge boxes")
    if (boxes[:,3:]<=boxes[:,:3]).any():raise ValueError(f"{name} must have positive extents")


def encode_box_deltas(truth:Tensor,proposals:Tensor)->Tensor:
    """Standard RCNN center offsets / proposal size, then log size ratios."""
    _boxes(truth,"truth");_boxes(proposals,"proposals")
    if truth.shape!=proposals.shape or truth.device!=proposals.device:raise ValueError("Aligned truth/proposal boxes required")
    extent=proposals[:,3:]-proposals[:,:3];target_extent=truth[:,3:]-truth[:,:3]
    center=(proposals[:,:3]+proposals[:,3:])/2;target_center=(truth[:,:3]+truth[:,3:])/2
    return torch.cat(((target_center-center)/extent,(target_extent/extent).log()),dim=1)


def decode_box_deltas(deltas:Tensor,proposals:Tensor)->Tensor:
    _boxes(proposals,"proposals")
    if deltas.shape!=proposals.shape or deltas.device!=proposals.device or not torch.isfinite(deltas).all():
        raise ValueError("Finite proposal-aligned Nx6 deltas required")
    extent=proposals[:,3:]-proposals[:,:3];center=(proposals[:,:3]+proposals[:,3:])/2
    predicted_center=center+deltas[:,:3].clamp(-10,10)*extent
    predicted_extent=extent*deltas[:,3:].clamp(-5,5).exp()
    return torch.cat((predicted_center-predicted_extent/2,predicted_center+predicted_extent/2),dim=1)


def _groups(channels:int)->int:
    return next(value for value in (4,2,1) if channels%value==0)


def _coordinates(shape,reference:Tensor)->Tensor:
    # Uniform AABB bin centers, X/Y/Z order, not stretched edge coordinates.
    z,y,x=torch.meshgrid(*[(torch.arange(length,device=reference.device,dtype=reference.dtype)+.5)*2/length-1
                           for length in shape],indexing="ij")
    return torch.stack((x,y,z),dim=0).unsqueeze(0)


class SmallRawROIHead(nn.Module):
    """Binary foreground classifier/regressor with an optional learned ROI mask.

    ``classify(context, proposal_boxes)`` accepts only signal and geometry.
    ``mask_logits(roi_patches)`` takes raw patches sampled at the SAME actual
    ROI-bin centers used by the original analytic TRAIN mask supervision.
    Labels, GT boxes and ellipsoid quadrics are never forward arguments.
    """
    def __init__(self,method:int,in_channels:int=3,width:int=8,context_size_mm:float=8.,
                 mask_size:int=8,dropout:float=.1,use_coordinates:bool=True,
                 normalization_center=None,normalization_scale=None):
        super().__init__()
        if method not in (3,4) or in_channels!=3:raise ValueError("Methods3/4 require three native mean/variance/max channels")
        if isinstance(width,bool) or not isinstance(width,int) or not 4<=width<=16:raise ValueError("width must be4..16")
        if not math.isfinite(context_size_mm) or context_size_mm<=0 or not 0<=dropout<1:raise ValueError("Invalid context size/dropout")
        if isinstance(mask_size,bool) or not isinstance(mask_size,int) or mask_size<4:raise ValueError("mask_size must be>=4")
        if not isinstance(use_coordinates,bool):raise ValueError("use_coordinates must be boolean")
        center=torch.as_tensor([0.,0.,0.] if normalization_center is None else normalization_center,dtype=torch.float32)
        scale=torch.as_tensor([1.,1.,1.] if normalization_scale is None else normalization_scale,dtype=torch.float32)
        if center.shape!=(3,) or scale.shape!=(3,) or not torch.isfinite(center).all() or not torch.isfinite(scale).all() or (scale<=0).any():
            raise ValueError("Fixed TRAIN-only normalization requires finite3-vectors and positive scales")
        self.method=method;self.width=width;self.context_size_mm=float(context_size_mm)
        self.mask_size=mask_size;self.dropout_probability=float(dropout);self.use_coordinates=use_coordinates
        self.register_buffer("normalization_center",center.reshape(1,3,1,1,1))
        self.register_buffer("normalization_scale",scale.reshape(1,3,1,1,1))
        incoming=3+(3 if use_coordinates else 0);hidden=width*2
        self.encoder=nn.Sequential(
            nn.Conv3d(incoming,width,3,padding=1,bias=False),nn.GroupNorm(_groups(width),width),nn.SiLU(),
            nn.Conv3d(width,hidden,3,padding=1,bias=False),nn.GroupNorm(_groups(hidden),hidden),nn.SiLU(),
            nn.Conv3d(hidden,hidden,3,padding=1,bias=False),nn.GroupNorm(_groups(hidden),hidden),nn.SiLU())
        # Global convolutional mean/max +12 absolute raw descriptors +3 sizes.
        self.body=nn.Sequential(nn.Linear(hidden*2+12+3,hidden*2),nn.SiLU(),nn.Dropout(dropout))
        self.classifier=nn.Linear(hidden*2,1);self.regressor=nn.Linear(hidden*2,6)
        nn.init.normal_(self.regressor.weight,std=.001);nn.init.zeros_(self.regressor.bias)
        if method==4:
            self.mask_network=nn.Sequential(
                nn.Conv3d(incoming,width,3,padding=1,bias=False),nn.GroupNorm(_groups(width),width),nn.SiLU(),
                nn.Conv3d(width,width,3,padding=1),nn.SiLU(),nn.Conv3d(width,1,1))

    def get_config(self):
        return {"method":self.method,"in_channels":3,"width":self.width,"context_size_mm":self.context_size_mm,
            "mask_size":self.mask_size,"dropout":self.dropout_probability,"use_coordinates":self.use_coordinates,
            "normalization_center":self.normalization_center.detach().cpu().reshape(-1).tolist(),
            "normalization_scale":self.normalization_scale.detach().cpu().reshape(-1).tolist()}

    def _validate(self,patches:Tensor,name:str):
        if patches.ndim!=5 or patches.shape[1]!=3 or min(patches.shape[-3:])<3 or not patches.is_floating_point() or not torch.isfinite(patches).all():
            raise ValueError(f"{name} must be finite floating Nx3xDxHxW patches")
        if patches.device!=self.normalization_center.device:raise ValueError("Patches and head must use the same device")

    def _input(self,patches):
        normalized=(patches.float()-self.normalization_center)/self.normalization_scale
        if self.use_coordinates:
            coordinates=_coordinates(normalized.shape[-3:],normalized).expand(len(normalized),-1,-1,-1,-1)
            return normalized,torch.cat((normalized,coordinates),dim=1)
        return normalized,normalized

    @staticmethod
    def raw_descriptors(patches:Tensor)->Tensor:
        """12 amplitude-preserving values, before GroupNorm/spatial encoding."""
        mean=patches.mean(dim=(-3,-2,-1));maximum=patches.amax(dim=(-3,-2,-1))
        center=[length//2 for length in patches.shape[-3:]]
        central=patches[:,:,center[0]-1:center[0]+2,center[1]-1:center[1]+2,center[2]-1:center[2]+2].mean(dim=(-3,-2,-1))
        coordinates=_coordinates(patches.shape[-3:],patches)
        shell=coordinates.square().sum(dim=1).sqrt()>=.75
        outer=patches[:,:,shell[0]].mean(dim=-1)
        return torch.cat((mean,maximum,central,central-outer),dim=1)

    def classify(self,context:Tensor,proposal_boxes:Tensor):
        self._validate(context,"context");_boxes(proposal_boxes,"proposal_boxes")
        if len(context)!=len(proposal_boxes) or context.device!=proposal_boxes.device:raise ValueError("One world-mm proposal per context patch is required")
        if not len(context):
            zero=context.sum()*0+self.classifier.weight.sum()*0
            return {"logits":zero.expand(0),"deltas":zero.expand(0,6),"boxes":proposal_boxes}
        normalized,incoming=self._input(context);features=self.encoder(incoming)
        pooled=torch.cat((features.mean(dim=(-3,-2,-1)),features.amax(dim=(-3,-2,-1))),dim=1)
        size=(proposal_boxes[:,3:]-proposal_boxes[:,:3])/self.context_size_mm
        hidden=self.body(torch.cat((pooled,self.raw_descriptors(normalized),size.log()),dim=1))
        logits=self.classifier(hidden).squeeze(1);deltas=self.regressor(hidden)
        return {"logits":logits,"deltas":deltas,"boxes":decode_box_deltas(deltas,proposal_boxes)}

    def mask_logits(self,roi_patches:Tensor)->Tensor:
        if self.method!=4:raise ValueError("A learned mask head is available only for method4")
        self._validate(roi_patches,"roi_patches")
        if tuple(roi_patches.shape[-3:])!=(self.mask_size,)*3:
            raise ValueError("Mask inputs must be sampled at the configured actual-ROI bin centers")
        if not len(roi_patches):
            zero=roi_patches.sum()*0+next(self.mask_network.parameters()).sum()*0
            return zero.expand(0,1,self.mask_size,self.mask_size,self.mask_size)
        _,incoming=self._input(roi_patches)
        return self.mask_network(incoming)

    def forward(self,context:Tensor,proposal_boxes:Tensor,roi_patches:Tensor|None=None):
        output=self.classify(context,proposal_boxes)
        output["mask_logits"]=self.mask_logits(roi_patches) if roi_patches is not None else None
        return output
