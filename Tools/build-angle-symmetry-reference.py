"""Fit three normal-TRAIN reference groups for the 18-angle star-void protocol."""

import argparse
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))

from multiview_rcnn.dataset import read_json, write_json
from multiview_rcnn.reference import fit_normal_reference, reference_key
from segmentation.evaluation import load_inference_groups, sha256


def build_reference(protocol_path, output):
    protocol_path = Path(protocol_path).resolve()
    protocol = read_json(protocol_path)
    train_ids = protocol["train_volume_ids"]
    if set(train_ids) & (set(protocol["validation_volume_ids"]) | set(protocol["test_volume_ids"])):
        raise ValueError("Training overlaps the frozen holdout")
    groups = load_inference_groups(protocol_path, train_ids)
    output = Path(output).resolve()
    if output.exists() and any(output.iterdir()):
        raise ValueError(f"Reference output must be new or empty: {output}")

    period = 60
    phases = (0, 20, 40)
    expected_angles = set(range(0, 360, 20))
    references = {}
    fit_groups = []
    for group in groups:
        if group["camera"]["axis"] != "z" or {view["gantry_angle_deg"] for view in group["views"]} != expected_angles:
            raise ValueError("Angle symmetry requires the complete 18-view Z-axis acquisition")
        sample_class = group["metadata"].get("sample_class")
        if sample_class not in {"normal", "defective"}:
            raise ValueError("Reference fitting requires a certified source sample class")
        views = []
        for view in group["views"]:
            phase = view["gantry_angle_deg"] % period
            fit_view = {**view, "gantry_angle_deg": phase}
            fit_key = reference_key(group, fit_view)
            references[reference_key(group, view)] = (phase, fit_key)
            views.append(fit_view)
        fit_groups.append({**group, "views": views, "defects": [] if sample_class == "normal" else [True]})

    output.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix=".reference-", dir=output) as temporary:
        fitted_path = fit_normal_reference(fit_groups, train_ids, temporary)
        reference = read_json(fitted_path)
        pooled = reference["conditions"]
        if {phase for phase, _ in references.values()} != set(phases) or len(pooled) * 6 != len(references):
            raise ValueError("Every reference group must represent exactly six physical angles")
        reference["conditions"] = {
            key: {**pooled[fit_key], "angle_group_deg": phase}
            for key, (phase, fit_key) in sorted(references.items())
        }
        reference["angle_grouping"] = {
            "period_deg": period,
            "physical_angles_by_group_deg": {str(phase): list(range(phase, 360, period)) for phase in phases},
            "unique_reference_arrays": len(pooled),
            "protocol_sha256": sha256(protocol_path),
            "image_domain": "native AIE float32",
        }
        for condition in pooled.values():
            (Path(temporary) / condition["path"]).replace(output / condition["path"])
        reference_path = output / "reference.json"
        write_json(reference_path, reference)
    return reference_path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    options = parser.parse_args()
    print(build_reference(options.protocol, options.output))
