"""Small inference is GT-free and composition never changes accepted base output."""
from pathlib import Path
import sys
import unittest
from unittest import mock
import numpy as np
import torch
from torch import nn

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'Implement'))
from multiview_rcnn_small.composed import predict_small_path,suppress_small,combine_paths,_device_for_head
from multiview_rcnn_small.geometry import Grid


def box(center,side=2.):
    center=np.asarray(center,dtype=float);return np.r_[center-side/2,center+side/2]


class ProbeHead(nn.Module):
    def __init__(self,method=4):
        super().__init__();self.dummy=nn.Parameter(torch.zeros(1));self.method=method
        self.mask_size=8;self.context_size_mm=8.;self.contexts=[];self.mask_inputs=[];self.inference_modes=[]

    def classify(self,context,proposals):
        self.contexts.append(context.detach().clone());self.inference_modes.append(self.training)
        delta=proposals.new_tensor([.4,-.2,.3,.4,-.2,.3])
        scores=(proposals[:,:3]+proposals[:,3:]).sum(dim=1)*0
        return {'boxes':proposals+delta,'logits':scores}

    def mask_logits(self,patches):
        self.mask_inputs.append(patches.detach().clone())
        return patches[:,:1]*0+self.dummy


class SmallCompositionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def signal(self):
        grid=Grid((20,18,16),np.array([.5,.75,1.]),np.array([-4.75,-6.375,-7.5]))
        points=grid.points();ramp=points[...,0]+2*points[...,1]+3*points[...,2]
        values=np.stack((ramp,np.full_like(ramp,2.),ramp+5)).astype(np.float32)
        return values,grid

    def test_small_nms_removes_duplicates_but_keeps_nearby_low_iou_objects(self):
        boxes=np.asarray([box([0,0,0]),box([.1,0,0]),box([1.6,0,0])])
        kept=suppress_small(boxes,np.array([.7,.9,.8]))
        np.testing.assert_array_equal(kept,[1,2])
        tied=suppress_small(np.asarray([box([0,0,0])]*2+[box([8,0,0])]),[.5,.5,.5])
        np.testing.assert_array_equal(tied,[0,2])

    def test_nms_json_and_float32_head_values_agree_near_iou_boundary(self):
        boundary=np.float32(1.4/1.3)
        for shift in (np.nextafter(boundary,np.float32(0)),boundary,np.nextafter(boundary,np.float32(2))):
            boxes=np.asarray([box([0,0,0]),box([float(shift),0,0])],np.float32)
            scores=np.array([.9,.8],np.float32)
            np.testing.assert_array_equal(suppress_small(boxes,scores),suppress_small(boxes.tolist(),scores.tolist()))

    def test_unspecified_cuda_index_resolves_to_actual_head_device(self):
        from types import SimpleNamespace
        head=SimpleNamespace(parameters=lambda:iter([SimpleNamespace(device=torch.device('cuda:0'))]))
        self.assertEqual(_device_for_head(head,'cuda'),torch.device('cuda:0'))
        self.assertEqual(_device_for_head(head,'cuda:0'),torch.device('cuda:0'))
        with self.assertRaises(ValueError):_device_for_head(head,'cuda:1')
        with self.assertRaises(ValueError):_device_for_head(head,'cpu')

    def test_composition_preserves_base_bytes_order_ids_and_variable_roi_masks(self):
        base=np.array([box([-2,0,0]),box([-2,0,0])],np.float64);scores=np.array([.0001,.9],np.float64)
        small=np.array([box([-2,0,0]),box([4,0,0]),box([4.1,0,0]),box([8,0,0])],np.float32)
        sm_scores=np.array([.99,.91,.9,.1],np.float32)
        bm=[np.full((2,2,2),.1),np.full((3,3,3),.2)]
        masks=[np.full((4,4,4),.3+index*.1) for index in range(4)]
        baseline_bytes=base.tobytes();score_bytes=scores.tobytes()
        result=combine_paths(base,scores,small,sm_scores,.8,bm,masks)
        self.assertEqual(result['boxes_mm'][:2].tobytes(),baseline_bytes)
        self.assertEqual(result['scores'][:2].tobytes(),score_bytes)
        self.assertEqual(result['sources'],['base','base','small'])
        np.testing.assert_array_equal(result['source_indices'],[0,1,1])
        np.testing.assert_array_equal(result['retained_small_indices'],[1])
        np.testing.assert_array_equal(result['instance_ids'],[0,1,2])
        self.assertEqual([mask.shape for mask in result['roi_masks']],[(2,2,2),(3,3,3),(4,4,4)])
        np.testing.assert_array_equal(result['roi_masks'][2],masks[1])
        self.assertEqual(base.tobytes(),baseline_bytes);self.assertEqual(scores.tobytes(),score_bytes)

    def test_empty_base_and_normal_below_threshold_stay_empty(self):
        result=combine_paths([],[],[box([1,2,3])],[.2],.8)
        self.assertEqual(result['boxes_mm'].shape,(0,6));self.assertEqual(result['scores'].shape,(0,))
        self.assertIsNone(result['roi_masks']);self.assertEqual(result['base_count'],0)
        true=combine_paths([],[],np.asarray([box([1,2,3])],np.float32),np.array([.9],np.float32),.8)
        self.assertEqual(true['boxes_mm'].dtype,np.float32);self.assertEqual(true['sources'],['small'])

    def test_mask_bins_sample_actual_decoded_world_roi_without_gt(self):
        values,grid=self.signal();head=ProbeHead(4).train();center=np.array([[.1,.4,1.2]],np.float32)
        before=head.dummy.detach().clone()
        with mock.patch('multiview_rcnn_small.patches.original_quadric_targets',side_effect=AssertionError('GT input')):
            result=predict_small_path(head,values,grid,center,'cpu',True,batch_size=1)
        self.assertTrue(head.training);self.assertEqual(head.inference_modes,[False])
        self.assertEqual(head.contexts[0].shape,(1,3,17,17,17))
        actual_box=result['boxes_mm'][0];fractions=(np.arange(8)+.5)/8
        z,y,x=np.meshgrid(fractions,fractions,fractions,indexing='ij')
        points=actual_box[:3]+np.stack((x,y,z),axis=-1)*(actual_box[3:]-actual_box[:3])
        expected=points[...,0]+2*points[...,1]+3*points[...,2]
        np.testing.assert_allclose(head.mask_inputs[0][0,0].numpy(),expected,rtol=0,atol=4e-6)
        np.testing.assert_allclose(head.mask_inputs[0][0,1].numpy(),2.,rtol=0,atol=1e-6)
        self.assertEqual(result['roi_masks'].shape,(1,8,8,8));np.testing.assert_array_equal(result['roi_masks'],.5)
        torch.testing.assert_close(head.dummy.detach(),before,rtol=0,atol=0)

    def test_unregressed_profile_uses_actual_proposal_roi_for_mask_bins(self):
        values,grid=self.signal();head=ProbeHead(4)
        center=np.array([[.1,.4,1.2]],np.float32)
        result=predict_small_path(head,values,grid,center,'cpu',False)
        np.testing.assert_allclose(result['boxes_mm'][0],box(center[0]),rtol=0,atol=1e-7)
        self.assertFalse(result['refine_boxes'])

    def test_empty_candidates_never_call_head_and_three_channels_are_required(self):
        values,grid=self.signal();head=ProbeHead(4)
        with mock.patch.object(head,'classify',side_effect=AssertionError('No candidate')):
            result=predict_small_path(head,values,grid,[],'cpu')
        self.assertEqual(result['roi_masks'].shape,(0,8,8,8));self.assertEqual(result['boxes_mm'].shape,(0,6))
        with self.assertRaisesRegex(ValueError,'mean/variance/max'):
            predict_small_path(head,np.zeros((5,*grid.size[::-1])),grid,[[0,0,0]],'cpu')

    def test_actual_small_heads_predict_boxes_and_optional_local_masks(self):
        from multiview_rcnn_small.small_head import SmallRawROIHead
        values,grid=self.signal()
        for method in (3,4):
            head=SmallRawROIHead(method,width=4).eval()
            result=predict_small_path(head,values,grid,[[0,0,0],[3,2,1]],'cpu',batch_size=1)
            self.assertEqual(result['boxes_mm'].shape,(2,6));self.assertEqual(result['scores'].shape,(2,))
            self.assertTrue(np.isfinite(result['scores']).all())
            self.assertTrue((result['boxes_mm'][:,3:]>result['boxes_mm'][:,:3]).all())
            if method==4:
                self.assertEqual(result['roi_masks'].shape,(2,8,8,8))
                self.assertTrue(((result['roi_masks']>=0)&(result['roi_masks']<=1)).all())
            else:self.assertIsNone(result['roi_masks'])


if __name__=='__main__':unittest.main()
