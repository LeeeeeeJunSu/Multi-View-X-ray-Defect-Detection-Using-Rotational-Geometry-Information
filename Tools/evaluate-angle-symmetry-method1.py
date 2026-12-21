"""Calibrate and evaluate Method 1 trained with a shared ANC model per 60-degree phase."""

import argparse
from datetime import datetime, timezone
import hashlib
import importlib.util
import json
from pathlib import Path
import sys

import numpy as np
from PIL import Image
import torch


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))

from multiview_rcnn.dataset import read_json, write_json
from multiview_rcnn.geometry import source_grid
from multiview_rcnn.reference import NormalReference
from segmentation.data import load_development_groups


def load_method1_tools():
    path = ROOT / "Tools/apply-method1-localization.py"
    spec = importlib.util.spec_from_file_location("symmetry_method1_application", path)
    application = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(application)
    return application


def verify_training(dataset, protocol, normal_train, normal_validation):
    """Check phase routing and the actual identities used to fit each new ANC model."""
    report = read_json(dataset["training_report"])
    if report["status"] != "complete" or report["angle_group_period_deg"] != 60:
        raise ValueError("A completed 60-degree grouped ANC training run is required")
    if len(report["models"]) != 3 or {g["gantry_angle_deg"] for g in report["models"]} != {0, 20, 40}:
        raise ValueError("The expected 0, 20 and 40-degree model groups were not fitted")
    test_ids = set(protocol["test_volume_ids"])
    if test_ids & (normal_train | normal_validation):
        raise ValueError("An ANC fit membership overlaps TEST")
    for model in report["models"]:
        samples = read_json(model["training_dataset"])["samples"]
        angles = range(int(model["gantry_angle_deg"]), 360, 60)
        for split, expected in (("train", normal_train), ("valid", normal_validation)):
            selected = [row for row in samples if row["split"] == split]
            membership = {
                (row["volume_id"], row["gantry_angle_deg"]) for row in selected if row["explicit_clean_volume"]
            }
            expected_samples = {(volume, angle) for volume in expected for angle in angles}
            if membership != expected_samples or len(selected) != len(membership):
                raise ValueError(f"ANC {split} membership or phase image count differs from the common split")
    for group in dataset["groups"]:
        if len(group["views"]) != 18:
            raise ValueError("The grouped inference must retain the full 18-view acquisition")
        for view in group["views"]:
            if view["model_angle_deg"] != view["gantry_angle_deg"] % 60 or not view["backprojection_included"]:
                raise ValueError("The grouped ANC routing differs from the actual backprojection geometry")
    return report


def nominal_truth(base, group, metadata):
    size, matrix, origin = base.volume_tools.grid_contract(metadata)
    return base.volume_tools.ground_truth({
        "id": group["volume_id"], "size": size, "matrix": matrix, "origin": origin, "defects": group["defects"],
    })[0]


def calibrate_cam(base, normal_groups, validation, entries, output, source_record):
    """Fit the historical all-view envelope residual and reselect its cutoffs on VAL."""
    metadata = read_json(entries[normal_groups[0]["volume_id"]]["normalized_volume_metadata"])
    shape = source_grid(metadata).size[::-1]
    fit_groups = [
        {"id": group["volume_id"], "score_path": entries[group["volume_id"]]["normalized_volume"]}
        for group in normal_groups
    ]
    fingerprint = {"manifest_sha256": source_record["sha256"], "fit_inputs": []}
    for group in fit_groups:
        path = Path(group["score_path"])
        stat = path.stat()
        fingerprint["fit_inputs"].append((group["id"], str(path), stat.st_size, stat.st_mtime_ns))
    cache_key = hashlib.sha256(json.dumps(fingerprint, sort_keys=True).encode()).hexdigest()
    mean, std, upper = base.fit_reference(fit_groups, shape, output, cache_key)
    coverage = np.fromfile(entries[fit_groups[0]["id"]]["normalization_coverage"], dtype="<f4").reshape(shape)
    floor = max(0.001, float(np.percentile(std[coverage > 0], 25)))
    deviation = np.maximum(std, floor)
    bins = 4096
    all_hist = np.zeros(bins, dtype=np.int64)
    truth_hist = np.zeros(bins, dtype=np.int64)
    volume_statistics = []
    for group in validation:
        entry = entries[group["volume_id"]]
        metadata = read_json(entry["normalized_volume_metadata"])
        truth = nominal_truth(base, group, metadata)
        raw = np.fromfile(entry["normalized_volume"], dtype="<f4").reshape(shape)
        coverage = np.fromfile(entry["normalization_coverage"], dtype="<f4").reshape(shape)
        support = coverage >= coverage.max() * .999
        score = base.transform(raw, mean, deviation, upper, support, "envelope_z")
        quantized = np.minimum((score * (bins - 1)).astype(np.int32), bins - 1)
        histogram = np.bincount(quantized.ravel(), minlength=bins)
        all_hist += histogram
        truth_hist += np.bincount(quantized[truth], minlength=bins)
        volume_statistics.append({
            "volume_id": group["volume_id"], "has_defect": bool(group["defects"]), "maximum": float(score.max()),
            "top100_mean": base.top_mean(histogram, 100), "top1000_mean": base.top_mean(histogram, 1000),
        })
        np.save(output / (group["volume_id"] + "_validation_score.npy"), score)
        print(f"M1 grouped CAM validation calibration: {group['volume_id']}", flush=True)

    positives = truth_hist.sum()
    hits = positives - np.cumsum(truth_hist)
    predicted = all_hist.sum() - np.cumsum(all_hist)
    dice = 2 * hits / np.maximum(predicted + positives, 1)
    threshold = float(np.flatnonzero(dice == dice.max())[-1] / (bins - 1))
    labels = [row["has_defect"] for row in volume_statistics]
    gates = {
        feature: base.presence_fit([row[feature] for row in volume_statistics], labels)
        for feature in ("maximum", "top100_mean", "top1000_mean")
    }
    rows = []
    for group in validation:
        identifier = group["volume_id"]
        metadata = read_json(entries[identifier]["normalized_volume_metadata"])
        truth = nominal_truth(base, group, metadata)
        score = np.load(output / (identifier + "_validation_score.npy"), mmap_mode="r")
        prediction = score > np.float32(threshold)
        tp = np.count_nonzero(truth & prediction)
        fp = np.count_nonzero(prediction) - tp
        fn = np.count_nonzero(truth) - tp
        rows.append({"volume_id": identifier, "has_defect": bool(group["defects"]),
                     "voxel_metrics": base.metrics(tp, fp, fn, truth.size - tp - fp - fn)})
    candidates = {"envelope_z:all_views": {
        "volume_statistics": volume_statistics, "presence": gates,
        "exact_localization": {"threshold": threshold, "volumes": rows},
    }}
    selected = base.gated_profiles(candidates)[0]
    return {
        "kind": "envelope_z", "support": "all_views", "std_floor": floor, "histogram_bins": bins,
        "selected": selected, "presence_calibration": gates, "validation_volume_statistics": volume_statistics,
        "templates": {name: output / file for name, file in (
            ("mean", "normal_mean.npy"), ("std", "normal_std.npy"), ("upper", "normal_max.npy"),
        )},
    }


