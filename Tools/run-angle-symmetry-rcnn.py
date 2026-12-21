"""Retrain and evaluate the grouped-angle Method 3 and 4 profiles."""

import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))

OLD = ROOT / "Data/output/development_20261112"
EXPERIMENT = ROOT / "Data/output/angle_symmetry_20261118"


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def write(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_suffix(".tmp")
    with temporary.open("w", encoding="utf-8") as stream:
        json.dump(value, stream, indent=2, allow_nan=False)
        stream.write("\n")
    temporary.replace(path)


def sha(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def cli(name, args, log):
    command = [sys.executable, "-u", str(ROOT / "Tools" / name), *map(str, args)]
    log.parent.mkdir(parents=True, exist_ok=True)
    environment = {**os.environ, "OMP_NUM_THREADS": "4", "MKL_NUM_THREADS": "4", "OPENBLAS_NUM_THREADS": "4"}
    with log.open("a", encoding="utf-8") as stream:
        print(json.dumps(command), file=stream, flush=True)
        options = {"creationflags": subprocess.CREATE_NO_WINDOW} if os.name == "nt" else {}
        subprocess.run(command, cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT,
                       env=environment, check=True, **options)


def train_base_stage(experiment, method, stage, initial=None):
    method_dir = experiment / f"method{method}"
    stage_dir = method_dir / stage
    checkpoint_receipt = stage_dir / "completed.json"
    if checkpoint_receipt.exists():
        receipt = read(checkpoint_receipt)
        checkpoint = Path(receipt["checkpoint"])
        if receipt["checkpoint_sha256"] != sha(checkpoint):
            raise ValueError(f"Completed checkpoint changed: {checkpoint}")
        return Path(receipt["run"]), Path(receipt["configuration"]), checkpoint

    template = "fine_reference" if stage == "base_v2" else "raw_roi_v3"
    config = read(OLD / "configs" / f"method_{method}_{template}.json")
    config["output_directory"] = str(stage_dir)
    config["normal_reference_path"] = str(experiment / "reference/reference.json")
    config["training"]["protocol_path"] = str(OLD / "protocol.json")
    config["training"].pop("resume_checkpoint", None)
    config["training"].pop("initial_checkpoint", None)
    config["training"].pop("initial_checkpoint_sha256", None)
    if initial:
        config["training"].update(initial_checkpoint=str(initial), initial_checkpoint_sha256=sha(initial))

    stage_dir.mkdir(parents=True, exist_ok=True)
    previous = sorted(stage_dir.glob("run_*/training/resume.pt"))
    if previous:
        config["training"]["resume_checkpoint"] = str(previous[-1])
        config["training"].pop("initial_checkpoint", None)
        config["training"].pop("initial_checkpoint_sha256", None)
    configuration_path = stage_dir / "configuration.json"
    write(configuration_path, config)
    log = stage_dir / "training.log"
    print(f"M{method} {stage} ({config['training']['epochs']} epochs) started. Log: {log}", flush=True)
    cli("run-learning-method.py", ["--method", method, configuration_path], log)
    run = max(stage_dir.glob("run_*"), key=lambda path: path.name)
    checkpoint = run / "training/model.pt"
    history = read(run / "training/history.json")
    completed = history["epochs"][-1]["epoch"]
    if read(run / "dataset.json")["status"] != "trained" or completed != config["training"]["epochs"]:
        raise ValueError(f"M{method} {stage} did not complete its training schedule")
    write(checkpoint_receipt, {
        "run": str(run), "configuration": str(configuration_path), "checkpoint": str(checkpoint),
        "checkpoint_sha256": sha(checkpoint), "completed_epochs": completed,
        "start_weights": str(initial) if initial else "ResNet-50 ImageNet-1K V1",
    })
    print(f"M{method} {stage} completed: {checkpoint_receipt}", flush=True)
    return run, configuration_path, checkpoint


def train_base(experiment, method):
    _, _, checkpoint = train_base_stage(experiment, method, "base_v2")
    train_base_stage(experiment, method, "base_v3", checkpoint)


def load_tool(filename):
    spec = importlib.util.spec_from_file_location(Path(filename).stem, ROOT / "Tools" / filename)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def profile_tool(base_profile):
    """Pin the validated base SHA directly so composing a head needs no preliminary TEST."""
    small_tool = load_tool("apply-small-rcnn.py")
    original_loader = small_tool.module
    view_path = Path(base_profile).resolve()
    expected_hash = sha(view_path)

    def load(name, filename):
        module = original_loader(name, filename)
        if filename == "apply-rcnn-profile.py":
            verify = module.verified_profile

            def verify_bound(profile_path, expected_sha256=None):
                if Path(profile_path).resolve() != view_path or expected_sha256 not in (None, expected_hash):
                    raise ValueError("Unexpected grouped base profile identity")
                return verify(profile_path, expected_hash)

            module.verified_profile = verify_bound
        return module

    small_tool.module = load
    return small_tool


def prepare_patches(experiment):
    raw_manifest = experiment / "rcnn_raw/cache_manifest.json"
    patch_directory = experiment / "rcnn_patches"
    patch_manifest = patch_directory / "cache.json"
    if not patch_manifest.exists():
        if patch_directory.exists() and any(patch_directory.iterdir()):
            raise ValueError(f"Incomplete patch cache: {patch_directory}")
        cli("train-small-rcnn.py", ["prepare", "--raw-manifest", raw_manifest, "--output", patch_directory],
            experiment / "rcnn_patches.log")
    if read(patch_manifest)["raw_manifest_sha256"] != sha(raw_manifest):
        raise ValueError("Grouped raw manifest changed after patch preparation")
    return patch_manifest


def calibrate_base(experiment, method):
    method_dir = experiment / f"method{method}"
    trained = read(method_dir / "base_v3/completed.json")
    run_configuration = Path(trained["run"]) / "configuration.json"
    validation = method_dir / "base_validation"
    report_path = validation / "selection.json"
    if not report_path.exists() or read(report_path)["status"] != "complete":
        cli("develop-rcnn-validation.py", ["--protocol", OLD / "protocol.json", "--scope", "common_validation",
            "--methods", method, f"--run{method}", trained["run"], f"--config{method}", run_configuration,
            "--minimum-completed-epoch", trained["completed_epochs"], "--output-directory", validation],
            method_dir / "base_validation.log")
    base_dir = method_dir / "base"
    freeze_dir = base_dir / f"method{method}_final"
    base_profile = freeze_dir / "frozen_selection.json"
    if not base_profile.exists():
        freezer = load_tool("freeze-rcnn-profile.py")
        selected = read(report_path)["methods"][str(method)]["selected"]["metrics"]
        metric = "bbox_f1" if method == 3 else "f1"
        accepted = selected[metric] >= .5 and (selected["presence_balanced_accuracy"] or 0.) >= .8
        freezer.freeze_profile(report_path, method, run_configuration, freeze_dir,
                               min_detection_f1=.5 if accepted else 0., min_presence_ba=.8 if accepted else 0.)
        write(base_dir / "base_validation_gate.json", {"passed_original_release_gate": accepted,
              "metric": metric, "value": selected[metric], "presence_balanced_accuracy": selected["presence_balanced_accuracy"],
              "original_detection_f1_minimum": .5, "original_presence_ba_minimum": .8})
    base_records = base_dir / f"base_validation_records_method{method}.json"
    if not base_records.exists():
        load_tool("export-small-base-validation.py").export(method, base_dir, base_dir, OLD / "protocol.json")
    return base_profile, base_records


def train_small(experiment, method, base_records, patch_manifest):
    import torch

    method_dir = experiment / f"method{method}"
    head_root = method_dir / "small_head"
    head_dir = head_root
    attempts = sorted(head_root.glob("retry_*"))
    if attempts:
        head_dir = attempts[-1]
    history = head_dir / "history.json"
    if not history.exists() or read(history)["status"] != "complete":
        resume = head_dir / "resume.pt"
        if head_dir.exists() and any(head_dir.iterdir()):
            head_dir = head_root / f"retry_{len(attempts) + 1:02d}"
        args = ["train", "--cache", patch_manifest, "--base-records", base_records,
                "--output", head_dir, "--method", method, "--epochs", 50]
        if resume.exists():
            args.extend(["--resume", resume])
        cli("train-small-rcnn.py", args, method_dir / "small_training.log")
    latest_path = head_dir / "latest.pt"
    if not latest_path.exists():
        saved = torch.load(head_dir / "resume.pt", map_location="cpu", weights_only=True)
        if saved["epoch"] != 50:
            raise ValueError("Small head training did not complete all 50 epochs")
        keys = ("schema", "method", "model_config", "state_dict", "epoch", "contract")
        torch.save({key: saved[key] for key in keys}, latest_path)
    folder = "small_validation_independent" if method == 3 else "small_validation"
    evaluation = method_dir / folder
    report = evaluation / "native_validation.json"
    if not report.exists() or read(report)["status"] != "complete":
        if evaluation.exists() and any(evaluation.iterdir()):
            raise ValueError(f"Incomplete native validation: {evaluation}")
        cli("evaluate-small-native-validation.py", ["--checkpoints", head_dir / "best.pt", latest_path,
            "--base-records", base_records, "--patch-cache", patch_manifest, "--output", evaluation],
            method_dir / "small_validation.log")
    return report


def wait_for(path, *, value=None, timeout=4 * 60 * 60):
    if not path.exists():
        print(f"Waiting for {path}", flush=True)
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if path.exists() and (value is None or read(path).get("status") == value):
            return
        time.sleep(10)
    raise TimeoutError(f"Dependency did not complete: {path}")


def validate_transfer(experiment, base_records, patch_manifest):
    """Reproduce the historical M4-to-M3 small classifier and regressor transfer."""
    import torch

    method_dir = experiment / "method3"
    source_report = experiment / "method4/small_validation/native_validation.json"
    wait_for(source_report, value="complete")
    source = read(source_report)
    candidate = source["selected"] or source["diagnostic_best"]
    source_path = Path(candidate["checkpoint"])
    if (source["method"] != 4 or source["test_used_for_selection"] or source["scope"] != "validation_only"
            or sha(source_path) != candidate["checkpoint_sha256"] or source["patch_cache_sha256"] != sha(patch_manifest)):
        raise ValueError("M4 transfer source differs from its grouped native VALIDATION selection")
    promoted = method_dir / "small_head/transferred_method4.pt"
    if not promoted.exists():
        trained = torch.load(source_path, map_location="cpu", weights_only=True)
        config = {**trained["model_config"], "method": 3}
        weights = {key: value for key, value in trained["state_dict"].items() if not key.startswith("mask_network.")}
        contract = {**trained["contract"], "method": 3, "model_config": config,
                    "base_records": str(base_records), "base_records_sha256": sha(base_records)}
        temporary = promoted.with_suffix(".tmp")
        torch.save({"schema": trained["schema"], "method": 3, "epoch": trained["epoch"], "model_config": config,
                    "state_dict": weights, "contract": contract,
                    "transfer_provenance": {"source_method": 4, "source_checkpoint": str(source_path),
                                            "source_checkpoint_sha256": sha(source_path), "source_epoch": trained["epoch"],
                                            "selection_report": str(source_report), "selection_report_sha256": sha(source_report),
                                            "omitted_parameter_prefix": "mask_network."}}, temporary)
        temporary.replace(promoted)
    evaluation = method_dir / "small_validation"
    report = evaluation / "native_validation.json"
    if not report.exists() or read(report)["status"] != "complete":
        if evaluation.exists() and any(evaluation.iterdir()):
            raise ValueError(f"Incomplete transferred native validation: {evaluation}")
        cli("evaluate-small-native-validation.py", ["--checkpoints", promoted, "--base-records", base_records,
            "--patch-cache", patch_manifest, "--output", evaluation], method_dir / "small_validation_transfer.log")
    return report


def freeze_diagnostic(small_tool, report_path, base_profile, raw_manifest, output):
    """Record the same real VAL operating point for research measurements when gates fail."""
    import torch

    report = read(report_path)
    if not (report["status"] == "complete" and report["scope"] == "validation_only"
            and not report["test_used_for_selection"] and not report["accepted"]):
        raise ValueError("An unsuccessful completed validation-gated result is required")
    base_tool = small_tool.module("experiment_diagnostic_base", "apply-rcnn-profile.py")
    base, settings, protocol, _ = base_tool.verified_profile(base_profile)
    candidate = report["diagnostic_best"]
    if (report["method"] != base["method"] or report["protocol_sha256"] != base["protocol_sha256"]
            or sha(base_profile) != report["frozen_base_profile_sha256"]
            or set(report["validation_volume_ids"]) != set(protocol["validation_volume_ids"])
            or not candidate["native_metrics"]["base_prefix_preserved_exactly"]
            or settings["mask_threshold"] != report["mask_threshold_base"]
            or settings["mask_threshold"] != report["mask_threshold_small"]):
        raise ValueError("Diagnostic native validation or base identity differs")
    checkpoint = Path(candidate["checkpoint"])
    if sha(checkpoint) != candidate["checkpoint_sha256"]:
        raise ValueError("Diagnostic checkpoint changed")
    saved = torch.load(checkpoint, map_location="cpu", weights_only=True)
    patches = Path(saved["contract"]["cache"])
    if (saved["method"] != base["method"] or saved["epoch"] != candidate["epoch"]
            or sha(patches) != saved["contract"]["cache_sha256"] or sha(patches) != report["patch_cache_sha256"]
            or Path(read(patches)["raw_manifest"]).resolve() != Path(raw_manifest).resolve()
            or read(patches)["raw_manifest_sha256"] != sha(raw_manifest)):
        raise ValueError("Diagnostic checkpoint input contract changed")
    raw = read(raw_manifest)["contract"]
    if (raw["protocol_sha256"] != base["protocol_sha256"] or raw["grid_size_xyz"] != [160] * 3
            or not raw["candidate_refinement"]["prediction_only"]):
        raise ValueError("Diagnostic proposal contract changed")
    output.mkdir(parents=True, exist_ok=True)
    head = output / "head.pt"
    head.write_bytes(checkpoint.read_bytes())
    selection = {
        "status": "frozen_before_test", "schema": small_tool.SCHEMA, "method": base["method"], "frozen_at": small_tool.now(),
        "protocol": base["protocol"], "protocol_sha256": base["protocol_sha256"],
        "base_profile": small_tool.asset(base_profile), "head_checkpoint": small_tool.asset(head),
        "validation_report": small_tool.asset(report_path), "raw_manifest": small_tool.asset(raw_manifest),
        "selected_epoch": saved["epoch"], "validation_selection": candidate,
        "small_threshold": float(candidate["small_threshold"]), "refine_boxes": bool(candidate["refine_boxes"]),
        "mask_threshold": settings["mask_threshold"], "raw_proposal_contract": raw, "head_config": saved["model_config"],
        "implementation": [small_tool.asset(path) for path in sorted((ROOT / "Implement/multiview_rcnn_small").glob("*.py"))]
                          + [small_tool.asset(Path(__file__)), small_tool.asset(Path(small_tool.__file__))]
                          + [small_tool.asset(ROOT / "Tools" / name) for name in
                             ("apply-rcnn-profile.py", "freeze-rcnn-profile.py", "compare-improved-methods.py")],
        "test_used_for_selection": False, "test_had_prior_exposure": True,
        "passed_original_release_gate": False, "research_diagnostic_only": True,
    }
    path = output / "frozen_selection.json"
    write(path, selection)
    write(output / "freeze_receipt.json", {"selection": str(path), "selection_sha256": sha(path)})
    return path


def finish(experiment, method, stage, wait):
    import torch

    method_dir = experiment / f"method{method}"
    torch.set_num_threads(4)
    if wait:
        wait_for(method_dir / "base_v3/completed.json")
    patch_manifest = prepare_patches(experiment)
    raw_manifest = experiment / "rcnn_raw/cache_manifest.json"
    base_profile, base_records = calibrate_base(experiment, method)
    report = train_small(experiment, method, base_records, patch_manifest)
    if method == 3:
        report = validate_transfer(experiment, base_records, patch_manifest)
    tool = profile_tool(base_profile)
    output = method_dir / "final"
    selection = output / "frozen_selection.json"
    if not selection.exists():
        if read(report)["accepted"]:
            tool.freeze(report, base_profile, raw_manifest, output)
        else:
            freeze_diagnostic(tool, report, base_profile, raw_manifest, output)
    validation = method_dir / "validation/dataset.json"
    if not validation.exists():
        tool.FrozenSmall(selection).apply(validation.parent, "validation")
    if read(validation)["status"] != "complete":
        raise ValueError(f"Incomplete frozen VALIDATION export: {validation}")
    print(f"M{method} frozen VALIDATION export: {validation}", flush=True)
    if stage == "validate":
        return
    test = method_dir / "test/dataset.json"
    test_report = output / "test_evaluation.json"
    if (not test_report.exists() or read(test_report)["status"] != "complete") and not test.exists():
        tool.evaluate(selection, test.parent)
    if read(test)["status"] != "complete" or read(test_report)["status"] != "complete":
        raise ValueError(f"Incomplete frozen TEST export: {test}")
    print(f"M{method} frozen TEST export: {test}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--experiment", type=Path, default=EXPERIMENT)
    parser.add_argument("--method", type=int, choices=(3, 4))
    parser.add_argument("--stage", choices=("base", "patches", "validate", "test"), default="base")
    parser.add_argument("--wait-for-base", action="store_true")
    options = parser.parse_args()
    experiment = options.experiment.resolve()
    if options.stage == "patches":
        print(prepare_patches(experiment))
    elif options.method is None:
        parser.error("--method is required for base, validation, and test stages")
    elif options.stage == "base":
        train_base(experiment, options.method)
    else:
        finish(experiment, options.method, options.stage, options.wait_for_base)
