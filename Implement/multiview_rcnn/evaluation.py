"""Contour-region evaluation shared by multiview R-CNN and Mask R-CNN.

The fourth-week project report, page 1, specifies descending-IoU, one-to-one
object matching at IoU >= 0.7, plus separate image-level presence accuracy.
Callers project predicted 3D boxes (method 3) or instance masks (method 4) into
each view before calling this module; it does not select model thresholds.
"""

from __future__ import annotations

import math
from collections.abc import Iterable

import numpy as np


_COUNT_KEYS = (
    "tp", "fp", "fn", "presence_tp", "presence_tn", "presence_fp", "presence_fn",
    "image_count", "truth_instances", "predicted_instances",
)


def _metrics(counts: dict) -> dict:
    """Use micro counts and define ratios with empty denominators as zero."""
    tp, fp, fn = counts["tp"], counts["fp"], counts["fn"]
    return {
        **counts,
        "precision": tp / (tp + fp) if tp + fp else 0.0,
        "recall": tp / (tp + fn) if tp + fn else 0.0,
        "f1": 2 * tp / (2 * tp + fp + fn) if 2 * tp + fp + fn else 0.0,
        "presence_accuracy": (
            (counts["presence_tp"] + counts["presence_tn"]) / counts["image_count"]
            if counts["image_count"] else 0.0
        ),
    }


def _visible_masks(masks: Iterable[np.ndarray], shape: tuple | None) -> tuple[list, tuple | None]:
    visible = []
    for index, mask in enumerate(masks):
        array = np.asarray(mask)
        if array.ndim != 2 or array.dtype != np.bool_:
            raise ValueError("Instance masks must be 2D NumPy boolean arrays.")
        if not all(array.shape):
            raise ValueError("Instance masks must have nonzero image dimensions.")
        if shape is None:
            shape = array.shape
        elif array.shape != shape:
            raise ValueError("All truth and predicted masks must use the same image shape.")
        area = int(np.count_nonzero(array))
        if area:
            visible.append((index, array, area))
    return visible, shape


def evaluate_instances(
    truth_masks: Iterable[np.ndarray],
    predicted_masks: Iterable[np.ndarray],
    iou_threshold: float = 0.7,
) -> dict:
    """Evaluate one image using globally descending, one-to-one IoU matches.

    Masks must already be binary and share a 2D image shape. All-zero masks are
    invisible projections and do not count as objects or establish presence.
    Match indices refer to the original input sequences, before this filtering.
    Tied overlaps use truth index, then prediction index for repeatable results.
    Image-level presence is independent of localization matching success.
    """
    threshold = float(iou_threshold)
    if not math.isfinite(threshold) or not 0.0 <= threshold <= 1.0:
        raise ValueError("iou_threshold must be finite and between zero and one.")
    truth, shape = _visible_masks(truth_masks, None)
    predicted, _ = _visible_masks(predicted_masks, shape)

    candidates = []
    for truth_index, truth_mask, truth_area in truth:
        for predicted_index, predicted_mask, predicted_area in predicted:
            intersection = int(np.count_nonzero(truth_mask & predicted_mask))
            overlap = intersection / (truth_area + predicted_area - intersection)
            if overlap >= threshold:
                candidates.append((overlap, truth_index, predicted_index))
    candidates.sort(key=lambda candidate: (-candidate[0], candidate[1], candidate[2]))

    used_truth, used_predicted, matches = set(), set(), []
    for overlap, truth_index, predicted_index in candidates:
        if truth_index in used_truth or predicted_index in used_predicted:
            continue
        used_truth.add(truth_index)
        used_predicted.add(predicted_index)
        matches.append({"truth_index": truth_index, "predicted_index": predicted_index, "iou": overlap})

    truth_present, predicted_present = bool(truth), bool(predicted)
    counts = {
        "tp": len(matches),
        "fp": len(predicted) - len(matches),
        "fn": len(truth) - len(matches),
        "presence_tp": int(truth_present and predicted_present),
        "presence_tn": int(not truth_present and not predicted_present),
        "presence_fp": int(not truth_present and predicted_present),
        "presence_fn": int(truth_present and not predicted_present),
        "image_count": 1,
        "truth_instances": len(truth),
        "predicted_instances": len(predicted),
    }
    return {**_metrics(counts), "matches": matches}


def aggregate_evaluations(rows: Iterable[dict]) -> dict:
    """Sum image evaluations and recompute object micro metrics and accuracy.

    Aggregated results can themselves be aggregated without averaging ratios.
    An empty input has zero counts and zero-valued ratios.
    """
    counts = dict.fromkeys(_COUNT_KEYS, 0)
    for row in rows:
        for key in _COUNT_KEYS:
            value = row[key]
            if isinstance(value, bool) or not isinstance(value, (int, np.integer)) or value < 0:
                raise ValueError(f"Evaluation count {key!r} must be a nonnegative integer.")
            counts[key] += int(value)
    return _metrics(counts)


