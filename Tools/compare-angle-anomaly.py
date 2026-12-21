"""Compare complete single-model and angle-specific ANC runs on identical holdouts.

Only Python's standard library is required. The script reads existing models and
reports; it never trains, infers, changes thresholds, or modifies source results.
"""

import argparse
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
import math
import ntpath
from pathlib import Path
from statistics import fmean


ROOT = Path(__file__).resolve().parent.parent
DEFAULT_BASELINE_RUN = ROOT / "Data/output/method_1/run_20261026_122633_69068_0000"
DEFAULT_BASELINE_TRAINING = (
    ROOT / "Data/output/method_1/run_20261026_121629_52152_0000/training/dataset.json"
)
COUNTS = ("true_positive", "false_positive", "false_negative", "true_negative")
SPLITS = {"train", "valid", "test"}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_json(path):
    with Path(path).open("r", encoding="utf-8-sig") as handle:
        value = json.load(handle)
    require(isinstance(value, dict), f"Expected a JSON object: {path}")
    return value


def reference(value, parent):
    require(isinstance(value, (str, Path)) and str(value), "A required file reference is missing")
    path = Path(value)
    return (path if path.is_absolute() else Path(parent) / path).resolve()


def path_key(value):
    return ntpath.normcase(ntpath.normpath(str(value)))


def basename(value):
    return ntpath.basename(str(value)).casefold()


def run_directory(value):
    path = Path(value).resolve()
    if path.is_file():
        require(path.name.casefold() == "dataset.json", f"Expected a run directory: {path}")
        path = path.parent
    if not (path / "dataset.json").is_file():
        latest = read_json(path / "latest.json")
        require(latest.get("status") == "complete", f"Latest run is not complete: {path}")
        dataset_path = reference(latest.get("dataset_path"), path)
        require(dataset_path.name.casefold() == "dataset.json", "Latest pointer must select dataset.json")
        path = dataset_path.parent
    return path


def integer(value, name):
    require(type(value) is int and value >= 0, f"{name} must be a nonnegative integer")
    return value


def finite(value, name):
    require(type(value) in (int, float) and math.isfinite(value), f"{name} must be finite")
    return float(value)


def normalized_angle(value):
    angle = finite(value, "gantry angle") % 360.0
    return 0.0 if min(angle, 360.0 - angle) < 1e-6 else angle


def same_angle(left, right):
    difference = abs(normalized_angle(left) - normalized_angle(right))
    return min(difference, 360.0 - difference) <= 1e-4


def acquisition_key(row):
    volume = row.get("volume_id")
    require(isinstance(volume, str) and volume, "Acquisition volume_id is missing")
    return volume, integer(row.get("photons"), "photons"), integer(row.get("view_index"), "view_index")


def ratio(numerator, denominator):
    return numerator / denominator if denominator else None


def metrics(counts):
    tp, fp, fn, tn = (integer(counts[key], key) for key in COUNTS)
    return {
        **dict(zip(COUNTS, (tp, fp, fn, tn))),
        "accuracy": ratio(tp + tn, tp + fp + fn + tn),
        "precision": ratio(tp, tp + fp),
        "recall": ratio(tp, tp + fn),
        "f1": ratio(2 * tp, 2 * tp + fp + fn),
        "dice": ratio(2 * tp, 2 * tp + fp + fn),
        "iou": ratio(tp, tp + fp + fn),
    }


def sum_metrics(rows):
    counts = dict.fromkeys(COUNTS, 0)
    for row in rows:
        for key in COUNTS:
            counts[key] += integer(row[key], key)
    return metrics(counts)


def classification_metrics(predictions):
    """predictions maps acquisition keys to (actual_anomaly, predicted_anomaly)."""
    counts = dict.fromkeys(COUNTS, 0)
    for actual, predicted in predictions.values():
        field = ("true_positive" if actual and predicted else "false_positive" if predicted else
                 "false_negative" if actual else "true_negative")
        counts[field] += 1
    return metrics(counts)


