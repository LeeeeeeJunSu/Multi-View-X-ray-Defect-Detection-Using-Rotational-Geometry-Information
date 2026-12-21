"""Apply a frozen calibration threshold to saved normalized float32 volumes.

The strict float32 comparison matches Rigel's src > Threshold binary operation.
Source normalized RAWs remain intact; output masks are headerless uint8 (0/1).
"""

import argparse
import hashlib
import json
from pathlib import Path

import numpy as np


def read(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def write(path, obj):
    Path(path).write_text(json.dumps(obj, indent=2, ensure_ascii=False, allow_nan=False) + "\n", encoding="utf-8")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def resolve(parent, value):
    path = Path(value)
    return path if path.is_absolute() else parent / path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", required=True, type=Path)
    parser.add_argument("--selection", required=True, type=Path)
    parser.add_argument("--output-dir", required=True, type=Path)
    parser.add_argument("--profiles", nargs="+", default=["localization", "presence"])
    args = parser.parse_args()
    run = args.run.resolve()
    selection = args.selection.resolve()
    report = read(selection)
    dataset = read(run / "dataset.json")
    require(report.get("status") == "complete", "Threshold selection must be complete")
    require(Path(report["source_run"]).resolve() == run, "Threshold profile belongs to a different inference run")
    require(dataset["status"] == "complete", "Only completed runs can be thresholded")
    require(dataset["reconstruction_output"] == "normalized_volume", "Expected normalized input volumes")
    digest = hashlib.sha256(selection.read_bytes()).hexdigest()
    profiles = report["profiles"]
    names = args.profiles
    require(len(names) == len(set(names)) and set(names) <= set(profiles), "Requested profiles must exist and be unique")
    destination = args.output_dir.resolve()
    destination.mkdir(parents=True, exist_ok=True)
    expected = {
        name: {(row["volume_id"], row["photons"]): row for row in profiles[name]["volumes"]}
        for name in names
    }
    manifest = {"status": "running", "source_run_directory": str(run), "selection_report": str(selection),
                "selection_report_sha256": digest, "comparison": "float32 score > float32 threshold",
                "selection_status": report.get("selection_status", "calibrated"),
                "dtype": "uint8", "mask_values": [0, 1], "header_offset_bytes": 0, "profiles": {}}
    for name in names:
        threshold = np.float32(profiles[name]["threshold"])
        require(np.isfinite(threshold) and 0 <= threshold <= 1, "Threshold must be finite in [0,1]")
        manifest["profiles"][name] = {"threshold": float(threshold), "groups": []}
    for index, group in enumerate(dataset["groups"], 1):
        require(group["status"] == "complete", "Incomplete source group")
        source = resolve(run, group["normalized_volume"])
        metadata_path = resolve(run, group["normalized_volume_metadata"])
        metadata = read(metadata_path)
        require(metadata["dtype"] == "float32" and metadata["byte_order"] == "little_endian", "Unsupported RAW type")
        require(metadata["threshold_applied"] is False and metadata["clamp_applied"] is False,
                "Input must precede threshold and clamp")
        count = int(np.prod(metadata["size"], dtype=np.int64))
        require(source.stat().st_size == count * 4, "Input RAW byte count differs from metadata")
        scores = np.fromfile(source, dtype="<f4")
        require(np.isfinite(scores).all(), "Nonfinite source voxel")
        for name in names:
            profile = manifest["profiles"][name]
            threshold = np.float32(profile["threshold"])
            mask = (scores > threshold).astype(np.uint8)
            folder = destination / name / group["volume_id"] / f'photons_{group["photons"]}'
            folder.mkdir(parents=True, exist_ok=True)
            path = folder / "threshold_mask.raw"
            mask.tofile(path)
            positive = int(np.count_nonzero(mask))
            evaluated = expected[name][(group["volume_id"], group["photons"])]["voxel_metrics"]
            require(positive == evaluated["tp"] + evaluated["fp"], "Exported mask differs from evaluated profile")
            require(path.stat().st_size == count, "Output RAW byte count differs from expected size")
            exported = {key: metadata[key] for key in ("size", "spacing_mm", "origin_mm", "direction_vectors")}
            exported.update({"dtype": "uint8", "axis_order": "x-fastest, then y, then z", "header_offset_bytes": 0,
                             "byte_order": "not_applicable", "mask_values": [0, 1], "threshold_applied": True,
                             "threshold": float(threshold), "comparison": "score > threshold", "profile": name,
                             "source_normalized_volume": str(source), "source_metadata": str(metadata_path),
                             "selection_report": str(selection), "positive_voxels": positive,
                             "volume_is_defective": positive > 0})
            write(path.with_suffix(".json"), exported)
            profile["groups"].append({"volume_id": group["volume_id"], "photons": group["photons"],
                                      "mask_path": str(path), "mask_metadata": str(path.with_suffix(".json")),
                                      "positive_voxels": positive, "volume_is_defective": positive > 0})
        print(f'Applied frozen profiles {index}/{len(dataset["groups"])}', flush=True)
    manifest.update({"status": "complete", "groups": len(dataset["groups"]),
                     "exported_raw_files": len(names) * len(dataset["groups"])})
    write(destination / "dataset.json", manifest)
    print(destination / "dataset.json", flush=True)


if __name__ == "__main__":
    main()
