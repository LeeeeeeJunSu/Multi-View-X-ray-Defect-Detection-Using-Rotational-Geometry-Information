"""Differentiable geometry-fused 3D Faster/Mask R-CNN for methods 3 and 4.

Boxes use XYZ voxel-edge coordinates, volumes use CDHW, and detector grids use
``grid_sample(..., align_corners=True)`` normalized XY coordinates.  The image
backbone is shared across all views.  No torchvision detection C++ operators are
needed: anchors, box coding, IoU, NMS and ROI pooling are implemented in PyTorch.
"""

from __future__ import annotations

from typing import Any

import torch
from torch import Tensor, nn
from torch.nn import functional as F


def box_iou_3d(boxes: Tensor, other: Tensor) -> Tensor:
    """Pairwise axis-aligned 3D IoU with empty/zero-volume boxes supported."""
    intersection = (
        torch.minimum(boxes[:, None, 3:], other[None, :, 3:])
        - torch.maximum(boxes[:, None, :3], other[None, :, :3])
    ).clamp(min=0).prod(dim=2)
    first = (boxes[:, 3:] - boxes[:, :3]).clamp(min=0).prod(dim=1)
    second = (other[:, 3:] - other[:, :3]).clamp(min=0).prod(dim=1)
    return intersection / (first[:, None] + second[None, :] - intersection).clamp(min=1e-8)


def nms_3d(boxes: Tensor, scores: Tensor, threshold: float, limit: int) -> Tensor:
    """Greedy score-ordered NMS, returning indices on the input device."""
    order = scores.argsort(descending=True)
    kept: list[Tensor] = []
    while order.numel() and len(kept) < limit:
        current = order[0]
        kept.append(current)
        if order.numel() == 1:
            break
        remaining = order[1:]
        overlap = box_iou_3d(boxes[current].unsqueeze(0), boxes[remaining])[0]
        order = remaining[overlap <= threshold]
    return torch.stack(kept) if kept else torch.empty(0, dtype=torch.long, device=boxes.device)


def encode_boxes(target: Tensor, anchors: Tensor) -> Tensor:
    size = (anchors[:, 3:] - anchors[:, :3]).clamp(min=1e-5)
    target_size = (target[:, 3:] - target[:, :3]).clamp(min=1e-5)
    center = (anchors[:, :3] + anchors[:, 3:]) / 2
    target_center = (target[:, :3] + target[:, 3:]) / 2
    return torch.cat(((target_center - center) / size, (target_size / size).log()), dim=1)


def decode_boxes(deltas: Tensor, anchors: Tensor) -> Tensor:
    size = (anchors[:, 3:] - anchors[:, :3]).clamp(min=1e-5)
    center = (anchors[:, :3] + anchors[:, 3:]) / 2
    predicted_center = center + deltas[:, :3].clamp(-10, 10) * size
    predicted_size = deltas[:, 3:].clamp(-5, 5).exp() * size
    return torch.cat((predicted_center - predicted_size / 2, predicted_center + predicted_size / 2), dim=1)


def clip_boxes(boxes: Tensor, shape: tuple[int, int, int]) -> Tensor:
    depth, height, width = shape
    maximum = boxes.new_tensor((width, height, depth))
    return torch.cat((boxes[:, :3].clamp(min=0).minimum(maximum),
                      boxes[:, 3:].clamp(min=0).minimum(maximum)), dim=1)


def _groups(channels: int) -> int:
    for groups in (8, 4, 2, 1):
        if channels % groups == 0:
            return groups
    return 1