def rank_auc(rows):
    """Mann-Whitney ROC AUC with average ranks for exact score ties."""
    ordered = sorted((finite(score, "anomaly_score"), bool(positive)) for positive, score in rows)
    positives = sum(positive for _, positive in ordered)
    negatives = len(ordered) - positives
    if not positives or not negatives:
        return None
    positive_rank_sum = 0.0
    start = 0
    while start < len(ordered):
        end = start + 1
        while end < len(ordered) and ordered[end][0] == ordered[start][0]:
            end += 1
        average_rank = ((start + 1) + end) / 2.0
        positive_rank_sum += average_rank * sum(positive for _, positive in ordered[start:end])
        start = end
    return (positive_rank_sum - positives * (positives + 1) / 2.0) / (positives * negatives)


def score_statistics(rows):
    def summarize(values):
        return {"count": len(values), "min": min(values) if values else None,
                "max": max(values) if values else None, "mean": fmean(values) if values else None}

    return {
        "normal": summarize([score for positive, score in rows if not positive]),
        "anomaly": summarize([score for positive, score in rows if positive]),
        "roc_auc": rank_auc(rows),
        "auc_direction": "Higher anomaly_score is treated as more anomalous",
        "auc_ties": "Exact score ties receive average ranks",
    }


def training_dataset(path):
    path = Path(path).resolve()
    data = read_json(path)
    require(data.get("status") == "complete" and data.get("method") == "anc",
            f"Expected a complete ANC training dataset: {path}")
    require(data.get("split_unit") == "whole_volume" and data.get("independent_volume_holdout") is True,
            f"Independent whole-volume holdouts are required: {path}")
    require(isinstance(data.get("samples"), list) and data["samples"], f"No training samples: {path}")
    samples, memberships, filenames, source_images = {}, {}, set(), set()
    for sample in data["samples"]:
        key = acquisition_key(sample)
        require(key not in samples, f"Duplicate training acquisition {key}: {path}")
        require(sample.get("split") in SPLITS, f"Invalid sample split: {path}")
        require(type(sample.get("explicit_clean_volume")) is bool, f"Unknown normal/anomaly identity: {path}")
        normalized_angle(sample.get("gantry_angle_deg"))
        previous = memberships.setdefault(key[0], sample["split"])
        require(previous == sample["split"], f"Volume {key[0]} leaks across splits: {path}")
        filename = basename(sample.get("image", ""))
        require(filename and filename not in filenames, f"Missing/duplicate training image filename: {path}")
        source = path_key(reference(sample.get("source_image"), path.parent))
        require(source not in source_images, f"Duplicate training source image: {path}")
        filenames.add(filename)
        source_images.add(source)
        samples[key] = sample
    tests = {key for key, sample in samples.items() if sample["split"] == "test"}
    require(tests, f"No independent test acquisitions: {path}")
    return {"path": path, "data": data, "samples": samples, "memberships": memberships, "test_keys": tests}


def training_metadata(training):
    data, samples = training["data"], training["samples"]
    return {
        "dataset": str(training["path"]), "sample_count": len(samples),
        "volume_count": len(training["memberships"]), "split_unit": data["split_unit"],
        "independent_volume_holdout": True, "seed": data.get("seed"),
        "sample_counts_by_split": dict(Counter(sample["split"] for sample in samples.values())),
        "volume_counts_by_split": dict(Counter(training["memberships"].values())),
        "test_acquisition_count": len(training["test_keys"]),
        "test_volume_ids": sorted(volume for volume, split in training["memberships"].items() if split == "test"),
    }


