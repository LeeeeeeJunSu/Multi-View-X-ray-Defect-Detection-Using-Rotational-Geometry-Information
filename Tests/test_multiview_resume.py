"""Completed-epoch recovery preserves stochastic training and optimizer state."""
import copy
from pathlib import Path
import sys
import tempfile
import unittest

import torch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.dataset import load_groups, read_json, split_volumes, write_json
from multiview_rcnn.pipeline import RESUME_SCHEMA, train
from test_multiview_dataset import create_fixture


class ResumeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        torch.set_num_threads(2)

    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(prefix="multiview resume ")
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        config = create_fixture(self.root / "fixture")
        self.settings, self.groups = load_groups(config)
        self.splits = split_volumes(self.groups, self.settings["training"])

    def invoke(self, destination, settings=None, method=3):
        path = self.root / destination
        path.mkdir(parents=True, exist_ok=True)
        train(self.groups, settings or self.settings, method, path, self.splits, torch.device("cpu"))
        return path

    def assert_state_equal(self, first, second):
        if torch.is_tensor(first):
            self.assertTrue(torch.equal(first, second))
        elif isinstance(first, dict):
            self.assertEqual(first.keys(), second.keys())
            for key in first:
                self.assert_state_equal(first[key], second[key])
        elif isinstance(first, (tuple, list)):
            self.assertEqual(len(first), len(second))
            for one, two in zip(first, second):
                self.assert_state_equal(one, two)
        else:
            self.assertEqual(first, second)

    def test_two_epochs_equal_one_epoch_plus_resume_for_both_methods(self):
        for method in (3, 4):
            with self.subTest(method=method):
                uninterrupted = copy.deepcopy(self.settings)
                uninterrupted["training"]["epochs"] = 2
                full = self.invoke(f"full_{method}", uninterrupted, method)
                first = self.invoke(f"first_{method}", method=method)
                resumed_settings = copy.deepcopy(uninterrupted)
                resumed_settings["training"]["resume_checkpoint"] = str(first / "training/resume.pt")
                # A self-contained epoch checkpoint remains usable if the
                # separate inference artifact has been moved or removed.
                (first / "training/model.pt").unlink()
                recovered = self.invoke(f"resumed_{method}", resumed_settings, method)
                before = torch.load(full / "training/resume.pt", weights_only=True)
                after = torch.load(recovered / "training/resume.pt", weights_only=True)
                self.assertEqual(after["schema"], RESUME_SCHEMA)
                self.assertEqual(after["completed_epoch"], 2)
                for key in ("state_dict", "optimizer_state", "rng_state", "history", "best_checkpoint"):
                    self.assert_state_equal(before[key], after[key])
                self.assertEqual(read_json(full / "training/history.json")["epochs"],
                                 read_json(recovered / "training/history.json")["epochs"])

    def test_old_best_only_checkpoint_cannot_claim_epoch_resume(self):
        first = self.invoke("old_best")
        settings = copy.deepcopy(self.settings)
        settings["training"].update(epochs=2, resume_checkpoint=str(first / "training/model.pt"))
        with self.assertRaisesRegex(ValueError, "best-only"):
            self.invoke("invalid_best", settings)

    def test_resume_rejects_changed_contract_and_malformed_history(self):
        first = self.invoke("contract_original")
        saved = torch.load(first / "training/resume.pt", weights_only=True)
        for key in ("method", "splits", "input_contract", "model_config", "optimizer_contract",
                    "source_data_generation_directory", "device_type", "history"):
            with self.subTest(field=key):
                changed = copy.deepcopy(saved)
                changed[key] = [] if key == "history" else "changed"
                path = self.root / f"changed_{key}.pt"
                torch.save(changed, path)
                settings = copy.deepcopy(self.settings)
                settings["training"].update(epochs=2, resume_checkpoint=str(path))
                with self.assertRaises(ValueError):
                    self.invoke(f"invalid_{key}", settings)

    def test_completed_resume_can_export_without_extra_epoch(self):
        first = self.invoke("completed_original")
        settings = copy.deepcopy(self.settings)
        settings["training"]["resume_checkpoint"] = str(first / "training/resume.pt")
        restored = self.invoke("completed_restored", settings)
        self.assertEqual(read_json(restored / "training/history.json")["epochs"],
                         read_json(first / "training/history.json")["epochs"])
        self.assertTrue((restored / "training/model.pt").is_file())
        saved = torch.load(restored / "training/resume.pt", weights_only=True)
        self.assertEqual(saved["best_checkpoint_path"], str((restored / "training/model.pt").resolve()))
        settings["training"]["epochs"] = 0
        with self.assertRaisesRegex(ValueError, "precede"):
            self.invoke("requested_earlier_epoch", settings)


if __name__ == "__main__":
    unittest.main()
