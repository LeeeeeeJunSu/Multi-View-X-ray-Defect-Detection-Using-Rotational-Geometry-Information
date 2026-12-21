"""CPU regression tests for the trainable method 3/4 model (no downloads)."""
from __future__ import annotations

import sys
import unittest
from pathlib import Path

import torch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Implement"))
from multiview_rcnn.model import MultiViewRCNN, box_iou_3d, decode_boxes, encode_boxes, nms_3d


class MultiViewModelTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        torch.set_num_threads(2)

    def fixture(self):
        torch.manual_seed(37)
        images = torch.rand(3, 3, 16, 16)
        grid = torch.zeros(3, 6, 6, 6, 2)
        grid[..., 0] = torch.linspace(-0.8, 0.8, 6)[None, None, None, :]
        grid[..., 1] = torch.linspace(-0.8, 0.8, 6)[None, :, None, None]
        valid = torch.ones(3, 6, 6, 6, dtype=torch.bool)
        boxes = torch.tensor([[1., 1., 1., 4., 4., 4.]])
        masks = torch.zeros(1, 6, 6, 6)
        masks[:, 1:4, 1:4, 1:4] = 1
        masks[:, 1, 1, 1] = 0
        return images, grid, valid, {"boxes": boxes, "masks": masks}

    def model(self, method=3):
        return MultiViewRCNN(method=method, backbone="tiny", pretrained=False,
                             feature_channels=8, anchor_sizes=(2, 4), proposals=4,
                             score_threshold=0., mask_size=4)

    def test_geometry_lift_normalizes_coverage_and_backpropagates(self):
        features = torch.tensor([[[[2., 2.], [2., 2.]]], [[[8., 8.], [8., 8.]]]], requires_grad=True)
        grid = torch.zeros(2, 1, 1, 2, 2)
        valid = torch.tensor([[[[True, False]]], [[[True, False]]]])
        fused, coverage = MultiViewRCNN.lift_features(features, grid, valid)
        self.assertEqual(fused.flatten().tolist(), [5., 0.])
        self.assertEqual(coverage.flatten().tolist(), [2., 0.])
        fused.sum().backward()
        self.assertTrue(torch.all(features.grad > 0))

    def test_stride_two_sampling_uses_actual_input_pixel_centers(self):
        features = torch.arange(0, 16, 2, dtype=torch.float32).reshape(1, 1, 1, 8)
        columns = torch.tensor([0., 2., 14., 15.])
        grid = torch.zeros(1, 1, 1, len(columns), 2)
        grid[..., 0] = 2 * columns / 15 - 1
        converted = MultiViewRCNN.input_to_feature_grid(grid, (1, 16), (1, 8), 2)
        fused, coverage = MultiViewRCNN.lift_features(features, converted, torch.ones(1, 1, 1, len(columns)))
        # Input column 14 must sample feature 7 exactly. Column 15 extends the
        # border feature rather than being attenuated toward zero padding.
        torch.testing.assert_close(fused.flatten(), torch.tensor([0., 2., 14., 14.]))
        torch.testing.assert_close(coverage.flatten(), torch.ones(len(columns)))
        self.assertEqual(self.model().backbone.output_stride, 2)

    def test_c4_sampling_uses_stride_sixteen_and_extends_aperture_edge(self):
        features = torch.arange(0, 256, 16, dtype=torch.float32).reshape(1, 1, 1, 16)
        columns = torch.tensor([0., 16., 128., 240., 255.])
        grid = torch.zeros(1, 1, 1, len(columns), 2)
        grid[..., 0] = 2 * columns / 255 - 1
        converted = MultiViewRCNN.input_to_feature_grid(grid, (256, 256), (1, 16), 16)
        fused, _ = MultiViewRCNN.lift_features(features, converted, torch.ones(1, 1, 1, len(columns)))
        torch.testing.assert_close(fused.flatten(), torch.tensor([0., 16., 128., 240., 240.]))

    def test_feature_lattice_transform_keeps_xy_order_and_singletons_finite(self):
        grid = torch.tensor([[[[[0., 0.]]]]])
        # Input center (32,16) is feature index (2,1), the feature-map center.
        converted = MultiViewRCNN.input_to_feature_grid(grid, (33, 65), (3, 5), 16)
        torch.testing.assert_close(converted, torch.zeros_like(converted))
        singleton = MultiViewRCNN.input_to_feature_grid(grid, (16, 16), (1, 1), 16)
        self.assertTrue(torch.isfinite(singleton).all())
        torch.testing.assert_close(singleton, torch.zeros_like(singleton))

    def test_box_coder_and_iou_nms(self):
        boxes = torch.tensor([[0., 0., 0., 4., 4., 4.], [1., 1., 1., 5., 5., 5.]])
        anchors = torch.tensor([[0., 0., 0., 2., 2., 2.], [0., 0., 0., 6., 6., 6.]])
        self.assertTrue(torch.allclose(decode_boxes(encode_boxes(boxes, anchors), anchors), boxes))
        self.assertAlmostEqual(box_iou_3d(boxes, boxes)[0, 1].item(), 27 / 101, places=6)
        self.assertEqual(nms_3d(boxes, torch.tensor([.4, .8]), .2, 8).tolist(), [1])
        self.assertEqual(nms_3d(boxes[:0], torch.tensor([]), .2, 8).tolist(), [])

    def test_both_models_train_all_heads_with_finite_gradients(self):
        for method in (3, 4):
            with self.subTest(method=method):
                model = self.model(method)
                output = model(*self.fixture()[:3], targets=self.fixture()[3])
                losses = output["losses"]
                self.assertEqual(len(losses), 5 if method == 4 else 4)
                total = sum(losses.values())
                self.assertTrue(torch.isfinite(total))
                total.backward()
                for name in ("rpn_objectness", "rpn_deltas", "roi_classifier", "roi_regressor"):
                    parameter = getattr(model, name).weight
                    self.assertIsNotNone(parameter.grad, name)
                    self.assertTrue(torch.isfinite(parameter.grad).all(), name)
                self.assertGreater(model.backbone.body[0].weight.grad.abs().sum().item(), 0)
                if method == 4:
                    self.assertGreater(model.mask_head[-1].weight.grad.abs().sum().item(), 0)

    def test_normal_volume_has_finite_background_losses(self):
        model = self.model(4)
        images, grid, valid, _ = self.fixture()
        targets = {"boxes": torch.empty(0, 6), "masks": torch.empty(0, 6, 6, 6)}
        losses = model(images, grid, valid, targets)["losses"]
        self.assertTrue(all(torch.isfinite(value) for value in losses.values()))
        self.assertEqual(losses["loss_mask"].item(), 0)
        sum(losses.values()).backward()

    def test_eval_detections_and_learned_masks_match_grid(self):
        for method in (3, 4):
            model = self.model(method).eval()
            with torch.no_grad():
                output = model(*self.fixture()[:3])
            self.assertGreater(len(output["boxes"]), 0)
            self.assertLessEqual(len(output["boxes"]), 4)
            self.assertTrue((output["boxes"][:, :3] >= 0).all())
            self.assertTrue((output["boxes"][:, 3:] <= 6).all())
            if method == 4:
                self.assertEqual(output["masks"].shape, (len(output["boxes"]), 6, 6, 6))
                self.assertTrue(((output["masks"] >= 0) & (output["masks"] <= 1)).all())
                self.assertGreater(output["masks"].max().item(), 0)
                self.assertTrue((output["masks"] < 1).all(), "Mask output was replaced by filled boxes")
            else:
                self.assertEqual(output["masks"].shape[0], 0)

    def test_unobserved_grid_does_not_generate_proposals(self):
        images, grid, valid, _ = self.fixture()
        valid.zero_()
        with torch.no_grad():
            result = self.model().eval()(images, grid, valid)
        self.assertEqual(result["boxes"].shape, (0, 6))
        self.assertEqual(result["coverage"].sum().item(), 0)

    def test_checkpoint_config_and_state_roundtrip(self):
        model = self.model(4).eval()
        restored = MultiViewRCNN(**model.get_config()).eval()
        restored.load_state_dict(model.state_dict())
        with torch.no_grad():
            before, after = model(*self.fixture()[:3]), restored(*self.fixture()[:3])
        self.assertTrue(torch.equal(before["boxes"], after["boxes"]))
        self.assertTrue(torch.equal(before["masks"], after["masks"]))

    def test_resnet_stem_and_first_stage_are_frozen(self):
        model = MultiViewRCNN(backbone="resnet50", pretrained=False, feature_channels=8, proposals=2)
        self.assertEqual(model.backbone.output_stride, 16)
        model.train()
        for module in model.backbone.frozen:
            self.assertFalse(module.training)
            self.assertTrue(all(not parameter.requires_grad for parameter in module.parameters()))
        self.assertTrue(any(parameter.requires_grad for parameter in model.backbone.body[5].parameters()))
        torch.testing.assert_close(model.backbone.input_mean.flatten(),torch.tensor([.485,.456,.406]))
        torch.testing.assert_close(model.backbone.input_std.flatten(),torch.tensor([.229,.224,.225]))

    def test_unresolved_subvoxel_instances_do_not_train_empty_foreground_masks(self):
        images, grid, valid, targets = self.fixture()
        targets["masks"].zero_()
        output = self.model(4)(images,grid,valid,targets)
        self.assertEqual(float(output["losses"]["loss_mask"]),0)
        self.assertGreater(float(output["losses"]["loss_roi_class"]),0)

    def test_invalid_targets_fail_explicitly(self):
        images, grid, valid, targets = self.fixture()
        model = self.model(4)
        with self.assertRaisesRegex(ValueError, "ground-truth"):
            model(images, grid, valid)
        with self.assertRaisesRegex(ValueError, "mask"):
            model(images, grid, valid, {"boxes": targets["boxes"]})
        targets["boxes"][0, 3] = 100
        with self.assertRaisesRegex(ValueError, "fit inside"):
            model(images, grid, valid, targets)


if __name__ == "__main__":
    unittest.main()
