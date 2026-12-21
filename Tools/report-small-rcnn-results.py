"""Report fixed small-object M3/M4 results; never infer, calibrate or train."""
from __future__ import annotations

import argparse
import datetime
import hashlib
import json
import math
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]


def read(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def asset(path):
    path = Path(path).resolve()
    return {"path": path.as_posix(), "sha256": sha(path)}


def score(value):
    if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) or not 0 <= value <= 1:
        raise ValueError("Scores must be finite values in [0,1]")
    return float(value)


def counts(tp, fp, fn):
    values = (tp, fp, fn)
    if any(isinstance(v, bool) or not isinstance(v, int) or v < 0 for v in values):
        raise ValueError("Instance counts must be nonnegative integers")
    return {"tp": tp, "fp": fp, "fn": fn,
            "precision": tp/(tp+fp) if tp+fp else 0.,
            "recall": tp/(tp+fn) if tp+fn else 0.,
            "f1": 2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.}


def center_metrics(value):
    result = counts(value["tp"], value["fp"], value["fn"])
    for key in ("precision", "recall", "f1"):
        if not math.isclose(score(value[key]), result[key], abs_tol=1e-12):
            raise ValueError(f"Center {key} disagrees with instance counts")
    return result


def native_metrics(value):
    if value.get("status") != "complete" or value["volume_count"] != 20 or value["view_count"] != 360:
        raise ValueError("Native comparison requires completed common TEST20 / 360 views")
    return {"contour_iou07_f1": score(value["strict_contour_iou07"]["f1"]),
            "bbox_iou05_f1": score(value["additional_bbox_iou05"]["f1"]),
            "pixel_dice": score(value["native_union_pixels"]["dice"]),
            "volume_balanced_accuracy": score(value["volume_presence"]["balanced_accuracy"]),
            "strict_counts": {key: value["strict_contour_iou07"][key] for key in ("tp", "fp", "fn")},
            "bbox_counts": {key: value["additional_bbox_iou05"][key] for key in ("tp", "fp", "fn")}}


def size_metrics(buckets, baseline=False):
    result = {}
    for diameter in (2, 4, 6):
        key = str(diameter) if baseline else str(float(diameter))
        item = buckets[key]
        truth = item["truth_instances"] if baseline else item["truth"]
        hit = item["tp"] if baseline else item["matched"]
        if isinstance(truth, bool) or isinstance(hit, bool) or not isinstance(truth, int) or not isinstance(hit, int) or not 0 <= hit <= truth:
            raise ValueError("Size hits must be integer counts within original GT totals")
        result[str(diameter)] = {"truth": truth, "hits": hit, "misses": truth-hit,
                                 "recall": hit/truth if truth else 0.}
    return result


