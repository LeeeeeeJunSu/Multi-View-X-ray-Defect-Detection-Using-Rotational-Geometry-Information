"""Fractional 3D box ROIs retain subvoxel localization information."""
from pathlib import Path
import sys
import unittest
from unittest import mock
import torch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from multiview_rcnn.model import MultiViewRCNN,encode_boxes


class BoxRoiAlignTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def model(self,enabled=False,method=3,balanced=False):
        return MultiViewRCNN(method=method,backbone="tiny",pretrained=False,feature_channels=8,
            proposals=4,anchor_sizes=(2,4),mask_size=4,score_threshold=0.,
            box_roi_align=enabled,balanced_detection_losses=balanced)

    def ramp(self):
        z,y,x=torch.meshgrid(torch.arange(6)+.5,torch.arange(7)+.5,torch.arange(8)+.5,indexing="ij")
        return (x+2*y+3*z)[None,None]

    def test_linear_world_ramp_matches_exact_fractional_bin_centers(self):
        box=torch.tensor([[1.1,1.2,1.3,5.7,5.3,4.8]])
        result=MultiViewRCNN._roi_align(self.ramp(),box,3)[0,0]
        bins=(torch.arange(3)+.5)/3
        z,y,x=torch.meshgrid(bins,bins,bins,indexing="ij")
        expected=(box[0,0]+x*(box[0,3]-box[0,0])
                  +2*(box[0,1]+y*(box[0,4]-box[0,1]))
                  +3*(box[0,2]+z*(box[0,5]-box[0,2])))
        torch.testing.assert_close(result,expected,rtol=1e-6,atol=2e-6)

    def test_two_mm_sized_fractional_boxes_are_distinct_while_legacy_crops_match(self):
        first=torch.tensor([2.05]*3+[3.90]*3);second=first+.09
        boxes=torch.stack((first,second));truth=torch.tensor([[2.10]*3+[3.95]*3]).expand(2,-1)
        model=self.model();legacy=model._roi_pool(self.ramp(),boxes,7)
        self.assertTrue(torch.equal(legacy[0],legacy[1]))
        self.assertFalse(torch.equal(encode_boxes(truth,boxes)[0],encode_boxes(truth,boxes)[1]))
        aligned=MultiViewRCNN._roi_align(self.ramp(),boxes,7)
        torch.testing.assert_close(aligned[1]-aligned[0],torch.full_like(aligned[0],.09*6),rtol=1e-5,atol=1e-5)

    def test_feature_and_fractional_box_gradients_are_finite_and_nonzero(self):
        features=self.ramp().requires_grad_();box=torch.tensor([[1.1,1.2,1.3,5.7,5.3,4.8]],requires_grad=True)
        MultiViewRCNN._roi_align(features,box,4).mean().backward()
        self.assertTrue(torch.isfinite(features.grad).all());self.assertGreater(features.grad.abs().sum().item(),0)
        self.assertTrue(torch.isfinite(box.grad).all());self.assertTrue((box.grad.abs()>0).all())

    def test_chunked_rois_match_full_forward_and_feature_box_gradients(self):
        from torch.nn import functional as F
        torch.manual_seed(17)
        features=torch.randn(1,3,6,7,8,dtype=torch.float64,requires_grad=True)
        low=torch.rand(19,3,dtype=torch.float64)+1
        boxes=torch.cat((low,low+torch.rand(19,3,dtype=torch.float64)+2),dim=1).requires_grad_()
        original_features=features.detach().clone().requires_grad_()
        original_boxes=boxes.detach().clone().requires_grad_()
        fractions=(torch.arange(5,dtype=torch.float64)+.5)/5
        z,y,x=torch.meshgrid(fractions,fractions,fractions,indexing='ij')
        positions=torch.stack((x,y,z),dim=-1)[None]
        positions=original_boxes[:,None,None,None,:3]+positions*(original_boxes[:,None,None,None,3:]-original_boxes[:,None,None,None,:3])
        grid=2*positions/torch.tensor([8,7,6],dtype=torch.float64)-1
        original=F.grid_sample(original_features.expand(19,-1,-1,-1,-1),grid,
                               mode='bilinear',padding_mode='border',align_corners=False)
        sampler=F.grid_sample
        with mock.patch('torch.nn.functional.grid_sample',wraps=sampler) as calls:
            chunked=MultiViewRCNN._roi_align(features,boxes,5)
        self.assertEqual([call.args[0].shape[0] for call in calls.call_args_list],[8,8,3])
        torch.testing.assert_close(chunked,original,rtol=0,atol=0)
        weights=torch.randn_like(original)
        (original*weights).sum().backward();(chunked*weights).sum().backward()
        torch.testing.assert_close(features.grad,original_features.grad,rtol=1e-12,atol=1e-12)
        torch.testing.assert_close(boxes.grad,original_boxes.grad,rtol=1e-12,atol=1e-12)

    def test_border_padding_and_non_cube_axes(self):
        box=torch.tensor([[-2.,-2.,-2.,0.,0.,0.]])
        result=MultiViewRCNN._roi_align(self.ramp(),box,3)
        torch.testing.assert_close(result,torch.full((1,1,3,3,3),3.))
        empty=MultiViewRCNN._roi_align(self.ramp(),torch.empty(0,6),5)
        self.assertEqual(empty.shape,(0,1,5,5,5))

    def test_default_configuration_and_state_layout_stay_checkpoint_compatible(self):
        legacy=self.model();explicit=self.model(False);explicit.load_state_dict(legacy.state_dict(),strict=True)
        self.assertNotIn("box_roi_align",legacy.get_config())
        self.assertEqual(set(legacy.state_dict()),set(explicit.state_dict()))
        boxes=torch.tensor([[1.2,1.2,1.2,4.9,4.9,4.9]])
        torch.testing.assert_close(legacy._box_pool(self.ramp(),boxes,7),legacy._roi_pool(self.ramp(),boxes,7))
        aligned=self.model(True);self.assertTrue(aligned.get_config()["box_roi_align"])
        restored=MultiViewRCNN(**aligned.get_config());restored.load_state_dict(aligned.state_dict(),strict=True)
        self.assertTrue(restored.box_roi_align)

    def test_mask_head_keeps_legacy_quantized_pool_when_box_align_enabled(self):
        original=self.model(False,4);aligned=self.model(True,4);aligned.load_state_dict(original.state_dict(),strict=True)
        features=torch.rand(1,8,6,6,6);boxes=torch.tensor([[1.2,1.3,1.4,4.1,4.2,4.3]])
        original.eval();aligned.eval()
        torch.testing.assert_close(original._mask_logits(features,boxes),aligned._mask_logits(features,boxes))
        with mock.patch.object(aligned,"_roi_align",side_effect=RuntimeError("box-only path")):
            aligned._mask_logits(features,boxes)

    def test_opt_in_training_updates_box_heads_for_both_loss_modes(self):
        images=torch.rand(3,3,16,16);grid=torch.zeros(3,6,6,6,2);valid=torch.ones(3,6,6,6,dtype=torch.bool)
        targets={"boxes":torch.tensor([[1.2,1.3,1.4,4.1,4.2,4.3]]),"masks":torch.zeros(1,6,6,6)}
        targets["masks"][:,1:4,1:4,1:4]=1
        for balanced in (False,True):
            model=self.model(True,4,balanced);result=model(images,grid,valid,targets)
            self.assertTrue(all(torch.isfinite(v) for v in result["losses"].values()))
            sum(result["losses"].values()).backward()
            self.assertGreater(model.roi_classifier.weight.grad.abs().sum().item(),0)
            self.assertGreater(model.roi_regressor.weight.grad.abs().sum().item(),0)

    def test_invalid_boxes_and_option_are_rejected(self):
        with self.assertRaisesRegex(ValueError,"boolean"):
            MultiViewRCNN(pretrained=False,box_roi_align="yes")
        for boxes in (torch.tensor([[0.,0.,0.,0.,1.,1.]]),torch.full((1,6),float('nan')),torch.zeros(1,4)):
            with self.assertRaises(ValueError):MultiViewRCNN._roi_align(self.ramp(),boxes,3)
        with self.assertRaises(ValueError):MultiViewRCNN._roi_align(self.ramp(),torch.empty(0,6),0)


if __name__=="__main__":unittest.main()
