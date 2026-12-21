"""Measure and visualize all four frozen 60-degree grouped experiment exports."""
from __future__ import annotations

import argparse
import importlib.util
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "Tools"
BASELINE = ROOT / "Data/output/development_20261112"
BASELINE_SMALL = ROOT / "Data/output/small_defect_20261112"
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.dataset import read_json, resolve, write_json


def load_tool(name, filename):
    spec = importlib.util.spec_from_file_location(name, TOOLS / filename)
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


def asset(path, sha256):
    return {"path": str(Path(path).resolve()), "sha256": sha256(path)}


def center_metrics(method, exports, manifest_path, truth, center_matches):
    totals = dict(tp=0, fp=0, fn=0)
    size_counts = {size: dict(matched=0, truth=0) for size in (2, 4, 6)}
    per_volume = []
    normal_fp = 0
    for key, group in sorted(truth.items()):
        item = exports[key]
        if method <= 2:
            objects = read_json(resolve(manifest_path.parent, item["fitted_spheres"]))["objects"]
        else:
            instances = read_json(resolve(manifest_path.parent, item["instances"]))["instances"]
            objects = []
            for instance in instances:
                box = np.asarray(instance["box_world_mm"], dtype=np.float64)
                objects.append({"center_mm": (box[:3] + box[3:]) / 2})
        defects = group["defects"]
        match = center_matches(defects, objects)
        for metric in totals:
            totals[metric] += match[metric]
        matched = {entry["truth_index"] for entry in match["matches"]}
        for index, defect in enumerate(defects):
            diameter = float(defect["diameter_mm"])
            size_counts[diameter]["truth"] += 1
            size_counts[diameter]["matched"] += index in matched
        if not defects:
            normal_fp += match["fp"]
        per_volume.append({"volume_id": key[0], "photons": key[1], **match})
    tp, fp, fn = totals["tp"], totals["fp"], totals["fn"]
    return {**totals, "precision": tp / (tp + fp) if tp + fp else 0.0,
            "recall": tp / (tp + fn) if tp + fn else 0.0,
            "f1": 2 * tp / (2 * tp + fp + fn) if 2 * tp + fp + fn else 0.0,
            "by_diameter_mm": size_counts, "normal_volume_fp": normal_fp,
            "volumes": per_volume}


def summarize(native, center):
    counts = center["by_diameter_mm"][2]
    return {"two_mm_hits": counts["matched"], "two_mm_total": counts["truth"],
            "two_mm_center_recall": counts["matched"] / counts["truth"],
            "center_f1": center["f1"], "center_precision": center["precision"],
            "center_fp": center["fp"], "normal_volume_fp": center["normal_volume_fp"],
            "contour_f1": native["strict_contour_iou07"]["f1"],
            "bbox_f1": native["additional_bbox_iou05"]["f1"],
            "pixel_dice": native["native_union_pixels"]["dice"],
            "volume_balanced_accuracy": native["volume_presence"]["balanced_accuracy"]}


def phase_metrics(evaluation, native):
    phases = {phase: [] for phase in (0, 20, 40)}
    for view in evaluation["views"]:
        phase = round(float(view["gantry_angle_deg"]) % 60, 6)
        phases[phase].append(view)
    if any(len(rows) != 120 for rows in phases.values()):
        raise ValueError("Every angle group must contain six TEST views per volume")
    return {phase: {
        "views": len(rows),
        "contour_iou07": native.aggregate_evaluations(row["strict_contour_iou07"] for row in rows),
        "bbox_iou05": native.aggregate_evaluations(row["additional_bbox_iou05"] for row in rows),
        "native_union_pixels": native.sum_pixels(row["native_union_pixels"] for row in rows),
    } for phase, rows in phases.items()}