def inspect_angle_datasets(manifest_path, baseline, require_complete=True):
    """A prepared manifest is accepted only by explicit read-only function checks."""
    manifest_path = Path(manifest_path).resolve()
    manifest = read_json(manifest_path)
    allowed_statuses = {"complete"} if require_complete else {"prepared", "complete"}
    require(manifest.get("status") in allowed_statuses and manifest.get("model_grouping") == "gantry_angle" and
            manifest.get("method") == "method1_anomaly", f"Invalid angle-model manifest: {manifest_path}")
    models = manifest.get("models")
    require(isinstance(models, list) and models, "Angle-model manifest has no models")
    require(integer(manifest.get("models_expected"), "models_expected") == len(models),
            "Angle-model expected total is inconsistent")
    if require_complete:
        require(integer(manifest.get("models_completed"), "models_completed") == len(models),
                "Not all angle models completed")
    combined, combined_tests, checked, angles = {}, set(), [], []
    for model in models:
        require(model.get("status") in allowed_statuses, "An angle model is incomplete")
        angle = normalized_angle(model.get("gantry_angle_deg"))
        require(not any(same_angle(angle, previous) for previous in angles), "Duplicate/equivalent angle models")
        angles.append(angle)
        path = reference(model.get("training_dataset"), manifest_path.parent)
        training = training_dataset(path)
        require(training["memberships"] == baseline["memberships"],
                f"Angle {angle} has different whole-volume splits from baseline")
        require(training["data"].get("seed") == baseline["data"].get("seed"), "Training split seeds differ")
        for key, sample in training["samples"].items():
            require(same_angle(sample["gantry_angle_deg"], angle), f"Angle {angle} contains another angle: {key}")
            require(key in baseline["samples"] and key not in combined, f"Unknown/duplicate angle acquisition: {key}")
            original = baseline["samples"][key]
            require(original["split"] == sample["split"] and
                    original["explicit_clean_volume"] == sample["explicit_clean_volume"],
                    f"Angle sample split or class differs from baseline: {key}")
            require(same_angle(original["gantry_angle_deg"], sample["gantry_angle_deg"]),
                    f"Angle sample acquisition angle differs from baseline: {key}")
            for field in ("source_image", "source_capture_image", "source_defects", "source_view_annotations"):
                require(path_key(reference(original.get(field), baseline["path"].parent)) ==
                        path_key(reference(sample.get(field), path.parent)), f"Source {field} differs: {key}")
            combined[key] = sample
        require(not (combined_tests & training["test_keys"]), "Angle-model test keys overlap")
        combined_tests.update(training["test_keys"])
        checked.append({"entry": model, "angle": angle, "training": training})
    require(combined.keys() == baseline["samples"].keys(), "Angle datasets do not cover the same source acquisitions")
    require(combined_tests == baseline["test_keys"], "Angle datasets do not have exactly the baseline test keys")
    return manifest, checked


def category_name(value):
    require(isinstance(value, str), "An ANC category name is missing")
    name = value.casefold()
    require(name in {"normal", "anomaly"}, f"Unknown ANC category: {value}")
    return name


def engine_classification(training, report_path):
    report_path = Path(report_path).resolve()
    report = read_json(report_path)
    require(report.get("status") == "complete" and report.get("task_may_be_running") is False,
            f"Training completion is unconfirmed: {report_path}")
    require(isinstance(report.get("task_id"), str) and report["task_id"], "Training report has no task_id")
    artifacts = report.get("artifacts", {})
    prediction_path = reference(artifacts.get("predict_result"), report_path.parent)
    prediction = read_json(prediction_path)
    require(prediction.get("label_type") == "anc" and isinstance(prediction.get("data"), list),
            f"Expected ANC engine predictions: {prediction_path}")
    labels_path = reference(training["data"].get("labels", {}).get("test"), training["path"].parent)
    labels = read_json(labels_path)
    categories = {item["id"]: category_name(item["name"]) for item in labels["categories"]}
    require(len(categories) == len(labels["categories"]) and set(categories.values()) == {"normal", "anomaly"},
            "ANC test labels require distinct Normal and Anomaly categories")
    by_name = {basename(sample["image"]): key for key, sample in training["samples"].items()
               if key in training["test_keys"]}
    names, image_ids = set(), {}
    for image in labels["images"]:
        name = basename(image["file_name"])
        require(image["id"] not in image_ids and name in by_name and name not in names,
                "Unknown/duplicate ANC test image ID or filename")
        image_ids[image["id"]] = name
        names.add(name)
    require(names == by_name.keys(), "Engine labels differ from the independent test dataset")
    truth = {}
    for annotation in labels["annotations"]:
        require(annotation["image_id"] in image_ids and annotation["category_id"] in categories,
                "ANC annotation refers to an unknown image or category")
        name = image_ids[annotation["image_id"]]
        require(name not in truth, "Multiple ANC classifications for one test image")
        positive = categories[annotation["category_id"]] == "anomaly"
        require(positive == (not training["samples"][by_name[name]]["explicit_clean_volume"]),
                "Engine test category differs from source volume truth")
        truth[name] = positive
    require(truth.keys() == names, "A test image has no classification annotation")
    predictions, seen_names = {}, set()
    for item in prediction["data"]:
        name = basename(item["fileName"])
        require(name in truth and name not in seen_names, "Unknown/duplicate engine prediction filename")
        require(item.get("set", "test").casefold() == "test", "Engine result contains a non-test prediction")
        seen_names.add(name)
        predictions[by_name[name]] = truth[name], category_name(item["classLabel"]) == "anomaly"
    require(seen_names == names, "Engine predictions omit independent test images")
    raw_metrics_path = reference(artifacts.get("metrics"), report_path.parent)
    return predictions, {
        "training_report": str(report_path), "task_id": report["task_id"],
        "predict_result": str(prediction_path), "label_test": str(labels_path),
        "engine_output_version": prediction.get("version"), "test_images": len(predictions),
        "positive_class": "Anomaly", "metrics": classification_metrics(predictions),
        "engine_reported_metrics": read_json(raw_metrics_path),
        "engine_metric_aggregation": "Preserved verbatim; not assumed identical to anomaly-positive metrics",
    }


