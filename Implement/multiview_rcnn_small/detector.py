"""GT-free additive small-object inference with an untouched accepted base path.

The base's voxel-edge tensors are never reconstructed from world coordinates.
Only new small boxes undergo the world-to-feature conversion. Fine ROI masks
retain their original probabilities and physical boxes; coarse pasted masks
exist solely for compatibility with the legacy artifact exporter.
"""
from __future__ import annotations

import math
import numpy as np
import torch
from torch import nn
from torch.nn import functional as F

from .composed import combine_paths, predict_small_path


def _grid_geometry(grid):
    size = np.asarray(grid.size, dtype=float)
    spacing = np.asarray(grid.spacing, dtype=float)
    origin = np.asarray(grid.origin, dtype=float)
    if (size.shape != (3,) or not np.isfinite(size).all() or (size < 1).any()
            or (size != np.floor(size)).any() or spacing.shape != (3,)
            or not np.isfinite(spacing).all() or (spacing <= 0).any()
            or origin.shape != (3,) or not np.isfinite(origin).all()):
        raise ValueError("Feature Grid requires positive XYZ size/spacing and finite origin")
    return tuple(int(value) for value in size[::-1]), spacing, origin - spacing / 2


def _paste_small_masks(boxes, probabilities, shape):
    """Legacy integer-bound paste; native projection uses fine masks instead."""
    result = probabilities.new_zeros((len(boxes),) + tuple(shape))
    size_xyz = boxes.new_tensor(shape[::-1])
    for index, box in enumerate(boxes):
        # Fully outside boxes have no coarse support; do not invent an edge voxel.
        if ((box[3:] <= 0) | (box[:3] >= size_xyz)).any():
            continue
        lower = torch.floor(box[:3]).clamp(min=0).minimum(size_xyz - 1).long()
        upper = torch.ceil(box[3:]).minimum(size_xyz).maximum(lower + 1).long()
        x1, y1, z1 = lower.tolist()
        x2, y2, z2 = upper.tolist()
        resized = F.interpolate(probabilities[index][None, None],
                                size=(z2-z1, y2-y1, x2-x1),
                                mode="trilinear", align_corners=False)[0, 0]
        result[index, z1:z2, y1:y2, x1:x2] = resized
    return result


