"""Actual proposal-based validation for checkpoint/score selection.

GT is never fed to inference. The inexpensive per-epoch metric is 3D box IoU
0.5, with volume-level presence balanced accuracy and matched-mask Dice. Final
2D contour/bbox performance remains a separate evaluation contract.
"""
import numpy as np
from .dataset import group_tensors


def box_iou_3d_numpy(truth, prediction):
    truth, prediction = np.asarray(truth, dtype=float), np.asarray(prediction, dtype=float)
    intersection = np.maximum(0, np.minimum(truth[:, None, 3:], prediction[None, :, 3:])
                              - np.maximum(truth[:, None, :3], prediction[None, :, :3])).prod(-1)
    truth_volume = np.maximum(0, truth[:, 3:] - truth[:, :3]).prod(-1)
    predicted_volume = np.maximum(0, prediction[:, 3:] - prediction[:, :3]).prod(-1)
    return intersection / np.maximum(1e-12, truth_volume[:, None] + predicted_volume[None, :] - intersection)


def prediction_record(truth_boxes, predicted_boxes, scores, truth_masks=None,
                      predicted_masks=None, mask_threshold=.5):
    overlap = box_iou_3d_numpy(truth_boxes, predicted_boxes)
    pairs = [(float(overlap[i, j]), int(i), int(j))
             for i, j in zip(*np.where(overlap >= .5))]
    pairs.sort(key=lambda item: (-item[0], item[1], item[2]))
    dice = {}
    if truth_masks is not None and predicted_masks is not None:
        truth_masks = np.asarray(truth_masks) >= .5
        predicted_masks = np.asarray(predicted_masks) >= mask_threshold
        for _, first, second in pairs:
            denominator = int(truth_masks[first].sum()) + int(predicted_masks[second].sum())
            dice[(first, second)] = (2 * int(np.count_nonzero(truth_masks[first] & predicted_masks[second]))
                                     / denominator if denominator else 0.)
    return {"truth_count": len(truth_boxes), "scores": np.asarray(scores, dtype=float),
            "pairs": pairs, "mask_dice": dice}


def aggregate_detection_records(records, threshold):
    tp = fp = fn = presence_tp = presence_tn = presence_fp = presence_fn = 0
    mask_dice = []
    for row in records:
        selected = row["scores"] >= threshold
        matched_truth, matched_predictions = set(), set()
        for _, first, second in row["pairs"]:
            if not selected[second] or first in matched_truth or second in matched_predictions:
                continue
            matched_truth.add(first)
            matched_predictions.add(second)
            if (first, second) in row["mask_dice"]:
                mask_dice.append(row["mask_dice"][(first, second)])
        truth_count, predicted_count = row["truth_count"], int(selected.sum())
        tp += len(matched_truth)
        fp += predicted_count - len(matched_truth)
        fn += truth_count - len(matched_truth)
        if truth_count:
            presence_tp += int(predicted_count > 0)
            presence_fn += int(predicted_count == 0)
        else:
            presence_tn += int(predicted_count == 0)
            presence_fp += int(predicted_count > 0)
    positive, negative = presence_tp + presence_fn, presence_tn + presence_fp
    sensitivity = presence_tp / positive if positive else None
    specificity = presence_tn / negative if negative else None
    return {"tp": tp, "fp": fp, "fn": fn,
            "precision": tp / (tp + fp) if tp + fp else None,
            "recall": tp / (tp + fn) if tp + fn else None,
            "f1": 2 * tp / (2 * tp + fp + fn) if 2 * tp + fp + fn else 0.,
            "presence_tp": presence_tp, "presence_tn": presence_tn,
            "presence_fp": presence_fp, "presence_fn": presence_fn,
            "presence_balanced_accuracy": ((sensitivity + specificity) / 2
                                            if sensitivity is not None and specificity is not None else None),
            "matched_mask_dice": float(np.mean(mask_dice)) if mask_dice else 0.,
            "volume_count": len(records)}


def detection_selection_key(selection):
    metrics = selection["metrics"]
    return (metrics["f1"], metrics["presence_balanced_accuracy"] or 0.,
            metrics.get("matched_mask_dice", 0.), metrics["recall"] or 0.,
            metrics["precision"] or 0., -metrics["fp"], selection["score_threshold"])


def calibrate_detection_records(records, mask_threshold=.5):
    thresholds = sorted({0., .5, 1., *(float(score) for row in records for score in row["scores"])})
    candidates = [{"score_threshold": threshold, "mask_threshold": float(mask_threshold),
                   "metrics": aggregate_detection_records(records, threshold)} for threshold in thresholds]
    selected = max(candidates, key=detection_selection_key)
    return {**selected, "metric": "validation_3d_bbox_iou_0.5",
            "ground_truth_in_inference": False,
            "tie_break": "presence balanced accuracy, matched-mask Dice, recall, precision, fewer FP, higher score",
            "threshold_candidates": len(candidates)}


def evaluate_validation_detection(model, groups, settings, device):
    import torch
    if not groups:
        raise ValueError("Detection checkpoint selection requires validation volumes")
    previous_training, previous_threshold = model.training, model.score_threshold
    records = []
    try:
        model.eval()
        # Change runtime filtering only. The model's constructor/config contract
        # stays unchanged and calibrated thresholds are stored separately.
        model.score_threshold = 0.
        for group in groups:
            images, samples, valid, targets, _ = group_tensors(group, settings, device)
            with torch.no_grad():
                predicted = model(images, samples, valid)
            masks = predicted["masks"].detach().cpu().numpy() if model.method == 4 else None
            record = prediction_record(targets["boxes"].detach().cpu().numpy(),
                                       predicted["boxes"].detach().cpu().numpy(),
                                       predicted["scores"].detach().cpu().numpy(),
                                       targets["masks"].detach().cpu().numpy() if model.method == 4 else None,
                                       masks, settings.get("mask_threshold", .5))
            records.append(record)
    finally:
        model.score_threshold = previous_threshold
        model.train(previous_training)
    selected = calibrate_detection_records(records, settings.get("mask_threshold", .5))
    selected["validation_volume_ids"] = sorted({group["volume_id"] for group in groups})
    return selected
