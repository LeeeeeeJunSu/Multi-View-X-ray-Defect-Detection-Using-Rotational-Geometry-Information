"""Export a frozen evaluation partition's native images and analytic GT for review.

This artifact builder is separate from frozen model inference. Display contrast
never changes image inputs, annotations, masks, or model operating points.
"""
from __future__ import annotations

import argparse
import datetime
import hashlib
from pathlib import Path
import sys

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.dataset import read_json, resolve, write_json
from multiview_rcnn.geometry import projected_truth
from segmentation.evaluation import load_inference_groups


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def bbox(mask):
    y, x = np.nonzero(mask)
    return [int(x.min()), int(y.min()), int(x.max()) + 1, int(y.max()) + 1] if len(x) else None


def display_pixels(pixels):
    if pixels.ndim != 2 or not np.isfinite(pixels).all():
        raise ValueError("Source image must be a finite native scalar detector array")
    low, high = (float(value) for value in np.percentile(pixels, [1, 99]))
    if high <= low:
        low, high = float(pixels.min()), float(pixels.max())
    shown = (np.clip((pixels - low) / (high - low), 0, 1) if high > low else np.zeros_like(pixels))
    return np.rint(shown * 255).astype(np.uint8), {
        "method": "linear clip, per-view native-image percentiles 1 and 99",
        "low": low, "high": high, "output_range": [0, 255],
        "display_only": True, "same_image_for_every_method": True,
    }