class SmallPathAdapter(nn.Module):
    """Inference-only union of a frozen base and a learned raw ROI extension.

    ``raw_data`` is the prediction-only ``raw_runtime.propose_group`` result.
    The required fields are statistics/stats, grid and centers_world_mm. No
    annotations are inspected. The external exporter retains its inherited
    global mask threshold (0.7 in the first controlled M4 profile).
    """

    def __init__(self, base_model, head, raw_data, feature_grid,
                 small_threshold, refine_boxes=True):
        super().__init__()
        self.method = int(base_model.method)
        if self.method not in (3, 4) or int(head.method) != self.method:
            raise ValueError("Base and small head must have the same method, 3 or 4")
        if (isinstance(small_threshold, bool) or not math.isfinite(small_threshold)
                or not 0 <= small_threshold <= 1):
            raise ValueError("Small score threshold must be finite 0..1")
        if not isinstance(refine_boxes, bool):
            raise ValueError("refine_boxes must be boolean")
        if not isinstance(raw_data, dict):
            raise ValueError("raw_data must be a prediction-only proposal mapping")
        for key in ("grid", "centers_world_mm"):
            if key not in raw_data:
                raise ValueError(f"Missing raw proposal field: {key}")
        if "statistics" not in raw_data and "stats" not in raw_data:
            raise ValueError("Missing native mean/variance/max raw statistics")
        self.base_model = base_model
        self.head = head
        self.raw_data = raw_data
        self.feature_grid = feature_grid
        self.shape, self.spacing, self.edge_origin = _grid_geometry(feature_grid)
        self.small_threshold = float(small_threshold)
        self.refine_boxes = refine_boxes
        self.score_threshold = float(base_model.score_threshold)
        self.last_sources = []
        self.last_provenance = {}
        self.base_model.eval()

    def train(self, mode=True):
        super().train(mode)
        # Calling adapter.train() must never activate base BN/dropout or losses.
        self.base_model.eval()
        return self

    @torch.no_grad()
    def forward(self, images, sampling_grid, valid):
        self.base_model.eval()
        base = self.base_model(images, sampling_grid, valid)
        boxes, scores = base["boxes"], base["scores"]
        if (boxes.ndim != 2 or boxes.shape[1] != 6 or scores.shape != (len(boxes),)
                or not boxes.is_floating_point() or not scores.is_floating_point()
                or not torch.isfinite(boxes).all() or not torch.isfinite(scores).all()):
            raise ValueError("Base must return finite floating Nx6 boxes and N scores")
        if tuple(base["coverage"].shape) != self.shape:
            raise ValueError("Base coverage and feature Grid dimensions differ")
        if boxes.device != images.device or scores.device != boxes.device:
            raise ValueError("Base outputs and images must use the same device")
        spacing = np.tile(self.spacing, 2)
        origin = np.tile(self.edge_origin, 2)
        # This conversion is for containment decisions only, never base export.
        world_base = boxes.detach().cpu().numpy().astype(np.float64) * spacing + origin
        statistics = self.raw_data["statistics"] if "statistics" in self.raw_data else self.raw_data["stats"]
        small = predict_small_path(self.head, statistics, self.raw_data["grid"],
                                   self.raw_data["centers_world_mm"], images.device,
                                   refine_boxes=self.refine_boxes)
        combined = combine_paths(world_base, scores.detach().cpu().numpy(),
                                 small["boxes_mm"], small["scores"], self.small_threshold)
        retained = combined["retained_small_indices"]
        self.last_sources = list(combined["sources"])
        self.last_provenance = {
            "base_count": len(boxes),
            "raw_proposal_count": len(self.raw_data["centers_world_mm"]),
            "small_nms_count": len(small["scores"]),
            "retained_small_path_indices": retained.tolist(),
            "retained_raw_candidate_indices": small["candidate_indices"][retained].tolist(),
            "source_indices": combined["source_indices"].tolist(),
            "small_candidates_rejected_inside_base_boxes": combined["small_candidates_rejected_inside_base_boxes"],
            "small_threshold": self.small_threshold, "refine_boxes": self.refine_boxes,
            "base_path_preserved": True, "mask_probabilities_rescaled": False,
            "coarse_mask_role": "compatibility only; native projection uses actual-box ROI probabilities",
        }
        if not len(retained):
            return base
        new_boxes = torch.as_tensor((small["boxes_mm"][retained]-origin)/spacing,
                                    dtype=boxes.dtype, device=boxes.device)
        new_scores = torch.as_tensor(small["scores"][retained],
                                     dtype=scores.dtype, device=scores.device)
        output = dict(base)
        output["boxes"] = torch.cat((boxes, new_boxes), dim=0)
        output["scores"] = torch.cat((scores, new_scores), dim=0)
        if "roi_boxes" in base:
            # The legacy alias is geometry, with the exact original base prefix.
            output["roi_boxes"] = torch.cat((base["roi_boxes"], new_boxes), dim=0)
        if self.method == 4:
            fine = base.get("roi_masks")
            masks = base["masks"]
            resolution = (int(self.head.mask_size),)*3
            if (fine is None or fine.shape != (len(boxes),)+resolution
                    or masks.shape != (len(boxes),)+self.shape):
                raise ValueError("M4 base must expose unchanged fine ROI masks at the small head's resolution")
            small_fine = torch.as_tensor(small["roi_masks"][retained],
                                         dtype=fine.dtype, device=fine.device)
            output["roi_masks"] = torch.cat((fine, small_fine), dim=0)
            coarse = _paste_small_masks(new_boxes, small_fine, self.shape).to(masks)
            output["masks"] = torch.cat((masks, coarse), dim=0)
        return output
