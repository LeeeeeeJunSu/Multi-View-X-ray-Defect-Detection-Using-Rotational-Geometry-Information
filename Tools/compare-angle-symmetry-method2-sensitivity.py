"""Evaluate the exact prior Method 2 small-defect operating point with grouped weights."""

from __future__ import annotations

import argparse
from copy import deepcopy
from datetime import datetime, timezone
import importlib.util
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
EXPERIMENT = ROOT / "Data/output/angle_symmetry_20261118/method2"
PRIOR = ROOT / "Data/output/development_20261112/method2_sensitivity"
MODE = "grouped_angle_fixed_prior_small_defect_sensitivity"


def load_runtime(experiment):
    source = experiment / "source/Tools/apply-method2-localization.py"
    spec = importlib.util.spec_from_file_location("grouped_sensitivity_runtime", source)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def assess_gate(precision, small_recall, volume_ba):
    gate = {"center_precision": (precision, 0.7), "two_mm_center_recall": (small_recall, 0.6),
            "volume_balanced_accuracy": (volume_ba, 0.8)}
    return {"passed": all(observed >= minimum for observed, minimum in gate.values()),
            "criteria": {key: {"observed": observed, "minimum": minimum, "passed": observed >= minimum}
                         for key, (observed, minimum) in gate.items()}}


def summarize_centers(center):
    tp, fp, fn = (center[key] for key in ("tp", "fp", "fn"))
    return {"tp": tp, "fp": fp, "fn": fn, "precision": tp / (tp + fp) if tp + fp else 0.,
            "recall": tp / (tp + fn) if tp + fn else 0., "f1": center["f1"]}


def validation_summary(candidate):
    center = candidate["additional_original_ellipsoid_center_matching"]
    summary = summarize_centers(center)
    small = center["by_diameter_mm"]["2.0"]
    ba = candidate["volume_presence"]["balanced_accuracy"]
    return {"center": summary, "by_diameter_mm": center["by_diameter_mm"], "volume_balanced_accuracy": ba,
            "contour_f1": candidate["strict_contour_iou07"]["f1"],
            "pixel_dice": candidate["native_union_pixels"]["dice"],
            "gate": assess_gate(summary["precision"], small["matched"] / small["truth"], ba)}


def freeze(runtime, experiment, output):
    primary_path = experiment / "frozen/frozen_selection.json"
    primary = runtime.FrozenLocalizer(primary_path).selection
    prior_path = PRIOR / "frozen_selection.json"
    prior = runtime.read_json(prior_path)
    prior_digest = runtime.sha256(prior_path)
    if runtime.read_json(PRIOR / "freeze_receipt.json")["selection_sha256"] != prior_digest:
        raise ValueError("Historical sensitivity selection changed")
    if primary["protocol_sha256"] != prior["protocol_sha256"] or primary["refinement_reference"] != prior["normal_reference"]:
        raise ValueError("Sensitivity parity requires the historical cohort and raw localization reference")
    profile = deepcopy(primary["profile"])
    profile["seed_threshold"] = 0.2
    if profile != prior["profile"]:
        raise ValueError("Grouped diagnostic must preserve the exact prior sensitivity operating profile")
    [cached] = [candidate for candidate in primary["validation_tradeoffs"]
                if candidate["candidate"]["source_raw_profile"]["seed_threshold"] == profile["seed_threshold"]]
    validation = validation_summary(cached)
    print(f"Grouped .2 VAL historical gate: {validation['gate']}", flush=True)

    runtime.M1.fresh(output)
    runner = output / Path(__file__).name
    runner.write_bytes(Path(__file__).read_bytes())
    evaluation = {**primary, "profile": profile, "profile_sha256": runtime.profile_sha(profile),
                  "frozen_at": datetime.now(timezone.utc).isoformat(), "operating_mode": MODE,
                  "recommended": False, "diagnostic_fixed_before_test": True, "test_used_for_selection": False,
                  "validation": validation, "validation_tradeoffs": [cached],
                  "grouped_quality_selection": runtime.M1.file_record(primary_path),
                  "prior_sensitivity_selection": runtime.M1.file_record(prior_path),
                  "parameter_difference_from_grouped_quality": {"seed_threshold": [primary["profile"]["seed_threshold"], 0.2]},
                  "parameter_difference_from_prior_operating_profile": {}}
    evaluation["assets"] = [*primary["assets"], *(runtime.M1.file_record(path) for path in
                            (primary_path, prior_path, PRIOR / "freeze_receipt.json", runner))]
    selection = output / "frozen_selection.json"
    runtime.write_json(selection, evaluation)
    runtime.write_json(output / "freeze_receipt.json", {"selection": str(selection),
                       "selection_sha256": runtime.sha256(selection), "profile_sha256": evaluation["profile_sha256"]})
    return selection


