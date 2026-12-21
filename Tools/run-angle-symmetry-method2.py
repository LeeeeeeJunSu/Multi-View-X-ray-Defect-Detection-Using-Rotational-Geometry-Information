"""Train and evaluate the three-phase Method 2 experiment in an isolated snapshot."""

from __future__ import annotations

import argparse
import hashlib
import importlib.util
from pathlib import Path
import shutil
import sys
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parents[1]
BASELINE = ROOT / "Data/output/development_20261112"
ANGLE_PERIOD = 60.0
SEED_THRESHOLDS = (0.2, 0.35, 0.5, 0.65, 0.8)
LOCALIZATION_TOOLS = (
    "apply-method2-localization.py",
    "develop-method2-localization.py",
    "apply-method1-localization.py",
    "develop-method1-localization.py",
    "develop-method1.py",
    "sweep-volume-thresholds.py",
    "compare-improved-methods.py",
)


def sha256(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def replace_once(path, old, new):
    source = path.read_text(encoding="utf-8")
    if source.count(old) != 1:
        raise ValueError(f"Expected exactly one source match in {path}: {old!r}")
    path.write_text(source.replace(old, new), encoding="utf-8")


def build_snapshot(source):
    """Keep historical files pinned by the accepted baseline SHA manifests intact."""
    source.mkdir(parents=True)
    for package in ("segmentation", "multiview_rcnn"):
        shutil.copytree(ROOT / "Implement" / package, source / "Implement" / package,
                        ignore=shutil.ignore_patterns("__pycache__", "*.pyc"))
    (source / "Tools").mkdir()
    for filename in LOCALIZATION_TOOLS:
        shutil.copy2(ROOT / "Tools" / filename, source / "Tools" / filename)

    data = source / "Implement/segmentation/data.py"
    replace_once(data, "def input_channels(pixels,reference,group,view,intensity_window,clip_z=6.0):",
                 "def input_channels(pixels,reference,group,view,intensity_window,clip_z=6.0,angle_period_deg=360.):")
    replace_once(data, '    angle=np.deg2rad(view["gantry_angle_deg"])',
                 '    angle=2*np.pi*(view["gantry_angle_deg"]%angle_period_deg)/angle_period_deg')
    replace_once(data, "def prepare_cache(protocol_path,reference_path,output_directory,clip_z=6.0,input_size=None):",
                 "def prepare_cache(protocol_path,reference_path,output_directory,clip_z=6.0,input_size=None,angle_period_deg=360.):")
    replace_once(data, '    key=hashlib.sha256(json.dumps(contract,sort_keys=True).encode()).hexdigest()',
                 '''    if angle_period_deg != 360.:
        if angle_period_deg != 60.:
            raise ValueError("This experiment requires the recorded 60-degree angle grouping")
        contract["angle_period_deg"]=float(angle_period_deg)
        contract["channels"][-2:]=["sin_angle_phase", "cos_angle_phase"]
    key=hashlib.sha256(json.dumps(contract,sort_keys=True).encode()).hexdigest()''')
    replace_once(data, "features=input_channels(pixels,reference,group,view,window,clip_z)",
                 "features=input_channels(pixels,reference,group,view,window,clip_z,angle_period_deg)")

    evaluation = source / "Implement/segmentation/evaluation.py"
    replace_once(evaluation, 'input_contract["intensity_window"],input_contract["clip_z"]))',
                 'input_contract["intensity_window"],input_contract["clip_z"],input_contract.get("angle_period_deg",360.)))')
    replace_once(evaluation, 'view,window,contract["clip_z"]))',
                 'view,window,contract["clip_z"],contract.get("angle_period_deg",360.)))')

    localizer = source / "Tools/apply-method2-localization.py"
    replace_once(localizer, 'SCHEMA="method2_seg_proposal_raw_local_nonoverlap_posthoc_v3"',
                 'SCHEMA="method2_angle_symmetry_seg_proposal_raw_local_v1"')
    replace_once(localizer, 'or source["seed_grid_size"]!=[160]*3 or source["seed_threshold"]!=.5',
                 'or source["seed_grid_size"]!=[160]*3 or not (0 < source["seed_threshold"] < 1)')
    replace_once(localizer, 'or source["presence_threshold"]!=.785 or source["raw_profile"]["raw_peak_fraction"]!=.5',
                 'or not (0 < source["presence_threshold"] < 1) or source["raw_profile"]["raw_peak_fraction"]!=.5')
    replace_once(localizer, '    runtime=[Path(__file__),ROOT/"Tools/develop-method2-localization.py",ROOT/"Tools/develop-method1-localization.py",',
                 '''    refinement=Path(review["refinement_reference"])
    refinement_manifest=read_json(refinement)
    if not set(refinement_manifest["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):
        raise ValueError("Refinement reference includes non-TRAIN normals")
    runtime=[Path(__file__),ROOT/"Tools/develop-method2-localization.py",ROOT/"Tools/develop-method1-localization.py",''')
    replace_once(localizer, '    assets=list({str(Path(item["path"]).resolve()):item for item in assets}.values())',
                 '''    assets.append(M1.file_record(refinement))
    assets.extend(dict(path=str(refinement.parent/item["path"]),sha256=item["sha256"])
                  for item in refinement_manifest["conditions"].values())
    assets.extend(dict(path=path,sha256=digest) for path,digest in review["source_artifacts_sha256"].items())
    assets=list({str(Path(item["path"]).resolve()):item for item in assets}.values())''')
    replace_once(localizer, 'checkpoint=M1.file_record(checkpoint),normal_reference=M1.file_record(contract["reference"]),',
                 'checkpoint=M1.file_record(checkpoint),normal_reference=M1.file_record(contract["reference"]),\n'
                 '        refinement_reference=M1.file_record(refinement),')
    replace_once(localizer, 'self.reference=NormalReference(self.selection["normal_reference"]["path"])',
                 'self.reference=NormalReference(self.selection["normal_reference"]["path"])\n'
                 '        self.refinement_reference=NormalReference(self.selection["refinement_reference"]["path"])')
    replace_once(localizer, 'images.append(self.reference.standardize(pixels,group,view))',
                 'images.append(self.refinement_reference.standardize(pixels,group,view))')


def load_tool(source, name):
    path = source / "Tools" / name
    spec = importlib.util.spec_from_file_location(path.stem, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def train_experiment(args, output):
    from multiview_rcnn.dataset import read_json
    from segmentation.data import prepare_cache
    from segmentation.training import train

    reference = read_json(args.reference)
    conditions = reference["conditions"].values()
    if len(conditions) != 18 or len({item["path"] for item in conditions}) != 3:
        raise ValueError("Method 2 expects 18 acquisition keys mapped to three TRAIN-only reference arrays")
    training = output / "training"
    resume = training / "latest.pt"
    history = training / "history.json"
    configuration = training / "configuration.json"
    if configuration.exists():
        previous = read_json(configuration)["input_contract"]
        if (previous.get("angle_period_deg") != ANGLE_PERIOD or
                previous["protocol_sha256"] != sha256(args.protocol) or previous["reference_sha256"] != sha256(args.reference)):
            raise ValueError("An earlier run at this output path uses a different protocol or reference")
    if history.exists():
        recorded = read_json(history)
        completed_epochs = len(recorded["epochs"])
        if completed_epochs > args.epochs:
            raise ValueError("Requested epoch count precedes the saved checkpoint")
        if recorded.get("status") == "complete" and completed_epochs == args.epochs:
            print(f"Training already complete at {args.epochs} epochs: {training}", flush=True)
            return
    cache = prepare_cache(args.protocol, args.reference, output / "cache", angle_period_deg=ANGLE_PERIOD)
    train(cache, training, epochs=args.epochs, device=args.device, batch_size=16, patch_size=64,
          seed=1729, resume=resume if resume.exists() else None, positive_sampling="component")


def validation_center_metrics(records, spheres_by_volume, runtime):
    counts = {key: 0 for key in ("tp", "fp", "fn")}
    diameters = {}
    for record in records:
        group = record["group"]
        defects = group["defects"]
        measured = runtime.center_matches(defects, spheres_by_volume[group["volume_id"]])
        hits = {match["truth_index"] for match in measured["matches"]}
        for key in counts:
            counts[key] += measured[key]
        for index, defect in enumerate(defects):
            diameter = str(float(defect["diameter_mm"]))
            bucket = diameters.setdefault(diameter, {"truth": 0, "matched": 0})
            bucket["truth"] += 1
            bucket["matched"] += int(index in hits)
    true_positives, false_positives, false_negatives = (counts[key] for key in ("tp", "fp", "fn"))
    denominator = 2 * true_positives + false_positives + false_negatives
    return {**counts, "f1": 2 * true_positives / denominator if denominator else 0.0,
            "by_diameter_mm": diameters}


def validation_review(args, output, runtime):
    import torch
    from multiview_rcnn.dataset import read_json, write_json
    from multiview_rcnn.reference import NormalReference

    torch.set_num_threads(4)
    study = runtime.STUDY
    training = output / "training"
    if read_json(training / "history.json")["status"] != "complete":
        raise ValueError("Training must complete before validation selection")
    predictions = training / "best_validation_predictions.json"
    protocol, records, shape_prior, probability_arrays = study.load_inputs(args.protocol, predictions)
    if shape_prior["training_shapes"] != ["sphere"] or shape_prior["training_overlapping_sphere_pairs"]:
        raise ValueError("Method 2 localization requires the documented TRAIN shape prior")
    baseline = BASELINE / "method2_v3/frozen_selection.json"
    baseline_profile = read_json(baseline)["profile"]
    receipt = read_json(predictions)
    if receipt["input_contract"].get("angle_period_deg") != ANGLE_PERIOD:
        raise ValueError("Validation probabilities lack the expected angle phase encoding")
    refinement_reference_path = BASELINE / "normal_reference/reference.json"
    refinement_reference = NormalReference(refinement_reference_path)
    scores = study.load_or_fuse(records, 160, output / "validation_fusion", output / "unused_legacy_fusion")
    selection_dir = output / "validation_selection"
    selection_dir.mkdir(exist_ok=True)
    driver_snapshot = output / "source/Tools" / Path(__file__).name
    if not driver_snapshot.exists():
        shutil.copy2(Path(__file__), driver_snapshot)
    source_paths = (predictions, probability_arrays, training / "best.pt", training / "configuration.json",
                    driver_snapshot, baseline, refinement_reference_path)
    provenance = {str(path.resolve()): sha256(path) for path in source_paths}
    candidates = []
    for value in SEED_THRESHOLDS:
        path = selection_dir / f"seed_{value:g}.json"
        if path.exists():
            cached = read_json(path)
            if cached["source_artifacts_sha256"] != provenance:
                raise ValueError(f"Validation inputs changed for cached candidate {path}")
            result = cached["result"]
        else:
            refined = study.raw_ancillary_candidate(
                records, scores, shape_prior["sphere_diameters_mm"], value, baseline_profile["raw_profile"],
                refinement_reference, baseline_profile["presence_threshold"], analytic=False,
            )
            result = study.raw_nonoverlap_candidate(records, scores, refined, analytic=False)
            write_json(path, {"source_artifacts_sha256": provenance, "result": result})
        candidates.append(result)
        print(f"M2 VAL seed={value:g}: contour F1={result['strict_contour_iou07']['f1']:.4f}, "
              f"volume BA={result['volume_presence']['balanced_accuracy']:.4f}", flush=True)
    selected = study.choose_primary(candidates)
    meets_gate = selected is not None
    if not meets_gate:
        selected = max(candidates, key=lambda result: (result["volume_presence"]["balanced_accuracy"],
                                                        result["strict_contour_iou07"]["f1"],
                                                        result["native_union_pixels"]["dice"]))
    details = [{**{key: result[key] for key in ("candidate", "strict_contour_iou07", "native_union_pixels", "volume_presence")},
                "additional_original_ellipsoid_center_matching": validation_center_metrics(
                    records, result["predicted_fitted_spheres"], runtime)} for result in candidates]
    metrics = {key: selected[key] for key in ("strict_contour_iou07", "native_union_pixels", "volume_presence",
                                               "object_recall_by_nominal_diameter_mm")}
    metrics["additional_original_ellipsoid_center_matching"] = validation_center_metrics(
        records, selected["predicted_fitted_spheres"], runtime)
    review = {
        "status": "ready_for_parent_review_not_frozen",
        "test_files_opened": False,
        "test_used_for_selection": False,
        "source_artifacts_sha256": provenance,
        "selected_candidate": selected["candidate"],
        "selection_rule": "VAL strict contour F1 at IoU >= 0.7 with volume BA >= 0.8; ties by native Dice then BA. "
                          "If no candidate passes, select largest VAL BA, then contour F1 and native Dice.",
        "selection_meets_volume_ba_gate": meets_gate,
        "validation_metrics": metrics,
        "checkpoint_epoch": receipt["epoch"],
        "model_angle_groups_deg": {str(phase): list(range(phase, 360, 60)) for phase in (0, 20, 40)},
        "train_only_shape_prior": shape_prior,
        "refinement_reference": str(refinement_reference_path),
        "tradeoffs": details,
        "validation_volume_ids": protocol["validation_volume_ids"],
    }
    path = selection_dir / "review_candidate.json"
    write_json(path, review)
    return path


def finish_experiment(args, output, source):
    runtime = load_tool(source, "apply-method2-localization.py")
    selection_dir = output / "frozen"
    selection = selection_dir / "frozen_selection.json"
    if not selection.exists():
        review = validation_review(args, output, runtime)
        runtime.freeze(review, selection_dir, network_device=args.device)

    validation = output / "validation_export"
    if not (validation / "dataset.json").exists():
        runtime.FrozenLocalizer(selection).export(validation, "validation")
    else:
        manifest = runtime.read_json(validation / "dataset.json")
        if manifest.get("status") != "complete" or manifest["frozen_selection_sha256"] != sha256(selection):
            raise ValueError(f"Validation export is incomplete or based on a different selection: {validation}")

    report = selection_dir / "frozen_test_evaluation.json"
    if not report.exists():
        report = runtime.evaluate_frozen(selection, output / "test_export")
    else:
        result = runtime.read_json(report)
        if result.get("status") != "complete" or result["selection_sha256"] != sha256(selection):
            raise ValueError(f"Frozen test report is incomplete or refers to a different selection: {report}")
    print(report, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("train", "finish", "run", "apply"))
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--protocol", type=Path, default=BASELINE / "protocol.json")
    parser.add_argument("--reference", type=Path,
                        default=ROOT / "Data/output/angle_symmetry_20261118/reference/reference.json")
    parser.add_argument("--epochs", type=int, default=60)
    parser.add_argument("--device", choices=("cuda", "cpu"), default="cuda")
    parser.add_argument("--partition", choices=("train", "validation", "test", "all"), default="test")
    parser.add_argument("--export", type=Path)
    args = parser.parse_args()
    output = args.output.resolve()
    source = output / "source"
    if not source.exists():
        output.mkdir(parents=True, exist_ok=True)
        with TemporaryDirectory(prefix=".source-", dir=output) as temporary:
            staged = Path(temporary) / "snapshot"
            build_snapshot(staged)
            staged.replace(source)
    sys.path.insert(0, str(source / "Implement"))
    if args.phase in ("train", "run"):
        train_experiment(args, output)
    if args.phase in ("finish", "run"):
        finish_experiment(args, output, source)
    if args.phase == "apply":
        if args.export is None:
            parser.error("apply requires --export")
        runtime = load_tool(source, "apply-method2-localization.py")
        selection = output / "frozen/frozen_selection.json"
        print(runtime.FrozenLocalizer(selection).export(args.export, args.partition), flush=True)


if __name__ == "__main__":
    main()
