"""Full detector-resolution residual U-Net with foreground-aware supervision."""
import torch
from torch import nn
from torch.nn import functional as F


def groups(channels):
    return next(group for group in (8,4,2,1) if channels%group==0)


class ResidualBlock(nn.Module):
    def __init__(self,channels,output):
        super().__init__()
        self.first=nn.Conv2d(channels,output,3,padding=1,bias=False)
        self.norm1=nn.GroupNorm(groups(output),output)
        self.second=nn.Conv2d(output,output,3,padding=1,bias=False)
        self.norm2=nn.GroupNorm(groups(output),output)
        self.shortcut=nn.Identity() if channels==output else nn.Conv2d(channels,output,1,bias=False)

    def forward(self,value):
        hidden=F.leaky_relu(self.norm1(self.first(value)),.1)
        hidden=self.norm2(self.second(hidden))
        return F.leaky_relu(hidden+self.shortcut(value),.1)


class ResidualUNet(nn.Module):
    def __init__(self,in_channels=4,base_channels=16,levels=3):
        super().__init__()
        if in_channels<1 or base_channels<4 or levels not in (2,3,4):
            raise ValueError("Require positive input channels, base>=4 and levels2/3/4")
        self.config={"in_channels":int(in_channels),"base_channels":int(base_channels),"levels":int(levels)}
        channels=[base_channels*2**level for level in range(levels+1)]
        self.encoders=nn.ModuleList([ResidualBlock(in_channels if index==0 else channels[index-1],width)
                                     for index,width in enumerate(channels)])
        self.decoders=nn.ModuleList([ResidualBlock(channels[index+1]+channels[index],channels[index])
                                     for index in reversed(range(levels))])
        self.output=nn.Conv2d(channels[0],1,1)
        nn.init.constant_(self.output.bias,-2.0)

    def get_config(self):
        return dict(self.config)

    def forward(self,images):
        if images.ndim!=4 or images.shape[1]!=self.config["in_channels"]:
            raise ValueError("Segmentation input must be NxCxHxW with configured channels")
        if min(images.shape[-2:])<2**self.config["levels"]:
            raise ValueError("Image is too small for the configured encoder levels")
        skips=[]
        value=images
        for index,encoder in enumerate(self.encoders):
            if index:
                value=F.max_pool2d(value,2)
            value=encoder(value)
            skips.append(value)
        for decoder,skip in zip(self.decoders,reversed(skips[:-1])):
            value=F.interpolate(value,size=skip.shape[-2:],mode="bilinear",align_corners=False)
            value=decoder(torch.cat((value,skip),dim=1))
        return self.output(value)


def segmentation_loss(logits,target,pos_weight=64.0,dice_weight=1.0):
    if logits.shape!=target.shape or logits.ndim!=4 or logits.shape[1]!=1:
        raise ValueError("Segmentation logits/targets must have identical Nx1xHxW dimensions")
    if not torch.isfinite(target).all() or (target<0).any() or (target>1).any():
        raise ValueError("Segmentation targets must be finite binary probabilities")
    if pos_weight<=0 or dice_weight<0:
        raise ValueError("Loss weights must be positive")
    bce=F.binary_cross_entropy_with_logits(logits,target,pos_weight=logits.new_tensor(float(pos_weight)))
    probabilities=logits.sigmoid()
    positive=target.flatten(1).sum(1)>0
    if positive.any():
        truth=target[positive].flatten(1)
        prediction=probabilities[positive].flatten(1)
        dice=1-((2*(truth*prediction).sum(1)+1)/(truth.sum(1)+prediction.sum(1)+1)).mean()
    else:
        dice=logits.sum()*0
    return {"loss_bce":bce,"loss_dice":dice,"loss":bce+float(dice_weight)*dice}
