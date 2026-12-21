"""Learned small raw head: real gradients, physical boxes, masks and empties."""
from pathlib import Path
import sys
import unittest
import torch
from torch.nn import functional as F

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn_small.small_head import SmallRawROIHead,encode_box_deltas,decode_box_deltas
from multiview_rcnn_small.patches import augment_patch_batch


def transform_boxes(boxes,matrix):
    bits=boxes.new_tensor([[x,y,z] for x in (0,1) for y in (0,1) for z in (0,1)])
    corners=boxes[:,None,:3]+bits[None]*(boxes[:,None,3:]-boxes[:,None,:3])
    corners=corners@matrix.T
    return torch.cat((corners.amin(1),corners.amax(1)),dim=1)


class SmallRawHeadTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def test_context_classifier_and_actual_roi_mask_shapes_and_roundtrip(self):
        torch.manual_seed(4)
        head=SmallRawROIHead(4);head.eval()
        self.assertLess(sum(p.numel() for p in head.parameters()),30000)
        context=torch.randn(2,3,13,17,15)
        proposals=torch.tensor([[-1,-1,-1,1,1,1],[10,20,30,14,24,34]],dtype=torch.float32)
        roi=torch.randn(1,3,8,8,8)
        output=head(context,proposals,roi)
        self.assertEqual(output["logits"].shape,(2,));self.assertEqual(output["deltas"].shape,(2,6))
        self.assertEqual(output["mask_logits"].shape,(1,1,8,8,8))
        self.assertTrue(all(value is None or torch.isfinite(value).all() for value in output.values()))
        restored=SmallRawROIHead(**head.get_config());restored.load_state_dict(head.state_dict());restored.eval()
        repeated=restored(context,proposals,roi)
        for key in output:torch.testing.assert_close(output[key],repeated[key])
        with self.assertRaises(ValueError):head.mask_logits(torch.zeros(1,3,17,17,17))
        with self.assertRaises(ValueError):SmallRawROIHead(3).mask_logits(roi)

    def test_empty_context_and_masks_have_finite_differentiable_zero(self):
        head=SmallRawROIHead(4,width=4)
        result=head(torch.empty(0,3,13,13,13),torch.empty(0,6),torch.empty(0,3,8,8,8))
        self.assertEqual(result["logits"].shape,(0,));self.assertEqual(result["boxes"].shape,(0,6))
        self.assertEqual(result["mask_logits"].shape,(0,1,8,8,8))
        loss=result["logits"].sum()+result["deltas"].sum()+result["mask_logits"].sum();loss.backward()
        self.assertEqual(float(loss),0)
        with self.assertRaises(ValueError):head(torch.zeros(1,3,13,13,13),torch.zeros(1,6))
        with self.assertRaises(ValueError):SmallRawROIHead(4,normalization_scale=[1,0,1])

    def test_absolute_evidence_survives_and_world_translation_does_not_change_logits(self):
        torch.manual_seed(5);head=SmallRawROIHead(3,width=4,dropout=0);head.eval()
        patch=torch.randn(1,3,13,13,13)
        before=head.raw_descriptors(patch);after=head.raw_descriptors(patch+2)
        torch.testing.assert_close(after[:,:9]-before[:,:9],torch.full((1,9),2.),atol=1e-6,rtol=1e-6)
        torch.testing.assert_close(after[:,9:],before[:,9:],atol=1e-6,rtol=1e-6)
        box=torch.tensor([[-1.,-1.,-1.,1.,1.,1.]])
        shift=torch.tensor([[17.,-23.,5.,17.,-23.,5.]])
        first=head.classify(patch,box);second=head.classify(patch,box+shift)
        torch.testing.assert_close(first["logits"],second["logits"])
        torch.testing.assert_close(first["deltas"],second["deltas"])
        torch.testing.assert_close(first["boxes"]+shift,second["boxes"])

    def test_joint_xy_rotation_reflections_match_xyz_targets_without_gt_expansion(self):
        truth=torch.tensor([[-.9,-2.4,-2.8,1.1,1.6,3.2]])
        proposals=torch.tensor([[-.5,-.8,-.6,1.5,1.2,1.4]])
        original=truth.clone();deltas=encode_box_deltas(truth,proposals)
        torch.testing.assert_close(decode_box_deltas(deltas,proposals),truth)
        raw=torch.zeros(1,3,17,17,17);raw[:,:,9,5,10]=1
        masks=raw[:,:1].clone()
        augmented,changed,roi,target=augment_patch_batch(raw,deltas,raw,masks,rotation=1,flips=(True,False,True))
        rotation=torch.tensor([[0.,1.,0.],[-1.,0.,0.],[0.,0.,1.]])
        reflection=torch.diag(torch.tensor([-1.,1.,-1.]));matrix=reflection@rotation
        rotated_truth=transform_boxes(truth,matrix);rotated_proposals=transform_boxes(proposals,matrix)
        torch.testing.assert_close(changed,encode_box_deltas(rotated_truth,rotated_proposals))
        torch.testing.assert_close(decode_box_deltas(changed,rotated_proposals),rotated_truth)
        point=torch.nonzero(augmented[0,0])[0].flip(0).float()-8
        torch.testing.assert_close(point,matrix@torch.tensor([2.,-3.,1.]))
        torch.testing.assert_close(augmented,roi);torch.testing.assert_close(augmented[:,:1],target)
        torch.testing.assert_close(truth,original)

    def test_actual_gradient_overfits_shifted_small_signal_and_original_spherical_masks(self):
        torch.manual_seed(12);head=SmallRawROIHead(4,width=4,dropout=0)
        side=13;axis=(torch.arange(side)+.5)*8/side-4
        z,y,x=torch.meshgrid(axis,axis,axis,indexing="ij");points=torch.stack((x,y,z),dim=-1)
        proposals=torch.tensor([[-1.4,-.8,-.9,.6,1.2,1.1],[-.8,-.7,-1.2,1.2,1.3,.8],
            [-1.1,-1.3,-.7,.9,.7,1.3],[-.7,-1.1,-.8,1.3,.9,1.2],*([[-1,-1,-1,1,1,1]]*4)],dtype=torch.float32)
        centers=(proposals[:,:3]+proposals[:,3:])/2
        # All positive proposal centers remain inside the ORIGINAL2mm sphere.
        self.assertTrue((centers[:4].square().sum(1)<1).all())
        context=torch.randn(8,3,side,side,side)*.12;context[:,1]+=1.;context[:,2]+=1.8
        material_phase=torch.tensor([[.2,.1,-.1],[-.2,.2,.1],[.1,-.2,.15],[-.15,.1,-.2]])
        for index in range(4):
            delta=points+centers[index]-material_phase[index]
            signal=torch.exp(-delta.square().sum(-1)/(2*.75**2))
            context[index,0]+=signal*1.6;context[index,1]+=signal*.3;context[index,2]+=signal*2
        # Hard normal impulses have comparable maxima without compact support.
        context[4:,0,6,6,6]+=1.6;context[4:,2,6,6,6]+=2
        roi=torch.randn(4,3,8,8,8)*.12;roi[:,1]+=1.;roi[:,2]+=2.
        fraction=(torch.arange(8)+.5)/8*2-1
        zz,yy,xx=torch.meshgrid(fraction,fraction,fraction,indexing="ij")
        truth_mask=((xx**2+yy**2+zz**2)<=1).float()[None,None].expand(4,-1,-1,-1,-1)
        labels=torch.tensor([1.]*4+[0.]*4);truth_box=torch.tensor([[-1.,-1.,-1.,1.,1.,1.]]).expand(4,-1)
        target_delta=encode_box_deltas(truth_box,proposals[:4]);optimizer=torch.optim.Adam(head.parameters(),lr=.006)
        initial=None
        for _ in range(80):
            optimizer.zero_grad();output=head(context,proposals,roi)
            classification=F.binary_cross_entropy_with_logits(output["logits"],labels)
            regression=F.smooth_l1_loss(output["deltas"][:4],target_delta,beta=1/9)
            mask_loss=F.binary_cross_entropy_with_logits(output["mask_logits"],truth_mask)
            loss=classification+regression+mask_loss
            if initial is None:initial=float(loss.detach())
            loss.backward();optimizer.step()
        head.eval()
        with torch.no_grad():output=head(context,proposals,roi)
        prediction=output["mask_logits"].sigmoid()>.5
        dice=2*(prediction&truth_mask.bool()).sum()/(prediction.sum()+truth_mask.sum())
        self.assertLess(float(loss.detach()),initial*.25)
        self.assertTrue(torch.equal(output["logits"]>0,labels.bool()))
        self.assertGreater(float(dice),.9)
        self.assertLess(float((output["deltas"][:4]-target_delta).abs().mean()),.12)
        self.assertTrue(all(p.grad is None or torch.isfinite(p.grad).all() for p in head.parameters()))


if __name__=="__main__":unittest.main()
