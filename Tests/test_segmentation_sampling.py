"""Small connected foreground objects receive equal patch-selection chance."""
from pathlib import Path
import sys
import unittest
import numpy as np

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from segmentation.data import PatchDataset


class ComponentSamplingTests(unittest.TestCase):
    def dataset(self,policy):
        # Unequal foreground areas: 4 versus 256 pixels, far apart.
        dataset=object.__new__(PatchDataset)
        dataset.positive_sampling=policy;dataset._components={}
        dataset.masks=np.zeros((1,1,40,40),np.uint8)
        dataset.masks[0,0,2:4,2:4]=1
        dataset.masks[0,0,20:36,20:36]=1
        return dataset

    def test_component_sampling_removes_large_object_area_bias(self):
        shares={}
        for policy in ("pixel","component"):
            dataset=self.dataset(policy);rng=np.random.default_rng(1729)
            points=np.array([dataset._positive_point(0,rng) for _ in range(4000)])
            self.assertTrue((dataset.masks[0,0,points[:,0],points[:,1]]>0).all())
            shares[policy]=float((points[:,0]<10).mean())
        self.assertLess(shares["pixel"],.03)
        self.assertGreater(shares["component"],.46)
        self.assertLess(shares["component"],.54)

    def test_component_selection_is_seeded_and_cached_without_mutating_gt(self):
        dataset=self.dataset("component");before=dataset.masks.copy()
        first=np.random.default_rng(91);second=np.random.default_rng(91)
        a=[dataset._positive_point(0,first) for _ in range(100)]
        cached=dataset._components[0]
        b=[dataset._positive_point(0,second) for _ in range(100)]
        np.testing.assert_array_equal(a,b)
        np.testing.assert_array_equal(dataset.masks,before)
        self.assertIs(dataset._components[0],cached)

    def test_invalid_policy_is_rejected_before_cache_access(self):
        with self.assertRaisesRegex(ValueError,"positive_sampling"):
            PatchDataset("nonexistent.json",positive_sampling="invented")


if __name__=="__main__":unittest.main()