def evaluate_profiles(localization, reference, raw_audit, cam, validation, entries, output, priors):
    profiles = localization.raw_profiles(cam, priors, raw_audit)
    selected = cam["selected"]
    feature = selected["presence_feature"]
    statistics = {row["volume_id"]: row for row in cam["validation_volume_statistics"]}
    results = {name: {"rows": [], "presence": np.zeros(4, np.int64)} for name in profiles}
    for group in validation:
        identifier = group["volume_id"]
        entry = entries[identifier]
        grid = source_grid(read_json(entry["normalized_volume_metadata"]))
        accepted = statistics[identifier][feature] > np.float32(selected["presence_threshold"])
        if accepted:
            score = np.load(output / (identifier + "_validation_score.npy"), mmap_mode="r")
            coverage = np.fromfile(entry["normalization_coverage"], dtype="<f4").reshape(grid.size[::-1])
            support = coverage >= coverage.max() * .999
            images = []
            for view in group["views"]:
                with Image.open(view["image"]) as image:
                    pixels = np.array(image, dtype=np.float32)
                images.append(reference.standardize(pixels, group, view))
            images = np.asarray(images, dtype=np.float32)[:, None]
        truth = bool(group["defects"])
        for name, profile in profiles.items():
            mask = np.zeros(grid.size[::-1], dtype=bool)
            if accepted:
                _, proposals = localization.candidate_mask(score, grid, support, profile, priors)
                mask, _ = localization.refine_with_raw_local(images, group, proposals, grid, support, profile, priors)
            predicted = bool(mask.any())
            result = results[name]
            result["rows"].extend(localization.validate_mask(group, mask, grid))
            result["presence"] += (truth and predicted, not truth and predicted, truth and not predicted,
                                   not truth and not predicted)
        print(f"M1 grouped raw-localization review: {identifier}", flush=True)
    metrics = {name: localization.aggregate(result["rows"], result["presence"]) for name, result in results.items()}
    name = max(metrics, key=lambda candidate: (
        metrics[candidate]["volume_presence"]["balanced_accuracy"] >= .8,
        metrics[candidate]["strict_contour_iou07"]["f1"],
        metrics[candidate]["native_union_pixels"]["dice"],
    ))
    return name, profiles[name], metrics


