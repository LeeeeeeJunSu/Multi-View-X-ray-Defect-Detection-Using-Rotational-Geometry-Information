"""Select final volume thresholds on calibration volumes, then evaluate fixed profiles.

Usage: python Tools/sweep-volume-thresholds.py --run RUN --protocol SPLITS.json
           --output-dir OUTPUT

The protocol supplies calibration_volume_ids and test_volume_ids.  Primary
evaluation uses every voxel in the actual reconstruction grid, including normal
volumes and partially covered FOV edges.  No diagnostic support mask is applied.
GT is regenerated from nominal world-coordinate spheres at voxel centres.

RigelImageProcessing/RgImageThreshold.h defines binary thresholding as src > t.
Its bundled RgImageThresholdTests.cpp checks the boundary behaviour.  Thresholds
are float32, as in that public C++ API.  No RAW or source configuration is edited.
"""

import argparse
import csv
import json
import math
from pathlib import Path

import numpy as np


GRID_KEYS = ("size", "spacing_mm", "origin_mm", "direction_vectors")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def write_json(path, data):
    Path(path).write_text(json.dumps(data, ensure_ascii=False, indent=2, allow_nan=False) + "\n", encoding="utf-8")


def resolve(base, value):
    path = Path(value)
    return path if path.is_absolute() else Path(base) / path


def grid_contract(metadata):
    require(metadata.get("dtype") == "float32" and metadata.get("byte_order") == "little_endian",
            "Expected little-endian float32 volume")
    require(metadata.get("axis_order") == "x-fastest, then y, then z", "Unsupported RAW axis order")
    require(metadata.get("result_stage") == "normalized_volume" and
            metadata.get("threshold_applied") is False and metadata.get("clamp_applied") is False,
            "Threshold selection requires the unclamped, pre-threshold normalized volume")
    size = np.asarray(metadata["size"], dtype=np.int64)
    spacing = np.asarray(metadata["spacing_mm"], dtype=np.float64)
    origin = np.asarray(metadata["origin_mm"], dtype=np.float64)
    directions = np.asarray(metadata["direction_vectors"], dtype=np.float64)
    require(size.shape == spacing.shape == origin.shape == (3,) and directions.shape == (3, 3),
            "Invalid volume grid metadata")
    require(bool((size > 0).all()) and size.tolist() == metadata["size"] and bool((spacing > 0).all()),
            "Nonpositive or fractional volume grid")
    require(bool(np.isfinite(spacing).all()) and bool(np.isfinite(origin).all()) and
            bool(np.isfinite(directions).all()) and
            bool(np.allclose(directions @ directions.T, np.eye(3), rtol=0, atol=1e-6)),
            "Invalid spacing/origin/directions")
    return size, directions.T @ np.diag(spacing), origin


def sphere_roi(defect, size, matrix, origin):
    require(defect.get("shape") == "sphere", "World GT evaluator currently supports nominal spheres only")
    diameters = defect.get("axis_diameters_mm")
    if diameters is None:
        diameters = [defect["diameter_mm"]] * 3
    diameters = np.asarray(diameters, dtype=np.float64)
    centre = np.asarray(defect["center_mm"], dtype=np.float64)
    require(diameters.shape == centre.shape == (3,) and bool(np.isfinite(diameters).all()) and
            bool(np.isfinite(centre).all()) and float(diameters[0]) > 0 and
            bool(np.allclose(diameters, diameters[0], rtol=0, atol=1e-9)), "Invalid nominal sphere")
    radius = float(diameters[0]) / 2
    inverse = np.linalg.inv(matrix)
    index_centre = inverse @ (centre - origin)
    index_radius = radius * np.linalg.norm(inverse, axis=1)
    low = np.maximum(np.ceil(index_centre - index_radius).astype(np.int64), 0)
    high = np.minimum(np.floor(index_centre + index_radius).astype(np.int64), size - 1)
    fully_inside = bool(((index_centre - index_radius >= -.5) &
                         (index_centre + index_radius <= size - .5)).all())
    if not bool((high >= low).all()):
        return None, None, fully_inside
    z, y, x = np.meshgrid(np.arange(low[2], high[2] + 1), np.arange(low[1], high[1] + 1),
                          np.arange(low[0], high[0] + 1), indexing="ij")
    indices = np.stack([x, y, z], axis=-1)
    world = indices @ matrix.T + origin
    inside = np.sum((world - centre) ** 2, axis=-1) <= radius ** 2
    slices = tuple(slice(int(low[a]), int(high[a]) + 1) for a in (2, 1, 0))
    return slices, inside, fully_inside


