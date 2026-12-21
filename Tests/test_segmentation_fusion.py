"""Camera-normalized soft fusion and held-out-safe calibration contracts."""
import importlib.util
from pathlib import Path
import sys
import unittest
import numpy as np
import torch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"Implement"))
from segmentation.fusion import calibrate_volume_thresholds,fuse_probabilities


class SegmentationFusionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def group(self):
        return {"volume_id":"fixture","camera":{"size":[9,9],"pitch":[1.,1.],"sod":10.,
            "entrance_sdd":20.,"axis":"z"},"metadata":{"size":[19,19,19],"spacing_mm":[1,1,1],
            "origin_mm":[-9,-9,-9],"direction_vectors":np.eye(3).tolist()},"views":[
            {"gantry_angle_deg":0.,"scan_z_mm":0.},{"gantry_angle_deg":90.,"scan_z_mm":0.}]}

    def test_zero_and_one_maps_normalize_coverage_and_zero_uncovered_voxels(self):
        group=self.group()
        for value in (0.,1.):
            score,coverage,grid=fuse_probabilities(group,np.full((2,9,9),value,np.float32),grid_size=(17,17,17))
            self.assertEqual(score.shape,(17,17,17));self.assertEqual(grid.size,(17,17,17))
            self.assertEqual(score.dtype,np.float32);self.assertTrue((coverage>0).any())
            self.assertTrue((coverage==0).any())
            np.testing.assert_allclose(score[coverage>0],value,atol=1e-6)
            self.assertTrue((score[coverage==0]==0).all())
        self.assertNotIn("feature_grid",group,"Fusion changed another method's group grid")

    def test_zero_score_views_remain_in_the_denominator(self):
        maps=np.zeros((2,9,9),np.float32);maps[0]=1
        score,coverage,_=fuse_probabilities(self.group(),maps,grid_size=(17,17,17))
        self.assertEqual(coverage[8,8,8],2)
        self.assertAlmostEqual(score[8,8,8],.5,places=6)

    def test_non_cubic_xyz_grid_returns_zyx_arrays(self):
        score,coverage,grid=fuse_probabilities(self.group(),np.ones((2,9,9),np.float32),grid_size=(7,9,11))
        self.assertEqual(grid.size,(7,9,11))
        self.assertEqual(score.shape,(11,9,7));self.assertEqual(coverage.shape,score.shape)
        np.testing.assert_allclose(grid.points()[5,4,3],[0,0,0],atol=1e-12)
        self.assertAlmostEqual(score[5,4,3],1.,places=6)

    def test_single_hot_origin_projects_to_calibrated_grid_center(self):
        maps=np.zeros((2,9,9),np.float32);maps[:,4,4]=1
        score,coverage,grid=fuse_probabilities(self.group(),maps,grid_size=(17,17,17))
        np.testing.assert_allclose(grid.points()[8,8,8],[0,0,0],atol=1e-12)
        self.assertAlmostEqual(score[8,8,8],1.,places=6)
        self.assertLess(score[8,8,9],score[8,8,8])
        # A singly observed ray can also reach1 near the FOV boundary. Among
        # points observed by both cameras, the landmark intersection is unique.
        full_view_score=np.where(coverage==2,score,-1)
        self.assertEqual(tuple(np.unravel_index(full_view_score.argmax(),score.shape)),(8,8,8))
        self.assertEqual(coverage[8,8,8],2)

    def test_invalid_probability_shape_range_and_nonfinite_values_are_rejected(self):
        cases=[np.zeros((1,9,9),np.float32),np.zeros((2,1,9,9),np.float32),
            np.full((2,9,9),np.nan,np.float32),np.full((2,9,9),1.01,np.float32),
            np.full((2,9,9),-.01,np.float32)]
        for values in cases:
            with self.subTest(shape=values.shape),self.assertRaises(ValueError):
                fuse_probabilities(self.group(),values,grid_size=(9,9,9))

    def records(self):
        truth=np.zeros((1,4,4),bool);truth.ravel()[:10]=True
        defective=np.full(truth.shape,.1,np.float32);defective[truth]=.6;defective.ravel()[0]=.9
        normal=np.full(truth.shape,.1,np.float32);normal.ravel()[15]=.8
        return [{"volume_id":"normal","score":normal,"truth":np.zeros_like(truth),"has_defect":False,"split":"validation"},
                {"volume_id":"defective","score":defective,"truth":truth,"has_defect":True,"split":"validation"}]

    def test_presence_and_localization_choose_independent_validation_profiles(self):
        result=calibrate_volume_thresholds(self.records(),candidates=[.5,.7,.85,.95])
        presence=result["profiles"]["presence"];localization=result["profiles"]["localization"]
        self.assertAlmostEqual(presence["threshold"],.85,places=6)
        self.assertAlmostEqual(localization["threshold"],.5,places=6)
        self.assertEqual(presence["metrics"]["balanced_accuracy"],1)
        self.assertGreater(localization["metrics"]["micro_dice"],presence["metrics"]["micro_dice"])
        self.assertEqual(result["selection_scope"],"validation_only")

    def test_sorted_sweep_matches_independent_brute_force_counts(self):
        records=self.records();records[0]["score"].ravel()[0]=.5
        result=calibrate_volume_thresholds(records,candidates=[0,.1,.5,.6,.8,.9,1])
        for row in result["curve"]:
            expected=np.zeros(4,dtype=np.int64)
            for record in records:
                mask=record["score"]>np.float32(row["threshold"]);truth=record["truth"]
                expected+=np.array([(mask&truth).sum(),(mask&~truth).sum(),(~mask&truth).sum(),(~mask&~truth).sum()])
            self.assertEqual(tuple(row[k] for k in ("voxel_tp","voxel_fp","voxel_fn","voxel_tn")),tuple(expected))

    def test_degenerate_zero_scores_have_no_recommended_threshold(self):
        records=self.records()
        for record in records:record["score"].fill(0)
        result=calibrate_volume_thresholds(records)
        self.assertEqual(result["selection_status"],"degenerate_all_scores_zero")
        for profile in result["profiles"].values():
            self.assertIsNone(profile["recommendation_threshold"])
            self.assertEqual(profile["metrics"]["balanced_accuracy"],.5)
            self.assertEqual(profile["metrics"]["micro_dice"],0)

    def test_no_test_or_training_records_duplicates_or_invalid_gt(self):
        for split in ("test","train"):
            records=self.records();records[0]["split"]=split
            with self.assertRaisesRegex(ValueError,"validation records only"):
                calibrate_volume_thresholds(records)
        records=self.records();records[1]["volume_id"]=records[0]["volume_id"]
        with self.assertRaisesRegex(ValueError,"unique"):
            calibrate_volume_thresholds(records)
        records=self.records();records[1]["truth"]=records[1]["truth"].astype(np.float32)
        with self.assertRaisesRegex(ValueError,"boolean truth"):
            calibrate_volume_thresholds(records)

    def test_calibration_requires_both_presence_classes_and_positive_gt(self):
        with self.assertRaisesRegex(ValueError,"both normal and defective"):
            calibrate_volume_thresholds(self.records()[1:])
        records=self.records();records[1]["truth"].fill(False)
        with self.assertRaisesRegex(ValueError,"positive GT"):
            calibrate_volume_thresholds(records)

    def test_optional_components_require_explicit_small_grid_and_scipy(self):
        for arguments in ({"component_profile":{"minimum_component_voxels":2}},
            {"candidates":np.linspace(0,1,65),"component_profile":{"minimum_component_voxels":2}},
            {"candidates":[.5],"component_profile":{"minimum_component_voxels":1}}):
            with self.subTest(arguments=str(arguments)),self.assertRaises(ValueError):
                calibrate_volume_thresholds(self.records(),**arguments)

    @unittest.skipUnless(importlib.util.find_spec("scipy") is not None,"optional SciPy unavailable")
    def test_component_profile_filters_isolated_false_positive_only_when_requested(self):
        records=self.records()
        plain=calibrate_volume_thresholds(records,candidates=[.5])
        filtered=calibrate_volume_thresholds(records,candidates=[.5],component_profile={"minimum_component_voxels":2})
        self.assertEqual(plain["profiles"]["presence"]["metrics"]["presence_fp"],1)
        self.assertEqual(filtered["profiles"]["presence"]["metrics"]["presence_fp"],0)
        self.assertEqual(filtered["profiles"]["presence"]["metrics"]["presence_tp"],1)
        self.assertIsNone(plain["profiles"]["presence"]["component_profile"])


if __name__=="__main__":unittest.main()
