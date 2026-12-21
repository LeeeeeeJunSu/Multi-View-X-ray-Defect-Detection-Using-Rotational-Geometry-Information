"""Native geometry statistics retain weak signals and exclude absent rays."""
from pathlib import Path
import sys
import unittest
import torch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from multiview_rcnn.signals import raw_view_statistics


class RawSignalTests(unittest.TestCase):
    def test_masked_views_do_not_change_mean_variance_max_or_gradients(self):
        images=torch.tensor([1.,3.,100.])[:,None,None,None].expand(3,1,2,2).clone().requires_grad_()
        grid=torch.zeros(3,2,2,2,2);valid=torch.ones(3,2,2,2,dtype=torch.bool);valid[2]=False
        stats,coverage=raw_view_statistics(images,grid,valid)
        torch.testing.assert_close(stats[0,:,0,0,0],torch.tensor([2.,1.,3.]))
        self.assertTrue((coverage==2).all())
        stats.sum().backward()
        self.assertTrue(torch.isfinite(images.grad).all())
        self.assertEqual(float(images.grad[2].abs().sum()),0.)
        self.assertGreater(float(images.grad[:2].abs().sum()),0.)

    def test_detector_pixel_coordinates_and_fractional_interpolation_are_preserved(self):
        image=torch.tensor([[[[0.,2.,4.],[0.,2.,4.]]]])
        grid=torch.tensor([[[[[-1.,0.],[-.5,0.],[0.,0.],[1.,0.]]]]])
        stats,coverage=raw_view_statistics(image,grid,torch.ones(1,1,1,4,dtype=torch.bool))
        torch.testing.assert_close(stats[0,0,0,0],torch.tensor([0.,1.,2.,4.]))
        torch.testing.assert_close(stats[0,2],stats[0,0])
        self.assertEqual(float(stats[0,1].sum()),0.)

    def test_no_observations_have_zero_finite_statistics(self):
        image=torch.ones(2,1,3,3,requires_grad=True)
        stats,coverage=raw_view_statistics(image,torch.zeros(2,1,2,3,2),torch.zeros(2,1,2,3,dtype=torch.bool))
        self.assertTrue(torch.isfinite(stats).all());self.assertEqual(float(stats.sum()),0.)
        stats.sum().backward();self.assertTrue(torch.isfinite(image.grad).all())
        self.assertEqual(float(image.grad.abs().sum()),0.);self.assertEqual(float(coverage.sum()),0.)

    def test_invalid_shapes_and_nonfinite_values_are_rejected(self):
        image=torch.ones(2,1,3,3);grid=torch.zeros(2,1,2,3,2);valid=torch.ones(2,1,2,3,dtype=torch.bool)
        with self.assertRaises(ValueError):raw_view_statistics(image.expand(2,3,3,3),grid,valid)
        with self.assertRaises(ValueError):raw_view_statistics(image,grid,valid.float())
        image[0,0,0,0]=float("nan")
        with self.assertRaises(ValueError):raw_view_statistics(image,grid,valid)


if __name__=="__main__":unittest.main()
