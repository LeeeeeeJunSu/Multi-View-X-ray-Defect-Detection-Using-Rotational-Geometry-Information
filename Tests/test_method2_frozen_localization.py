"""Exact posthoc M2 prediction is target-independent and TEST is once-only."""
import importlib.util
from pathlib import Path
import unittest
from unittest.mock import patch
import numpy as np
import torch
from PIL import Image
import test_improved_application as fixtures

ROOT=Path(__file__).resolve().parents[1]
SPEC=importlib.util.spec_from_file_location("m2_frozen_localization",ROOT/"Tools/apply-method2-localization.py")
APP=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(APP)
from multiview_rcnn.dataset import read_json,write_json


class FrozenMethod2Tests(unittest.TestCase):
    def setUp(self):
        fixture=fixtures.ImprovedApplicationTests();fixture.setUp();self.addCleanup(fixture.doCleanups)
        self.root=fixture.root
        fixture.protocol.update(validation_volume_ids=["volume_0004"],test_volume_ids=["volume_0002","volume_0005"])
        write_json(fixture.protocol_path,fixture.protocol)
        # Broad physical FOV keeps the synthetic160-grid/local neighborhood
        # inexpensive while exercising actual model forward/fusion/refinement.
        for path in (self.root/"capture").glob("volume_*/configuration.json"):
            config=read_json(path);config["detector"]["pixel_pitch_mm"]=[12.,12.];write_json(path,config)
        base=read_json(fixture.method2_selection())
        for path in (self.root/"preprocessing"/"volume_0005").rglob("aie.tiff"):
            with Image.open(path) as image:shape=np.asarray(image).shape
            Image.fromarray(np.full(shape,1000.,np.float32)).save(path)
        saved=torch.load(base["checkpoint"],map_location="cpu",weights_only=True)
        saved["state_dict"]["output.weight"].zero_();saved["state_dict"]["output.bias"].fill_(5.)
        checkpoint=self.root/"best.pt";torch.save(saved,checkpoint)
        profile=dict(local_radius_mm=5.,maximum_center_shift_mm=2.,raw_sigma_mm=.335,
                     minimum_peak_mean_z=1.08,normal_mean_z_q999=.63,raw_peak_fraction=.5,raw_center="centroid")
        self.review=self.root/"review.json"
        write_json(self.review,dict(status="ready_for_parent_review_not_frozen",test_files_opened=False,
            selected_candidate=dict(representation="seg_proposal_raw_local_nonoverlap_spheres",
                instance_policy="8-connected projected semantic union",source_raw_profile=dict(seed_grid_size=[160]*3,
                    seed_threshold=.5,presence_threshold=.785,raw_profile=profile)),
            train_only_shape_prior=dict(sphere_diameters_mm=[2.,4.,6.]),
            source_artifacts_sha256={str(checkpoint):APP.sha256(checkpoint)},validation_metrics={},tradeoffs=[]))

    def test_actual_forward_fusion_nonempty_prediction_reproduces_after_deleting_all_gt(self):
        selection=APP.freeze(self.review,self.root/"frozen","cpu");before=selection.read_bytes()
        first=read_json(APP.FrozenLocalizer(selection).export(self.root/"before"))
        self.assertFalse(first["inference_gt_annotations_opened"])
        a=first["groups"][1]
        self.assertTrue(np.fromfile(a["fused_mask"],dtype="<f4").any())
        for path in (self.root/"capture").rglob("defects*.json"):path.unlink()
        with patch("segmentation.evaluation.targets_on_grid",side_effect=AssertionError("No prediction GT allowed")):
            second=read_json(APP.FrozenLocalizer(selection).export(self.root/"after"))
        for a,b in zip(first["groups"],second["groups"]):
            for key in ("fused_score","fused_mask","normalization_coverage"):
                np.testing.assert_array_equal(np.fromfile(a[key],dtype="<f4"),np.fromfile(b[key],dtype="<f4"))
            self.assertEqual(read_json(a["fitted_spheres"]),read_json(b["fitted_spheres"]))
        self.assertEqual(selection.read_bytes(),before)

    def test_selection_and_model_tampering_fail_before_prediction(self):
        selection=APP.freeze(self.review,self.root/"frozen","cpu");before=selection.read_bytes()
        changed=read_json(selection);changed["profile"]["seed_threshold"]=.2;write_json(selection,changed)
        with self.assertRaisesRegex(ValueError,"selection hash changed"):APP.FrozenLocalizer(selection)
        selection.write_bytes(before);checkpoint=Path(read_json(selection)["checkpoint"]["path"])
        checkpoint.write_bytes(b"tampered")
        with self.assertRaisesRegex(ValueError,"asset hash changed"):APP.FrozenLocalizer(selection)

    def test_once_guard_and_fresh_registration_preserve_other_methods(self):
        selection=APP.freeze(self.review,self.root/"frozen","cpu")
        report=read_json(APP.evaluate_frozen(selection,self.root/"test_export"))
        self.assertFalse(report["test_used_for_selection"]);self.assertTrue(report["test_had_prior_v1_exposure"])
        self.assertEqual(report["metrics"]["strict_contour_iou07"]["image_count"],6)
        with self.assertRaisesRegex(ValueError,"already started/completed"):APP.evaluate_frozen(selection,self.root/"again")
        manifest=self.root/"improved_methods.json";old=dict(selection="preserved")
        write_json(manifest,dict(schema="improved_frozen_methods_v1",methods=dict(method1_v2=old,method2=old)))
        APP.register(selection,manifest);updated=read_json(manifest)
        self.assertEqual(updated["methods"]["method1_v2"],old);self.assertEqual(updated["methods"]["method2"],old)
        self.assertIn("method2_v3",updated["methods"])

    def test_atomic_guard_survives_incomplete_run(self):
        directory=self.root/"guard";directory.mkdir();APP.claim_test_once(directory,"abc")
        with self.assertRaisesRegex(ValueError,"already started/completed"):APP.claim_test_once(directory,"abc")

    def test_original_rotated_ellipsoid_center_matching_is_one_to_one(self):
        defects=[dict(shape="ellipsoid",center_mm=[0,0,0],axis_diameters_mm=[6,2,2],rotation_deg=[0,0,90]),
                 dict(shape="sphere",center_mm=[10,0,0],diameter_mm=2.)]
        objects=[dict(center_mm=[0,2,0]),dict(center_mm=[0,1,0]),dict(center_mm=[2,0,0])]
        counts=APP.center_matches(defects,objects)
        self.assertEqual((counts["tp"],counts["fp"],counts["fn"]),(1,2,1))
        self.assertEqual(counts["matches"][0]["prediction_index"],1)


if __name__=="__main__":unittest.main()