def report_summary(report):
    metrics = report["metrics"]
    center = metrics["additional_original_ellipsoid_center_matching"]
    return {"center": summarize_centers(center), "by_diameter_mm": center["by_diameter_mm"],
            "normal_volume_center_fp": sum(volume["additional_original_ellipsoid_center_matching"]["fp"]
                                           for volume in report["volumes"] if not volume["has_defect"]),
            "volume_balanced_accuracy": metrics["volume_presence"]["balanced_accuracy"],
            "contour_f1": metrics["strict_contour_iou07"]["f1"],
            "bbox_f1": metrics["additional_bbox_iou05"]["f1"], "pixel_dice": metrics["native_union_pixels"]["dice"],
            "volumes": len(report["volumes"]), "views": len(report["views"])}


def mark_export(runtime, export, profile):
    manifest = runtime.read_json(export)
    manifest.update(method="method2_grouped_sensitivity", operating_mode=MODE, recommended=False,
                    validation_gate_passed=profile["validation"]["gate"]["passed"])
    runtime.write_json(export, manifest)


def measure_test(runtime, experiment, output, selection, profile):
    path = output / "frozen_test_evaluation.json"
    if not path.exists():
        runtime.evaluate_frozen(selection, output / "test_export")
    report = runtime.read_json(path)
    prior_report_path = PRIOR / "frozen_test_evaluation.json"
    before = runtime.read_json(prior_report_path)
    quality = runtime.read_json(experiment / "frozen/frozen_test_evaluation.json")
    if {item["protocol_sha256"] for item in (report, before, quality)} != {profile["protocol_sha256"]}:
        raise ValueError("TEST protocols differ across operating modes")
    for item in (before, quality):
        if [(v["volume_id"], v["photons"]) for v in item["volumes"]] != [(v["volume_id"], v["photons"]) for v in report["volumes"]]:
            raise ValueError("TEST cohorts differ across operating modes")
    mark_export(runtime, report["export_manifest"], profile)
    report.update(operating_mode=MODE, recommended=False, validation_gate=profile["validation"]["gate"])
    runtime.write_json(path, report)
    prior_selection = runtime.read_json(PRIOR / "frozen_selection.json")
    prior_validation = prior_selection["validation"]
    payload = {"status": "complete", "protocol_sha256": report["protocol_sha256"],
               "seed_threshold": profile["profile"]["seed_threshold"], "test_used_for_selection": False,
               "test_had_prior_exposure": True, "operating_mode": MODE, "recommended": False,
               "validation": {"grouped": profile["validation"], "previous": {
                   "center": summarize_centers(prior_validation["center_metrics"]),
                   "by_diameter_mm": prior_validation["by_diameter_mm"],
                   "volume_balanced_accuracy": prior_validation["volume_presence"]["balanced_accuracy"],
                   "gate": assess_gate(prior_validation["center_metrics"]["precision"],
                                       prior_validation["by_diameter_mm"]["2.0"]["recall"],
                                       prior_validation["volume_presence"]["balanced_accuracy"])}},
               "test": {"previous_sensitivity": report_summary(before), "grouped_sensitivity": report_summary(report),
                        "grouped_quality": report_summary(quality)},
               "assets": {"previous_sensitivity_test": runtime.M1.file_record(prior_report_path),
                          "grouped_sensitivity_test": runtime.M1.file_record(path),
                          "grouped_quality_test": runtime.M1.file_record(experiment / "frozen/frozen_test_evaluation.json")}}
    summary = output / "sensitivity_comparison.json"
    runtime.write_json(summary, payload)
    print(summary, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("freeze", "validation", "test", "run"), default="run", nargs="?")
    parser.add_argument("--experiment", type=Path, default=EXPERIMENT)
    args = parser.parse_args()
    experiment = args.experiment.resolve()
    output = experiment / "sensitivity_comparison"
    runtime = load_runtime(experiment)
    selection = output / "frozen_selection.json"
    if args.phase in ("freeze", "run") and not selection.exists():
        freeze(runtime, experiment, output)
    profile = runtime.read_json(selection)
    if profile.get("operating_mode") != MODE or profile["profile"]["seed_threshold"] != 0.2:
        raise ValueError("Expected the frozen exact-prior 0.2 diagnostic")
    if args.phase in ("validation", "run"):
        export = output / "validation_export/dataset.json"
        if not export.exists():
            runtime.FrozenLocalizer(selection).export(export.parent, "validation")
        if runtime.read_json(export)["status"] != "complete":
            raise ValueError("Validation predictions were interrupted")
        mark_export(runtime, export, profile)
    if args.phase in ("test", "run"):
        measure_test(runtime, experiment, output, selection, profile)


if __name__ == "__main__":
    main()