def method_row(method, selection, result, baseline, baseline_native):
    if selection.get("status") != "frozen_before_test" or selection["method"] != method:
        raise ValueError("A correctly labelled frozen selection is required")
    if result.get("status") != "complete" or baseline.get("status") != "complete":
        raise ValueError("Both fixed TEST reports must be complete")
    if (selection.get("test_used_for_selection") is not False
            or result.get("test_used_for_selection") is not False
            or result.get("unseen_test_claim") is not False):
        raise ValueError("The report must retain the known posthoc cohort disclosure")
    if selection["protocol_sha256"] != result["protocol_sha256"] or selection["protocol_sha256"] != baseline_native["protocol_sha256"]:
        raise ValueError("Baseline and improved methods use different protocols")
    old_ids = sorted(baseline["test_volume_ids"])
    new_ids = sorted(row["volume_id"] for row in result["volumes"])
    if len(old_ids) != 20 or old_ids != new_ids or len(set(new_ids)) != 20:
        raise ValueError("Baseline and improved TEST volume identities differ")
    old = baseline["physical_center_inside_original_ellipsoid"]
    before = {"center": center_metrics(old["metrics"]),
              "by_diameter_mm": size_metrics(old["size_buckets"], True),
              "normal_volume_fp": old["false_positives_on_normal_volumes"],
              "native": native_metrics(baseline_native)}
    after = {"center": center_metrics(result["physical_center"]),
             "by_diameter_mm": size_metrics(result["physical_center"]["by_diameter_mm"]),
             "normal_volume_fp": result["physical_center"]["normal_volume_fp"],
             "native": native_metrics(result["native2d"])}
    for stage in (before, after):
        if sum(v["truth"] for v in stage["by_diameter_mm"].values()) != stage["center"]["tp"]+stage["center"]["fn"]:
            raise ValueError("Physical center counts and size totals disagree")
        if sum(v["hits"] for v in stage["by_diameter_mm"].values()) != stage["center"]["tp"]:
            raise ValueError("Size hit counts disagree with one-to-one center matches")
    if {k: v["truth"] for k, v in before["by_diameter_mm"].items()} != {k: v["truth"] for k, v in after["by_diameter_mm"].items()}:
        raise ValueError("Original GT size denominators changed")
    return {"method": method, "representation": "projected 3D boxes" if method == 3 else "learned fine ROI masks",
            "selected_source_epoch": selection["selected_epoch"], "small_threshold": selection["small_threshold"],
            "mask_threshold": selection["mask_threshold"], "before": before, "after": after,
            "delta": {"center_precision": after["center"]["precision"]-before["center"]["precision"],
                      "center_recall": after["center"]["recall"]-before["center"]["recall"],
                      "center_f1": after["center"]["f1"]-before["center"]["f1"],
                      **{key: after["native"][key]-before["native"][key] for key in ("contour_iou07_f1", "bbox_iou05_f1", "pixel_dice")}},
            "larger_object_center_hits_preserved": all(after["by_diameter_mm"][key]["hits"] >= before["by_diameter_mm"][key]["hits"] for key in ("4", "6")),
            "test_volume_ids": new_ids}


def training_trace(history, selected_epoch):
    if history.get("status") != "complete" or not isinstance(selected_epoch, int):
        raise ValueError("A completed source training trace and frozen selected epoch are required")
    rows = history["epochs"]
    epochs = [row["epoch"] for row in rows]
    if selected_epoch not in epochs or epochs != sorted(set(epochs)):
        raise ValueError("Frozen epoch missing or duplicate/unordered training epochs")
    output = {"epochs": epochs, "selected_epoch": selected_epoch,
              "source": "Method 4 shared raw-head training; Method 3 uses identical classifier/regressor weights",
              "validation_curve_scope": "Recorded validation epochs only, with validation-only threshold calibration; final frozen native-review operating point is reported separately"}
    for key in ("classification", "regression", "mask"):
        values = [float(row["training"][key]) for row in rows]
        if not all(math.isfinite(v) and v >= 0 for v in values):
            raise ValueError("Training losses must be finite and nonnegative")
        output[key] = values
    validation_rows = [row for row in rows if "validation" in row]
    output["validation_epochs"] = [row["epoch"] for row in validation_rows]
    local = [(row["validation"].get("selected") or row["validation"]["diagnostic_best"])["metrics"] for row in validation_rows]
    output["validation_2mm_recall"] = [score(v["recall_2mm"]) for v in local]
    output["validation_center_precision"] = [score(v["physical_center"]["precision"]) for v in local]
    output["validation_center_f1"] = [score(v["physical_center"]["f1"]) for v in local]
    return output


def verify_transfer(head3, head4):
    import torch
    provenance = head3.get("transfer_provenance", {})
    if provenance.get("source_method") != 4 or provenance.get("source_epoch") != head4["epoch"] or head3["epoch"] != head4["epoch"]:
        raise ValueError("Method 3 transfer provenance differs from selected Method 4 source")
    if any(key.startswith("mask_network.") for key in head3["state_dict"]):
        raise ValueError("Method 3 transfer must omit the mask module")
    shared = {key: value for key, value in head4["state_dict"].items() if not key.startswith("mask_network.")}
    if set(shared) != set(head3["state_dict"]) or any(not torch.equal(value, head3["state_dict"][key]) for key, value in shared.items()):
        raise ValueError("Transferred classifier/regressor tensors are not identical")
    return {"verified_identical_shared_state": True, "source_epoch": head4["epoch"],
            "shared_state_tensor_count": len(shared), "method3_mask_module_present": False,
            "operation": provenance["operation"], "source_checkpoint_sha256": provenance["source_checkpoint_sha256"]}