def ground_truth(group):
    truth = np.zeros(tuple(reversed(group["size"])), dtype=bool)
    rois = []
    for defect in group["defects"]:
        slices, inside, fully_inside = sphere_roi(defect, group["size"], group["matrix"], group["origin"])
        if slices is not None:
            truth[slices] |= inside
        rois.append((defect, slices, inside, fully_inside))
    return truth, rois


def load_scores(group):
    expected = math.prod(int(v) for v in group["size"]) * 4
    path = group["score_path"]
    require(path.stat().st_size == expected, f"RAW size mismatch: {path}")
    scores = np.fromfile(path, dtype="<f4").reshape(tuple(reversed(group["size"])))
    require(bool(np.isfinite(scores).all()), f"Nonfinite score: {path}")
    return scores


def metric_counts(tp, fp, fn, tn):
    tp, fp, fn, tn = (int(v) for v in (tp, fp, fn, tn))
    ratio = lambda a, b: a / b if b else None
    denominator = 2 * tp + fp + fn
    return {"tp": tp, "fp": fp, "fn": fn, "tn": tn,
            "precision": ratio(tp, tp + fp), "recall": ratio(tp, tp + fn),
            "f1": 2 * tp / denominator if denominator else 1.0,
            "dice": 2 * tp / denominator if denominator else 1.0,
            "iou": tp / (tp + fp + fn) if tp + fp + fn else 1.0}


def exact_candidates(positive_scores):
    """All states that can maximize Dice on finite float32 scores, for 0 <= t <= 1.

    Between successive positive scores TP is fixed; removing negatives improves
    Dice.  Thus a maximum exists immediately below a positive float32 score, or
    at a domain endpoint.  Equal-score negative voxels remain inseparable.
    """
    positive_scores = np.asarray(positive_scores, dtype=np.float32)
    require(positive_scores.size > 0, "Calibration set has no foreground GT voxels")
    predecessors = np.nextafter(positive_scores, np.float32(-np.inf))
    candidates = predecessors[(predecessors >= 0) & (predecessors <= 1)]
    return np.unique(np.concatenate((np.asarray([0, 1], dtype=np.float32), candidates)))


def select_dice(candidates, true_positives, predicted_positives, positives):
    require(positives > 0, "Dice calibration requires positive GT voxels")
    best, best_tp, best_denominator = None, -1, 1
    for index, (tp, predicted) in enumerate(zip(true_positives, predicted_positives)):
        tp, denominator = int(tp), int(predicted) + int(positives)
        cross, incumbent = tp * best_denominator, best_tp * denominator
        if best is None or cross > incumbent or (cross == incumbent and candidates[index] > candidates[best]):
            best, best_tp, best_denominator = index, tp, denominator
    return int(best)


def select_presence(max_scores, labels):
    max_scores, labels = np.asarray(max_scores, dtype=np.float32), np.asarray(labels, dtype=bool)
    positives, negatives = int(labels.sum()), int((~labels).sum())
    require(positives > 0 and negatives > 0, "Presence calibration requires normal and defective volumes")
    candidates = np.unique(np.concatenate((np.asarray([0, 1], dtype=np.float32),
                                           max_scores[(max_scores >= 0) & (max_scores <= 1)])))
    best, best_key, rows = None, None, []
    for threshold in candidates:
        predicted = max_scores > threshold
        tp, fp = int(np.count_nonzero(predicted & labels)), int(np.count_nonzero(predicted & ~labels))
        fn, tn = positives - tp, negatives - fp
        # The common denominator of balanced accuracy is 2*positives*negatives.
        key = (tp * negatives + tn * positives, -fp, tp, float(threshold))
        if best_key is None or key > best_key:
            best, best_key = float(threshold), key
        rows.append({"threshold": float(threshold), **metric_counts(tp, fp, fn, tn),
                     "balanced_accuracy": .5 * (tp / positives + tn / negatives),
                     "false_positive_rate": fp / negatives})
    return best, rows


