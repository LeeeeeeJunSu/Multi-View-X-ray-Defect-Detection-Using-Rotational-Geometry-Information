"""Fresh native-image raw runtime remains independent of target metadata."""
import copy
from pathlib import Path
import unittest
import numpy as np
from scipy import ndimage
import test_improved_application as fixtures

from multiview_rcnn.dataset import read_json
from multiview_rcnn.reference import NormalReference
from segmentation.evaluation import load_inference_groups
from multiview_rcnn_small.raw_runtime import raw_group_statistics,propose_group,clear_sampling_cache


class RawRuntimeTests(unittest.TestCase):
    def setUp(self):
        fixture=fixtures.ImprovedApplicationTests();fixture.setUp();self.addCleanup(fixture.doCleanups)
        self.root=fixture.root;self.protocol=fixture.protocol_path
        selection=read_json(fixture.method2_selection())
        self.reference=NormalReference(selection["input_contract"]["reference"])
        self.addCleanup(clear_sampling_cache)

    def test_nonempty_fresh_prediction_identical_after_gt_deletion_and_target_metadata_mutation(self):
        original=load_inference_groups(self.protocol,["volume_0004"])[0]
        first=propose_group(original,self.reference,"cpu",16)
        self.assertGreater(len(first["centers_world_mm"]),0)
        for path in (self.root/"capture").rglob("defects*.json"):path.unlink()
        changed=load_inference_groups(self.protocol,["volume_0004"])[0]
        changed["defects"]=[dict(center_mm=[1000,1000,1000],diameter_mm=999)]
        changed["metadata"]["has_defects"]=False;changed["metadata"]["defect_count"]=500
        changed["camera"]["ground_truth_path"]="must-not-be-read.json"
        for view in changed["views"]:view["defects_path"]="missing.json"
        second=propose_group(changed,self.reference,"cpu",16)
        for key in ("statistics","coverage","dog","centers_world_mm","scores","raw_strengths"):
            np.testing.assert_array_equal(first[key],second[key])

    def test_quantized_statistics_precede_dog_and_explicit_view_count(self):
        group=load_inference_groups(self.protocol,["volume_0004"])[0]
        stats,cov,grid=raw_group_statistics(group,self.reference,"cpu",16)
        self.assertEqual(stats.dtype,np.float16);self.assertEqual(cov.dtype,np.uint8)
        result=propose_group(group,self.reference,"cpu",16)
        mean=stats[0].astype(np.float32)
        dog=(ndimage.gaussian_filter(mean,.335/grid.spacing[::-1],mode="nearest")-
             ndimage.gaussian_filter(mean,1.5/grid.spacing[::-1],mode="nearest")).astype(np.float16)
        np.testing.assert_array_equal(result["dog"],dog)
        self.assertEqual(result["view_count"],3)

    def test_invalid_geometry_or_refinement_contract_is_rejected(self):
        group=load_inference_groups(self.protocol,["volume_0004"])[0]
        with self.assertRaises(ValueError):raw_group_statistics(group,self.reference,"cpu",16.5)
        with self.assertRaisesRegex(ValueError,"fixed sigma"):
            propose_group(group,self.reference,"cpu",16,dict(candidate_refinement=dict(gaussian_sigma_mm=1.)))


if __name__=="__main__":unittest.main()
