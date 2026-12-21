"""Freezing preserves selected latest weights and cannot evaluate TEST early."""
import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.pipeline import SCHEMA,RESUME_SCHEMA,_input_contract
spec=importlib.util.spec_from_file_location("freeze_rcnn_test",ROOT/"Tools/freeze-rcnn-profile.py")
tool=importlib.util.module_from_spec(spec);spec.loader.exec_module(tool)


class FrozenRcnnTests(unittest.TestCase):
    def fixture(self,root):
        protocol={"status":"frozen_development_protocol","split_unit":"whole_volume",
                  "train_volume_ids":["train"],"validation_volume_ids":["validation"],"test_volume_ids":["test"],
                  "source_data_generation_directory":str(root/"source")}
        pp=root/"protocol.json";write_json(pp,protocol)
        settings={"source_data_generation_directory":str(root/"source"),"input_size":[16,16]}
        cp=root/"configuration.json";write_json(cp,settings)
        state={"schema":RESUME_SCHEMA,"method":3,"completed_epoch":40,"history":[{"epoch":40,"validation_loss":.9}],
               "state_dict":{"value":torch.tensor(40.)},"best_checkpoint":{"state_dict":{"value":torch.tensor(37.)}},
               "model_config":{"backbone":"tiny"},"input_contract":_input_contract(settings),
               "splits":{"train":["train"],"validation":["validation"],"test":["test"]},
               "source_data_generation_directory":str(root/"source")}
        mp=root/"resume.pt";torch.save(state,mp)
        chosen={"method":3,"epoch":40,"checkpoint":str(mp),"score_threshold":.67,"mask_threshold":.5,
                "metrics":{"bbox_f1":.6,"presence_balanced_accuracy":1.}}
        report={"status":"complete","scope":"common validation only; frozen test untouched","protocol":str(pp),
                "protocol_sha256":tool.digest(pp),"methods":{"3":{"selected":chosen,
                "calibration_volume_ids":["validation"],"test_overlap_in_historical_model_training":[],
                "candidates":[{"checkpoint":str(mp),"checkpoint_sha256":tool.digest(mp)}]}}}
        rp=root/"validation.json";write_json(rp,report)
        return rp,cp,mp,report

    def test_selected_latest_state_is_frozen_without_test_images_annotations_or_inference(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,mp,_=self.fixture(root)
            with mock.patch("PIL.Image.open",side_effect=AssertionError("No image reads while freezing")),mock.patch("multiview_rcnn.pipeline.run",side_effect=AssertionError("No inference while freezing")):
                path=tool.freeze_profile(rp,3,cp,root/"frozen")
            selected,config=tool.verify_selection(path)
            weights=torch.load(selected["checkpoint"],weights_only=True)
            self.assertEqual(weights["schema"],SCHEMA);self.assertEqual(weights["best_epoch"],40)
            self.assertEqual(float(weights["state_dict"]["value"]),40.)
            self.assertNotIn("best_checkpoint",weights)
            self.assertEqual(config["volume_ids"],["test"])
            self.assertEqual(config["inference_score_threshold"],.67)
            self.assertEqual(config["execution_mode"],"infer")
            self.assertEqual(selected["test_predictions_during_freeze"],0)

    def test_contaminated_validation_scope_is_rejected_before_output(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,_,report=self.fixture(root)
            report["methods"]["3"]["calibration_volume_ids"]=["test"];write_json(rp,report)
            with self.assertRaisesRegex(ValueError,"Validation IDs"):
                tool.freeze_profile(rp,3,cp,root/"rejected")
            self.assertFalse((root/"rejected").exists())

    def test_checkpoint_tampering_is_rejected_before_output(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,mp,_=self.fixture(root)
            with mp.open("ab") as stream:stream.write(b"changed")
            with self.assertRaisesRegex(ValueError,"checkpoint hash"):
                tool.freeze_profile(rp,3,cp,root/"rejected")
            self.assertFalse((root/"rejected").exists())

    def test_gate_failure_and_nonfinite_override_are_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,_,_=self.fixture(root)
            for minimum in (.9,float("nan")):
                with self.assertRaises(ValueError):tool.freeze_profile(rp,3,cp,root/"rejected",minimum)
            self.assertFalse((root/"rejected").exists())

    def test_frozen_configuration_tampering_and_duplicate_completed_test_are_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,_,_=self.fixture(root)
            path=tool.freeze_profile(rp,3,cp,root/"frozen")
            write_json(path.parent/"test_evaluation.json",{"status":"complete"})
            with mock.patch("multiview_rcnn.pipeline.run",side_effect=AssertionError("Duplicate test inference")):
                with self.assertRaisesRegex(ValueError,"already has"):tool.evaluate_frozen(path)
            config_path=Path(read_json(path)["configuration"])
            config=read_json(config_path);config["inference_score_threshold"]=.1;write_json(config_path,config)
            with self.assertRaisesRegex(ValueError,"configuration hash"):tool.verify_selection(path)

    def test_concurrent_test_evaluation_is_rejected_before_inference(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);rp,cp,_,_=self.fixture(root)
            path=tool.freeze_profile(rp,3,cp,root/"frozen")
            (path.parent/"test_started.lock").write_text(tool.digest(path),encoding="utf-8")
            with mock.patch("multiview_rcnn.pipeline.run",side_effect=AssertionError("Concurrent test inference")):
                with self.assertRaisesRegex(ValueError,"already started"):tool.evaluate_frozen(path)


if __name__=="__main__":unittest.main()