def figures(rows, output):
    metrics = (
        ("two_mm_center_recall", "2 mm center recall"),
        ("center_f1", "3D center F1"),
        ("contour_f1", "2D contour F1 · IoU ≥ 0.7"),
        ("bbox_f1", "2D box F1 · IoU ≥ 0.5"),
        ("pixel_dice", "2D foreground Dice"),
        ("volume_balanced_accuracy", "Volume balanced accuracy"),
    )
    figure, axes = plt.subplots(2, 3, figsize=(12, 6.6), layout="constrained")
    figure.suptitle("60° angle groups on the same TEST20", fontsize=16, fontweight="semibold")
    positions = np.arange(len(rows))
    for axis, (field, title) in zip(axes.flat, metrics):
        axis.bar(positions - .17, [row["baseline"][field] for row in rows], .32,
                 color="#abb8c5", label="Previous frozen")
        axis.bar(positions + .17, [row["grouped"][field] for row in rows], .32,
                 color="#167d74", label="60° groups")
        axis.set_title(title, loc="left", fontsize=11)
        axis.set_ylim(0, 1.05)
        axis.set_xticks(positions, [f"M{row['method']}" for row in rows])
        axis.spines[["top", "right"]].set_visible(False)
        axis.grid(axis="y", alpha=.19)
        axis.set_axisbelow(True)
    axes[0, 0].legend(frameon=False, fontsize=8, loc="upper left")
    figure.savefig(output / "test_metrics.png", dpi=175, facecolor="white")
    plt.close(figure)


def markdown(report):
    lines = [
        "# 60° 각도 그룹 재학습 결과",
        "",
        "공통 TEST 20개 볼륨의 18각도, 총 360장을 이전 동결 모델과 비교했습니다. "
        "체크포인트와 임계값은 검증 데이터로 선택했습니다. 이 TEST는 이전 개발에서 평가한 자료입니다.",
        "",
        "각도 그룹은 0°·20°·40°이며, 3D 투영과 역투영에는 각 영상의 실제 촬영 각도를 사용했습니다.",
        "",
        "| 방법 | 2mm 중심 검출 | 3D 중심 F1 | 중심 오검출 | 2D 윤곽 F1 | 2D 상자 F1 | 전경 Dice | 볼륨 BA |",
        "|---|---:|---:|---:|---:|---:|---:|---:|",
    ]
    fields = ("center_f1", "center_fp", "contour_f1", "bbox_f1", "pixel_dice",
              "volume_balanced_accuracy")
    for row in report["methods"]:
        before, after = row["baseline"], row["grouped"]
        cells = [f"M{row['method']}", f"{before['two_mm_hits']}/{before['two_mm_total']} → "
                 f"{after['two_mm_hits']}/{after['two_mm_total']}"]
        for field in fields:
            pattern = "d" if field == "center_fp" else ".3f"
            cells.append(f"{before[field]:{pattern}} → {after[field]:{pattern}}")
        lines.append("| " + " | ".join(cells) + " |")
    lines += [
        "",
        "각 셀은 이전 동결 모델 → 60° 그룹 재학습입니다. 중심 검출은 원래 정답 타원체 내부의 "
        "예측 중심을 일대일 매칭합니다. 2D 윤곽 IoU 기준은 0.7, 상자 IoU 기준은 0.5입니다.",
        "",
        "표의 M2는 각 실행의 기본 모드입니다. 2mm 민감도 모드는 SEG 후보 문턱 0.20을 쓰는 "
        "별도 설정입니다.",
    ]
    diagnostic = [f"M{row['method']}" for row in report["methods"] if row["research_diagnostic_only"]]
    if diagnostic:
        lines += ["", f"{', '.join(diagnostic)}는 기존 소형 결함 검증 기준에 미달하여 "
                  "동일 TEST 비교를 위한 실험 결과로 기록했습니다."]
    lines += [
        "",
        "![메소드별 공통 TEST 지표](test_metrics.png)",
        "",
        "[TEST 검출 갤러리](gallery/index.html) · [전체 집계 및 출처](test_comparison.json)",
    ]
    if "validation_gallery" in report:
        lines += ["", "[VALIDATION 검출 갤러리](validation-gallery/index.html)"]
    lines.append("")
    return "\n".join(lines)


