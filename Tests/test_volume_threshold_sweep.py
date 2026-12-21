"""Independent small-data checks for exact selection, world GT and held-out testing."""

import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

import numpy as np


TOOL = Path(__file__).resolve().parents[1] / "Tools" / "sweep-volume-thresholds.py"
SPEC = importlib.util.spec_from_file_location("sweep_volume_thresholds", TOOL)
SWEEP = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(SWEEP)


class ThresholdTests(unittest.TestCase):
    def test_exact_candidates_match_every_float32_prediction_state(self):
        random = np.random.default_rng(31)
        for _ in range(50):
            values = random.choice(np.asarray([0, .1, .2, .4, .5, .8, 1], dtype=np.float32), 33)
            truth = random.random(33) < .2
            truth[0] = True
            positives = values[truth]
            candidates = SWEEP.exact_candidates(positives)
            tp = np.asarray([np.count_nonzero(truth & (values > t)) for t in candidates])
            predicted = np.asarray([np.count_nonzero(values > t) for t in candidates])
            best = SWEEP.select_dice(candidates, tp, predicted, truth.sum())
            exhaustive = np.unique(np.concatenate(([0, 1], values, np.nextafter(values, np.float32(-np.inf)))))
            exhaustive = exhaustive[(exhaustive >= 0) & (exhaustive <= 1)]
            expected = max(2 * np.count_nonzero(truth & (values > t)) /
                           (np.count_nonzero(values > t) + truth.sum()) for t in exhaustive)
            actual = 2 * tp[best] / (predicted[best] + truth.sum())
            self.assertEqual(actual, expected)

    def test_strict_boundary_and_predecessor(self):
        values = np.asarray([.5, .4], dtype=np.float32)
        truth = np.asarray([True, False])
        candidates = SWEEP.exact_candidates(values[truth])
        tp = np.asarray([np.count_nonzero(truth & (values > t)) for t in candidates])
        predicted = np.asarray([np.count_nonzero(values > t) for t in candidates])
        best = SWEEP.select_dice(candidates, tp, predicted, 1)
        self.assertEqual(candidates[best], np.nextafter(np.float32(.5), np.float32(-np.inf)))
        self.assertFalse(bool(values[0] > np.float32(.5)))

    def test_world_sphere_union_on_rotated_grid(self):
        size = np.asarray([7, 5, 3])
        matrix = np.asarray([[0, -.5, 0], [.75, 0, 0], [0, 0, 1.25]])
        origin = np.asarray([2, -2, -1])
        defects = [{"shape": "sphere", "diameter_mm": 2, "center_mm": [1.5, .25, .25]},
                   {"shape": "sphere", "diameter_mm": 1.5, "center_mm": [1, 1, .25]}]
        group = {"size": size, "matrix": matrix, "origin": origin, "defects": defects}
        actual, _ = SWEEP.ground_truth(group)
        expected = np.zeros((3, 5, 7), dtype=bool)
        for z in range(3):
            for y in range(5):
                for x in range(7):
                    point = origin + matrix @ [x, y, z]
                    expected[z, y, x] = any(np.linalg.norm(point - d["center_mm"]) <= d["diameter_mm"] / 2
                                            for d in defects)
        np.testing.assert_array_equal(actual, expected)

    def test_presence_ties_prefer_lower_false_positive_rate(self):
        threshold, rows = SWEEP.select_presence([.9, .8], [False, True])
        self.assertEqual(threshold, 1)
        self.assertEqual(max(r["balanced_accuracy"] for r in rows), .5)

    def test_all_zero_calibration_is_identified_as_degenerate(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "zero.raw"
            np.zeros((3, 3, 3), dtype="<f4").tofile(path)
            common = {"size": np.asarray([3, 3, 3]), "matrix": np.eye(3), "origin": np.asarray([-1, -1, -1]),
                      "score_path": path}
            normal = {**common, "id": "normal", "defects": []}
            faulty = {**common, "id": "fault", "defects":
                      [{"shape": "sphere", "center_mm": [0, 0, 0], "diameter_mm": 1}]}
            selected = SWEEP.calibrate([normal, faulty], {"normal", "fault"}, .1)
            self.assertTrue(selected["all_zero_calibration_scores"])
            self.assertEqual(selected["calibration_score_range"], [0, 0])
            self.assertTrue(all(r["tp"] == 0 and r["fp"] == 0 and r["dice"] == 0
                                for r in selected["calibration_curve"]))

    def test_cli_selection_ignores_test_scores(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            groups = []
            for name, defective, peak in (("cal_normal", False, .4), ("cal_fault", True, .6),
                                           ("test_normal", False, .99), ("test_fault", True, .3)):
                folder = root / name
                folder.mkdir()
                scores = np.full((3, 3, 3), .1, dtype="<f4")
                scores[1, 1, 1] = peak
                scores.tofile(folder / "normalized_volume.raw")
                metadata = {"dtype": "float32", "byte_order": "little_endian",
                            "axis_order": "x-fastest, then y, then z", "result_stage": "normalized_volume",
                            "threshold_applied": False, "clamp_applied": False,
                            "size": [3, 3, 3], "spacing_mm": [1, 1, 1], "origin_mm": [-1, -1, -1],
                            "direction_vectors": [[1, 0, 0], [0, 1, 0], [0, 0, 1]]}
                SWEEP.write_json(folder / "normalized_volume.json", metadata)
                defects = [{"id": 1, "shape": "sphere", "diameter_mm": 1, "center_mm": [0, 0, 0]}] if defective else []
                SWEEP.write_json(folder / "defects.json", {"coordinate_system": "volume_centered_mm", "defects": defects})
                groups.append({"volume_id": name, "photons": 1, "status": "complete",
                               "threshold_applied": False, "clamp_applied": False,
                               "normalized_volume": str(folder / "normalized_volume.raw"),
                               "source_defects": str(folder / "defects.json")})
            SWEEP.write_json(root / "dataset.json", {"status": "complete", "method": "fixture", "groups": groups})
            protocol = {"calibration_volume_ids": ["cal_normal", "cal_fault"],
                        "test_volume_ids": ["test_normal", "test_fault"]}
            SWEEP.write_json(root / "protocol.json", protocol)
            result = subprocess.run([sys.executable, str(TOOL), "--run", str(root), "--protocol", str(root / "protocol.json"),
                                     "--output-dir", str(root / "output"), "--coarse-step", ".1"],
                                    capture_output=True, text=True, check=False)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            report = json.loads((root / "output" / "selection.json").read_text())
            self.assertEqual(report["chosen_threshold"], float(np.nextafter(np.float32(.6), np.float32(-np.inf))))
            self.assertEqual(report["detection_threshold"], float(np.float32(.4)))
            self.assertEqual(report["profiles"]["localization"]["calibration"]["voxel_metrics"]["dice"], 1)
            self.assertEqual(report["profiles"]["presence"]["calibration"]["volume_presence"]["balanced_accuracy"], 1)
            self.assertEqual(report["profiles"]["presence"]["test"]["volume_presence"]["balanced_accuracy"], 0)
            self.assertFalse(report["diagnostic_fov_mask_applied"])


if __name__ == "__main__":
    unittest.main()