def _boxes_array(boxes) -> np.ndarray:
    array = np.asarray(boxes, dtype=np.float64)
    if array.size == 0:
        if array.ndim not in (1, 2) or (array.ndim == 2 and array.shape[1] != 4):
            raise ValueError("Boxes must be an Nx4 XYXY array")
        return array.reshape(0, 4)
    if array.ndim != 2 or array.shape[1] != 4 or not np.isfinite(array).all():
        raise ValueError("Boxes must be a finite Nx4 XYXY array")
    if (array[:, 2:] < array[:, :2]).any():
        raise ValueError("Box maximum coordinates cannot precede minimum coordinates")
    return array


def box_iou_2d(truth_boxes, predicted_boxes) -> np.ndarray:
    """Pairwise XYXY edge-coordinate IoUs, including empty/zero-area boxes."""
    truth, predicted = _boxes_array(truth_boxes), _boxes_array(predicted_boxes)
    sides = np.maximum(0, np.minimum(truth[:, None, 2:], predicted[None, :, 2:])
                       - np.maximum(truth[:, None, :2], predicted[None, :, :2]))
    intersection = sides.prod(axis=-1)
    truth_area = (truth[:, 2:] - truth[:, :2]).prod(axis=-1)
    predicted_area = (predicted[:, 2:] - predicted[:, :2]).prod(axis=-1)
    union = truth_area[:, None] + predicted_area[None, :] - intersection
    return np.divide(intersection, union, out=np.zeros_like(intersection), where=union > 0)


def boxes_from_masks(masks: Iterable[np.ndarray]) -> np.ndarray:
    """Return occupied-pixel bounding rectangles; invisible masks are omitted.

    The result is an additional localization diagnostic, not a replacement for
    the fourth-week report's contour-region IoU >=0.7 evaluation.
    """
    visible, _ = _visible_masks(masks, None)
    boxes = []
    for _, mask, _ in visible:
        y, x = np.nonzero(mask)
        boxes.append((x.min(), y.min(), x.max() + 1, y.max() + 1))
    return np.asarray(boxes, dtype=np.float64).reshape(-1, 4)


def evaluate_boxes2d(truth_boxes, predicted_boxes, iou_threshold: float = 0.5) -> dict:
    """Additional box-localization metric with global one-to-one IoU matching.

    Coordinates are XYXY pixel edges. Zero-area projections are invisible;
    reversed or nonfinite boxes are rejected. Existing mask evaluation remains
    unchanged, and this metric must be labeled separately from strict contours.
    """
    threshold = float(iou_threshold)
    if not math.isfinite(threshold) or not 0 <= threshold <= 1:
        raise ValueError("Box IoU threshold must be finite and between zero and one")
    truth, predicted = _boxes_array(truth_boxes), _boxes_array(predicted_boxes)
    truth_ids = np.flatnonzero((truth[:, 2:] > truth[:, :2]).all(axis=1))
    predicted_ids = np.flatnonzero((predicted[:, 2:] > predicted[:, :2]).all(axis=1))
    overlap = box_iou_2d(truth[truth_ids], predicted[predicted_ids])
    candidates = [(float(overlap[i, j]), int(truth_ids[i]), int(predicted_ids[j]))
                  for i, j in zip(*np.nonzero(overlap >= threshold))]
    candidates.sort(key=lambda item: (-item[0], item[1], item[2]))
    used_truth, used_predicted, matches = set(), set(), []
    for iou, truth_index, predicted_index in candidates:
        if truth_index in used_truth or predicted_index in used_predicted:
            continue
        used_truth.add(truth_index); used_predicted.add(predicted_index)
        matches.append({"truth_index": truth_index, "predicted_index": predicted_index, "iou": iou})
    truth_present, predicted_present = bool(len(truth_ids)), bool(len(predicted_ids))
    counts = {"tp":len(matches), "fp":len(predicted_ids)-len(matches), "fn":len(truth_ids)-len(matches),
        "presence_tp":int(truth_present and predicted_present),
        "presence_tn":int(not truth_present and not predicted_present),
        "presence_fp":int(not truth_present and predicted_present),
        "presence_fn":int(truth_present and not predicted_present), "image_count":1,
        "truth_instances":len(truth_ids), "predicted_instances":len(predicted_ids)}
    return {**_metrics(counts), "matches":matches, "localization_representation":"2d_bounding_rectangles",
            "object_iou_threshold":threshold}


def evaluate_bounding_boxes(truth_masks: Iterable[np.ndarray], predicted_masks: Iterable[np.ndarray],
                            iou_threshold: float = 0.5) -> dict:
    """Evaluate bounding rectangles of visible masks as a separate diagnostic."""
    truth, shape = _visible_masks(truth_masks, None)
    predicted, _ = _visible_masks(predicted_masks, shape)
    result = evaluate_boxes2d(boxes_from_masks([item[1] for item in truth]),
                              boxes_from_masks([item[1] for item in predicted]), iou_threshold)
    for match in result["matches"]:
        match["truth_index"] = truth[match["truth_index"]][0]
        match["predicted_index"] = predicted[match["predicted_index"]][0]
    return result
