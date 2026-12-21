"""Opt-in finer features and sparse-foreground losses preserve old models."""
from pathlib import Path
import sys
import unittest
import torch
from torch.nn import functional as F

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from multiview_rcnn.model import MultiViewRCNN, _ImageBackbone


class DevelopmentModelTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def tiny(self,balanced=False,method=3):
        return MultiViewRCNN(method=method,backbone="tiny",pretrained=False,feature_channels=8,
            proposals=4,anchor_sizes=(2,4),mask_size=4,score_threshold=0.,balanced_detection_losses=balanced)

    def rpn_fixture(self,negative_count=512):
        truth=torch.tensor([[1.,1.,1.,3.,3.,3.]])
        far=torch.arange(negative_count,dtype=torch.float32)*4+10
        negatives=torch.stack((far,far*0,far*0,far+2,far*0+2,far*0+2),dim=1)
        anchors=torch.cat((truth,negatives),dim=0)
        return truth,anchors,torch.ones(len(anchors),dtype=torch.bool)

    def test_sparse_positive_gradient_is_not_diluted_by_hundreds_of_negatives(self):
        truth,anchors,observed=self.rpn_fixture()
        gradients=[]
        for balanced in (False,True):
            model=self.tiny(balanced)
            logits=torch.zeros(len(anchors),requires_grad=True)
            deltas=torch.zeros(len(anchors),6,requires_grad=True)
            model._rpn_losses(logits,deltas,anchors,truth,observed)["loss_rpn_objectness"].backward()
            gradients.append(logits.grad)
        self.assertGreater(gradients[1][0].abs().item(),50*gradients[0][0].abs().item())
        torch.testing.assert_close(gradients[1][0].abs(),gradients[1][1:].abs().sum())
        self.assertLess(int(torch.count_nonzero(gradients[1][1:])),len(anchors)-1)

    def test_hardest_observed_negative_gets_a_gradient(self):
        truth,anchors,observed=self.rpn_fixture(32)
        logits=torch.full((len(anchors),),-10.);logits[0]=0;logits[17]=8;logits.requires_grad_()
        deltas=torch.zeros(len(anchors),6,requires_grad=True)
        model=self.tiny(True)
        model._rpn_losses(logits,deltas,anchors,truth,observed)["loss_rpn_objectness"].backward()
        self.assertGreater(logits.grad[17].item(),.1)
        self.assertEqual(int(torch.count_nonzero(logits.grad[1:])),3)
        observed[17]=False;logits.grad=None
        model._rpn_losses(logits,deltas,anchors,truth,observed)["loss_rpn_objectness"].backward()
        self.assertEqual(logits.grad[17].item(),0)

    def test_normal_sample_has_only_negative_class_supervision(self):
        _,anchors,observed=self.rpn_fixture(512)
        logits=torch.zeros(len(anchors),requires_grad=True)
        losses=self.tiny(True)._rpn_losses(logits,torch.zeros(len(anchors),6),anchors,torch.empty(0,6),observed)
        self.assertTrue(torch.isfinite(losses["loss_rpn_objectness"]))
        self.assertEqual(losses["loss_rpn_box"].item(),0)
        losses["loss_rpn_objectness"].backward()
        self.assertGreater(logits.grad.sum().item(),0)
        self.assertTrue((logits.grad>=0).all())

    def test_roi_class_balancing_preserves_total_positive_gradient(self):
        logits=torch.zeros(101,2,requires_grad=True);labels=torch.zeros(101,dtype=torch.long);labels[0]=1
        losses=F.cross_entropy(logits,labels,reduction="none")
        MultiViewRCNN._class_balanced_mean(losses,labels).backward()
        torch.testing.assert_close(logits.grad[0,1].abs(),logits.grad[1:,1].abs().sum())
        self.assertAlmostEqual(logits.grad[0,1].item(),-.25,places=6)

    def test_c4_context_samples_real_c2_pixel_centers(self):
        context=torch.tensor([[[[0.,16.,32.],[100.,116.,132.]]]],requires_grad=True)
        fine=_ImageBackbone.context_to_fine_lattice(context,(5,10))
        torch.testing.assert_close(fine[0,0,0,:],torch.tensor([0.,4.,8.,12.,16.,20.,24.,28.,32.,32.]))
        torch.testing.assert_close(fine[0,0,4,4],torch.tensor(116.))
        fine.sum().backward();self.assertTrue((context.grad>0).all())
        singleton=_ImageBackbone.context_to_fine_lattice(torch.tensor([[[[7.]]]]),(5,10))
        torch.testing.assert_close(singleton,torch.full((1,1,5,10),7.))

    def test_c2_c4_fusion_freezes_early_stages_and_backpropagates_to_context(self):
        model=MultiViewRCNN(pretrained=False,feature_channels=8,proposals=2,feature_level="c2_c4")
        model.train();features=model.backbone(torch.rand(2,3,64,64))
        self.assertEqual(features.shape,(2,8,16,16));self.assertEqual(model.backbone.output_stride,4)
        features.square().mean().backward()
        for module in model.backbone.frozen:
            self.assertFalse(module.training)
            self.assertTrue(all(not p.requires_grad and p.grad is None for p in module.parameters()))
        self.assertTrue(any(p.grad is not None and p.grad.abs().sum()>0 for p in model.backbone.body[5].parameters()))
        self.assertTrue(any(p.grad is not None and p.grad.abs().sum()>0 for p in model.backbone.body[6].parameters()))
        self.assertGreater(model.backbone.c2_projection.weight.grad.abs().sum().item(),0)
        self.assertGreater(model.backbone.projection.weight.grad.abs().sum().item(),0)
        self.assertEqual(model.get_config()["feature_level"],"c2_c4")

    def test_new_options_are_recorded_and_old_config_state_roundtrip_unchanged(self):
        legacy=self.tiny();expected={"method","backbone","pretrained","feature_channels","anchor_sizes",
            "proposals","score_threshold","nms_threshold","mask_size"}
        self.assertEqual(set(legacy.get_config()),expected)
        restored=MultiViewRCNN(**legacy.get_config());restored.load_state_dict(legacy.state_dict(),strict=True)
        self.assertEqual(set(legacy.state_dict()),set(restored.state_dict()))
        upgraded=self.tiny(True);cfg=upgraded.get_config()
        self.assertEqual((cfg["rpn_positive_iou"],cfg["rpn_negative_iou"]),(.3,.1))
        clone=MultiViewRCNN(**cfg);clone.load_state_dict(upgraded.state_dict(),strict=True)
        self.assertEqual(clone.get_config(),cfg)

    def test_opt_in_balanced_models_train_detection_and_mask_heads(self):
        images=torch.rand(3,3,16,16);grid=torch.zeros(3,6,6,6,2);valid=torch.ones(3,6,6,6,dtype=torch.bool)
        targets={"boxes":torch.tensor([[1.,1.,1.,4.,4.,4.]]),"masks":torch.zeros(1,6,6,6)}
        targets["masks"][:,1:4,1:4,1:4]=1
        for method in (3,4):
            model=self.tiny(True,method);losses=model(images,grid,valid,targets)["losses"]
            self.assertTrue(all(torch.isfinite(v) for v in losses.values()))
            sum(losses.values()).backward()
            self.assertGreater(model.rpn_objectness.weight.grad.abs().sum().item(),0)
            self.assertGreater(model.roi_classifier.weight.grad.abs().sum().item(),0)
            if method==4:self.assertGreater(model.mask_head[-1].weight.grad.abs().sum().item(),0)

    def test_invalid_new_options_fail_explicitly(self):
        for options in ({"feature_level":"unknown"},{"backbone":"tiny","feature_level":"c2_c4"},
                        {"rpn_positive_iou":.1,"rpn_negative_iou":.3},
                        {"hard_negative_ratio":0},{"balanced_detection_losses":"yes"}):
            with self.subTest(options=options),self.assertRaises(ValueError):
                MultiViewRCNN(pretrained=False,**options)


if __name__=="__main__":unittest.main()