class _ImageBackbone(nn.Module):
    def __init__(self, name: str, pretrained: bool, channels: int, feature_level: str = "c4") -> None:
        super().__init__()
        self.frozen: list[nn.Module] = []
        self.feature_level = feature_level
        if feature_level not in ("c4", "c2_c4") or (feature_level == "c2_c4" and name != "resnet50"):
            raise ValueError("feature_level must be c4, or c2_c4 with a resnet50 backbone")
        if name == "resnet50":
            self.output_stride = 4 if feature_level == "c2_c4" else 16
            self.register_buffer("input_mean", torch.tensor((.485, .456, .406))[None, :, None, None])
            self.register_buffer("input_std", torch.tensor((.229, .224, .225))[None, :, None, None])
            # C4 = stem + the first three residual stages.  The stem and layer1
            # are the two frozen stages specified by the internal week-3 plan.
            from torchvision.models import ResNet50_Weights, resnet50
            base = resnet50(weights=ResNet50_Weights.IMAGENET1K_V1 if pretrained else None)
            self.body = nn.Sequential(
                base.conv1, base.bn1, base.relu, base.maxpool,
                base.layer1, base.layer2, base.layer3,
            )
            self.frozen = [self.body[index] for index in (0, 1, 4)]
            for module in self.frozen:
                for parameter in module.parameters():
                    parameter.requires_grad_(False)
            if feature_level == "c2_c4":
                fine_channels = channels // 2
                self.c2_projection = nn.Conv2d(256, fine_channels, 1)
                self.projection = nn.Conv2d(1024, channels - fine_channels, 1)
            else:
                # Preserve original parameter names/shapes for old checkpoints.
                self.projection = nn.Conv2d(1024, channels, 1)
        elif name == "tiny":
            self.output_stride = 2
            # Explicitly selected only for smoke tests / constrained experiments.
            self.body = nn.Sequential(
                nn.Conv2d(3, channels, 3, padding=1),
                nn.GroupNorm(_groups(channels), channels), nn.ReLU(),
                nn.Conv2d(channels, channels, 3, stride=2, padding=1),
                nn.GroupNorm(_groups(channels), channels), nn.ReLU(),
            )
            self.projection = nn.Identity()
        else:
            raise ValueError("backbone must be resnet50 or tiny")
        self.train(self.training)

    def train(self, mode: bool = True) -> _ImageBackbone:
        super().train(mode)
        # Frozen batch-normalization running statistics must remain frozen too.
        for module in self.frozen:
            module.eval()
        return self

    def forward(self, images: Tensor) -> Tensor:
        if hasattr(self, "input_mean"):
            images = (images - self.input_mean) / self.input_std
        if self.feature_level == "c2_c4":
            fine = self.body[:5](images)
            context = self.projection(self.body[5:](fine))
            context = self.context_to_fine_lattice(context, tuple(fine.shape[-2:]))
            return torch.cat((self.c2_projection(fine), context), dim=1)
        return self.projection(self.body(images))

    @staticmethod
    def context_to_fine_lattice(context: Tensor, fine_shape: tuple[int, int]) -> Tensor:
        """Sample C4 context at C2 centers (input strides 16 and 4).

        A 256px image has C2 centers 0..252 but C4 centers 0..240. Stretching
        endpoints with interpolate would misregister the interior features.
        """
        height, width = fine_shape
        context_height, context_width = context.shape[-2:]
        x = torch.arange(width, device=context.device, dtype=context.dtype) / 4
        y = torch.arange(height, device=context.device, dtype=context.dtype) / 4
        x = 2 * x / (context_width - 1) - 1 if context_width > 1 else torch.zeros_like(x)
        y = 2 * y / (context_height - 1) - 1 if context_height > 1 else torch.zeros_like(y)
        yy, xx = torch.meshgrid(y, x, indexing="ij")
        grid = torch.stack((xx, yy), dim=-1)[None].expand(context.shape[0], -1, -1, -1)
        return F.grid_sample(context, grid, mode="bilinear", padding_mode="border", align_corners=True)


class _Bottleneck3D(nn.Module):
    """A fresh-weight 3D conversion of the ResNet bottleneck topology."""
    def __init__(self, input_channels: int, width: int) -> None:
        super().__init__()
        output_channels = width * 4
        self.body = nn.Sequential(
            nn.Conv3d(input_channels, width, 1, bias=False),
            nn.GroupNorm(_groups(width), width), nn.ReLU(),
            nn.Conv3d(width, width, 3, padding=1, bias=False),
            nn.GroupNorm(_groups(width), width), nn.ReLU(),
            nn.Conv3d(width, output_channels, 1, bias=False),
            nn.GroupNorm(_groups(output_channels), output_channels),
        )
        self.shortcut = nn.Identity() if input_channels == output_channels else nn.Sequential(
            nn.Conv3d(input_channels, output_channels, 1, bias=False),
            nn.GroupNorm(_groups(output_channels), output_channels),
        )

    def forward(self, value: Tensor) -> Tensor:
        return F.relu(self.body(value) + self.shortcut(value))


