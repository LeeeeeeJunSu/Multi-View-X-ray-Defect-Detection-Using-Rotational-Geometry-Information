"""Prepare grouped-reference TRAIN/VAL candidates for the M3/M4 small heads."""

import argparse
import json
from pathlib import Path
import sys

import numpy as np
from scipy import ndimage
import torch

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "Implement"))

from multiview_rcnn_small.dataset import read_json, write_json
from multiview_rcnn_small.geometry import source_grid
from multiview_rcnn_small.raw_candidates import find_candidates, refine_centers
from multiview_rcnn_small.raw_runtime import raw_group_statistics
from multiview_rcnn_small.reference import NormalReference
from segmentation.data import load_development_groups
from segmentation.evaluation import sha256


def save_array(path, array):
    temporary = path.with_suffix(".tmp")
    with temporary.open("wb") as stream:
        np.save(stream, array, allow_pickle=False)
    temporary.replace(path)


def build_statistics(group, reference, device, output):
    output.mkdir(parents=True, exist_ok=True)
    record_path = output / "statistics.json"
    if record_path.exists():
        return read_json(record_path)
    statistics, coverage, grid = raw_group_statistics(group, reference, device, grid_size=160)
    mean = statistics[0].astype(np.float32)
    spacing = grid.spacing[::-1]
    dog = (ndimage.gaussian_filter(mean, .335 / spacing, mode="nearest")
           - ndimage.gaussian_filter(mean, 1.5 / spacing, mode="nearest")).astype(np.float16)
    record = {
        "volume_id": group["volume_id"], "photons": group["photons"], "split": group["split"],
        "view_count": len(group["views"]), "grid": grid.metadata(), "defects_path": group["defects_path"],
    }
    for key, name, array in (("stats_npy", "statistics", statistics), ("coverage_npy", "coverage", coverage),
                             ("dog_npy", "dog", dog)):
        path = output / f"{name}.npy"
        save_array(path, array)
        record[key] = str(path)
    write_json(record_path, record)
    return record


def calibrate_training_normals(records, protocol_hash, reference_hash, path):
    rows = []
    for record in records:
        coverage = np.load(record["coverage_npy"], mmap_mode="r")
        valid = coverage == record["view_count"]
        if not valid.any():
            raise ValueError("No reconstruction voxels are observed in all 18 views")
        statistics = np.load(record["stats_npy"], mmap_mode="r")
        dog = np.load(record["dog_npy"], mmap_mode="r")
        signals = {}
        for name, values in (("mean_z", statistics[0]), ("dog_z", dog)):
            retained = values[valid].astype(np.float32)
            signals[name] = {"q999": float(np.quantile(retained, .999)), "maximum": float(retained.max())}
        rows.append({"volume_id": record["volume_id"], "signals": signals})
    summary = {}
    for name in ("mean_z", "dog_z"):
        summary[name] = {
            "normal_median_q999": float(np.median([row["signals"][name]["q999"] for row in rows])),
            "normal_worst_maximum": max(row["signals"][name]["maximum"] for row in rows),
        }
    write_json(path, {
        "scope": "normal TRAIN volumes, full physical 18-view support",
        "protocol_sha256": protocol_hash, "normal_reference_sha256": reference_hash,
        "summary": summary, "normals": rows,
    })
    return {name: metrics["normal_median_q999"] for name, metrics in summary.items()}


def generate_proposals(record, thresholds):
    grid = source_grid(record["grid"])
    statistics = np.load(record["stats_npy"], mmap_mode="r")
    coverage = np.load(record["coverage_npy"], mmap_mode="r")
    dog = np.load(record["dog_npy"], mmap_mode="r")
    candidates = find_candidates(statistics, coverage, grid, record["view_count"], thresholds, dog=dog)
    centers = refine_centers(statistics, coverage, grid, record["view_count"], candidates["centers_world_mm"],
                             noise_floor=thresholds["mean_z"])
    destination = Path(record["stats_npy"]).with_name("candidates.npz")
    temporary = destination.with_suffix(".tmp")
    with temporary.open("wb") as stream:
        np.savez(stream, centers_world_mm=centers, seed_centers_world_mm=candidates["centers_world_mm"],
                 scores=candidates["scores"], raw_strengths=candidates["raw_strengths"],
                 seed_voxel_indices_zyx=candidates["voxel_indices_zyx"])
    temporary.replace(destination)
    return {**record, "candidates_npz": str(destination), "candidate_count": len(centers), "status": "complete"}


