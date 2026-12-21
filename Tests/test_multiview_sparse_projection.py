"""Sparse projections checked against independent exhaustive ray/cell tests."""

import importlib.util
import json
import math
from pathlib import Path
import sys
import tempfile
import unittest

import numpy as np


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.geometry import Grid
from multiview_rcnn.sparse_projection import project_sparse_mask


def camera(axis="z", size=(17, 15), pitch=(.4, .55), sod=20., sdd=31.):
    return dict(axis=axis, size=size, pitch=pitch, sod=sod, entrance_sdd=sdd)


def view(angle=0., scan=0.):
    return dict(gantry_angle_deg=angle, scan_z_mm=scan)


def rotate(point, axis, degrees):
    x, y, z = point
    c, s = math.cos(math.radians(degrees)), math.sin(math.radians(degrees))
    return np.array((x, c*y-s*z, s*y+c*z) if axis == "x" else (c*x-s*y, s*x+c*y, z))


def exhaustive_reference(mask, grid, calibrated_camera, calibrated_view):
    """No production projection, ray construction, or slab solver is used."""
    cam, vw = calibrated_camera, calibrated_view
    width, height = map(int,cam["size"])
    source = rotate((0, -cam["sod"], 0), cam["axis"], vw["gantry_angle_deg"])
    source += (0, 0, vw["scan_z_mm"])
    cells = []
    for z, y, x in np.argwhere(mask):
        center = grid.origin + np.array((x, y, z)) * grid.spacing
        cells.append((center - grid.spacing/2, center + grid.spacing/2))
    result = np.zeros((height, width), dtype=bool)
    for row in range(height):
        for col in range(width):
            detector = ((col-(width-1)/2)*cam["pitch"][0], cam["entrance_sdd"]-cam["sod"],
                        (row-(height-1)/2)*cam["pitch"][1])
            end = rotate(detector, cam["axis"], vw["gantry_angle_deg"]) + (0, 0, vw["scan_z_mm"])
            direction = end-source
            for low, high in cells:
                start_t, end_t = 0., 1.
                for axis in range(3):
                    if abs(direction[axis]) <= 1e-12:
                        if not low[axis] <= source[axis] <= high[axis]:
                            end_t = -1.
                            break
                    else:
                        t1, t2 = (low[axis]-source[axis])/direction[axis], (high[axis]-source[axis])/direction[axis]
                        start_t, end_t = max(start_t, min(t1,t2)), min(end_t, max(t1,t2))
                if end_t >= start_t:
                    result[row, col] = True
                    break
    return result