def freeze(args, app):
    output = args.output.resolve()
    calibration = output / "calibration"
    calibration.mkdir(parents=True, exist_ok=True)
    selection_directory = output / "selection"
    if (selection_directory / "frozen_selection.json").exists():
        raise FileExistsError("This Method 1 selection is already frozen")

    protocol_path = args.protocol.resolve()
    dataset_path = args.run.resolve() / "dataset.json"
    dataset = read_json(dataset_path)
    protocol, groups, _ = load_development_groups(protocol_path)
    entries = {group["volume_id"]: group for group in dataset["groups"]}
    expected_ids = set(protocol["train_volume_ids"] + protocol["validation_volume_ids"] + protocol["test_volume_ids"])
    acquisition = Path(dataset["source_data_generation_directory"]).resolve()
    if (dataset["status"] != "complete" or set(entries) != expected_ids
        or acquisition != Path(protocol["source_data_generation_directory"]).resolve()):
        raise ValueError("The complete native export from the common acquisition protocol is required")
    train = [group for group in groups if group["split"] == "train"]
    validation = [group for group in groups if group["split"] == "validation"]
    normal_train = [group for group in train if not group["defects"]]
    normal_ids = {group["volume_id"] for group in normal_train}
    report = verify_training(dataset, protocol, normal_ids, {group["volume_id"] for group in validation if not group["defects"]})
    reference = NormalReference(args.reference)
    if set(reference.metadata["normal_training_volume_ids"]) != normal_ids:
        raise ValueError("The grouped raw reference must use the common normal TRAIN volumes")
    record = app.file_record
    protocol_record = record(protocol_path)
    reference_record = record(args.reference)
    raw_audit = read_json(args.raw_audit)
    if (raw_audit["normal_reference_sha256"] != reference_record["sha256"]
        or raw_audit["protocol_sha256"] != protocol_record["sha256"]
        or {row["volume_id"] for row in raw_audit["normals"]} != normal_ids):
        raise ValueError("Raw-localization calibration must use the same grouped TRAIN reference and normal volumes")
    priors = sorted({float(defect["diameter_mm"]) for group in train for defect in group["defects"]})
    if any(defect["shape"] != "sphere" for group in train for defect in group["defects"]):
        raise ValueError("The existing Method 1 localizer requires a spherical TRAIN diameter prior")
    source_record = record(dataset_path)
    torch.set_num_threads(4)
    cam = calibrate_cam(app.localization.anc, normal_train, validation, entries, calibration, source_record)
    name, profile, metrics = evaluate_profiles(app.localization, reference, raw_audit, cam, validation, entries, calibration, priors)
    cam["templates"] = {key: record(value) for key, value in cam["templates"].items()}
    base_path = calibration / "cam_calibration.json"
    write_json(base_path, {**cam, "calibrated_on": "VALIDATION only", "normal_training_volume_ids": sorted(normal_ids)})
    comparison = calibration / "validation_profiles.json"
    write_json(comparison, {"selected": name, "candidates": metrics, "test_used_for_selection": False})
    reference_assets = [
        {"path": str(args.reference.resolve().parent / item["path"]), "sha256": item["sha256"]}
        for item in reference.metadata["conditions"].values()
    ]
    runtime_files = [
        __file__, app.__file__, app.localization.__file__, app.localization.anc.__file__,
        *[ROOT / "Implement/multiview_rcnn" / name for name in (
            "geometry.py", "signals.py", "sparse_projection.py", "evaluation.py", "reference.py", "dataset.py",
        )],
        ROOT / "Implement/segmentation/data.py", ROOT / "Implement/segmentation/evaluation.py",
    ]
    assets = [source_record, protocol_record, reference_record, record(args.raw_audit), record(base_path), record(comparison),
              record(dataset["training_report"]), *cam["templates"].values(), *reference_assets,
              *[record(model["model_path"]) for model in report["models"]],
              *[record(model["training_dataset"]) for model in report["models"]],
              *[record(path) for path in runtime_files]]
    selection = {
        "schema": app.SCHEMA, "status": "frozen_before_test", "version": 2,
        "frozen_at": datetime.now(timezone.utc).isoformat(), "angle_group_period_deg": 60,
        "test_used_for_selection": False,
        "posthoc_development_after_previous_test_results_seen": True, "test_used_for_v2_selection": False,
        "test_had_prior_v1_exposure": True, "nominal_ground_truth_changed": False,
        "selection_scope": "TRAIN grouped ANC calibration and shape priors; VALIDATION-only gate, threshold and raw-localizer profile",
        "source_v1_selection": record(base_path), "protocol": protocol_record["path"], "protocol_sha256": protocol_record["sha256"],
        "source_cam_manifest": source_record, "normal_reference": reference_record, "diameter_prior_mm": priors,
        "profile": profile, "validation": metrics[name], "assets": list({item["path"]: item for item in assets}.values()),
    }
    selection_path = selection_directory / "frozen_selection.json"
    write_json(selection_path, selection)
    write_json(selection_directory / "freeze_receipt.json", {
        "selection": str(selection_path), "selection_sha256": record(selection_path)["sha256"], "profile": name,
        "frozen_before_v2_test": True, "posthoc_prior_v1_test_seen": True,
    })
    return selection_path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True, help="Completed native grouped Method 1 run directory")
    parser.add_argument("--protocol", type=Path, required=True)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--raw-audit", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    app = load_method1_tools()
    selection = freeze(args, app)
    print(app.FrozenLocalizer(selection).export(args.output / "validation_exports", "validation"), flush=True)
    print(app.evaluate_frozen(selection, args.output / "test_exports"), flush=True)


if __name__ == "__main__":
    main()