def prepare(protocol_path, reference_path, output, device):
    protocol_path = protocol_path.resolve()
    reference_path = reference_path.resolve()
    output = output.resolve()
    protocol, groups, _ = load_development_groups(protocol_path)
    reference = NormalReference(reference_path)
    protocol_hash, reference_hash = sha256(protocol_path), sha256(reference_path)
    if len(reference.metadata["conditions"]) != 18 or len({item["path"] for item in reference.metadata["conditions"].values()}) != 18:
        raise ValueError("Grouped reference was calibrated on another acquisition protocol")
    output.mkdir(parents=True, exist_ok=True)
    identity = {"protocol_sha256": protocol_hash, "normal_reference_sha256": reference_hash}
    marker = output / "source.json"
    if marker.exists() and read_json(marker) != identity:
        raise ValueError("Existing statistics cache has a different source")
    if not marker.exists():
        write_json(marker, identity)
    manifest = output / "cache_manifest.json"
    if manifest.exists():
        return manifest

    def build(group):
        folder = output / group["volume_id"] / f"photons_{group['photons']}"
        return build_statistics(group, reference, device, folder)

    normal_groups = [group for group in groups if group["split"] == "train" and not group["defects"]]
    if {group["volume_id"] for group in normal_groups} != set(reference.metadata["normal_training_volume_ids"]):
        raise ValueError("The TRAIN normals differ from the grouped reference")
    normal_records = []
    for group in normal_groups:
        normal_records.append(build(group))
        print(f"TRAIN normal {len(normal_records)}/{len(normal_groups)} {group['volume_id']}", flush=True)
    audit = output / "normal_signal_audit.json"
    thresholds = calibrate_training_normals(normal_records, protocol_hash, reference_hash, audit)
    started = torch.cuda.is_available() and device == "cuda"
    outputs = []
    for group in groups:
        record = generate_proposals(build(group), thresholds)
        outputs.append(record)
        print(f"Candidates {len(outputs)}/{len(groups)} {record['split']} {record['volume_id']}: {record['candidate_count']}",
              flush=True)
    contract = {
        **identity, "grid_size_xyz": [160] * 3,
        "candidate_thresholds": thresholds, "candidate_source": "combined", "candidate_top_k": 128,
        "candidate_minimum_distance_mm": 1.5, "candidate_local_maximum_radius_mm": .8,
        "threshold_source_train_only": {"path": str(audit), "sha256": sha256(audit)},
        "candidate_refinement": {"name": "local_native_mean_z_centroid", "prediction_only": True,
                                 "noise_floor": thresholds["mean_z"], "radius_mm": 2., "maximum_shift_mm": 1.,
                                 "gaussian_sigma_mm": .335, "peak_fraction": .5},
    }
    result = {"status": "complete", "protocol": str(protocol_path), "contract": contract, "groups": outputs,
              "groups_expected": len(groups), "groups_completed": len(outputs), "test_opened": False}
    if started:
        result["peak_gpu_allocated_mib"] = torch.cuda.max_memory_allocated() / 1024**2
    write_json(manifest, result)
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol", type=Path, required=True)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--device", choices=("cpu", "cuda"), default="cuda")
    args = parser.parse_args()
    torch.set_num_threads(4)
    path = prepare(args.protocol, args.reference, args.output, args.device)
    print(json.dumps({"cache_manifest": str(path)}))
