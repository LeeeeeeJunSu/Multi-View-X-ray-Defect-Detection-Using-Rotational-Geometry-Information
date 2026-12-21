"""Actual raw head + immutable base stub: composition and physical ROI mapping."""
from pathlib import Path
import inspect
import json
import sys
import unittest

import numpy as np
import torch
from torch import nn

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn_small.composed import combine_paths, predict_small_path
from multiview_rcnn_small.detector import SmallPathAdapter
from multiview_rcnn_small.geometry import Grid
from multiview_rcnn_small.small_head import SmallRawROIHead


class FrozenBaseStub(nn.Module):
    def __init__(self, method, grid, empty=False):
        super().__init__()
        self.method = method
        self.score_threshold = .83
        self.register_buffer("unchanged_state", torch.arange(7, dtype=torch.float32))
        shape = grid.size[::-1]
        spacing = np.tile(grid.spacing, 2)
        origin = np.tile(grid.origin-grid.spacing/2, 2)
        physical = np.array([[-1., -1., -1., 1., 1., 1.]])
        boxes = torch.tensor((physical-origin)/spacing, dtype=torch.float32)
        if empty:
            boxes = boxes[:0]
        count = len(boxes)
        self.output = {"boxes": boxes, "scores": torch.full((count,), .98),
                       "coverage": torch.full(shape, 18.), "losses": {},
                       "sentinel": torch.tensor([1.234567])}
        if method == 4:
            fine = torch.arange(512, dtype=torch.float32).reshape(1, 8, 8, 8)/511
            coarse = torch.arange(np.prod(shape), dtype=torch.float32).reshape((1,)+shape)
            coarse = coarse/coarse.max()
            self.output.update(masks=coarse[:count], roi_masks=fine[:count], roi_boxes=boxes)
        else:
            self.output["masks"] = torch.empty((0,)+shape)
        self.calls = 0

    def forward(self, images, sampling_grid, valid):
        if self.training:
            raise AssertionError("Adapter activated frozen base training")
        if torch.is_grad_enabled():
            raise AssertionError("Adapter enabled inference gradients")
        self.calls += 1
        return self.output


class SmallDetectorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        torch.set_num_threads(2)

    def fixture(self, method=4, empty=False):
        torch.manual_seed(12)
        feature = Grid((20, 16, 12), [.5, 1., 1.5], [-4.75, -7.5, -8.25])
        raw_grid = Grid((33, 33, 33), [.5]*3, [-8.]*3)
        points = raw_grid.points()
        x, y, z = (points[..., i] for i in range(3))
        mean = .2*x+.04*y+.01*z
        stats = np.stack((mean, 1+.1*np.cos(x), mean+2)).astype(np.float16)
        raw = {"statistics": stats, "grid": raw_grid,
               "centers_world_mm": np.array([[0, 0, 0], [4, 0, 0], [4.1, 0, 0], [-4, 0, 0]], np.float32)}
        head = SmallRawROIHead(method, width=4)
        with torch.no_grad():
            head.classifier.weight.zero_()
            head.classifier.bias.fill_(3.)
            head.regressor.weight.zero_()
            head.regressor.bias.zero_()
        base = FrozenBaseStub(method, feature, empty)
        images = torch.zeros(1, 3, 8, 8, requires_grad=True)
        sampling = torch.zeros((1,)+feature.size[::-1]+(2,))
        valid = torch.ones(sampling.shape[:-1], dtype=torch.bool)
        return base, head, raw, feature, (images, sampling, valid)

    def test_m4_actual_head_preserves_base_bytes_and_fine_roi_physical_alignment(self):
        base, head, raw, grid, inputs = self.fixture()
        before = {key: value.numpy().tobytes() for key, value in base.output.items() if torch.is_tensor(value)}
        state = {key: value.clone() for key, value in base.state_dict().items()}
        small = predict_small_path(head, raw["statistics"], raw["grid"], raw["centers_world_mm"], "cpu")
        origin = np.tile(grid.origin-grid.spacing/2, 2)
        spacing = np.tile(grid.spacing, 2)
        world_base = base.output["boxes"].numpy().astype(np.float64)*spacing+origin
        combined = combine_paths(world_base, base.output["scores"].numpy(), small["boxes_mm"], small["scores"], .9)
        retained = combined["retained_small_indices"]
        adapter = SmallPathAdapter(base, head, raw, grid, .9)
        adapter.train()
        self.assertFalse(base.training)
        output = adapter(*inputs)
        self.assertEqual(adapter.last_sources, ["base", "small", "small"])
        self.assertEqual(adapter.last_provenance["retained_raw_candidate_indices"], [1, 3])
        json.dumps(adapter.last_sources)
        json.dumps(adapter.last_provenance)
        self.assertEqual(output["boxes"].shape, (3, 6))
        for key in ("boxes", "scores", "masks", "roi_masks", "roi_boxes"):
            self.assertEqual(output[key][:1].numpy().tobytes(), before[key], key)
        self.assertIs(output["coverage"], base.output["coverage"])
        self.assertIs(output["sentinel"], base.output["sentinel"])
        self.assertIs(output["losses"], base.output["losses"])
        self.assertEqual(output["roi_masks"][1:].numpy().tobytes(), small["roi_masks"][retained].tobytes())
        # Fine masks correspond to actual decoded boxes, not the 8mm contexts.
        np.testing.assert_allclose(output["boxes"][1:].numpy()*spacing+origin,
                                   small["boxes_mm"][retained], atol=6e-7, rtol=0)
        self.assertGreater(float(output["roi_masks"][1].std()), .005)
        self.assertEqual(output["masks"].shape, (3,)+grid.size[::-1])
        for offset, box in enumerate(output["boxes"][1:], start=1):
            lower = box[:3].floor().long().tolist()
            upper = box[3:].ceil().long().tolist()
            x1, y1, z1 = lower
            x2, y2, z2 = upper
            support = output["masks"][offset] > 0
            expected = torch.zeros(grid.size[::-1], dtype=torch.bool)
            expected[z1:z2, y1:y2, x1:x2] = True
            torch.testing.assert_close(support, expected)
        self.assertFalse(any(value.requires_grad for value in output.values() if torch.is_tensor(value)))
        for key, value in state.items():
            torch.testing.assert_close(base.state_dict()[key], value, rtol=0, atol=0)

    def test_m3_appends_boxes_and_keeps_original_empty_mask_tensor(self):
        base, head, raw, grid, inputs = self.fixture(3)
        adapter = SmallPathAdapter(base, head, raw, grid, .9, False)
        output = adapter(*inputs)
        self.assertEqual(output["boxes"].shape, (3, 6))
        self.assertIs(output["masks"], base.output["masks"])
        self.assertNotIn("roi_masks", output)
        self.assertEqual(output["boxes"][:1].numpy().tobytes(), base.output["boxes"].numpy().tobytes())
        self.assertEqual(output["scores"][:1].numpy().tobytes(), base.output["scores"].numpy().tobytes())

    def test_no_accepted_small_returns_original_mapping_and_empty_raw_is_valid(self):
        base, head, raw, grid, inputs = self.fixture()
        adapter = SmallPathAdapter(base, head, raw, grid, .999)
        self.assertIs(adapter(*inputs), base.output)
        self.assertEqual(adapter.last_sources, ["base"])
        raw["centers_world_mm"] = np.empty((0, 3), np.float32)
        self.assertIs(adapter(*inputs), base.output)
        self.assertEqual(adapter.last_provenance["raw_proposal_count"], 0)

    def test_empty_base_supports_small_only_fine_masks(self):
        base, head, raw, grid, inputs = self.fixture(empty=True)
        output = SmallPathAdapter(base, head, raw, grid, .9)(*inputs)
        self.assertEqual(output["boxes"].shape, (3, 6))
        self.assertEqual(output["roi_masks"].shape, (3, 8, 8, 8))
        self.assertEqual(output["masks"].shape, (3,)+grid.size[::-1])

    def test_gt_free_contract_and_irrelevant_annotation_mutation(self):
        base, head, raw, grid, inputs = self.fixture()
        raw["defects"] = object()
        raw["targets"] = {"boxes": "poison"}
        adapter = SmallPathAdapter(base, head, raw, grid, .9)
        first = adapter(*inputs)
        del raw["defects"]
        raw["targets"] = None
        second = adapter(*inputs)
        for key in ("boxes", "scores", "masks", "roi_masks", "coverage"):
            torch.testing.assert_close(first[key], second[key], atol=0, rtol=0)
        parameters = list(inspect.signature(adapter.forward).parameters)
        self.assertEqual(parameters, ["images", "sampling_grid", "valid"])
        with self.assertRaises(TypeError):
            adapter(*inputs, targets={})

    def test_invalid_geometry_method_and_fine_mask_resolution_rejected(self):
        base, head, raw, grid, inputs = self.fixture()
        with self.assertRaises(ValueError):
            SmallPathAdapter(base, SmallRawROIHead(3), raw, grid, .9)
        for threshold in (-.1, 1.1, float("nan"), True):
            with self.assertRaises(ValueError):
                SmallPathAdapter(base, head, raw, grid, threshold)
        base.output["coverage"] = torch.zeros(1, 1, 1)
        with self.assertRaisesRegex(ValueError, "coverage"):
            SmallPathAdapter(base, head, raw, grid, .9)(*inputs)
        base.output["coverage"] = torch.ones(grid.size[::-1])
        base.output["roi_masks"] = torch.ones(1, 4, 4, 4)
        with self.assertRaisesRegex(ValueError, "fine ROI"):
            SmallPathAdapter(base, head, raw, grid, .9)(*inputs)


if __name__ == "__main__":
    unittest.main()