def load_groups(run):
    dataset = read_json(run / "dataset.json")
    require(dataset.get("status") == "complete", "Input inference run is incomplete")
    groups, identities, common = [], set(), None
    for entry in dataset["groups"]:
        ident = entry["volume_id"]
        require(ident not in identities, "Protocol requires one reconstruction group per volume ID")
        identities.add(ident)
        require(entry.get("status") == "complete" and entry.get("threshold_applied") is False and
                entry.get("clamp_applied") is False, f"Group is not pre-threshold normalized: {ident}")
        path = resolve(run, entry["normalized_volume"])
        metadata_path = resolve(run, entry.get("normalized_volume_metadata", str(path.with_suffix(".json"))))
        metadata = read_json(metadata_path)
        size, matrix, origin = grid_contract(metadata)
        contract = {key: metadata[key] for key in GRID_KEYS}
        require(common is None or contract == common, "Reconstruction groups use different voxel grids")
        common = contract
        defect_path = resolve(run, entry["source_defects"])
        defects = read_json(defect_path)
        require(defects.get("coordinate_system") == "volume_centered_mm", "Unexpected source GT coordinates")
        groups.append({"id": ident, "photons": entry["photons"], "score_path": path,
                       "metadata_path": metadata_path, "source_defects": defect_path,
                       "defects": defects["defects"], "size": size, "matrix": matrix, "origin": origin})
    require(groups, "No reconstruction groups")
    return dataset, groups, common


def validate_protocol(protocol, groups):
    calibration, test = protocol["calibration_volume_ids"], protocol["test_volume_ids"]
    require(isinstance(calibration, list) and isinstance(test, list), "Protocol IDs must be arrays")
    require(len(calibration) == len(set(calibration)) and len(test) == len(set(test)), "Duplicate protocol IDs")
    require(calibration and not set(calibration) & set(test), "Calibration and test sets must be disjoint")
    known = {g["id"] for g in groups}
    require(set(calibration + test) <= known, "Protocol refers to unknown volume IDs")
    return set(calibration), set(test)


def calibrate(groups, calibration_ids, coarse_step):
    positive_parts, minima, maxima, labels = [], [], [], []
    for index, group in enumerate(groups, 1):
        scores = load_scores(group)
        truth, _ = ground_truth(group)
        positive_parts.append(scores[truth])
        minima.append(float(scores.min()))
        maxima.append(float(scores.max()))
        labels.append(bool(group["defects"]))
        print(f'Calibration GT {index}/{len(groups)}: {group["id"]}', flush=True)
    positives = np.concatenate(positive_parts)
    del positive_parts
    positives.sort()
    exact = exact_candidates(positives)
    coarse = np.arange(0, 1 + coarse_step / 2, coarse_step, dtype=np.float64).astype(np.float32)
    coarse = np.unique(np.clip(np.concatenate((coarse, np.asarray([0, 1], dtype=np.float32))), 0, 1))
    candidates = np.unique(np.concatenate((exact, coarse)))
    tp = positives.size - np.searchsorted(positives, candidates, side="right")
    predicted = np.zeros(candidates.size, dtype=np.int64)
    total_voxels = 0
    for index, group in enumerate(groups, 1):
        scores = load_scores(group).reshape(-1)
        scores.sort()
        predicted += scores.size - np.searchsorted(scores, candidates, side="right")
        total_voxels += scores.size
        print(f'Exact calibration counts {index}/{len(groups)}: {group["id"]}', flush=True)
    best = select_dice(candidates, tp, predicted, positives.size)
    chosen = float(candidates[best])
    curve_indices = np.flatnonzero(np.isin(candidates, coarse) | (candidates == candidates[best]))
    curve = []
    for i in curve_indices:
        false_positive = int(predicted[i] - tp[i])
        curve.append({"threshold": float(candidates[i]),
                      **metric_counts(tp[i], false_positive, positives.size - tp[i],
                                      total_voxels - positives.size - false_positive),
                      "selected_for_localization": bool(i == best)})
    detection_threshold, presence_curve = select_presence(maxima, labels)
    return {"chosen_threshold": chosen, "detection_threshold": detection_threshold,
            "calibration_score_range": [min(minima), max(maxima)],
            "all_zero_calibration_scores": min(minima) == 0 and max(maxima) == 0,
            "exact_candidate_count": int(exact.size), "evaluated_calibration_threshold_count": int(candidates.size),
            "calibration_gt_positive_voxels": int(positives.size), "calibration_voxels": int(total_voxels),
            "calibration_curve": curve, "presence_curve": presence_curve,
            "candidate_rule": "0, 1, and the float32 predecessor of every distinct calibration GT-positive score",
            "localization_tie_break": "largest threshold among exactly equal Dice ratios",
            "presence_tie_break": "maximum balanced accuracy; then fewer false-positive volumes; then higher recall; then higher threshold"}


