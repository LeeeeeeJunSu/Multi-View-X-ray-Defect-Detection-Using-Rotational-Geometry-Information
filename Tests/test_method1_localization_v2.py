"""Posthoc v2 freeze/apply separation, hashes, GT invariance and one-off TEST."""
import importlib.util
from pathlib import Path
import unittest
import numpy as np
import test_improved_application as application_fixtures
from multiview_rcnn.dataset import read_json,write_json

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location("method1_localization_v2",ROOT/"Tools/apply-method1-localization.py")
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)


class Method1LocalizationV2Tests(unittest.TestCase):
    def setUp(self):
        fixture=application_fixtures.ImprovedApplicationTests();fixture.setUp();self.addCleanup(fixture.doCleanups)
        self.root=fixture.root
        fixture.protocol.update(validation_volume_ids=["volume_0004"],test_volume_ids=["volume_0002","volume_0005"])
        write_json(fixture.protocol_path,fixture.protocol)
        m2=read_json(fixture.method2_selection());reference=m2["input_contract"]["reference"]
        self.v1=fixture.method1_selection();v1=read_json(self.v1)
        source=Path(v1["source_run"]);source_data=read_json(source/"dataset.json");positive=source_data["groups"][0]
        np.full((3,3,3),2.,np.float32).tofile(positive["normalized_volume"])
        positive["source_defects"]=str(self.root/"capture/volume_0005/defects.json")
        np.zeros((3,3,3),np.float32).tofile(source/"normal.raw")
        normal={**positive,"volume_id":"volume_0002","normalized_volume":str(source/"normal.raw"),
            "source_volume_metadata":str(self.root/"capture/volume_0002/volume.json"),
            "source_defects":str(self.root/"capture/volume_0002/defects.json")}
        source_data["groups"].append(normal);write_json(source/"dataset.json",source_data)
        v1["source_dataset_sha256"]=module.sha256(source/"dataset.json");write_json(self.v1,v1)
        study=self.root/"posthoc";study.mkdir()
        audit=study/"audit.json";write_json(audit,{"train_spherical_diameter_prior_mm":{"2.0":1,"4.0":1,"6.0":1}})
        summary={"normal_worst_maximum":1.0803927183151245,"normal_median_q999":.630760837346316}
        write_json(self.root/"raw_multiview_signal_audit.json",{"scope":"TRAIN only","summary":{"mean_z":summary}})
        provenance=study/"provenance.json"
        write_json(provenance,{"selection":module.file_record(self.v1),"protocol":module.file_record(fixture.protocol_path),
            "source_cam_manifest":module.file_record(source/"dataset.json"),"normal_image_reference":module.file_record(reference),
            "audit":module.file_record(audit),"libraries":{}})
        profile={"shape":"spheres","threshold":.4,"minimum_volume_mm3":2.,"center":"binary","diameter_scale":1.,
            "sigma_mm":0.,"raw_peak_fraction":.5,"raw_center":"centroid","raw_sigma_mm":.335,
            "maximum_center_shift_mm":2.,"local_radius_mm":5.,"minimum_peak_mean_z":summary["normal_worst_maximum"],
            "normal_mean_z_q999":summary["normal_median_q999"]}
        candidate="cam_local_raw_fraction_0.5_centroid"
        write_json(study/"candidates"/(candidate+".json"),{"profile":profile})
        self.review=study/"review_summary.json"
        write_json(self.review,{"status":"validation_only_complete_pending_parent_review","test_used_for_current_selection":False,
            "selected_candidate":candidate,"selected_profile":profile,"provenance":module.file_record(provenance),
            "comparison":{"selected_ancillary_validation":{"metrics":{"volume_presence":{"balanced_accuracy":.9},"strict_contour_iou07":{"f1":.475}}}}})

    def test_frozen_actual_prediction_is_nonempty_and_identical_without_any_gt(self):
        selection=module.freeze(self.review,self.root/"frozen");before=selection.read_bytes();v1=self.v1.read_bytes()
        predictor=module.FrozenLocalizer(selection)
        first=read_json(predictor.export(self.root/"before"))
        self.assertEqual(first["partition"],"test")
        self.assertFalse(first["inference_gt_annotations_opened"])
        self.assertGreater(first["groups"][1]["predicted_voxels"],0)
        for path in (self.root/"capture").rglob("defects*.json"):path.unlink()
        second=read_json(module.FrozenLocalizer(selection).export(self.root/"after"))
        for a,b in zip(first["groups"],second["groups"]):
            for key in ("fused_score","fused_mask"):
                np.testing.assert_array_equal(np.fromfile(a[key],dtype="<f4"),np.fromfile(b[key],dtype="<f4"))
            self.assertEqual(read_json(a["fitted_spheres"]),read_json(b["fitted_spheres"]))
        self.assertEqual(selection.read_bytes(),before);self.assertEqual(self.v1.read_bytes(),v1)
        with self.assertRaises(ValueError):predictor.export(self.root/"before")

    def test_selection_or_model_asset_mutations_fail_before_inference(self):
        selection=module.freeze(self.review,self.root/"frozen");before=selection.read_bytes()
        changed=read_json(selection);changed["profile"]["raw_peak_fraction"]=.67;write_json(selection,changed)
        with self.assertRaisesRegex(ValueError,"selection hash changed"):module.FrozenLocalizer(selection)
        selection.write_bytes(before)
        v1=read_json(self.v1);np.save(v1["templates"]["upper"]["path"],np.ones((3,3,3),np.float32))
        with self.assertRaisesRegex(ValueError,"asset hash changed"):module.FrozenLocalizer(selection)
        self.assertEqual(selection.read_bytes(),before)

    def test_fixed_test_once_center_matching_and_separate_version_registration(self):
        selection=module.freeze(self.review,self.root/"frozen");before=selection.read_bytes()
        report=read_json(module.evaluate_frozen(selection,self.root/"test_export"))
        self.assertTrue(report["test_had_prior_v1_exposure"])
        self.assertFalse(report["test_used_for_v2_selection"])
        self.assertEqual(report["metrics"]["strict_contour_iou07"]["image_count"],6)
        self.assertIn("f1",report["metrics"]["additional_3d_center_matching"])
        with self.assertRaisesRegex(ValueError,"already started/completed"):
            module.evaluate_frozen(selection,self.root/"second_test_export")
        deployment=self.root/"improved_methods.json";old={"selection":"original_v1_unchanged"}
        write_json(deployment,{"schema":"improved_frozen_methods_v1","methods":{"method1":old}})
        module.register(selection,deployment)
        self.assertEqual(read_json(deployment)["methods"]["method1"],old)
        self.assertTrue(read_json(deployment)["methods"]["method1_v2"]["posthoc_prior_v1_test_seen"])
        self.assertEqual(selection.read_bytes(),before)
        defects=[{"center_mm":[0,0,0],"diameter_mm":2.},{"center_mm":[5,0,0],"diameter_mm":2.}]
        matched=module.center_matches(defects,[{"center_mm":[0,0,0]},{"center_mm":[.2,0,0]}])
        self.assertEqual((matched["tp"],matched["fp"],matched["fn"]),(1,1,1))


if __name__=="__main__":unittest.main()