def load_run(path):
    directory = run_directory(path)
    data = read_json(directory / "dataset.json")
    require(data.get("status") == "complete" and data.get("method") == "method1_anomaly",
            f"Expected a complete Method 1 result: {directory}")
    return directory, data


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def validate_baseline_model(run, training):
    directory, data = run
    configuration_path = reference(data.get("configuration"), directory)
    configuration = read_json(configuration_path)
    used_model = reference(configuration.get("model_path"), configuration_path.parent)
    report_path = training["path"].parent / "training.json"
    report = read_json(report_path)
    trained_model = reference(report.get("artifacts", {}).get("model"), report_path.parent)
    if path_key(used_model) == path_key(trained_model):
        return {"used_model": str(used_model), "training_model": str(trained_model), "link": "same path"}
    if used_model.suffix.casefold() == ".net":
        same_hash = sha256(used_model)
        require(same_hash == sha256(trained_model), "Baseline inference model differs from baseline training model")
        return {"used_model": str(used_model), "training_model": str(trained_model),
                "link": "identical SHA256 despite differing artifact paths", "sha256": same_hash}
    exported = reference(report.get("artifacts", {}).get("predictor"), report_path.parent)
    require(path_key(used_model) == path_key(exported), "Baseline predictor is not linked to its training report")
    return {"used_model": str(used_model), "training_model": str(trained_model), "link": "training predictor artifact"}


def runtime_scores(run, baseline, models=None):
    directory, data = run
    groups = data.get("groups")
    require(isinstance(groups, list), "Runtime groups are missing")
    require(data.get("groups_completed") == data.get("groups_expected") == len(groups),
            "Runtime group completion totals disagree")
    selected_models = {round(item["angle"], 6): item for item in models} if models is not None else None
    scores, seen_groups = {}, set()
    for group in groups:
        require(group.get("status") == "complete", "Runtime has an incomplete group")
        group_key = group["volume_id"], integer(group["photons"], "photons")
        require(group_key not in seen_groups, "Duplicate runtime volume/photon group")
        seen_groups.add(group_key)
        report_path = reference(group.get("run_report"), directory)
        report = read_json(report_path)
        require(report.get("status") == "complete" and report.get("volume_id") == group_key[0] and
                report.get("photons") == group_key[1], "Runtime report refers to another group or is incomplete")
        group_views = {integer(view["view_index"], "view_index") for view in group["views"]}
        require(len(group_views) == len(group["views"]), "Runtime manifest has duplicate view indices")
        report_views = set()
        for view in report["views"]:
            key = group_key + (integer(view["view_index"], "view_index"),)
            require(key in baseline["samples"] and key not in scores, f"Unknown/duplicate runtime view: {key}")
            report_views.add(key[2])
            sample = baseline["samples"][key]
            require(same_angle(view["gantry_angle_deg"], sample["gantry_angle_deg"]), "Runtime view angle differs")
            require(path_key(reference(view.get("image"), report_path.parent)) ==
                    path_key(reference(sample["source_image"], baseline["path"].parent)),
                    "Runtime view uses a different AIE input image")
            if selected_models is not None:
                matches = [item for item in selected_models.values() if same_angle(item["angle"], view["gantry_angle_deg"])]
                require(len(matches) == 1, "Runtime view has no unique angle model")
                model = matches[0]
                require(same_angle(view.get("model_angle_deg"), model["angle"]) and
                        path_key(reference(view.get("model_path"), report_path.parent)) ==
                        path_key(reference(model["entry"].get("model_path"), directory / "training")),
                        "Runtime view used a different angle model")
            scores[key] = not sample["explicit_clean_volume"], finite(view.get("anomaly_score"), "anomaly_score")
        require(report_views == group_views, "Runtime report and manifest view indices differ")
    require(scores.keys() == baseline["samples"].keys(), "Runtime scores do not cover the same source acquisitions")
    test_scores = {key: value for key, value in scores.items() if key in baseline["test_keys"]}
    per_angle = {}
    for key, row in test_scores.items():
        angle = normalized_angle(baseline["samples"][key]["gantry_angle_deg"])
        per_angle.setdefault(angle, []).append(row)
    angle_statistics = [{"gantry_angle_deg": angle, **score_statistics(rows)}
                        for angle, rows in sorted(per_angle.items())]
    defined_aucs = [item["roc_auc"] for item in angle_statistics if item["roc_auc"] is not None]
    return {"run": str(directory), "test_images": len(test_scores),
            "statistics": score_statistics(list(test_scores.values())), "per_angle": angle_statistics,
            "per_angle_macro_roc_auc": fmean(defined_aucs) if defined_aucs else None,
            "per_angle_macro_defined_angles": len(defined_aucs),
            "per_angle_macro_definition": "Arithmetic mean of within-angle ROC AUCs where normal and anomaly samples both exist; cross-angle score ranks are not compared"}