def aggregate(rows):
    if not rows:
        return {"volume_count": 0, "voxel_metrics": None, "volume_presence": None}
    counts = [sum(row["voxel_metrics"][key] for row in rows) for key in ("tp", "fp", "fn", "tn")]
    normal = [row for row in rows if not row["has_defect"]]
    defective = [row for row in rows if row["has_defect"]]
    tp = sum(row["predicted_defect"] for row in defective)
    fp = sum(row["predicted_defect"] for row in normal)
    presence = metric_counts(tp, fp, len(defective) - tp, len(normal) - fp)
    presence["specificity"] = (len(normal) - fp) / len(normal) if normal else None
    presence["balanced_accuracy"] = .5 * (presence["recall"] + presence["specificity"]) if normal and defective else None
    presence["accuracy"] = (tp + len(normal) - fp) / len(rows)
    defect_hits = sum(row["defect_hits"] for row in rows)
    defect_count = sum(row["nominal_defects"] for row in rows)
    return {"volume_count": len(rows), "normal_volume_count": len(normal), "defective_volume_count": len(defective),
            "voxel_metrics": metric_counts(*counts), "volume_presence": presence,
            "macro_dice_including_empty_truth": sum(r["voxel_metrics"]["dice"] for r in rows) / len(rows),
            "defective_volume_macro_dice": sum(r["voxel_metrics"]["dice"] for r in defective) / len(defective) if defective else None,
            "normal_volume_mean_false_positive_voxels": sum(r["voxel_metrics"]["fp"] for r in normal) / len(normal) if normal else None,
            "nominal_defects": defect_count, "defects_hit_by_any_positive_gt_voxel": defect_hits,
            "defect_hit_recall": defect_hits / defect_count if defect_count else None}


def evaluate(groups, thresholds, calibration_ids, test_ids):
    profiles = {name: [] for name in thresholds}
    for index, group in enumerate(groups, 1):
        scores = load_scores(group)
        truth, rois = ground_truth(group)
        positives = int(truth.sum())
        for name, threshold in thresholds.items():
            predicted = scores > np.float32(threshold)
            tp = int(np.count_nonzero(predicted & truth))
            predicted_count = int(np.count_nonzero(predicted))
            fp, fn = predicted_count - tp, positives - tp
            defect_results = []
            for defect, slices, inside, fully_inside in rois:
                sampled = int(np.count_nonzero(inside)) if inside is not None else 0
                hit = int(np.count_nonzero(predicted[slices][inside])) if sampled else 0
                defect_results.append({"id": defect.get("id"), "sampled_gt_voxels": sampled,
                                       "positive_gt_voxels": hit, "hit": hit > 0,
                                       "whole_sphere_inside_grid_cell_extent": fully_inside})
            profiles[name].append({"volume_id": group["id"], "photons": group["photons"],
                                   "partition": "calibration" if group["id"] in calibration_ids else
                                                "test" if group["id"] in test_ids else "other_descriptive",
                                   "has_defect": bool(group["defects"]), "predicted_defect": predicted_count > 0,
                                   "maximum_score": float(scores.max()), "minimum_score": float(scores.min()),
                                   "voxel_metrics": metric_counts(tp, fp, fn, scores.size - positives - fp),
                                   "nominal_defects": len(rois), "defect_hits": sum(d["hit"] for d in defect_results),
                                   "defects": defect_results, "score_path": str(group["score_path"])})
        print(f'Fixed-threshold evaluation {index}/{len(groups)}: {group["id"]}', flush=True)
    output = {}
    for name, rows in profiles.items():
        output[name] = {"threshold": thresholds[name],
                        "calibration": aggregate([r for r in rows if r["partition"] == "calibration"]),
                        "test": aggregate([r for r in rows if r["partition"] == "test"]),
                        "all_descriptive": aggregate(rows), "volumes": rows}
    return output


