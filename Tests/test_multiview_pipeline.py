"""Exercise actual optimizer -> checkpoint -> 3D/2D exports for both methods."""
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np
import torch
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT / "Implement"))
from multiview_rcnn.dataset import read_json, write_json
from multiview_rcnn.pipeline import run
from test_multiview_dataset import create_fixture


class PipelineTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        torch.set_num_threads(2)

    def test_both_methods_train_reload_project_and_hold_out_test(self):
        with tempfile.TemporaryDirectory(prefix="multiview pipeline ") as temporary:
            config_path = create_fixture(Path(temporary))
            original = read_json(config_path)
            for method in (3,4):
                with self.subTest(method=method):
                    settings = dict(original)
                    settings["output_directory"] = f"output_method_{method}"
                    settings["model"] = {**settings["model"],"score_threshold":0.0}
                    write_json(config_path,settings)
                    trained = run(config_path,method)
                    manifest = read_json(trained / "dataset.json")
                    self.assertEqual(manifest["status"],"complete")
                    self.assertEqual(manifest["groups_completed"],6)
                    self.assertEqual(manifest["inferred_views"],18)
                    self.assertTrue((trained / "training/model.pt").is_file())
                    history = read_json(trained / "training/history.json")
                    self.assertTrue(np.isfinite(history["epochs"][0]["train_loss"]))
                    evaluation = read_json(trained / "evaluation.json")
                    self.assertEqual(evaluation["metrics"]["image_count"],6)
                    self.assertEqual(set(evaluation["test_volume_ids"]),set(manifest["splits"]["test"]))
                    self.assertFalse(set(manifest["splits"]["train"]) & set(evaluation["test_volume_ids"]))
                    first = manifest["groups"][0]
                    self.assertEqual(np.fromfile(first["fused_mask"],dtype="<f4").size,8**3)
                    metadata = read_json(Path(first["fused_mask"]).with_suffix(".json"))
                    self.assertEqual(metadata["origin_mm"],[-3.5]*3)
                    self.assertEqual(metadata["spacing_mm"],[1]*3)
                    with Image.open(first["views"][0]["detection_mask"]) as image:
                        self.assertLessEqual(set(np.array(image).ravel()),{0,255})
                    instances = read_json(first["instances"])["instances"]
                    self.assertGreater(len(instances),0)
                    if method == 4:
                        self.assertTrue(all(Path(i["mask_probability"]).is_file() for i in instances))
                    settings["execution_mode"] = "infer"
                    settings["model_path"] = str(trained / "training/model.pt")
                    write_json(config_path,settings)
                    inferred = run(config_path,method)
                    reloaded = read_json(inferred / "dataset.json")
                    np.testing.assert_array_equal(np.fromfile(first["fused_score"],dtype="<f4"),
                        np.fromfile(reloaded["groups"][0]["fused_score"],dtype="<f4"))
                    latest = read_json(inferred.parent / "latest.json")
                    settings["input_min"], settings["input_max"] = 0.0, 2.0
                    write_json(config_path,settings)
                    with self.assertRaisesRegex(ValueError,"differs from training"):
                        run(config_path,method)
                    self.assertEqual(read_json(inferred.parent / "latest.json"),latest)
                    failed = sorted(inferred.parent.glob("run_*/dataset.json"))[-1]
                    self.assertEqual(read_json(failed)["status"],"failed")

    def test_preparation_and_validation_do_not_publish_inference(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = create_fixture(Path(temporary))
            settings = read_json(path)
            settings["execution_mode"] = "train_prepare"
            write_json(path,settings)
            prepared = run(path,4)
            manifest = read_json(prepared / "training/dataset.json")
            self.assertEqual(manifest["split_unit"],"whole_volume")
            self.assertFalse((prepared / "training/model.pt").exists())
            self.assertFalse((prepared.parent / "latest.json").exists())
            validated = run(path,3,True)
            self.assertEqual(read_json(validated / "dataset.json")["status"],"validated")
            self.assertFalse((prepared.parent / "latest.json").exists())


if __name__ == "__main__":
    unittest.main()