def native_size_summary(evaluation, annotations):
    """Attribute saved, unchanged native matches to original GT diameters.

    This fixed acquisition has every labelled object visible in each view.
    Reject any visibility difference rather than invent an FN denominator.
    No prediction, mask, match, threshold or model is recomputed here.
    """
    output = {}
    for label, key in (("contour_iou07", "strict_contour_iou07"), ("bbox_iou05", "additional_bbox_iou05")):
        buckets = {str(size): {"truth": 0, "hits": 0} for size in (2, 4, 6)}
        for row in evaluation["views"]:
            defects, metrics = annotations[row["volume_id"]], row[key]
            if metrics["truth_instances"] != len(defects):
                raise ValueError("GT visibility differs; explicit visible GT IDs would be required")
            matched = {item["truth_index"] for item in metrics["matches"]}
            if len(matched) != metrics["tp"] or any(index < 0 or index >= len(defects) for index in matched):
                raise ValueError("Stored matches are not valid one-to-one original GT indices")
            for index, defect in enumerate(defects):
                diameter = float(defect["diameter_mm"]) if defect["shape"] == "sphere" else max(defect["axis_diameters_mm"])
                item = buckets[f"{diameter:g}"]
                item["truth"] += 1
                item["hits"] += int(index in matched)
        for value in buckets.values():
            value["misses"] = value["truth"]-value["hits"]
            value["recall"] = value["hits"]/value["truth"] if value["truth"] else 0.
        if sum(v["hits"] for v in buckets.values()) != evaluation[key]["tp"] or sum(v["misses"] for v in buckets.values()) != evaluation[key]["fn"]:
            raise ValueError("Native size counts disagree with stored aggregate matches")
        output[label] = buckets
    return output