def auc_comparison(baseline_scores, angle_scores):
    rows = []
    require(len(baseline_scores["per_angle"]) == len(angle_scores["per_angle"]), "AUC angle counts differ")
    for baseline in baseline_scores["per_angle"]:
        matches = [item for item in angle_scores["per_angle"]
                   if same_angle(item["gantry_angle_deg"], baseline["gantry_angle_deg"])]
        require(len(matches) == 1, "AUC angles do not match uniquely between model strategies")
        specific = matches[0]
        require(all(baseline[category]["count"] == specific[category]["count"] for category in ("normal", "anomaly")),
                "Within-angle AUC sample counts differ")
        before, after = baseline["roc_auc"], specific["roc_auc"]
        rows.append({"gantry_angle_deg": baseline["gantry_angle_deg"],
                     "normal_images": baseline["normal"]["count"], "anomaly_images": baseline["anomaly"]["count"],
                     "single_model_roc_auc": before, "angle_model_roc_auc": after,
                     "difference": after - before if before is not None and after is not None else None})
    return {
        "pooled_raw_score_roc_auc": {"single_model": baseline_scores["statistics"]["roc_auc"],
                                     "angle_models": angle_scores["statistics"]["roc_auc"]},
        "within_angle_macro_roc_auc": {"single_model": baseline_scores["per_angle_macro_roc_auc"],
                                       "angle_models": angle_scores["per_angle_macro_roc_auc"]},
        "macro_definition": baseline_scores["per_angle_macro_definition"],
        "per_angle": rows,
    }


def object_metrics(rows):
    rows = list(rows)
    total = {key: sum(integer(row[key], key) for row in rows) for key in ("eligible", "detected", "excluded")}
    require(total["detected"] <= total["eligible"], "Detected object count exceeds eligible objects")
    return {**total, "recall": ratio(total["detected"], total["eligible"])}


def mask_aggregate(groups, volume_ids=None):
    selected = [group for group in groups if volume_ids is None or group["volume_id"] in volume_ids]
    actual_ids = {group["volume_id"] for group in selected}
    require(volume_ids is None or actual_ids == volume_ids, "Analysis omits requested test volumes")
    return {
        "volume_count": len(actual_ids), "volume_ids": sorted(actual_ids), "group_count": len(selected),
        "view_count": sum(len(group["views"]) for group in selected),
        "metrics_2d": sum_metrics(group["metrics_2d"]["micro"] for group in selected),
        "metrics_3d": sum_metrics(group["metrics_3d"] for group in selected),
        "score_metrics_2d": sum_metrics(group["score_metrics_2d"] for group in selected),
        "score_metrics_3d": sum_metrics(group["score_metrics_3d"] for group in selected),
        "object_metrics_2d": object_metrics(view["object_metrics"] for group in selected for view in group["views"]),
        "object_metrics_3d": object_metrics(group["object_metrics_3d"] for group in selected),
    }


