import sys
from pathlib import Path
import unittest
import numpy as np
import torch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'Implement'))
from multiview_rcnn_small.geometry import Grid
from multiview_rcnn_small.patches import sample_world_rois,original_quadric_targets,jittered_positive_centers,augment_patch_batch


class SmallPatchTests(unittest.TestCase):
    def test_world_sampling_respects_nonisotropic_axes_and_fractional_centers(self):
        grid=Grid((9,8,7),(.5,.7,.9),(-2,-2.1,-2.7))
        points=grid.points();ramp=points[...,0]+2*points[...,1]+3*points[...,2]
        stats=torch.from_numpy(np.stack((ramp,ramp*2,ramp*3)).astype(np.float32))
        box=np.array([[-.8,-.9,-1.,.9,1.,1.2]],np.float32)
        actual=sample_world_rois(stats,grid,box,3)[0,0]
        f=(np.arange(3)+.5)/3;z,y,x=np.meshgrid(f,f,f,indexing='ij')
        expected=box[0,0]+x*1.7+2*(box[0,1]+y*1.9)+3*(box[0,2]+z*2.2)
        np.testing.assert_allclose(actual.numpy(),expected,atol=2e-6)

    def test_positive_labels_use_original_quadric_and_shell_only_ignores_negatives(self):
        defects=[dict(shape='ellipsoid',center_mm=[0,0,0],axis_diameters_mm=[2,4,6],rotation_deg=[0,0,30])]
        points=np.array([[0,0,0],[.2,.2,.2],[5,5,5],[1.1,0,0]])
        labels,assigned=original_quadric_targets(points,defects,1.)
        self.assertEqual(labels[0],1);self.assertEqual(labels[1],1);self.assertEqual(labels[2],0)
        # A true sphere boundary remains strict: outside is ignored, not positive.
        labels,_=original_quadric_targets([[.9,0,0],[1.1,0,0],[2.1,0,0]],[dict(shape='sphere',center_mm=[0,0,0],diameter_mm=2)],1.)
        np.testing.assert_array_equal(labels,[1,-1,0])

    def test_jittered_training_centers_are_seeded_and_inside_original_solids(self):
        defects=[dict(shape='sphere',center_mm=[1,2,3],diameter_mm=2),dict(shape='ellipsoid',center_mm=[-1,0,2],axis_diameters_mm=[2,4,6],rotation_deg=[20,30,40])]
        points,assignments=jittered_positive_centers(defects,100)
        labels,matched=original_quadric_targets(points,defects,0.)
        self.assertTrue((labels==1).all());np.testing.assert_array_equal(assignments,matched)
        np.testing.assert_array_equal(points,jittered_positive_centers(defects,100)[0])

    def test_rotations_and_flips_transform_array_peak_and_xyz_deltas_together(self):
        patch=torch.zeros(1,3,7,7,7);patch[:,:,4,2,5]=1
        # Peak offset from index3: XYZ=(2,-1,1).
        target=torch.tensor([[2.,-1.,1.,.1,.2,.3]])
        for k in range(4):
            for flips in ((False,False,False),(True,False,True),(False,True,False)):
                result,delta,mask,truth=augment_patch_batch(patch,target,patch[:,:1],patch[:,0],rotation=k,flips=flips)
                index=torch.nonzero(result[0,0])[0];offset=(index-3).flip(0).float()
                torch.testing.assert_close(offset,delta[0,:3]);torch.testing.assert_close(mask[:,0],truth)


if __name__=='__main__':unittest.main()