def load_inputs(directory, baseline_directory):
    import torch
    summary_path = baseline_directory/"common_2d_final/summary.json"
    common = read(summary_path)
    rows, inputs, heads, selections = [], [asset(summary_path)], {}, {}
    for method in (3, 4):
        folder = directory/f"method{method}_final"
        selection_path, result_path = folder/"frozen_selection.json", folder/"test_evaluation.json"
        baseline_path = baseline_directory/f"method{method}_final/test_size_and_center_diagnostics.json"
        selection, result, baseline = read(selection_path), read(result_path), read(baseline_path)
        receipt = read(folder/"freeze_receipt.json")
        if sha(selection_path) != receipt["selection_sha256"] or result["frozen_selection_sha256"] != sha(selection_path):
            raise ValueError("Frozen selection SHA changed")
        if sha(selection["head_checkpoint"]["path"]) != selection["head_checkpoint"]["sha256"]:
            raise ValueError("Frozen head checkpoint SHA changed")
        if sha(selection["base_profile"]["path"]) != selection["base_profile"]["sha256"] or baseline["frozen_selection_sha256"] != selection["base_profile"]["sha256"]:
            raise ValueError("Baseline frozen profile differs")
        if result["native2d"]["frozen_selection_sha256"] != sha(selection_path):
            raise ValueError("Native metric selection identity differs")
        manifest_path = Path(result["export_manifest"])
        manifest = read(manifest_path)
        if (manifest.get("status") != "complete" or manifest.get("partition") != "test"
                or manifest.get("inference_gt_annotations_opened") is not False
                or manifest.get("training_or_calibration_performed") is not False
                or manifest.get("groups_completed") != 20
                or manifest.get("frozen_selection_sha256") != sha(selection_path)):
            raise ValueError("Expected complete prediction-only fixed TEST export")
        row = method_row(method, selection, result, baseline, common["methods"][f"method{method}"])
        annotations = {}
        for item in baseline["source_assets"]:
            path = Path(item["path"])
            if path.name == "defects.json":
                if sha(path) != item["sha256"]:
                    raise ValueError("Original source GT changed after baseline diagnostics")
                annotations[path.parent.name] = read(path)["defects"]
                inputs.append(asset(path))
        if set(annotations) != set(row["test_volume_ids"]):
            raise ValueError("Original TEST annotations missing from baseline provenance")
        evaluation_path = folder/"native2d/evaluation.json"
        evaluation = read(evaluation_path)
        if evaluation["frozen_selection_sha256"] != result["frozen_selection_sha256"]:
            raise ValueError("Stored native matches refer to another frozen selection")
        row["after"]["native_by_diameter_mm"] = native_size_summary(evaluation, annotations)
        row["before"]["native_by_diameter_mm"] = {
            label: {size: {"truth": value["truth_instances"], "hits": value["tp"], "misses": value["fn"], "recall": value["recall"]}
                    for size, value in baseline["native_2d"][old_label]["size_buckets"].items()}
            for label, old_label in (("contour_iou07", "strict_contour_iou_0_7"), ("bbox_iou05", "bbox_iou_0_5"))}
        for label in ("contour_iou07", "bbox_iou05"):
            for size in ("2", "4", "6"):
                if row["before"]["native_by_diameter_mm"][label][size]["truth"] != row["after"]["native_by_diameter_mm"][label][size]["truth"]:
                    raise ValueError("Native original-GT size denominators changed")
        rows.append(row)
        selections[method] = selection
        heads[method] = torch.load(selection["head_checkpoint"]["path"], map_location="cpu", weights_only=True)
        inputs.extend(asset(p) for p in (selection_path, result_path, baseline_path, manifest_path, evaluation_path, Path(selection["head_checkpoint"]["path"])))
    if rows[0]["test_volume_ids"] != rows[1]["test_volume_ids"] or selections[3]["protocol_sha256"] != selections[4]["protocol_sha256"]:
        raise ValueError("Method 3/4 cohorts or protocols differ")
    transfer = verify_transfer(heads[3], heads[4])
    if transfer["source_checkpoint_sha256"] != selections[4]["head_checkpoint"]["sha256"]:
        raise ValueError("Method 3 transferred from a different checkpoint")
    history_path = directory/"method4_head_v1/history.json"
    trace = training_trace(read(history_path), selections[4]["selected_epoch"])
    inputs.append(asset(history_path))
    validation = {}
    for method in (3, 4):
        selected = selections[method]["validation_selection"]
        validation[str(method)] = {"recall_2mm": score(selected["recall_2mm"]),
                                   "center": center_metrics(selected["center_metrics"]),
                                   "volume_balanced_accuracy": score(selected["volumeBA"]),
                                   "selected_epoch": selections[method]["selected_epoch"],
                                   "small_threshold": selections[method]["small_threshold"]}
    verification_path = directory/"application_verification.json"
    verification = read(verification_path)
    if (verification.get("status") != "passed" or len(verification["results"]) != 4
            or any(v.get("accepted_predictions_bit_identical") is not True or v.get("inference_gt_annotations_opened") is not False for v in verification["results"])
            or sum(v["native_views"] for v in verification["results"]) != 72):
        raise ValueError("Unified application parity verification is incomplete")
    inputs.append(asset(verification_path))
    return {"status": "complete", "schema": "frozen_small_rcnn_report_v1",
            "generated_at": datetime.datetime.now(datetime.timezone.utc).isoformat(),
            "scope": "Fixed common TEST20, 360 native views, 52 original physical defects; no result-based tuning",
            "posthoc_disclosure": "TRAIN60 learned weights; VALIDATION20 selected profiles; TEST20 was previously examined in earlier development and is a known posthoc cohort, not a new blind sample",
            "center_criterion": "Predicted 3D center inside ORIGINAL analytic GT ellipsoid (quadric<=1), one-to-one matching; not an IoU substitute",
            "benchmark_criteria": {"bbox": "native projected instance bbox IoU>=0.5", "contour": "native instance contour IoU>=0.7", "dice": "native union foreground pixel Dice"},
            "protocol_sha256": selections[3]["protocol_sha256"], "methods": rows,
            "frozen_validation": validation, "transfer": transfer, "training": trace,
            "baseline_path_retrained_or_recalibrated": False,
            "inference_labels_read": False, "report_only_no_inference_or_selection": True,
            "test_annotations_read_for_saved_match_size_reporting_only": True,
            "application_verification": verification,
            "source_assets": inputs+[asset(__file__)]}


def save_figure(fig, output, stem):
    paths = []
    for suffix in ("png", "svg"):
        path = output/f"{stem}.{suffix}"
        fig.savefig(path, dpi=175, bbox_inches="tight", facecolor="white")
        paths.append(path.resolve().as_posix())
    return paths