def export(protocol_path, output, partition="validation"):
    if partition not in ("validation", "test"):
        raise ValueError("The gallery requires a frozen evaluation partition")
    protocol_path, output = Path(protocol_path).resolve(), Path(output).resolve()
    if output.exists() and any(output.iterdir()):
        raise ValueError("Output must be new or empty")
    output.mkdir(parents=True, exist_ok=True)
    protocol = read_json(protocol_path)
    if protocol.get("status") != "frozen_development_protocol" or protocol.get("split_unit") != "whole_volume":
        raise ValueError("Expected frozen whole-volume protocol")
    identifiers = protocol[f"{partition}_volume_ids"]
    other_ids = set().union(*(protocol[f"{key}_volume_ids"]
                             for key in ("train", "validation", "test") if key != partition))
    if (len(identifiers) != 20 or len(set(identifiers)) != 20
            or set(identifiers) & other_ids):
        raise ValueError(f"Expected precisely the frozen nonoverlapping {partition.upper()}20")
    groups = load_inference_groups(protocol_path, identifiers)
    source = resolve(protocol_path.parent, protocol["source_data_generation_directory"])
    source_manifest = read_json(source / "dataset.json")
    if sha256(source / "dataset.json") != protocol["source_dataset_sha256"]:
        raise ValueError("Source manifest changed")
    volumes = {entry["id"]: entry for entry in source_manifest["volumes"]}
    manifest = {
        "status": "running", "schema": f"{partition}_gallery_truth_v1", "partition": partition,
        "protocol": str(protocol_path), "protocol_sha256": sha256(protocol_path),
        "source_data_generation_directory": str(source),
        "source_dataset_sha256": protocol["source_dataset_sha256"],
        "purpose": "visualization only; no inference, training, calibration, or selection",
        "truth_policy": "original analytic ray-ellipsoid projected_truth at native pixel centers; no dilation or tolerance expansion",
        "source_images_unchanged": True, "native_shape": [256, 256],
        "groups_expected": 20, "groups_completed": 0, "groups": [],
    }
    write_json(output / "truth_manifest.json", manifest)
    normal = defective = views_total = physical_total = 0
    sizes_total = {}
    for index, group in enumerate(groups, 1):
        annotation_path = resolve(source, volumes[group["volume_id"]]["defects_path"])
        annotations = read_json(annotation_path)
        if annotations.get("coordinate_system") != "volume_centered_mm":
            raise ValueError("Expected original world-mm annotations")
        defects = annotations["defects"]
        if len({item["id"] for item in defects}) != len(defects):
            raise ValueError("Duplicated GT instance ID")
        shape = tuple(group["camera"]["size"][::-1])
        if shape != (256, 256) or len(group["views"]) != 18:
            raise ValueError("Expected all 18 native 256-square acquisition views")
        sizes = {}
        for item in defects:
            size = str(float(item["diameter_mm"]))
            sizes[size] = sizes.get(size, 0) + 1
            sizes_total[size] = sizes_total.get(size, 0) + 1
        entry = {
            "volume_id": group["volume_id"], "photons": group["photons"],
            "defect_count": len(defects), "has_defect": bool(defects), "size_counts": sizes,
            "camera": group["camera"], "defects": defects,
            "annotation_source": str(annotation_path), "annotation_sha256": sha256(annotation_path),
            "configuration_source": group["configuration_path"],
            "configuration_sha256": sha256(group["configuration_path"]), "views": [],
        }
        for view in group["views"]:
            folder = output / group["volume_id"] / f"photons_{group['photons']}" / f"view_{view['view_index']:04d}"
            folder.mkdir(parents=True, exist_ok=False)
            with Image.open(view["image"]) as image:
                pixels = np.asarray(image, dtype=np.float32)
            if pixels.shape != shape:
                raise ValueError("Source pixel shape differs from calibrated detector")
            shown, window = display_pixels(pixels)
            display_path = folder / "image.png"
            Image.fromarray(shown).save(display_path)
            masks = projected_truth(defects, group["camera"], view)
            union = np.zeros(shape, dtype=bool)
            instances = []
            for number, (defect, mask) in enumerate(zip(defects, masks)):
                if mask.shape != shape or mask.dtype != np.bool_:
                    raise ValueError("Projected GT must retain native boolean support")
                path = folder / f"truth_{number:04d}.png"
                Image.fromarray(mask.astype(np.uint8) * 255).save(path)
                union |= mask
                instances.append({"id": defect["id"], "size_mm": float(defect["diameter_mm"]),
                                  "mask": str(path), "bbox": bbox(mask),
                                  "visible": bool(mask.any()), "area_pixels": int(mask.sum())})
            mask_path = folder / "truth.png"
            Image.fromarray(union.astype(np.uint8) * 255).save(mask_path)
            entry["views"].append({
                **{key: view[key] for key in ("view_index", "gantry_angle_deg", "scan_z_mm")},
                "source_image": view["image"], "source_image_sha256": sha256(view["image"]),
                "source_min": float(pixels.min()), "source_max": float(pixels.max()),
                "source_mean": float(pixels.mean()), "display_window": window,
                "image_display": str(display_path), "truth_mask": str(mask_path),
                "truth_instances": instances, "visible_truth_count": sum(item["visible"] for item in instances),
            })
        normal += int(not defects); defective += int(bool(defects))
        views_total += len(entry["views"]); physical_total += len(defects)
        manifest["groups"].append(entry); manifest["groups_completed"] = index
        write_json(output / "truth_manifest.json", manifest)
        print(f"{partition.upper()} truth {index}/20 {group['volume_id']}: {len(defects)} defects, 18 views", flush=True)
    if len(groups) != 20 or views_total != 360 or normal != 10 or defective != 10:
        raise ValueError("Coverage/classes differ from the frozen evaluation protocol")
    if {entry["volume_id"] for entry in manifest["groups"]} != set(identifiers):
        raise ValueError("Artifact cohort differs from the selected partition IDs")
    manifest.update(status="complete", normal_volumes=normal, defective_volumes=defective,
                    total_views=views_total, physical_defects=physical_total, size_counts=sizes_total,
                    completed_at=datetime.datetime.now(datetime.timezone.utc).isoformat(),
                    tool={"path": str(Path(__file__).resolve()), "sha256": sha256(__file__)})
    write_json(output / "truth_manifest.json", manifest)
    # Reload every emitted GT asset: check exact native geometry and original unions.
    checked_instances = 0
    for group in manifest["groups"]:
        for view in group["views"]:
            expected = projected_truth(group["defects"], group["camera"], view)
            union = np.zeros((256, 256), dtype=bool)
            for original, instance in zip(expected, view["truth_instances"]):
                with Image.open(instance["mask"]) as image:
                    saved = np.asarray(image) > 0
                if not np.array_equal(original, saved) or bbox(saved) != instance["bbox"]:
                    raise ValueError("GT export changed the original analytic support")
                union |= saved; checked_instances += 1
            with Image.open(view["truth_mask"]) as image:
                if not np.array_equal(union, np.asarray(image) > 0):
                    raise ValueError("Exported GT union differs from saved instance masks")
            with Image.open(view["image_display"]) as image:
                if image.size != (256, 256) or image.mode != "L":
                    raise ValueError("Native display image has been resized or converted incorrectly")
    if sha256(protocol_path) != manifest["protocol_sha256"]:
        raise ValueError("Protocol changed during export")
    write_json(output / "truth_verification.json", {
        "status": "passed", "manifest": str(output / "truth_manifest.json"),
        "manifest_sha256": sha256(output / "truth_manifest.json"),
        f"{partition}_volumes": 20, "native_views": 360, "normal_volumes": 10, "defective_volumes": 10,
        "physical_defects": physical_total, "size_counts": sizes_total,
        "original_instance_masks_reprojected_and_exactly_equal": checked_instances,
        "all_unions_equal": True, "all_display_images_native_grayscale": True,
        f"no_train_or_{'test' if partition == 'validation' else 'validation'}_images_or_annotations_opened": True,
    })
    return output / "truth_manifest.json"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol", type=Path, default=ROOT / "Data/output/development_20261112/protocol.json")
    parser.add_argument("--output", type=Path, default=ROOT / "Data/output/validation_visualization_20261112/truth")
    parser.add_argument("--partition", choices=("validation", "test"), default="validation")
    args = parser.parse_args()
    print(export(args.protocol, args.output, args.partition))


if __name__ == "__main__":
    main()
