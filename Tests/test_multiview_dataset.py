"""Repository-contract fixtures and tests for methods 3 and 4."""
from __future__ import annotations

import copy
from pathlib import Path
import sys
import tempfile
import unittest

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Implement"))
from multiview_rcnn.dataset import group_tensors, load_groups, read_json, split_volumes, validate_settings, write_json


def create_fixture(root: Path, *, preprocessed=True, photon_counts=(100,), views=3) -> Path:
    """Create six annotated volumes, two classes, and completed capture/AIE runs.

    Return root/config.json.  Source manifests are root/capture/{dataset,
    projections}.json; optional AIE manifests are root/preprocessing/.
    Tests and full pipeline smoke runs share this small, deterministic fixture.
    """
    root = Path(root).resolve()
    capture, prep = root / "capture", root / "preprocessing"
    capture.mkdir(parents=True, exist_ok=True)
    prep.mkdir(parents=True, exist_ok=True)
    source = {"status": "complete", "volumes": [], "projections_manifest": "projections.json",
              "acquisitions_expected": 6 * len(photon_counts) * views,
              "acquisitions_completed": 6 * len(photon_counts) * views}
    projections = {"status": "complete", "projections": []}
    selected = {"status": "complete", "projections": []}
    for index in range(6):
        identifier = f"volume_{index:04}"
        directory = capture / identifier
        directory.mkdir(exist_ok=True)
        metadata = {"size": [8, 8, 8], "spacing_mm": [1, 1, 1], "origin_mm": [-3.5] * 3,
                    "direction_vectors": np.eye(3).tolist(), "coordinate_system": "volume_centered_mm"}
        defects = {"coordinate_system": "volume_centered_mm", "defects": []}
        if index >= 3:
            defects["defects"].append({"id": "sphere_0", "shape": "sphere", "diameter_mm": 3.,
                                       "center_mm": [0., 0., 0.]})
        camera = {"acquisition": {"rotation_axis": "z", "view_count": views,
                                   "photon_counts": list(photon_counts)},
                  "geometry": {"sdo_mm": 100., "sdd_mm": 120.},
                  "detector": {"size": [16, 16], "pixel_pitch_mm": [1., 1.], "thickness_mm": .25}}
        write_json(directory / "volume.json", metadata)
        write_json(directory / "defects.json", defects)
        write_json(directory / "configuration.json", camera)
        (directory / "volume.raw").write_bytes(bytes(8 ** 3))
        source["volumes"].append({"id": identifier, "metadata_path": f"{identifier}/volume.json",
                                  "defects_path": f"{identifier}/defects.json",
                                  "configuration": f"{identifier}/configuration.json",
                                  "volume_path": f"{identifier}/volume.raw", "view_count": views})
        for photons in photon_counts:
            for view_index in range(views):
                relative = Path(identifier) / f"photons_{photons}" / f"view_{view_index:04}"
                view_root = capture / relative
                view_root.mkdir(parents=True, exist_ok=True)
                y, x = np.mgrid[:16, :16]
                pixels = (x + y + index) / 36.
                if index >= 3:
                    pixels = pixels - .2 * ((x - 7.5)**2 + (y - 7.5)**2 <= 3)
                pixels = pixels.astype(np.float32)
                Image.fromarray(pixels).save(view_root / "image.tiff")
                write_json(view_root / "defects_2d.json", {"coordinate_system": "detector_pixels",
                           "defects": [] if index < 3 else [{"id": "sphere_0", "visible": True}]})
                record = {"volume_id": identifier, "photons": photons, "view_index": view_index,
                          "status": "complete", "gantry_angle_deg": view_index * 360. / views,
                          "scan_z_mm": 0., "rotation_axis": "z", "has_defect_annotations": True,
                          "image_path": str((relative / "image.tiff").as_posix()),
                          "normalized_image_path": str((relative / "image.tiff").as_posix()),
                          "defects_path": str((relative / "defects_2d.json").as_posix())}
                projections["projections"].append(record)
                prepared = copy.deepcopy(record)
                prepared["source_image_path"] = str(view_root / "image.tiff")
                prepared["defects_path"] = str(view_root / "defects_2d.json")
                output = prep / relative / "aie.tiff"
                output.parent.mkdir(parents=True, exist_ok=True)
                Image.fromarray(pixels).save(output)
                prepared["preprocessed_image_path"] = str(output)
                selected["projections"].append(prepared)
    write_json(capture / "dataset.json", source)
    write_json(capture / "projections.json", projections)
    write_json(prep / "dataset.json", {"status": "complete", "stage": "preprocessing",
               "filter": "Rigel.AIE", "geometry_preserved": True,
               "source_data_generation_directory": str(capture), "projections_manifest": "projections.json",
               "source_projection_image": "image_path", "output_range": [0., 1.],
               "images_expected": source["acquisitions_expected"], "images_completed": source["acquisitions_completed"]})
    write_json(prep / "projections.json", selected)
    config = {"execution_mode": "train_infer", "output_directory": "output", "device": "cpu",
              "input_size": [16, 16], "feature_grid_size": [8, 8, 8], "feature_grid": "source_grid",
              "model": {"backbone": "tiny", "pretrained": False, "feature_channels": 8,
                        "proposals": 4, "anchor_sizes": [2, 4], "score_threshold": .5, "mask_size": 4},
              "training": {"epochs": 1, "seed": 1729, "learning_rate": .001,
                           "validation_fraction": .2, "test_fraction": .2}}
    if preprocessed:
        config["preprocessing_directory"] = "preprocessing"
        config["projection_image"] = "preprocessed_image_path"
    else:
        config.update(data_generation_directory="capture", projection_image="image_path", input_min=0., input_max=1.)
    write_json(root / "config.json", config)
    return root / "config.json"


class MultiViewDatasetTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.config_path = create_fixture(self.root)

    def modify(self, relative, callback):
        path = self.root / relative
        data = read_json(path)
        callback(data)
        write_json(path, data)

    def test_complete_preprocessing_and_source_provenance(self):
        settings, groups = load_groups(self.config_path)
        self.assertEqual(len(groups), 6)
        self.assertEqual(settings["selected_volume_ids"], [f"volume_{i:04}" for i in range(6)])
        self.assertEqual(sum(bool(g["defects"]) for g in groups), 3)
        self.assertEqual(len(groups[0]["views"]), 3)
        self.assertEqual((settings["input_min"], settings["input_max"]), (0., 1.))
        for group in groups:
            for view in group["views"]:
                self.assertIn("preprocessing", view["image"])
                self.assertIn("capture", view["source_image"])

    def test_source_only_input_and_latest_pointer(self):
        config = create_fixture(self.root / "raw", preprocessed=False)
        capture = config.parent / "capture"
        run = capture / "run_1"
        run.mkdir()
        manifest = read_json(capture / "dataset.json")
        manifest["projections_manifest"] = "../projections.json"
        for volume in manifest["volumes"]:
            for key in ("metadata_path", "defects_path", "configuration", "volume_path"):
                volume[key] = "../" + volume[key]
        write_json(run / "dataset.json", manifest)
        (capture / "dataset.json").unlink()
        write_json(capture / "latest.json", {"status": "complete", "dataset_path": "run_1/dataset.json"})
        settings, groups = load_groups(config)
        self.assertEqual(len(groups), 6)
        self.assertEqual(settings["source_data_generation_directory"], str(run.resolve()))

    def test_duplicate_selected_view_is_rejected(self):
        self.modify("preprocessing/projections.json", lambda d: d["projections"].append(copy.deepcopy(d["projections"][0])))
        with self.assertRaisesRegex(ValueError, "duplicated"):
            load_groups(self.config_path)

    def test_missing_selected_view_is_rejected(self):
        self.modify("preprocessing/projections.json", lambda d: d["projections"].pop())
        with self.assertRaisesRegex(ValueError, "exactly cover"):
            load_groups(self.config_path)

    def test_incomplete_source_status_is_rejected(self):
        self.modify("capture/projections.json", lambda d: d["projections"][0].update(status="running"))
        with self.assertRaisesRegex(ValueError, "incomplete"):
            load_groups(self.config_path)

    def test_deleted_view_from_both_manifests_cannot_hide_incomplete_group(self):
        for name in ("capture", "preprocessing"):
            self.modify(f"{name}/projections.json", lambda d: d["projections"].pop())
        self.modify("capture/dataset.json", lambda d: d.update(acquisitions_expected=17, acquisitions_completed=17))
        self.modify("preprocessing/dataset.json", lambda d: d.update(images_expected=17, images_completed=17))
        with self.assertRaisesRegex(ValueError, "views are incomplete"):
            load_groups(self.config_path)

    def test_changed_camera_and_source_provenance_rejected(self):
        self.modify("preprocessing/projections.json", lambda d: d["projections"][0].update(gantry_angle_deg=12.))
        with self.assertRaisesRegex(ValueError, "altered gantry_angle"):
            load_groups(self.config_path)
        self.config_path = create_fixture(self.root)
        self.modify("preprocessing/projections.json", lambda d: d["projections"][0].update(source_image_path="wrong.tiff"))
        with self.assertRaisesRegex(ValueError, "source image provenance"):
            load_groups(self.config_path)

    def test_missing_explicit_labels_are_rejected(self):
        self.modify("capture/volume_0000/defects.json", lambda d: d.pop("defects"))
        with self.assertRaisesRegex(ValueError, "Explicit world-coordinate defects"):
            load_groups(self.config_path)

    def test_missing_source_projection_annotations_are_rejected(self):
        projection = read_json(self.root / "capture/projections.json")["projections"][0]
        (self.root / "capture" / projection["defects_path"]).unlink()
        with self.assertRaisesRegex(ValueError, "source projection defect annotations"):
            load_groups(self.config_path)

    def test_input_dimensions_must_match_detector(self):
        projection = read_json(self.root / "preprocessing/projections.json")["projections"][0]
        Image.fromarray(np.zeros((15, 16), np.float32)).save(projection["preprocessed_image_path"])
        with self.assertRaisesRegex(ValueError, "detector-sized scalar"):
            load_groups(self.config_path)

    def test_unknown_subset_volume_is_rejected(self):
        self.modify("config.json", lambda d: d.update(volume_ids=["missing_volume"]))
        with self.assertRaisesRegex(ValueError, "unknown source volume"):
            load_groups(self.config_path)

    def test_nonfinite_pixels_are_rejected_during_validation(self):
        projection = read_json(self.root / "preprocessing/projections.json")["projections"][0]
        pixels = np.zeros((16, 16), np.float32)
        pixels[0, 0] = np.nan
        Image.fromarray(pixels).save(projection["preprocessed_image_path"])
        with self.assertRaisesRegex(ValueError, "nonfinite pixels"):
            load_groups(self.config_path)

    def test_photon_variants_share_independent_deterministic_splits(self):
        config = create_fixture(self.root / "photons", photon_counts=(100, 200))
        settings, groups = load_groups(config)
        self.assertEqual(len(groups), 12)
        first = split_volumes(groups, settings["training"])
        second = split_volumes(list(reversed(groups)), settings["training"])
        self.assertEqual(first, second)
        self.assertEqual([len(first[name]) for name in ("train", "validation", "test")], [2, 2, 2])
        all_ids = [identifier for ids in first.values() for identifier in ids]
        self.assertEqual(len(all_ids), len(set(all_ids)))
        for ids in first.values():
            self.assertEqual(sum(int(identifier[-4:]) >= 3 for identifier in ids), 1)
            self.assertEqual(sum(g["volume_id"] in ids for g in groups), 4)

    def test_subset_filter_preserves_all_provenance_checks(self):
        self.modify("config.json", lambda d: d.update(volume_ids=["volume_0000", "volume_0003"]))
        settings, groups = load_groups(self.config_path)
        self.assertEqual([g["volume_id"] for g in groups], ["volume_0000", "volume_0003"])
        self.assertEqual(settings["selected_volume_ids"], ["volume_0000", "volume_0003"])
        self.modify("preprocessing/projections.json", lambda d: d["projections"][-1].update(status="running"))
        with self.assertRaisesRegex(ValueError, "incomplete"):
            load_groups(self.config_path)

    def test_group_tensor_shapes_values_and_targets(self):
        import torch
        settings, groups = load_groups(self.config_path)
        images, sample, valid, targets, excluded = group_tensors(groups[3], settings, "cpu")
        self.assertEqual(images.shape, (3, 3, 16, 16))
        self.assertEqual(sample.shape, (3, 8, 8, 8, 2))
        self.assertEqual(valid.shape, (3, 8, 8, 8))
        self.assertTrue(torch.isfinite(images).all())
        self.assertTrue(torch.equal(images[:, 0], images[:, 1]))
        self.assertGreater(valid.sum().item(), 0)
        self.assertEqual(targets["boxes"].shape, (1, 6))
        self.assertEqual(targets["masks"].shape, (1, 8, 8, 8))
        self.assertGreater(targets["masks"].sum().item(), 0)
        self.assertEqual(excluded, [])

    def test_invalid_dimensions_and_finite_settings(self):
        baseline = read_json(self.config_path)
        cases = [("input_size", [16, 16.5]), ("input_size", [16]),
                 ("feature_grid_size", [8, 8, 0]), ("input_min", float("nan")),
                 ("training", {"epochs": True}), ("training", {"learning_rate": float("inf")}),
                 ("model", {"anchor_sizes": [float("nan")]}),
                 ("model", {"score_threshold": 2}), ("volume_ids", ["x", "x"])]
        for key, value in cases:
            with self.subTest(key=key, value=value):
                settings = copy.deepcopy(baseline)
                settings[key] = value
                with self.assertRaises(ValueError):
                    validate_settings(settings)

    def test_integral_json_floats_are_canonicalized_for_training(self):
        settings = read_json(self.config_path)
        settings["training"].update(epochs=1.0, seed=1729.0)
        settings["model"].update(feature_channels=8.0, proposals=4.0, mask_size=4.0)
        settings["input_size"] = [16.0,16.0]
        validate_settings(settings)
        for key in ("epochs","seed"):
            self.assertIsInstance(settings["training"][key],int)
        for key in ("feature_channels","proposals","mask_size"):
            self.assertIsInstance(settings["model"][key],int)
        self.assertTrue(all(isinstance(value,int) for value in settings["input_size"]))

    def test_consistently_corrupted_angles_still_fail_capture_schedule(self):
        for manifest in ("capture/projections.json","preprocessing/projections.json"):
            self.modify(manifest,lambda d:d["projections"][0].update(gantry_angle_deg=13.0))
        with self.assertRaisesRegex(ValueError,"declared acquisition schedule"):
            load_groups(self.config_path)


if __name__ == "__main__":
    unittest.main()