def figures(report, output):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.rcParams.update({"font.family": "DejaVu Sans", "font.size": 10,
                         "axes.spines.top": False, "axes.spines.right": False})
    colors = ("#8995a7", "#008c8c")
    rows = report["methods"]
    fig, axes = plt.subplots(1, 2, figsize=(12, 4.8))
    x = np.arange(4)
    labels = ["M3 base", "M3 + small", "M4 base", "M4 + small"]
    stages = [stage for row in rows for stage in (row["before"], row["after"])]
    values = [v["by_diameter_mm"]["2"]["recall"] for v in stages]
    bars = axes[0].bar(x, values, color=[colors[0], colors[1]]*2, width=.65)
    for bar, stage in zip(bars, stages):
        item = stage["by_diameter_mm"]["2"]
        axes[0].text(bar.get_x()+bar.get_width()/2, bar.get_height()+.025,
                     f'{item["hits"]}/{item["truth"]}', ha="center", fontweight="bold")
    axes[0].set(xticks=x, xticklabels=labels, ylim=(0, 1.08), ylabel="Original-ellipsoid center recall",
                title="2 mm defects: one-to-one 3D center hits")
    for index, key in enumerate(("precision", "recall", "f1")):
        axes[1].plot(x, [v["center"][key] for v in stages], marker=("o", "s", "D")[index],
                     label=f'Center {key.upper() if key == "f1" else key}', linewidth=2)
    axes[1].set(xticks=x, xticklabels=labels, ylim=(.45, 1.02), ylabel="Score",
                title="All 52 physical defects: center metrics")
    axes[1].legend(frameon=False, loc="lower right")
    for axis in axes:
        axis.grid(axis="y", alpha=.2)
    fig.suptitle("Learned small-object extension: fixed known TEST20", fontsize=15, fontweight="bold")
    fig.text(.5, -.01, "Center matches measure localization; original bbox/contour IoU benchmarks remain separate.", ha="center", color="#465267")
    fig.tight_layout(rect=(0, .04, 1, .93))
    paths = {"center_comparison": save_figure(fig, output, "small_center_comparison")}
    plt.close(fig)
    fig, axes = plt.subplots(1, 3, figsize=(13, 4.7))
    for axis, key, title in zip(axes, ("bbox_iou05_f1", "contour_iou07_f1", "pixel_dice"),
                                 ("Native bbox IoU 0.5 F1", "Native contour IoU 0.7 F1", "Native foreground pixel Dice")):
        for offset, stage_name in enumerate(("before", "after")):
            xx = np.arange(2)+(offset-.5)*.32
            yy = [row[stage_name]["native"][key] for row in rows]
            bars = axis.bar(xx, yy, width=.30, color=colors[offset], label=("Base", "+ learned small")[offset])
            for bar, value in zip(bars, yy):
                axis.text(bar.get_x()+bar.get_width()/2, value+.02, f"{value:.3f}", ha="center", fontsize=9)
        axis.set(xticks=np.arange(2), xticklabels=("Method 3", "Method 4"), ylim=(0, 1.06), title=title)
        axis.grid(axis="y", alpha=.2)
    axes[0].legend(frameon=False, loc="upper left")
    fig.suptitle("Original native benchmarks: same 20 volumes / 360 views", fontsize=15, fontweight="bold")
    fig.text(.5, -.01, "M3 projects boxes; strict contour IoU penalizes this representation. M4 contour F1 declines despite higher center recall and Dice.", ha="center", color="#465267")
    fig.tight_layout(rect=(0, .04, 1, .93))
    paths["native_comparison"] = save_figure(fig, output, "small_native_comparison")
    plt.close(fig)
    trace = report["training"]
    epochs, selected = trace["epochs"], trace["selected_epoch"]
    fig, axes = plt.subplots(2, 2, figsize=(12, 8))
    for axis, key, title in zip(axes.flat, ("classification", "regression", "mask"),
                                 ("TRAIN classification loss", "TRAIN box-regression loss", "TRAIN mask loss (Method 4)")):
        axis.plot(epochs, trace[key], color="#008c8c", linewidth=2)
        axis.set(title=title, xlabel="Source training epoch", ylabel="Loss")
        if key == "classification":
            axis.set_yscale("log")
    axis = axes[1, 1]
    for key, label in (("validation_2mm_recall", "VAL 2 mm center recall"),
                       ("validation_center_precision", "VAL all-size center precision"),
                       ("validation_center_f1", "VAL all-size center F1")):
        axis.plot(trace["validation_epochs"], trace[key], label=label, linewidth=1.6)
    axis.set(title="Recorded validation-only calibration", xlabel="Source training epoch", ylabel="Score", ylim=(0, 1.03))
    axis.legend(frameon=False, fontsize=9, loc="lower right")
    for axis in axes.flat:
        axis.axvline(selected, color="#c05237", linestyle="--", linewidth=1.5, label="Frozen epoch")
        axis.grid(alpha=.18)
        axis.text(selected+.5, .96, f"Frozen e{selected}", transform=axis.get_xaxis_transform(),
                  color="#a3402c", va="top", fontsize=9)
    fig.suptitle(f"Shared small raw head: {len(epochs)} epochs trained, epoch {selected} deployed", fontsize=15, fontweight="bold")
    fig.text(.5, .01, "M3 receives identical M4-source classifier/regressor tensors; its mask module is omitted. No separate M3 trial curve is shown.", ha="center", color="#465267", fontsize=10)
    fig.tight_layout(rect=(0, .05, 1, .94))
    paths["training_curves"] = save_figure(fig, output, "small_training_curves")
    plt.close(fig)
    return paths