def analysis_comparison(path, baseline, expected_runs):
    path = Path(path).resolve()
    analysis = read_json(path)
    require(analysis.get("status") == "complete", "Analysis metrics are incomplete")
    mapped = {}
    for method in analysis["methods"]:
        name = method["name"]
        if name not in expected_runs:
            continue
        require(name not in mapped and method.get("implementation") == "method1_anomaly",
                "Ambiguous or unsupported analysis method")
        require(path_key(reference(method.get("directory"), path.parent)) == path_key(expected_runs[name][0]),
                f"Analysis method directory differs: {name}")
        keys, group_keys = set(), set()
        for group in method["groups"]:
            group_key = group["volume_id"], integer(group["photons"], "photons")
            require(group_key not in group_keys, "Duplicate analysis volume/photon group")
            group_keys.add(group_key)
            for view in group["views"]:
                key = group_key + (integer(view["view_index"], "view_index"),)
                require(key not in keys, "Duplicate analysis view")
                keys.add(key)
            for group_field, view_field in (("metrics_2d", "metrics"), ("score_metrics_2d", "score_metrics")):
                total = sum_metrics(view[view_field] for view in group["views"])
                published = group[group_field]["micro"] if group_field == "metrics_2d" else group[group_field]
                require(all(total[key] == published[key] for key in COUNTS), "Analysis group/view counts disagree")
        require(keys == baseline["samples"].keys(), "Analysis does not cover the same original acquisitions")
        overall = mask_aggregate(method["groups"])
        for field in ("metrics_2d", "metrics_3d", "score_metrics_2d", "score_metrics_3d"):
            published = method[field]["micro"] if field in {"metrics_2d", "metrics_3d"} else method[field]
            require(all(overall[field][key] == published[key] for key in COUNTS), "Analysis published totals disagree")
        test_volumes = {volume for volume, split in baseline["memberships"].items() if split == "test"}
        heldout = mask_aggregate(method["groups"], test_volumes)
        require(heldout["view_count"] == len(baseline["test_keys"]), "Analysis test volume/view totals disagree")
        mapped[name] = {"directory": str(expected_runs[name][0]), "evaluation_scope": method.get("evaluation_scope"),
                        "all_source_acquisitions": overall, "test_volumes": heldout}
    require(mapped.keys() == expected_runs.keys(), "Analysis must include single_model and angle_models")
    return {"metrics": str(path), "ground_truth_2d": analysis.get("ground_truth_2d"),
            "ground_truth_3d": analysis.get("ground_truth_3d"),
            "object_recall_convention": analysis.get("object_recall_convention"),
            "score_metrics_convention": analysis.get("score_metrics_convention"),
            "secondary_score_threshold": analysis.get("score_threshold"), "methods": mapped}


def settings(run):
    directory, dataset = run
    path = reference(dataset.get("configuration"), directory)
    config = read_json(path)
    fields = ("execution_mode", "model_grouping", "neuro_device", "rigel_device", "rigel_gpu", "input_channels",
              "input_min", "input_max", "volume_threshold", "anomaly_score_max", "weight_cam_by_score", "training")
    return {"configuration": str(path), **{field: config[field] for field in fields if field in config}}