class SparseProjectionTests(unittest.TestCase):
    def assert_reference(self, mask, grid, cam, vw):
        actual = project_sparse_mask(mask, grid, cam, vw)
        np.testing.assert_array_equal(actual, exhaustive_reference(mask, grid, cam, vw))
        self.assertEqual(actual.dtype, np.bool_)
        return actual

    def test_empty_mask_and_detector_shape(self):
        grid = Grid((4, 3, 2), (.3, .7, 1.1), (-.4, .2, 1.))
        result = self.assert_reference(np.zeros((2,3,4), dtype=bool), grid, camera(size=(11,7)), view())
        self.assertEqual(result.shape, (7,11))
        self.assertFalse(result.any())

    def test_anisotropic_origin_pitch_and_both_rotation_axes(self):
        grid = Grid((4,3,2), (.7, .9, 1.1), (-1.3, -.8, -.3))
        mask = np.zeros((2,3,4), dtype=bool)
        mask[0,0,1] = mask[0,2,3] = mask[1,1,2] = True
        for axis in ("x", "z"):
            for angle in (0, 20, 57, 90, 180, 279):
                with self.subTest(axis=axis, angle=angle):
                    self.assert_reference(mask, grid, camera(axis), view(angle))

    def test_scan_z_translation_is_equivalent(self):
        mask = np.ones((2,2,2), dtype=bool)
        grid = Grid((2,2,2), (.8,.8,.8), (-.4,-.4,2.6))
        shifted = self.assert_reference(mask, grid, camera(), view(37,3))
        base = Grid(grid.size, grid.spacing, grid.origin-(0,0,3))
        np.testing.assert_array_equal(shifted, project_sparse_mask(mask,base,camera(),view(37)))

    def test_half_pitch_cell_has_area_when_center_misses_every_ray(self):
        grid = Grid((1,1,1), (.65,.65,.65), (.14,.03,.12))
        projected = self.assert_reference(np.ones((1,1,1),bool),grid,camera(),view(23))
        self.assertGreater(projected.sum(), 1)

    def test_oblique_silhouette_is_not_its_projected_bounding_rectangle(self):
        grid = Grid((1,1,1), (1.8,1.8,1.8), (0,0,0))
        calibrated = camera("x",size=(41,41),pitch=(.2,.2),sod=5,sdd=9)
        projected = self.assert_reference(np.ones((1,1,1),bool),grid,calibrated,view(39))
        y,x = np.nonzero(projected)
        self.assertGreater(len(x),0)
        self.assertLess(len(x),(y.max()-y.min()+1)*(x.max()-x.min()+1))

    def test_partial_detector_bounds_and_entirely_outside(self):
        for origin in ((2.1,.2,1.4), (100,0,100), (-100,0,-100)):
            with self.subTest(origin=origin):
                grid = Grid((2,2,2), (.8,.8,.8), origin)
                self.assert_reference(np.ones((2,2,2),bool),grid,camera(),view(13))

    def test_source_plane_and_detector_segment_clipping(self):
        for origin in ((0,-20,0),(0,-22,0),(0,13,0),(0,10.8,0)):
            with self.subTest(origin=origin):
                grid = Grid((1,1,1), (2,2,2), origin)
                self.assert_reference(np.ones((1,1,1),bool),grid,camera(),view())

    def test_singleton_detector_and_boundary_tangent(self):
        grid = Grid((1,1,1), (1,1,1), (.5,0,0))
        result = self.assert_reference(np.ones((1,1,1),bool),grid,camera(size=(1,1)),view())
        self.assertTrue(result[0,0])

    def test_integer_valued_json_detector_dimensions(self):
        grid = Grid((1,1,1),(1,1,1),(0,0,0))
        result = self.assert_reference(np.ones((1,1,1),bool),grid,camera(size=(11.,9.)),view())
        self.assertEqual(result.shape,(9,11))

    def test_union_of_cells_and_multiple_chunks(self):
        grid = Grid((14,14,14), (.08,.08,.08), (-.52,-.52,-.52))
        mask = np.ones(grid.size[::-1],bool)
        full = project_sparse_mask(mask,grid,camera(size=(11,9)),view(26))
        whole_cell = Grid((1,1,1), np.asarray(grid.size)*grid.spacing, (0,0,0))
        np.testing.assert_array_equal(full,exhaustive_reference(np.ones((1,1,1),bool),whole_cell,camera(size=(11,9)),view(26)))

    def test_invalid_binary_masks_and_camera_are_rejected(self):
        grid = Grid((2,2,2),(1,1,1),(0,0,0))
        for mask in (np.zeros((2,2)), np.zeros((1,2,2)), np.full((2,2,2),.5), np.full((2,2,2),np.nan), np.full((2,2,2),2)):
            with self.subTest(shape=mask.shape, value=mask.flat[0]):
                with self.assertRaises(ValueError):
                    project_sparse_mask(mask,grid,camera(),view())
        with self.assertRaises(ValueError):
            project_sparse_mask(np.zeros((2,2,2)),grid,camera("x"),view(scan=1))


class ComparisonContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        spec = importlib.util.spec_from_file_location("compare_improved_methods",ROOT/"Tools"/"compare-improved-methods.py")
        cls.cli = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(cls.cli)

    def test_semantic_objects_use_eight_connectivity_and_keep_single_pixels(self):
        mask = np.zeros((5,5),bool)
        mask[0,0] = mask[1,1] = mask[4,4] = True
        objects = self.cli.semantic_instances(mask)
        self.assertEqual(sorted(int(obj.sum()) for obj in objects), [1,2])

    def test_native_union_micro_counts_include_normal_false_positives(self):
        truth = np.zeros((3,3),bool)
        truth[0,0] = truth[0,1] = True
        pred = np.zeros_like(truth)
        pred[0,0] = pred[1,1] = True
        counts = self.cli.pixel_counts(truth,pred)
        counts = {k:v+self.cli.pixel_counts(np.zeros_like(truth),np.ones_like(pred))[k] for k,v in counts.items()}
        result = self.cli.pixel_metrics(counts)
        self.assertEqual((result["tp"],result["fp"],result["fn"],result["tn"]),(1,10,1,6))
        self.assertAlmostEqual(result["dice"],2/13)

    def test_pixel_aggregation_accepts_a_single_pass_generator(self):
        rows = [dict(tp=1,fp=2,fn=3,tn=4),dict(tp=5,fp=6,fn=7,tn=8)]
        result = self.cli.sum_pixels(row for row in rows)
        self.assertEqual({key:result[key] for key in rows[0]},dict(tp=6,fp=8,fn=10,tn=12))
        self.assertAlmostEqual(result["dice"],.4)

    def test_only_matching_frozen_test_exports_are_accepted(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            protocol,selection,manifest = root/"protocol.json",root/"selection.json",root/"dataset.json"
            protocol.write_text("{}",encoding="utf-8")
            frozen = dict(status="frozen_before_test",protocol_sha256=self.cli.sha256(protocol))
            selection.write_text(json.dumps(frozen),encoding="utf-8")
            entry = dict(volume_id="volume_0002",photons=100,status="complete")
            exported = dict(status="complete",frozen_selection=str(selection),
                            frozen_selection_sha256=self.cli.sha256(selection),
                            source_data_generation_directory=str(root),groups=[entry])
            manifest.write_text(json.dumps(exported),encoding="utf-8")
            expected = {("volume_0002",100):{}}
            _,groups,_ = self.cli.load_export(manifest,protocol,root,expected)
            self.assertEqual(groups.keys(),expected.keys())
            entry["volume_id"] = "train_volume"
            manifest.write_text(json.dumps(exported),encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"non-TEST"):
                self.cli.load_export(manifest,protocol,root,expected)

    def test_changed_selection_or_protocol_hash_is_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            protocol,selection,manifest = root/"protocol.json",root/"selection.json",root/"dataset.json"
            protocol.write_text("{}",encoding="utf-8")
            selection.write_text(json.dumps(dict(status="frozen_before_test",protocol_sha256="wrong")),encoding="utf-8")
            exported = dict(status="complete",frozen_selection=str(selection),
                            frozen_selection_sha256=self.cli.sha256(selection),
                            source_data_generation_directory=str(root),groups=[])
            manifest.write_text(json.dumps(exported),encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"different development protocol"):
                self.cli.load_export(manifest,protocol,root,{})
            selection.write_text("changed",encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"selection hash changed"):
                self.cli.load_export(manifest,protocol,root,{})

    def test_future_method3_adapter_preserves_overlapping_frozen_instances(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            grid = Grid((3,3,3),(1,1,1),(-1,-1,-1))
            boxes = [[-.5,-.5,-.5,.5,.5,.5],[0,-.5,-.5,1,.5,.5]]
            data = dict(feature_grid=grid.metadata(),instances=[dict(box_world_mm=box) for box in boxes])
            (root/"instances.json").write_text(json.dumps(data),encoding="utf-8")
            project,_ = self.cli.predictor(3,dict(instances="instances.json"),root)
            masks = project(camera(),view())
            self.assertEqual(len(masks),2)
            self.assertTrue((masks[0]&masks[1]).any())

    def test_future_method4_adapter_uses_frozen_threshold_and_full_voxel_cells(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            grid = Grid((3,3,3),(.5,.5,.5),(-.5,-.5,-.5))
            probabilities = np.zeros((3,3,3),dtype="<f4")
            probabilities[0,0,0],probabilities[1,1,1] = .5,.75
            probabilities.tofile(root/"mask.raw")
            data = dict(feature_grid=grid.metadata(),mask_threshold=.7,
                        instances=[dict(mask_probability="mask.raw")])
            (root/"instances.json").write_text(json.dumps(data),encoding="utf-8")
            project,provenance = self.cli.predictor(4,dict(instances="instances.json"),root)
            actual = project(camera(),view(29))
            self.assertEqual(len(actual),1)
            np.testing.assert_array_equal(actual[0],exhaustive_reference(probabilities>=.7,grid,camera(),view(29)))
            self.assertEqual(provenance["mask_threshold"],.7)


if __name__ == "__main__":
    unittest.main()