def render_gallery(gallery, partition, protocol, registry, predictions):
    subprocess.run([sys.executable, str(TOOLS / "export-validation-gallery-truth.py"),
                    "--protocol", str(protocol), "--partition", partition,
                    "--output", str(gallery / "truth")], check=True)
    subprocess.run([sys.executable, str(TOOLS / "visualize-validation-methods.py"),
                    "--protocol", str(protocol), "--partition", partition,
                    "--registry", str(registry), "--angle-period", "60",
                    "--output", str(gallery), "--prediction-manifests",
                    *(str(path.resolve()) for path in predictions)], check=True)
    return gallery / "index.html"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--protocol", type=Path, default=BASELINE / "protocol.json")
    parser.add_argument("--predictions", nargs=4, type=Path, required=True, metavar="TEST_MANIFEST")
    parser.add_argument("--validation-predictions", nargs=4, type=Path, metavar="VALIDATION_MANIFEST")
    args = parser.parse_args()
    output = args.output.resolve()
    if output.exists() and any(output.iterdir()):
        raise ValueError("Select a new or empty report output directory")
    output.mkdir(parents=True, exist_ok=True)
    native = load_tool("angle_symmetry_common_native", "compare-improved-methods.py")
    center = load_tool("angle_symmetry_original_center", "apply-method2-localization.py")
    protocol, source, truth = native.load_test_groups(args.protocol)
    sha256 = native.sha256
    protocol_sha = sha256(args.protocol)
    registry = {"schema": "angle_symmetry_frozen_methods_v1", "recommended": {}, "methods": {}}
    report = {"status": "complete", "generated_at": datetime.now(timezone.utc).isoformat(),
              "partition": "test", "test_previously_examined": True, "angle_period": 60,
              "angle_groups": {str(phase): list(range(phase, 360, 60)) for phase in (0, 20, 40)},
              "protocol": asset(args.protocol, sha256), "volume_count": len(truth),
              "view_count": sum(len(group["views"]) for group in truth.values()), "methods": []}

    for method, path in enumerate(args.predictions, 1):
        path = path.resolve()
        key = f"method{method}"
        grouped, exports, selection = native.load_export(path, args.protocol, source, truth)
        selection_data = read_json(selection)
        declared_method = str(grouped["method"]).split("_", 1)[0]
        if (declared_method not in (str(method), key) or grouped.get("partition") != "test"
                or grouped.get("inference_gt_annotations_opened") is not False
                or selection_data.get("test_used_for_selection") is not False):
            raise ValueError(f"Method {method} requires a complete validation-selected TEST export")
        before_profile = (BASELINE / f"{key}_v{2 if method == 1 else 3}" if method <= 2
                          else BASELINE_SMALL / f"{key}_final")
        before_path = before_profile / "frozen_test_results/dataset.json"
        _, before_exports, before_selection = native.load_export(before_path, args.protocol, source, truth)
        before_native_path = (BASELINE / "common_2d_final" / key / "evaluation.json" if method <= 2
                              else before_profile / "native2d/evaluation.json")
        before_native = read_json(before_native_path)
        if (before_native["protocol_sha256"] != protocol_sha
                or before_native["source_manifest_sha256"] != sha256(before_path)):
            raise ValueError(f"Method {method} baseline metrics don't match the frozen predictions")
        after_native = native.evaluate_method(method, path, args.protocol, source, truth, output / key)
        before_center = center_metrics(method, before_exports, before_path, truth, center.center_matches)
        after_center = center_metrics(method, exports, path, truth, center.center_matches)
        write_json(output / key / "center_matching.json", {"baseline": before_center, "grouped": after_center})
        native_path = output / key / "evaluation.json"
        report["methods"].append({
            "method": method, "baseline": summarize(before_native, before_center),
            "grouped": summarize(after_native, after_center),
            "research_diagnostic_only": bool(selection_data.get("research_diagnostic_only")),
            "baseline_manifest": asset(before_path, sha256), "grouped_manifest": asset(path, sha256),
            "baseline_selection": asset(before_selection, sha256), "grouped_selection": asset(selection, sha256),
            "native_evaluation": asset(native_path, sha256),
            "baseline_native_evaluation": asset(before_native_path, sha256),
            "center_evaluation": asset(output / key / "center_matching.json", sha256),
            "native_by_angle_group": {"baseline": phase_metrics(before_native, native),
                                      "grouped": phase_metrics(read_json(native_path), native)},
        })
        registry["recommended"][str(method)] = key
        registry["methods"][key] = {"selection": asset(selection, sha256)}

    registry_path = output / "frozen_methods.json"
    write_json(registry_path, registry)
    figures(report["methods"], output)
    path = render_gallery(output / "gallery", "test", args.protocol, registry_path, args.predictions)
    report["gallery"] = asset(path, sha256)
    if args.validation_predictions:
        path = render_gallery(output / "validation-gallery", "validation", args.protocol,
                              registry_path, args.validation_predictions)
        report["validation_gallery"] = asset(path, sha256)
    write_json(output / "test_comparison.json", report)
    (output / "test_comparison.md").write_text(markdown(report), encoding="utf-8")
    print(output / "test_comparison.md", flush=True)


if __name__ == "__main__":
    main()
