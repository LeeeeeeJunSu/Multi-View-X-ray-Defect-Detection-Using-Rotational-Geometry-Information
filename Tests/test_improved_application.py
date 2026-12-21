"""Frozen deployment rejects mutations and predicts independently of targets."""
import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.reference import fit_normal_reference
from segmentation.data import load_development_groups
from segmentation.model import ResidualUNet
from segmentation.training import SCHEMA
from test_multiview_dataset import create_fixture

spec=importlib.util.spec_from_file_location("improved_application",ROOT/"Tools/apply-improved-method.py")
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)


class ImprovedApplicationTests(unittest.TestCase):
    def setUp(self):
        self.temporary=tempfile.TemporaryDirectory();self.addCleanup(self.temporary.cleanup)
        self.root=Path(self.temporary.name);create_fixture(self.root,views=3)
        source=self.root/"capture";prep=self.root/"preprocessing"
        self.protocol={"status":"frozen_development_protocol","split_unit":"whole_volume",
            "source_data_generation_directory":str(source),"source_preprocessing_directory":str(prep),
            "source_dataset_sha256":module.sha256(source/"dataset.json"),
            "source_preprocessing_dataset_sha256":module.sha256(prep/"dataset.json"),
            "train_volume_ids":["volume_0000","volume_0001","volume_0003"],
            "validation_volume_ids":["volume_0002","volume_0004"],"test_volume_ids":["volume_0005"]}
        self.protocol_path=self.root/"protocol.json";write_json(self.protocol_path,self.protocol)

    def save_selection(self,directory,selection):
        path=self.root/directory/"frozen_selection.json";write_json(path,selection)
        write_json(path.parent/"frozen_test_evaluation.json",{"status":"complete","selection_sha256":module.sha256(path)})
        return path

    def method2_selection(self):
        _,groups,_=load_development_groups(self.protocol_path)
        reference=fit_normal_reference(groups,self.protocol["train_volume_ids"],self.root/"reference")
        contract={"protocol":str(self.protocol_path),"protocol_sha256":module.sha256(self.protocol_path),
                  "reference":str(reference),"reference_sha256":module.sha256(reference),
                  "clip_z":6.,"intensity_window":[0.,1.],"input_size":None}
        torch.manual_seed(10)
        model=ResidualUNet(base_channels=4,levels=2)
        checkpoint=self.root/"model.pt"
        torch.save({"schema":SCHEMA,"state_dict":model.state_dict(),
                    "contract":{"model_config":model.get_config(),"input_contract":contract}},checkpoint)
        calibration=self.root/"calibration.json";write_json(calibration,{"status":"validation_only_complete"})
        return self.save_selection("method2",{"status":"frozen_before_test","test_used_for_selection":False,"schema":SCHEMA,
            "input_contract":contract,"checkpoint":str(checkpoint),"checkpoint_sha256":module.sha256(checkpoint),
            "calibration":str(calibration),"calibration_sha256":module.sha256(calibration),"grid_size_xyz":[8,8,8],
            "selected":{"coverage_policy":{"minimum_fraction":1.},"presence_threshold":.1,"localization_threshold":.2}})

    def method1_selection(self):
        shape=(3,3,3);source=self.root/"cam";source.mkdir()
        references={}
        for key,array in (("mean",np.zeros(shape,np.float32)),("std",np.ones(shape,np.float32)),("upper",np.zeros(shape,np.float32))):
            path=self.root/(key+".npy");np.save(path,array);references[key]=module.file_record(path)
        raw=np.zeros(shape,np.float32);raw[1,1,1]=2;raw.tofile(source/"score.raw")
        np.full(shape,18,np.float32).tofile(source/"coverage.raw")
        metadata={"size":[3,3,3],"spacing_mm":[1,1,1],"origin_mm":[-1,-1,-1],
                  "direction_vectors":np.eye(3).tolist(),"dtype":"float32","coordinate_system":"volume_centered_mm",
                  "byte_order":"little_endian","axis_order":"x-fastest, then y, then z",
                  "result_stage":"normalized_volume","threshold_applied":False,"clamp_applied":False}
        write_json(source/"score.json",metadata)
        model=self.root/"anc.nrpd";model.write_bytes(b"Existing ANC model; not loaded by the application")
        entry={"status":"complete","volume_id":"volume_0005","photons":100,
               "normalized_volume":str(source/"score.raw"),"normalized_volume_metadata":str(source/"score.json"),
               "normalization_coverage":str(source/"coverage.raw"),
               "source_volume_metadata":str(self.root/"capture/volume_0005/volume.json"),
               "source_defects":str(self.root/"missing_annotations.json"),"views":[{"model_path":str(model)}]}
        write_json(source/"dataset.json",{"status":"complete","groups":[entry]})
        return self.save_selection("method1",{"status":"frozen_before_test","test_used_for_selection":False,
            "source_run":str(source),"source_dataset_sha256":module.sha256(source/"dataset.json"),
            "protocol":str(self.protocol_path),"protocol_sha256":module.sha256(self.protocol_path),
            "templates":references,"std_floor":.01,"kind":"envelope_z","support":"all_views",
            "support_rule":"coverage >= 0.999 * maximum coverage","histogram_bins":256,
            "selected":{"presence_feature":"maximum","presence_threshold":.3,"localization_threshold":.4}})

    def test_method2_actual_forward_and_fusion_do_not_depend_on_gt_files(self):
        selection=self.method2_selection();before=selection.read_bytes()
        deployment=self.root/"deployment.json"
        first=module.apply(2,selection,self.root/"before",device="cpu",deployment_manifest=deployment)
        # Delete every GT file, including held-out TEST, then predict again.
        for path in (self.root/"capture").rglob("defects*.json"):path.unlink()
        with patch("segmentation.evaluation.targets_on_grid",side_effect=AssertionError("GT cannot be an inference input")):
            second=module.apply(2,selection,self.root/"after",device="cpu",deployment_manifest=deployment)
        a=read_json(first);b=read_json(second)
        self.assertEqual(a["partition"],"test")
        self.assertEqual(a["volume_ids"],["volume_0005"])
        self.assertFalse(a["inference_gt_annotations_opened"])
        self.assertFalse(a["evaluation_metrics_computed"])
        for key in ("fused_score","fused_mask"):
            np.testing.assert_array_equal(np.fromfile(a["groups"][0][key],dtype="<f4"),np.fromfile(b["groups"][0][key],dtype="<f4"))
        np.testing.assert_array_equal(np.load(a["groups"][0]["probabilities_2d"]),np.load(b["groups"][0]["probabilities_2d"]))
        self.assertEqual(selection.read_bytes(),before)
        self.assertEqual(len(read_json(deployment)["methods"]["method2"]["applications"]),2)

    def test_method1_reuses_cam_without_annotations_or_selection_changes(self):
        selection=self.method1_selection();before=selection.read_bytes()
        path=module.apply(1,selection,self.root/"applied")
        result=read_json(path);row=result["groups"][0]
        self.assertEqual(row["predicted_voxels"],1)
        self.assertTrue(row["decision"]["predicted_defect"])
        self.assertFalse(result["training_or_calibration_performed"])
        self.assertEqual(selection.read_bytes(),before)
        with self.assertRaises(ValueError):module.apply(1,selection,self.root/"applied")

    def test_selection_and_referenced_file_hash_changes_are_rejected_before_output(self):
        selection=self.method1_selection();original=selection.read_bytes()
        value=read_json(selection);value["selected"]["presence_threshold"]+=.1;write_json(selection,value)
        with self.assertRaisesRegex(ValueError,"selection hash changed"):
            module.apply(1,selection,self.root/"rejected")
        self.assertFalse((self.root/"rejected").exists())
        selection.write_bytes(original)
        template=Path(read_json(selection)["templates"]["upper"]["path"])
        np.save(template,np.ones((3,3,3),np.float32))
        with self.assertRaisesRegex(ValueError,"file hash changed"):
            module.apply(1,selection,self.root/"rejected")
        self.assertEqual(selection.read_bytes(),original)
        self.assertFalse((self.root/"rejected").exists())

    def test_partition_filter_never_silently_includes_other_splits(self):
        self.assertEqual(module.selected_ids(self.protocol,"test"),["volume_0005"])
        self.assertEqual(len(module.selected_ids(self.protocol,"all")),6)
        with self.assertRaises(ValueError):module.selected_ids(self.protocol,"train",["volume_0005"])


if __name__=="__main__":unittest.main()