def write_csv(path, rows):
    with Path(path).open("w", encoding="utf-8", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    parser.add_argument("--protocol", type=Path, required=True)
    parser.add_argument("--output-dir", type=Path, required=True)
    parser.add_argument("--coarse-step", type=float, default=.001)
    args = parser.parse_args()
    require(math.isfinite(args.coarse_step) and 0 < args.coarse_step <= 1, "Invalid coarse threshold step")
    run, output = args.run.resolve(), args.output_dir.resolve()
    protocol = read_json(args.protocol)
    dataset, groups, grid = load_groups(run)
    calibration_ids, test_ids = validate_protocol(protocol, groups)
    selected = calibrate([g for g in groups if g["id"] in calibration_ids], calibration_ids, args.coarse_step)
    thresholds = {"localization": selected["chosen_threshold"], "presence": selected["detection_threshold"]}
    profiles = evaluate(groups, thresholds, calibration_ids, test_ids)
    all_zero = selected["all_zero_calibration_scores"]
    output.mkdir(parents=True, exist_ok=True)
    curve_path = output / "calibration_threshold_curve.csv"
    presence_path = output / "calibration_presence_curve.csv"
    write_csv(curve_path, selected.pop("calibration_curve"))
    write_csv(presence_path, selected.pop("presence_curve"))
    result = {"schema_version": 1, "status": "complete", "source_run": str(run), "source_run_directory": str(run),
              "source_method": dataset.get("method"), "protocol_path": str(args.protocol.resolve()),
              "protocol": protocol, "primary_region": "every voxel of the actual reconstruction grid",
              "diagnostic_fov_mask_applied": False, "grid": grid,
              "gt_definition": "Union of nominal world-coordinate spheres evaluated at actual reconstruction voxel centres",
              "threshold_comparison": "score > float32(threshold)", "threshold_domain": [0, 1],
              "empty_truth_dice_convention": "Dice=1 iff both prediction and GT are empty; otherwise normal-volume Dice=0",
              "presence_definition": "At least one voxel anywhere in the reconstruction grid exceeds threshold",
              "defect_hit_definition": "At least one sampled GT voxel of that nominal sphere exceeds threshold; false positives remain in voxel/presence metrics",
              "test_policy": "All thresholds selected on calibration only; no test-threshold curve or test retuning",
              "all_descriptive_policy": "Includes training/calibration volumes; not independent generalization performance",
              "chosen_threshold": thresholds["localization"], "detection_threshold": thresholds["presence"],
              "selection_status": "degenerate_all_calibration_scores_zero" if all_zero else "calibration_search_completed",
              "all_zero_calibration_scores": all_zero,
              "recommendation_threshold": None if all_zero else thresholds["presence"],
              "recommended_localization_threshold": None if all_zero else thresholds["localization"],
              "degenerate_selection_explanation":
                  "Every calibration score is zero. All thresholds in [0,1] produce the same empty prediction; "
                  "numeric chosen thresholds are deterministic tie representatives, not recommended operating values."
                  if all_zero else None,
              "selection": selected, "profiles": profiles,
              "calibration_threshold_curve_csv": str(curve_path), "calibration_presence_curve_csv": str(presence_path)}
    result_path = output / "selection.json"
    write_json(result_path, result)
    print(json.dumps({"result": str(result_path), "chosen_threshold": thresholds["localization"],
                      "detection_threshold": thresholds["presence"],
                      "profiles": {name: {key: value for key, value in profile.items() if key != "volumes"}
                                   for name, profile in profiles.items()}}, indent=2), flush=True)


if __name__ == "__main__":
    main()