def markdown(report):
    rows = report["methods"]
    final_hits = [row["after"]["by_diameter_mm"]["2"] for row in rows]
    headline = "; ".join(f'M{row["method"]}: {item["hits"]}/{item["truth"]} ({item["recall"]:.1%})' for row, item in zip(rows, final_hits))
    remaining = "; ".join(f'M{row["method"]}: {item["misses"]}' for row, item in zip(rows, final_hits))
    lines = ["# Learned small-object extension: Methods 3 and 4", "",
             f'The frozen extensions detect original 2 mm defects on the fixed TEST20: **{headline}**. Remaining small-defect misses: {remaining}.', "",
             "A hit requires a predicted 3D center inside the **original analytic ellipsoid**, with one-to-one matching. This center diagnostic does not replace the original native bbox/contour IoU metrics.", "",
             "| Profile | 2 mm hits | 4 mm hits | 6 mm hits | Center P | Center R | Center F1 | All FP | Normal FP |",
             "|---|---:|---:|---:|---:|---:|---:|---:|---:|"]
    for row in rows:
        for key, name in (("before", "base"), ("after", "+ learned small")):
            value = row[key]
            hit = [f'{value["by_diameter_mm"][size]["hits"]}/{value["by_diameter_mm"][size]["truth"]}' for size in ("2", "4", "6")]
            center = value["center"]
            lines.append(f'| M{row["method"]} {name} | {" | ".join(hit)} | {center["precision"]:.4f} | {center["recall"]:.4f} | {center["f1"]:.4f} | {center["fp"]} | {value["normal_volume_fp"]} |')
    lines += ["", "All accepted base outputs are retained. Both extensions reach 22/22 4 mm and 12/12 6 mm center hits; no larger-object center-hit regression appears in this cohort.", "",
              "| Profile | Native bbox IoU 0.5 F1 | Native contour IoU 0.7 F1 | Native pixel Dice | Volume BA |",
              "|---|---:|---:|---:|---:|"]
    for row in rows:
        for key, name in (("before", "base"), ("after", "+ learned small")):
            value = row[key]["native"]
            lines.append(f'| M{row["method"]} {name} | {value["bbox_iou05_f1"]:.4f} | {value["contour_iou07_f1"]:.4f} | {value["pixel_dice"]:.4f} | {value["volume_balanced_accuracy"]:.4f} |')
    lines += ["", "Method 4 improves center recall and pixel Dice, while strict contour F1 and bbox F1 decrease. These are measured tradeoffs, so this extension is not an across-the-board replacement for the previous profile. Method 3 still projects boxes; its contour IoU 0.7 result is limited by that representation.", "",
              "Native per-view recall below uses the saved original matches, attributed to GT size afterward. Fractions are **base → extension**; they count 18 views per physical object and are distinct from the physical-center hits above.", "",
              "| Method / native criterion | 2 mm TP / GT | 4 mm TP / GT | 6 mm TP / GT |",
              "|---|---:|---:|---:|"]
    for row in rows:
        for key, label in (("bbox_iou05", "bbox IoU 0.5"), ("contour_iou07", "contour IoU 0.7")):
            values = []
            for size in ("2", "4", "6"):
                before, after = (row[stage]["native_by_diameter_mm"][key][size] for stage in ("before", "after"))
                values.append(f'{before["hits"]}/{before["truth"]} → {after["hits"]}/{after["truth"]}')
            lines.append(f'| M{row["method"]} {label} | {" | ".join(values)} |')
    lines += ["",
              "![Original-ellipsoid center comparison]("+report["figures"]["center_comparison"][0]+")", "",
              "![Original native benchmarks]("+report["figures"]["native_comparison"][0]+")", "",
              "The small raw head uses TRAIN normal-reference mean/variance/max evidence, learned classification/regression, and a learned fine ROI mask for M4. The existing base detector is frozen. Final M3 receives **identical M4 epoch-6 classifier/regressor tensors**, with the mask module omitted; M4 deploys the same source epoch plus its learned mask. The shared source ran 50 epochs; later lower training loss did not change the frozen selection.", "",
              "| Frozen validation profile | Source epoch | 2 mm center recall | All-size center precision | Center F1 | Small threshold |",
              "|---|---:|---:|---:|---:|---:|"]
    for method in (3, 4):
        value = report["frozen_validation"][str(method)]
        lines.append(f'| M{method} | {value["selected_epoch"]} | {value["recall_2mm"]:.4f} | {value["center"]["precision"]:.4f} | {value["center"]["f1"]:.4f} | {value["small_threshold"]:.9f} |')
    lines += ["", "The validation curves below use only recorded validation epochs and their validation-only calibration; missing epochs have no invented observations. The final frozen native-review operating points are in the table above. These are not TEST curves.", "",
              "![Shared source training and validation traces]("+report["figures"]["training_curves"][0]+")", "",
              "TRAIN60 fits weights and reference statistics; VALIDATION20 selects the checkpoint and operating point. The same 20 TEST volumes were examined in earlier development, so these are **known posthoc-cohort results, not a new blind test**. Profiles were frozen before this evaluation; no TEST-based retuning was performed. The original GT, size denominators, IoU criteria and native image domain remain unchanged.", "",
              "Prediction and evaluation remain separate: inference consumes images, calibration/reference and proposal geometry; GT is read only afterward to measure the saved predictions. SHA-linked selections, checkpoints, source reports and identical transferred tensors are recorded in [the JSON report]("+report["json_path"]+").", "",
              "Both extensions are registered in the unified launcher: `python Tools/run-improved-method.py --method N --output NEW_DIR` (N = 3 or 4). The route is `Tools/apply-small-rcnn.py`; default partition is labelled TEST. Reapplication to one normal and one defect volume per method reproduced all four saved predictions and 72 native views bit-for-bit, with no GT annotation reads.", ""]
    return "\n".join(lines)


def build(directory, baseline_directory, output=None):
    directory, baseline_directory = Path(directory).resolve(), Path(baseline_directory).resolve()
    output = (directory/"reports") if output is None else Path(output).resolve()
    report = load_inputs(directory, baseline_directory)
    output.mkdir(parents=True, exist_ok=True)
    report["figures"] = figures(report, output)
    json_path, md_path = output/"small_rcnn_results.json", output/"small_rcnn_results.md"
    report["json_path"] = json_path.as_posix()
    report["markdown_path"] = md_path.as_posix()
    md_path.write_text(markdown(report), encoding="utf-8")
    json_path.write_text(json.dumps(report, indent=2, allow_nan=False)+"\n", encoding="utf-8")
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--directory", type=Path, default=ROOT/"Data/output/small_defect_20261112")
    parser.add_argument("--baseline-directory", type=Path, default=ROOT/"Data/output/development_20261112")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    report = build(args.directory, args.baseline_directory, args.output)
    print(report["markdown_path"])


if __name__ == "__main__":
    main()
