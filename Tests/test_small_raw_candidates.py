"""Physical proposal coordinates and context sampling, without target inputs."""
from pathlib import Path
import sys
import unittest
import numpy as np

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from multiview_rcnn.geometry import Grid
from multiview_rcnn_small.raw_candidates import find_candidates,context_patches,refine_centers


class RawCandidateTests(unittest.TestCase):
    def test_physical_nms_world_origin_and_full_view_coverage(self):
        grid=Grid((9,7,5),(.5,.75,1.),(-2.,3.,7.))
        stats=np.zeros((3,5,7,9),np.float32);stats[1]=1.
        stats[0,2,3,4]=3.;stats[0,2,3,6]=2.;stats[0,2,3,8]=1.8;stats[0,0,0,0]=10.
        coverage=np.full((5,7,9),18,np.uint8);coverage[0,0,0]=17
        result=find_candidates(stats,coverage,grid,18,dict(mean_z=.5,dog_z=.5),source="mean",minimum_distance_mm=1.5,dog=np.zeros_like(coverage))
        np.testing.assert_allclose(result["centers_world_mm"],[[0.,5.25,9.],[2.,5.25,9.]])
        self.assertEqual(result["raw_strengths"].shape,(2,5))

    def test_context_exact_physical_bins_and_explicit_view_fraction(self):
        grid=Grid((33,33,33),(.5,.5,.5),(-8.,-8.,-8.));points=grid.points()
        mean=points[...,0]+2*points[...,1]+3*points[...,2]
        stats=np.stack((mean,np.ones_like(mean),mean+2)).astype(np.float32)
        coverage=np.full(grid.size[::-1],9,np.uint8)
        patch=context_patches(stats,coverage,grid,18,[[0,0,0]],context_mm=8.,patch_size=17,dog=np.zeros_like(mean))
        self.assertEqual(patch.shape,(1,5,17,17,17))
        self.assertAlmostEqual(float(patch[0,0,8,8,8]),0.)
        self.assertAlmostEqual(float(patch[0,0,8,8,9]),8/17,places=6)
        np.testing.assert_allclose(patch[0,4],.5)

    def test_empty_candidates_are_stable_and_shape_is_explicit(self):
        grid=Grid((3,3,3),(1,1,1),(-1,-1,-1));stats=np.zeros((3,3,3,3),np.float32);cov=np.full((3,3,3),18)
        result=find_candidates(stats,cov,grid,18,dict(mean_z=.5,dog_z=.5))
        self.assertEqual(result["centers_world_mm"].shape,(0,3));self.assertEqual(result["raw_strengths"].shape,(0,5))

    def test_invalid_probability_statistics_and_noise_contract_rejected(self):
        grid=Grid((3,3,3),(1,1,1),(-1,-1,-1));stats=np.zeros((3,3,3,3),np.float32);cov=np.full((3,3,3),18)
        with self.assertRaises(ValueError):find_candidates(stats,cov,grid,18,dict(mean_z=0,dog_z=.5))
        stats[1,0,0,0]=-1
        with self.assertRaises(ValueError):find_candidates(stats,cov,grid,18,dict(mean_z=.5,dog_z=.5))

    def test_local_centroid_recovers_fractional_blob_and_enforces_shift_boundary(self):
        grid=Grid((31,31,31),(.5,.5,.5),(-7.5,-7.5,-7.5));points=grid.points()
        center=np.asarray([.2,.1,-.3]);mean=3*np.exp(-((points-center)**2).sum(-1)/(2*.7**2))
        stats=np.stack((mean,np.ones_like(mean),mean+2)).astype(np.float32);coverage=np.full(grid.size[::-1],18)
        seed=np.asarray([[1.,0.,0.]])
        refined=refine_centers(stats,coverage,grid,18,seed)
        self.assertLess(np.linalg.norm(refined[0]-center),.2)
        capped=refine_centers(stats,coverage,grid,18,seed,maximum_shift_mm=.25)
        self.assertLessEqual(np.linalg.norm(capped[0]-seed[0]),.250001)

    def test_no_signal_or_no_camera_observation_cannot_move_a_seed(self):
        grid=Grid((5,5,5),(.5,.5,.5),(-1,-1,-1));stats=np.zeros((3,5,5,5),np.float32)
        seed=np.asarray([[0.,0.,0.]])
        np.testing.assert_array_equal(refine_centers(stats,np.full((5,5,5),18),grid,18,seed),seed)
        stats[0]=10
        np.testing.assert_array_equal(refine_centers(stats,np.zeros((5,5,5)),grid,18,seed),seed)


if __name__=="__main__":unittest.main()