class MultiViewRCNN(nn.Module):
    """Joint multiview feature lifting, 3D RPN and ROI detection/mask heads.

    ``forward`` always returns a mapping.  Training returns scalar supervised
    ``losses`` and empty predictions; evaluation returns ``boxes``, ``scores``
    and, for method 4, full-volume per-instance mask probabilities.  ``coverage``
    is the number of valid detector observations at each 3D voxel center.
    """
    def __init__(self, method: int = 3, backbone: str = "resnet50", pretrained: bool = True,
                 feature_channels: int = 32, anchor_sizes: tuple[float, ...] = (2, 4, 8),
                 proposals: int = 32, score_threshold: float = 0.5,
                 nms_threshold: float = 0.3, mask_size: int = 8,
                 feature_level: str = "c4", balanced_detection_losses: bool = False,
                 rpn_positive_iou: float | None = None, rpn_negative_iou: float | None = None,
                 hard_negative_ratio: float = 3.0, box_roi_align: bool = False,
                 mask_roi_align: bool = False, raw_signal_features: bool = False,
                 instance_balanced_rpn: bool = False) -> None:
        super().__init__()
        if method not in (3, 4):
            raise ValueError("method must be 3 or 4")
        if feature_channels < 4 or proposals < 1 or mask_size < 2:
            raise ValueError("Require feature_channels >= 4, proposals >= 1 and mask_size >= 2")
        if not anchor_sizes or any(not torch.isfinite(torch.tensor(size)) or size <= 0 for size in anchor_sizes):
            raise ValueError("anchor_sizes must contain finite positive sizes")
        if not 0 <= score_threshold <= 1 or not 0 <= nms_threshold <= 1:
            raise ValueError("Detection/NMS thresholds must lie in [0,1]")
        if not isinstance(balanced_detection_losses, bool):
            raise ValueError("balanced_detection_losses must be boolean")
        if not isinstance(box_roi_align, bool):
            raise ValueError("box_roi_align must be boolean")
        if not isinstance(mask_roi_align,bool) or (mask_roi_align and method!=4):
            raise ValueError("mask_roi_align must be boolean and is available only for method 4")
        if not isinstance(raw_signal_features,bool):
            raise ValueError("raw_signal_features must be boolean")
        if not isinstance(instance_balanced_rpn,bool):
            raise ValueError("instance_balanced_rpn must be boolean")
        positive_iou = (.3 if balanced_detection_losses else .7) if rpn_positive_iou is None else rpn_positive_iou
        negative_iou = (.1 if balanced_detection_losses else .3) if rpn_negative_iou is None else rpn_negative_iou
        if not 0 <= negative_iou < positive_iou <= 1:
            raise ValueError("Require 0 <= rpn_negative_iou < rpn_positive_iou <= 1")
        if not torch.isfinite(torch.tensor(hard_negative_ratio)) or hard_negative_ratio <= 0:
            raise ValueError("hard_negative_ratio must be finite and positive")
        self.method = method
        self.config = dict(method=method, backbone=backbone, pretrained=pretrained,
                           feature_channels=feature_channels, anchor_sizes=tuple(anchor_sizes),
                           proposals=proposals, score_threshold=score_threshold,
                           nms_threshold=nms_threshold, mask_size=mask_size)
        # Default key set and state_dict layout remain exactly checkpoint-v1
        # compatible. Development options appear only when explicitly enabled.
        if feature_level != "c4":
            self.config["feature_level"] = feature_level
        if box_roi_align:
            self.config["box_roi_align"] = True
        if mask_roi_align:
            self.config["mask_roi_align"] = True
        if raw_signal_features:
            self.config["raw_signal_features"] = True
        if instance_balanced_rpn:
            self.config["instance_balanced_rpn"] = True
        if balanced_detection_losses:
            self.config.update(balanced_detection_losses=True, rpn_positive_iou=float(positive_iou),
                               rpn_negative_iou=float(negative_iou), hard_negative_ratio=float(hard_negative_ratio))
        else:
            if rpn_positive_iou is not None:
                self.config["rpn_positive_iou"] = float(positive_iou)
            if rpn_negative_iou is not None:
                self.config["rpn_negative_iou"] = float(negative_iou)
            if hard_negative_ratio != 3.0:
                self.config["hard_negative_ratio"] = float(hard_negative_ratio)
        self.backbone = _ImageBackbone(backbone, pretrained, feature_channels, feature_level)
        self.balanced_detection_losses = balanced_detection_losses
        self.rpn_positive_iou, self.rpn_negative_iou = positive_iou, negative_iou
        self.hard_negative_ratio = float(hard_negative_ratio)
        self.box_roi_align = box_roi_align
        self.mask_roi_align = mask_roi_align
        self.raw_signal_features = raw_signal_features
        self.instance_balanced_rpn = instance_balanced_rpn
        self.anchor_sizes = tuple(anchor_sizes)
        self.proposals = proposals
        self.score_threshold = score_threshold
        self.nms_threshold = nms_threshold
        self.mask_size = mask_size
        self.rpn_shared = nn.Conv3d(feature_channels, feature_channels, 3, padding=1)
        self.rpn_objectness = nn.Conv3d(feature_channels, len(anchor_sizes), 1)
        self.rpn_deltas = nn.Conv3d(feature_channels, len(anchor_sizes) * 6, 1)
        # ResNet-50 stage 4 has three bottlenecks; convert these to 3D with fresh
        # weights and configurable width after the C4 compression projection.
        width = max(4, feature_channels // 2)
        self.roi_body = nn.Sequential(
            _Bottleneck3D(feature_channels, width),
            _Bottleneck3D(width * 4, width),
            _Bottleneck3D(width * 4, width),
        )
        self.roi_classifier = nn.Linear(width * 4, 2)
        self.roi_regressor = nn.Linear(width * 4, 6)
        if method == 4:
            self.mask_head = nn.Sequential(
                nn.Conv3d(feature_channels, feature_channels, 3, padding=1),
                nn.GroupNorm(_groups(feature_channels), feature_channels), nn.ReLU(),
                nn.Conv3d(feature_channels, feature_channels, 3, padding=1), nn.ReLU(),
                nn.Conv3d(feature_channels, 1, 1),
            )
        # Start with anchors near their configured sizes and unconstrained scores.
        nn.init.normal_(self.rpn_deltas.weight, std=0.001)
        nn.init.zeros_(self.rpn_deltas.bias)
        nn.init.normal_(self.roi_regressor.weight, std=0.001)
        nn.init.zeros_(self.roi_regressor.bias)
        if raw_signal_features:
            # The normal-reference input encodes z clipped to +/-6 as [0,1].
            # Bypass CNN stride/max-pooling with signed calibrated mean/var/max.
            # A zero additive projection preserves all source-checkpoint behavior.
            self.raw_signal_projection=nn.Conv3d(3,feature_channels,3,padding=1)
            nn.init.zeros_(self.raw_signal_projection.weight)
            nn.init.zeros_(self.raw_signal_projection.bias)

    def get_config(self) -> dict[str, Any]:
        return dict(self.config)

    @staticmethod
    def input_to_feature_grid(sampling_grid: Tensor, input_shape: tuple[int, int],
                              feature_shape: tuple[int, int], stride: int) -> Tensor:
        """Map image-normalized detector coordinates onto the CNN feature lattice.

        Both backbones have receptive-field centers at input pixels 0, stride,
        2*stride, ... . A 256-pixel image's C4 centers end at 240, so stretching
        the entire feature map across input pixels 0..255 miscalibrates rays.
        Image resizing and grid sampling both use align_corners=True. Singleton
        feature axes have one available center and use normalized coordinate 0.
        """
        input_height, input_width = input_shape
        feature_height, feature_width = feature_shape
        x = ((sampling_grid[..., 0] + 1) * (input_width - 1) / (stride * (feature_width - 1)) - 1
             if feature_width > 1 else torch.zeros_like(sampling_grid[..., 0]))
        y = ((sampling_grid[..., 1] + 1) * (input_height - 1) / (stride * (feature_height - 1)) - 1
             if feature_height > 1 else torch.zeros_like(sampling_grid[..., 1]))
        return torch.stack((x, y), dim=-1)

    @staticmethod
    def lift_features(features: Tensor, sampling_grid: Tensor, valid: Tensor) -> tuple[Tensor, Tensor]:
        """Backproject feature-normalized coordinates with valid-view coverage.

        Extend the last feature to the detector aperture's right/bottom edge;
        valid already removes rays outside the original detector field of view.
        """
        views, depth, height, width, _ = sampling_grid.shape
        sampled = F.grid_sample(features, sampling_grid.reshape(views, depth, height * width, 2),
                                mode="bilinear", padding_mode="border", align_corners=True)
        sampled = sampled.reshape(views, features.shape[1], depth, height, width)
        weights = valid.to(dtype=sampled.dtype)
        coverage = weights.sum(dim=0)
        fused = (sampled * weights[:, None]).sum(dim=0) / coverage.clamp(min=1)[None]
        return fused.unsqueeze(0), coverage

    def _anchors(self, shape: tuple[int, int, int], reference: Tensor) -> Tensor:
        depth, height, width = shape
        z, y, x = torch.meshgrid(
            torch.arange(depth, device=reference.device, dtype=reference.dtype) + 0.5,
            torch.arange(height, device=reference.device, dtype=reference.dtype) + 0.5,
            torch.arange(width, device=reference.device, dtype=reference.dtype) + 0.5,
            indexing="ij",
        )
        centers = torch.stack((x, y, z), dim=-1)[..., None, :]
        sizes = reference.new_tensor(self.anchor_sizes)[None, None, None, :, None]
        return torch.cat((centers - sizes / 2, centers + sizes / 2), dim=-1).reshape(-1, 6)

    @staticmethod
    def _sample_labels(labels: Tensor, maximum: int, positive_fraction: float) -> Tensor:
        positive = torch.where(labels == 1)[0]
        negative = torch.where(labels == 0)[0]
        positive = positive[torch.randperm(positive.numel(), device=labels.device)[:int(maximum * positive_fraction)]]
        negative = negative[torch.randperm(negative.numel(), device=labels.device)[:maximum - positive.numel()]]
        return torch.cat((positive, negative))

    def _hard_balanced_indices(self, labels: Tensor, foreground_scores: Tensor,
                               maximum: int, positive_fraction: float) -> Tensor:
        """Retain rare positives and the most difficult observed negatives.

        Normal samples contain only negative targets; their hardest negatives
        receive the complete classification objective instead of inventing a
        positive class or diluting positives from defective samples.
        """
        positive = torch.where(labels == 1)[0]
        negative = torch.where(labels == 0)[0]
        positive = positive[torch.randperm(positive.numel(), device=labels.device)[:int(maximum*positive_fraction)]]
        count = (min(maximum-positive.numel(), max(1, int(self.hard_negative_ratio*positive.numel())))
                 if positive.numel() else maximum)
        if negative.numel():
            order = foreground_scores[negative].detach().topk(min(count,negative.numel())).indices
            negative = negative[order]
        return torch.cat((positive,negative))

    @staticmethod
    def _class_balanced_mean(losses: Tensor, labels: Tensor) -> Tensor:
        """Equal class contribution when both foreground and background exist."""
        if not losses.numel():
            return losses.sum()
        positive, negative = labels == 1, labels == 0
        if positive.any() and negative.any():
            return .5*(losses[positive].mean()+losses[negative].mean())
        return losses.mean()

    @staticmethod
    def _instance_mean(losses: Tensor, assignments: Tensor) -> Tensor:
        return torch.stack([losses[assignments==index].mean() for index in assignments.unique()]).mean()

    def _rpn_instance_indices(self,labels,logits,mandatory):
        """Reserve each GT before filling the unchanged 128-positive budget."""
        positive=torch.where(labels==1)[0];negative=torch.where(labels==0)[0]
        available=torch.ones_like(labels,dtype=torch.bool);available[mandatory]=False
        rest=positive[available[positive]]
        rest=rest[torch.randperm(rest.numel(),device=labels.device)[:max(0,128-len(mandatory))]]
        positive=torch.cat((mandatory,rest))
        if self.balanced_detection_losses:
            count=min(256-len(positive),max(1,int(self.hard_negative_ratio*len(positive)))) if len(positive) else 256
            negative=negative[logits[negative].detach().topk(min(count,len(negative))).indices]
        else:negative=negative[torch.randperm(len(negative),device=labels.device)[:256-len(positive)]]
        return torch.cat((positive,negative))

    def _rpn_losses(self, logits: Tensor, deltas: Tensor, anchors: Tensor,
                    truth: Tensor, observed: Tensor) -> dict[str, Tensor]:
        zero = logits.sum() * 0 + deltas.sum() * 0
        labels = torch.full_like(logits, -1)
        assigned = torch.zeros(anchors.shape[0], dtype=torch.long, device=anchors.device)
        mandatory=anchors.new_empty(0,dtype=torch.long)
        if truth.numel():
            overlap = box_iou_3d(anchors, truth)
            best, assigned = overlap.max(dim=1)
            labels[observed & (best < self.rpn_negative_iou)] = 0
            labels[observed & (best >= self.rpn_positive_iou)] = 1
            if observed.any():
                # Low-quality matching ensures every GT has a positive anchor.
                observed_overlap = overlap.masked_fill(~observed[:, None], -1)
                if self.instance_balanced_rpn and truth.shape[0]<=128:
                    # Reserve distinct anchors when overlapping GT share a best
                    # anchor; otherwise the later assignment erases the first.
                    reserved=torch.zeros_like(observed);forced=[]
                    for index in range(truth.shape[0]):
                        if not (observed & ~reserved).any():break
                        anchor=observed_overlap[:,index].masked_fill(reserved,-1).argmax()
                        reserved[anchor]=True;forced.append(anchor)
                    best_for_truth=torch.stack(forced)
                    mandatory=best_for_truth
                else:best_for_truth = observed_overlap.argmax(dim=0)
                labels[best_for_truth] = 1
                assigned[best_for_truth] = torch.arange(len(best_for_truth), device=anchors.device)
        else:
            labels[observed] = 0
        selected = (self._rpn_instance_indices(labels,logits,mandatory) if self.instance_balanced_rpn and truth.numel()
                    else self._hard_balanced_indices(labels, logits, 256, .5) if self.balanced_detection_losses
                    else self._sample_labels(labels, 256, 0.5))
        positive = selected[labels[selected] == 1]
        if self.instance_balanced_rpn and positive.numel():
            negative=selected[labels[selected]==0]
            positive_loss=self._instance_mean(F.binary_cross_entropy_with_logits(
                logits[positive],labels[positive],reduction='none'),assigned[positive])
            if negative.numel():
                negative_loss=F.binary_cross_entropy_with_logits(logits[negative],labels[negative])
                classification=(.5*(positive_loss+negative_loss) if self.balanced_detection_losses
                    else (positive_loss*len(positive)+negative_loss*len(negative))/len(selected))
            else:classification=positive_loss
        elif self.balanced_detection_losses:
            classification = (self._class_balanced_mean(
                F.binary_cross_entropy_with_logits(logits[selected], labels[selected], reduction="none"), labels[selected])
                if selected.numel() else zero)
        else:
            classification = F.binary_cross_entropy_with_logits(logits[selected], labels[selected]) if selected.numel() else zero
        if positive.numel() and self.instance_balanced_rpn:
            regression=F.smooth_l1_loss(deltas[positive],encode_boxes(truth[assigned[positive]],anchors[positive]),
                                      beta=1/9,reduction='none').mean(dim=1)
            regression=self._instance_mean(regression,assigned[positive])
        else:
            regression=(F.smooth_l1_loss(deltas[positive],encode_boxes(truth[assigned[positive]],anchors[positive]),
                                        beta=1/9) if positive.numel() else zero)
        return {
            "loss_rpn_objectness": classification,
            "loss_rpn_box": regression,
        }

    def _propose(self, logits: Tensor, deltas: Tensor, anchors: Tensor, observed: Tensor,
                 shape: tuple[int, int, int]) -> Tensor:
        indices = torch.where(observed)[0]
        if not indices.numel():
            return anchors[:0]
        scores = logits[indices].detach().sigmoid()
        selected = scores.topk(min(max(128, self.proposals * 8), scores.numel())).indices
        indices, scores = indices[selected], scores[selected]
        boxes = clip_boxes(decode_boxes(deltas[indices].detach(), anchors[indices]), shape)
        nonempty = (boxes[:, 3:] - boxes[:, :3]).amin(dim=1) >= 0.5
        boxes, scores = boxes[nonempty], scores[nonempty]
        return boxes[nms_3d(boxes, scores, self.nms_threshold, self.proposals)]

    @staticmethod
    def _bounds(box: Tensor, shape: tuple[int, int, int]) -> tuple[int, int, int, int, int, int]:
        depth, height, width = shape
        lower = box[:3].floor().long().tolist()
        upper = box[3:].ceil().long().tolist()
        x1, y1, z1 = (max(0, min(limit - 1, value))
                       for value, limit in zip(lower, (width, height, depth)))
        x2, y2, z2 = (max(start + 1, min(limit, value))
                       for value, start, limit in zip(upper, (x1, y1, z1), (width, height, depth)))
        return x1, y1, z1, x2, y2, z2

    def _roi_pool(self, features: Tensor, boxes: Tensor, output_size: int) -> Tensor:
        pooled = []
        for box in boxes:
            x1, y1, z1, x2, y2, z2 = self._bounds(box, tuple(features.shape[-3:]))
            pooled.append(F.adaptive_max_pool3d(features[:, :, z1:z2, y1:y2, x1:x2], output_size))
        if not pooled:
            return features.new_empty((0, features.shape[1], output_size, output_size, output_size))
        return torch.cat(pooled, dim=0)

    @staticmethod
    def _roi_align(features: Tensor, boxes: Tensor, output_size: int) -> Tensor:
        """Continuous 3D box ROIs sampled at bin centers in voxel-edge XYZ.

        Feature index0 is centered at edge coordinate0.5. Thus align_corners
        False uses normalized coordinates 2*x/width-1 (and likewise Y/Z),
        without integer crop boundaries or endpoint stretching. This optional
        The box and mask branches enable this sampler independently; legacy
        paths retain the original integer crop contract.
        """
        if features.ndim != 5 or features.shape[0] != 1:
            raise ValueError("3D ROIAlign requires a single NCDHW feature volume")
        if isinstance(output_size, bool) or not isinstance(output_size, int) or output_size < 1:
            raise ValueError("3D ROIAlign output_size must be a positive integer")
        if boxes.ndim != 2 or boxes.shape[1] != 6 or not torch.isfinite(boxes).all():
            raise ValueError("3D ROIAlign boxes must be finite Nx6 voxel-edge XYZ coordinates")
        if boxes.numel() and (boxes[:,3:] <= boxes[:,:3]).any():
            raise ValueError("3D ROIAlign boxes must have positive extents")
        if not boxes.shape[0]:
            return features.new_empty((0,features.shape[1],output_size,output_size,output_size))
        boxes = boxes.to(device=features.device,dtype=features.dtype)
        fractions = (torch.arange(output_size,device=features.device,dtype=features.dtype)+.5)/output_size
        z,y,x = torch.meshgrid(fractions,fractions,fractions,indexing="ij")
        positions = torch.stack((x,y,z),dim=-1)[None]
        positions = boxes[:,None,None,None,:3] + positions*(boxes[:,None,None,None,3:]-boxes[:,None,None,None,:3])
        depth,height,width = features.shape[-3:]
        grid = 2*positions/features.new_tensor((width,height,depth))-1
        # grid_sample backward materializes a gradient for each expanded full
        # volume. Bound that temporary at eight ROIs (not 64xC×80³), while all
        # bin coordinates and per-ROI interpolation remain exactly the same.
        chunks=[]
        for start in range(0,len(boxes),8):
            local=grid[start:start+8]
            chunks.append(F.grid_sample(features.expand(len(local),-1,-1,-1,-1),local,
                                        mode="bilinear",padding_mode="border",align_corners=False))
        return torch.cat(chunks,dim=0)

    def _box_pool(self, features: Tensor, boxes: Tensor, output_size: int) -> Tensor:
        return self._roi_align(features,boxes,output_size) if self.box_roi_align else self._roi_pool(features,boxes,output_size)

    def _mask_logits(self, features: Tensor, boxes: Tensor) -> Tensor:
        pooled=(self._roi_align(features,boxes,self.mask_size) if self.mask_roi_align
                else self._roi_pool(features,boxes,self.mask_size))
        return self.mask_head(pooled)[:, 0]

    def _roi_losses(self, features: Tensor, proposals: Tensor,
                    targets: dict[str, Tensor]) -> dict[str, Tensor]:
        truth = targets["boxes"]
        proposals = torch.cat((proposals, truth), dim=0)
        zero = features.sum() * 0
        if not proposals.shape[0]:
            losses = {"loss_roi_class": zero, "loss_roi_box": zero}
            if self.method == 4:
                losses["loss_mask"] = zero
            return losses
        if truth.shape[0]:
            overlap, matched = box_iou_3d(proposals, truth).max(dim=1)
            labels = (overlap >= 0.5).long()
        else:
            matched = torch.zeros(proposals.shape[0], dtype=torch.long, device=features.device)
            labels = torch.zeros(proposals.shape[0], dtype=torch.long, device=features.device)
        if self.balanced_detection_losses:
            # Proposal counts are bounded by the configured RPN count. Score
            # all candidates before choosing hard background ROIs; GT boxes
            # remain available for positive supervision, never at inference.
            hidden = self.roi_body(self._box_pool(features, proposals, 7)).mean(dim=(2, 3, 4))
            logits, deltas = self.roi_classifier(hidden), self.roi_regressor(hidden)
            selected = self._hard_balanced_indices(labels, logits[:,1]-logits[:,0], 64, .5)
            logits, deltas = logits[selected], deltas[selected]
            proposals, labels, matched = proposals[selected], labels[selected], matched[selected]
            classification = self._class_balanced_mean(F.cross_entropy(logits,labels,reduction="none"),labels)
        else:
            selected = self._sample_labels(labels, 64, 0.5)
            proposals, labels, matched = proposals[selected], labels[selected], matched[selected]
            pooled = self._box_pool(features, proposals, 7)
            hidden = self.roi_body(pooled).mean(dim=(2, 3, 4))
            logits, deltas = self.roi_classifier(hidden), self.roi_regressor(hidden)
            classification = F.cross_entropy(logits, labels)
        positive = labels == 1
        losses = {
            "loss_roi_class": classification,
            "loss_roi_box": F.smooth_l1_loss(deltas[positive], encode_boxes(truth[matched[positive]], proposals[positive]),
                                              beta=1 / 9) if positive.any() else zero,
        }
        if self.method == 4:
            # A subvoxel ellipsoid can have an analytic box but no sampled
            # foreground center. Do not teach an empty mask as that object's
            # segmentation; the preparation report exposes these instances.
            if truth.shape[0] and not self.mask_roi_align:
                resolved = targets["masks"].flatten(1).any(dim=1)
                positive = positive & resolved[matched]
            if positive.any():
                if self.mask_roi_align:
                    from .continuous_masks import analytic_roi_targets
                    expected=analytic_roi_targets(proposals[positive],
                        targets["mask_ellipsoid_centers"][matched[positive]],
                        targets["mask_ellipsoid_inverses"][matched[positive]],self.mask_size)
                else:
                    masks = targets["masks"]
                    expected = []
                    for box, match in zip(proposals[positive], matched[positive]):
                        x1, y1, z1, x2, y2, z2 = self._bounds(box, tuple(features.shape[-3:]))
                        crop = masks[match, z1:z2, y1:y2, x1:x2].float()[None, None]
                        expected.append(F.interpolate(crop, size=(self.mask_size,) * 3, mode="nearest")[0, 0])
                    expected=torch.stack(expected)
                losses["loss_mask"] = F.binary_cross_entropy_with_logits(
                    self._mask_logits(features, proposals[positive]), expected)
            else:
                losses["loss_mask"] = zero
        return losses

    def _detect(self, features: Tensor, proposals: Tensor,
                shape: tuple[int, int, int], return_roi_masks: bool = False):
        if not proposals.shape[0]:
            empty=(proposals,features.new_empty(0),features.new_empty((0,)+shape))
            return (*empty,features.new_empty((0,)+(self.mask_size,)*3)) if return_roi_masks else empty
        hidden = self.roi_body(self._box_pool(features, proposals, 7)).mean(dim=(2, 3, 4))
        scores = self.roi_classifier(hidden).softmax(dim=1)[:, 1]
        boxes = clip_boxes(decode_boxes(self.roi_regressor(hidden), proposals), shape)
        accepted = (scores >= self.score_threshold) & ((boxes[:, 3:] - boxes[:, :3]).amin(dim=1) >= 0.5)
        boxes, scores = boxes[accepted], scores[accepted]
        kept = nms_3d(boxes, scores, self.nms_threshold, self.proposals)
        boxes, scores = boxes[kept], scores[kept]
        masks = features.new_zeros((boxes.shape[0],) + shape) if self.method == 4 else features.new_empty((0,) + shape)
        probabilities=features.new_empty((0,)+(self.mask_size,)*3)
        if self.method == 4 and boxes.shape[0]:
            probabilities = self._mask_logits(features, boxes).sigmoid()
            for index, box in enumerate(boxes):
                x1, y1, z1, x2, y2, z2 = self._bounds(box, shape)
                resized = F.interpolate(probabilities[index][None, None], size=(z2 - z1, y2 - y1, x2 - x1),
                                        mode="trilinear", align_corners=False)[0, 0]
                masks[index, z1:z2, y1:y2, x1:x2] = resized
        return (boxes,scores,masks,probabilities) if return_roi_masks else (boxes,scores,masks)

    def forward(self, images: Tensor, sampling_grid: Tensor, valid: Tensor,
                targets: dict[str, Tensor] | None = None) -> dict[str, Any]:
        if images.ndim != 4 or images.shape[1] != 3 or not images.shape[0]:
            raise ValueError("images must be a nonempty Vx3xHxW tensor")
        if sampling_grid.ndim != 5 or sampling_grid.shape[0] != images.shape[0] or sampling_grid.shape[-1] != 2:
            raise ValueError("sampling_grid must be VxDxHxWx2 and match the image views")
        if valid.shape != sampling_grid.shape[:-1] or min(sampling_grid.shape[1:4]) < 1:
            raise ValueError("valid must match the VxDxHxW sampling grid")
        if not torch.isfinite(images).all() or not torch.isfinite(sampling_grid).all():
            raise ValueError("Images and sampling grids must be finite")
        if self.training and targets is None:
            raise ValueError("Training requires 3D ground-truth targets")
        image_features = self.backbone(images)
        feature_samples = self.input_to_feature_grid(
            sampling_grid, tuple(images.shape[-2:]), tuple(image_features.shape[-2:]), self.backbone.output_stride)
        features, coverage = self.lift_features(image_features, feature_samples, valid)
        if self.raw_signal_features:
            from .signals import raw_view_statistics
            statistics,_=raw_view_statistics(12*(images[:,:1]-.5),sampling_grid,valid.bool())
            features=features+self.raw_signal_projection(statistics)
        shape = tuple(features.shape[-3:])
        hidden = F.relu(self.rpn_shared(features))
        logits = self.rpn_objectness(hidden).permute(0, 2, 3, 4, 1).reshape(-1)
        deltas = self.rpn_deltas(hidden).reshape(1, len(self.anchor_sizes), 6, *shape)
        deltas = deltas.permute(0, 3, 4, 5, 1, 2).reshape(-1, 6)
        anchors = self._anchors(shape, features)
        observed = (coverage > 0).reshape(-1, 1).expand(-1, len(self.anchor_sizes)).reshape(-1)
        proposals = self._propose(logits, deltas, anchors, observed, shape)
        losses: dict[str, Tensor] = {}
        if self.training:
            assert targets is not None
            truth = targets["boxes"]
            if truth.ndim != 2 or truth.shape[1] != 6 or not torch.isfinite(truth).all():
                raise ValueError("targets.boxes must be finite Nx6 XYZ voxel-edge boxes")
            if truth.numel() and ((truth[:, 3:] <= truth[:, :3]).any() or
                                  (clip_boxes(truth, shape) - truth).abs().max() > 1e-4):
                raise ValueError("Ground-truth boxes must have positive sizes and fit inside the reconstruction grid")
            if self.method == 4 and ("masks" not in targets or targets["masks"].shape != (truth.shape[0],) + shape):
                raise ValueError("Method 4 requires one full-volume DxHxW mask per ground-truth box")
            if self.mask_roi_align:
                for key,expected_shape in (("mask_ellipsoid_centers",(len(truth),3)),
                                           ("mask_ellipsoid_inverses",(len(truth),3,3))):
                    if key not in targets or targets[key].shape!=expected_shape or not torch.isfinite(targets[key]).all():
                        raise ValueError("Continuous mask training requires original analytic ellipsoid targets")
            losses.update(self._rpn_losses(logits, deltas, anchors, truth, observed))
            losses.update(self._roi_losses(features, proposals, targets))
            boxes = features.new_empty((0, 6))
            scores = features.new_empty(0)
            masks = features.new_empty((0,) + shape)
            roi_masks=features.new_empty((0,)+(self.mask_size,)*3)
        else:
            if self.mask_roi_align:boxes,scores,masks,roi_masks=self._detect(features,proposals,shape,return_roi_masks=True)
            else:boxes, scores, masks = self._detect(features, proposals, shape)
        result=dict(losses=losses, boxes=boxes, scores=scores, masks=masks, coverage=coverage)
        if self.mask_roi_align:result.update(roi_masks=roi_masks,roi_boxes=boxes)
        return result