def compare(angle_run_path, analysis_path, baseline_run_path, baseline_training_path):
    baseline = training_dataset(baseline_training_path)
    baseline_run, angle_run = load_run(baseline_run_path), load_run(angle_run_path)
    require(angle_run[1].get("model_grouping") == "gantry_angle", "Run is not grouped by gantry angle")
    for field in ("source_data_generation_directory", "source_preprocessing_directory"):
        require(path_key(reference(baseline_run[1].get(field), baseline_run[0])) ==
                path_key(reference(angle_run[1].get(field), angle_run[0])), f"Run source provenance differs: {field}")
    manifest_path = angle_run[0] / "training" / "angle_models.json"
    manifest, angle_models = inspect_angle_datasets(manifest_path, baseline)
    baseline_predictions, baseline_engine = engine_classification(baseline, baseline["path"].parent / "training.json")
    pooled, per_angle = {}, []
    for model in angle_models:
        entry, training = model["entry"], model["training"]
        model_path = reference(entry.get("model_path"), manifest_path.parent)
        require(model_path.is_file() and model_path.stat().st_size > 0, "An angle predictor file is missing or empty")
        report_path = reference(entry.get("training_report"), manifest_path.parent)
        predictions, engine = engine_classification(training, report_path)
        report = read_json(report_path)
        require(path_key(reference(report.get("artifacts", {}).get("predictor"), report_path.parent)) ==
                path_key(model_path), "An angle model is not linked to its training predictor")
        require(not (pooled.keys() & predictions.keys()), "Duplicate engine test acquisitions across angle models")
        pooled.update(predictions)
        per_angle.append({"gantry_angle_deg": model["angle"], "model_path": str(model_path),
                          "training": training_metadata(training), "engine": engine})
    require(pooled.keys() == baseline_predictions.keys() == baseline["test_keys"],
            "Baseline and angle-model engines did not predict exactly the same test acquisitions")
    analysis = analysis_comparison(analysis_path, baseline, {"single_model": baseline_run, "angle_models": angle_run})
    require(path_key(reference(read_json(analysis_path).get("source_data_generation_directory"), Path(analysis_path).parent)) ==
            path_key(reference(baseline_run[1].get("source_data_generation_directory"), baseline_run[0])),
            "Analysis refers to a different source capture")
    baseline_scores = runtime_scores(baseline_run, baseline)
    angle_scores = runtime_scores(angle_run, baseline, angle_models)
    return {
        "schema_version": 1, "generated_at": datetime.now(timezone.utc).isoformat(),
        "comparison": "Single ANC model versus one ANC model per gantry angle",
        "positive_class": "Anomaly", "undefined_metrics": None,
        "aggregation": "Confusion counts are pooled before metric calculation; per-model metrics are not averaged",
        "all_source_scope": "Contains training/validation images and is not an independent test",
        "test_scope": "Identical independently held-out volumes and exact acquisition keys for both model strategies",
        "score_auc_limitation": "Angle-model pooled ROC AUC uses raw scores from independently trained models; cross-model calibration is not assumed. Per-angle AUC is also provided.",
        "verification": {"same_whole_volume_splits": True, "independent_volume_holdout": True,
                         "same_source_acquisition_keys": True, "source_acquisition_count": len(baseline["samples"]),
                         "same_test_acquisition_keys": True, "test_acquisition_count": len(baseline["test_keys"]),
                         "test_volume_count": sum(split == "test" for split in baseline["memberships"].values()),
                         "angle_model_count": len(angle_models), "baseline_model_link": validate_baseline_model(baseline_run, baseline)},
        "baseline": {"run": str(baseline_run[0]), "training": training_metadata(baseline),
                     "settings": settings(baseline_run), "engine_classification": baseline_engine,
                     "runtime_anomaly_scores": baseline_scores},
        "angle_models": {"run": str(angle_run[0]), "manifest": str(manifest_path),
                         "training_manifest_status": manifest["status"], "settings": settings(angle_run),
                         "pooled_engine_classification": classification_metrics(pooled), "per_angle": per_angle,
                         "runtime_anomaly_scores": angle_scores},
        "runtime_auc_comparison": auc_comparison(baseline_scores, angle_scores), "analysis": analysis,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--angle-run", required=True, type=Path)
    parser.add_argument("--analysis", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--baseline-run", type=Path, default=DEFAULT_BASELINE_RUN)
    parser.add_argument("--baseline-training", type=Path, default=DEFAULT_BASELINE_TRAINING)
    args = parser.parse_args()
    result = compare(args.angle_run, args.analysis, args.baseline_run, args.baseline_training)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8", newline="\n") as handle:
        json.dump(result, handle, ensure_ascii=False, indent=2, allow_nan=False)
        handle.write("\n")
    print(args.output.resolve())
    for name, data in (("single_model", result["baseline"]["engine_classification"]["metrics"]),
                       ("angle_models", result["angle_models"]["pooled_engine_classification"])):
        print(f"{name}: anomaly-positive classification {json.dumps(data, allow_nan=False)}")


if __name__ == "__main__":
    main()
