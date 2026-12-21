"""Independent checks of the fourth-week report's object/presence protocol."""

import importlib.util
from pathlib import Path
import unittest

import numpy as np


SOURCE = Path(__file__).resolve().parents[1] / "Implement" / "multiview_rcnn" / "evaluation.py"
SPEC = importlib.util.spec_from_file_location("multiview_evaluation", SOURCE)
EVALUATION = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EVALUATION)


def mask(indices, shape=(2, 5)):
    result = np.zeros(shape, dtype=bool)
    result.flat[list(indices)] = True
    return result


class InstanceEvaluationTests(unittest.TestCase):
    def test_exact_iou_boundary_is_inclusive(self):
        result = EVALUATION.evaluate_instances([mask(range(10))], [mask(range(7))])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (1, 0, 0))
        self.assertEqual(result["matches"][0]["iou"], 0.7)

    def test_below_iou_boundary_does_not_match(self):
        result = EVALUATION.evaluate_instances([mask(range(10))], [mask(range(6))])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (0, 1, 1))
        self.assertEqual(result["matches"], [])

    def test_match_candidates_are_sorted_globally_not_per_truth(self):
        # Per-truth greedy would consume prediction 0 for truth 0 at IoU .9,
        # leaving truth 1 unmatched. Global ordering yields 1.0 then .7.
        result = EVALUATION.evaluate_instances(
            [mask(range(10)), mask(range(9))],
            [mask(range(9)), mask([0, 1, 2, 3, 4, 5, 9])],
        )
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (2, 0, 0))
        self.assertEqual([(m["truth_index"], m["predicted_index"]) for m in result["matches"]],
                         [(1, 0), (0, 1)])

    def test_duplicate_predictions_cannot_match_one_truth_twice(self):
        instance = mask(range(4))
        result = EVALUATION.evaluate_instances([instance], [instance, instance])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (1, 1, 0))
        self.assertEqual(result["matches"][0]["predicted_index"], 0)

    def test_one_prediction_cannot_match_two_truth_objects(self):
        instance = mask(range(4))
        result = EVALUATION.evaluate_instances([instance, instance], [instance])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (1, 0, 1))
        self.assertEqual(result["matches"][0]["truth_index"], 0)

    def test_empty_normal_image_is_presence_true_negative(self):
        result = EVALUATION.evaluate_instances([], [])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (0, 0, 0))
        self.assertEqual(result["presence_tn"], 1)
        self.assertEqual(result["presence_accuracy"], 1.0)
        self.assertEqual((result["precision"], result["recall"], result["f1"]), (0.0, 0.0, 0.0))

    def test_invisible_projections_are_ignored_and_original_indices_survive(self):
        invisible = mask([])
        visible = mask(range(4))
        result = EVALUATION.evaluate_instances([invisible, visible], [visible, invisible])
        self.assertEqual((result["truth_instances"], result["predicted_instances"]), (1, 1))
        self.assertEqual(result["matches"], [{"truth_index": 1, "predicted_index": 0, "iou": 1.0}])
        normal = EVALUATION.evaluate_instances([invisible], [invisible])
        self.assertEqual(normal["presence_tn"], 1)

    def test_presence_success_is_separate_from_localization_success(self):
        result = EVALUATION.evaluate_instances([mask([0])], [mask([9])])
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (0, 1, 1))
        self.assertEqual(result["presence_tp"], 1)
        self.assertEqual(result["presence_accuracy"], 1.0)

    def test_aggregation_sums_all_object_and_presence_counts(self):
        instance = mask(range(3))
        rows = [
            EVALUATION.evaluate_instances([instance], [instance]),
            EVALUATION.evaluate_instances([], []),
            EVALUATION.evaluate_instances([], [instance]),
            EVALUATION.evaluate_instances([instance], []),
        ]
        result = EVALUATION.aggregate_evaluations(rows)
        self.assertEqual((result["tp"], result["fp"], result["fn"]), (1, 1, 1))
        self.assertEqual((result["precision"], result["recall"], result["f1"]), (0.5, 0.5, 0.5))
        self.assertEqual([result[key] for key in ("presence_tp", "presence_tn", "presence_fp", "presence_fn")],
                         [1, 1, 1, 1])
        self.assertEqual(result["presence_accuracy"], 0.5)
        self.assertEqual(result["image_count"], 4)
        self.assertEqual((result["truth_instances"], result["predicted_instances"]), (2, 2))

    def test_aggregation_uses_micro_counts_instead_of_average_ratios(self):
        instance = mask(range(3))
        hit = EVALUATION.evaluate_instances([instance], [instance])
        misses = EVALUATION.evaluate_instances([instance] * 3, [])
        result = EVALUATION.aggregate_evaluations([hit, misses])
        self.assertEqual(result["recall"], 0.25)
        self.assertEqual(result["f1"], 0.4)
        regrouped = EVALUATION.aggregate_evaluations([
            EVALUATION.aggregate_evaluations([hit]), EVALUATION.aggregate_evaluations([misses]),
        ])
        self.assertEqual(result, regrouped)

    def test_empty_aggregation_has_explicit_zero_metrics(self):
        result = EVALUATION.aggregate_evaluations([])
        self.assertEqual(result["image_count"], 0)
        self.assertEqual(result["presence_accuracy"], 0.0)
        self.assertEqual(result["f1"], 0.0)

    def test_invalid_thresholds_are_rejected(self):
        for threshold in (-0.1, 1.1, float("nan"), float("inf")):
            with self.subTest(threshold=threshold), self.assertRaises(ValueError):
                EVALUATION.evaluate_instances([], [], threshold)

    def test_invalid_masks_are_rejected_before_evaluation(self):
        for invalid in (np.zeros((2, 5), dtype=float), np.zeros(10, dtype=bool),
                        np.zeros((0, 5), dtype=bool)):
            with self.subTest(shape=invalid.shape, dtype=invalid.dtype), self.assertRaises(ValueError):
                EVALUATION.evaluate_instances([invalid], [])
        with self.assertRaises(ValueError):
            EVALUATION.evaluate_instances([mask([])], [np.zeros((5, 2), dtype=bool)])

    def test_invalid_aggregate_counts_are_rejected(self):
        for value in (-1, 1.5, True):
            row = EVALUATION.evaluate_instances([], [])
            row["tp"] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                EVALUATION.aggregate_evaluations([row])


if __name__ == "__main__":
    unittest.main()
