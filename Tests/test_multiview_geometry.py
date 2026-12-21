"""Independent coordinate and shape checks against the existing C++ contracts.

AcquisitionGeometry.h defines gantry R(+angle), with phantom R(-angle).
DefectProjection.cpp uses detector entrance SDD, U=local X, V=local Z.
The closest-approach reference below follows TrainingGeometryTests.cpp rather
than the production ray/ellipsoid quadratic solver.
"""

import importlib.util
import math
from pathlib import Path
import sys
import unittest

import numpy as np


SOURCE = Path(__file__).resolve().parents[1] / "Implement" / "multiview_rcnn" / "geometry.py"
SPEC = importlib.util.spec_from_file_location("multiview_geometry", SOURCE)
GEOMETRY = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = GEOMETRY
SPEC.loader.exec_module(GEOMETRY)


def camera(axis="z", size=(25, 31), pitch=(0.5, 0.75), sod=60.0, entrance_sdd=89.0):
    return dict(axis=axis, size=size, pitch=pitch, sod=sod, entrance_sdd=entrance_sdd)


def view(angle=0.0, scan_z=0.0):
    return dict(gantry_angle_deg=angle, scan_z_mm=scan_z)


def rotate(point, axis, degrees):
    """Elementary reference rotation independent of production matrices."""
    x, y, z = point
    c, s = math.cos(math.radians(degrees)), math.sin(math.radians(degrees))
    if axis == "x":
        return np.array((x, c * y - s * z, s * y + c * z))
    if axis == "y":
        return np.array((c * x + s * z, y, -s * x + c * z))
    return np.array((c * x - s * y, s * x + c * y, z))


def reference_truth(defect, calibrated_camera, calibrated_view):
    width, height = calibrated_camera["size"]
    sod, sdd = calibrated_camera["sod"], calibrated_camera["entrance_sdd"]
    angle, scan_z = calibrated_view["gantry_angle_deg"], calibrated_view["scan_z_mm"]
    axis = calibrated_camera["axis"]
    source = rotate((0, -sod, 0), axis, angle) + (0, 0, scan_z)
    center = np.asarray(defect["center_mm"])
    diameters = np.asarray(defect.get("axis_diameters_mm", [defect["diameter_mm"]] * 3))
    angles = defect.get("rotation_deg", (0, 0, 0))

    def local(point):
        point = point - center
        for shape_axis, shape_angle in zip(("z", "y", "x"), angles[::-1]):
            point = rotate(point, shape_axis, -shape_angle)
        return point * 2 / diameters

    start = local(source)
    result = np.zeros((height, width), dtype=bool)
    for y in range(height):
        for x in range(width):
            u = (x - (width - 1) / 2) * calibrated_camera["pitch"][0]
            v = (y - (height - 1) / 2) * calibrated_camera["pitch"][1]
            detector = rotate((u, sdd - sod, v), axis, angle) + (0, 0, scan_z)
            delta = local(detector) - start
            t = np.clip(-np.dot(start, delta) / np.dot(delta, delta), 0.0, 1.0)
            nearest = start + t * delta
            result[y, x] = np.dot(nearest, nearest) <= 1
    return result


class CalibratedCameraTests(unittest.TestCase):
    def test_z_rotation_sign_and_pixel_center_offset(self):
        u, v, valid = GEOMETRY.project_points([[2, 3, 4]], camera(), view(90))
        # Rz(-90) maps (2,3,4) to (3,-2,4), so source depth is 58.
        self.assertAlmostEqual(u[0], 12 + 3 * 89 / (58 * .5))
        self.assertAlmostEqual(v[0], 15 + 4 * 89 / (58 * .75))
        self.assertTrue(valid[0])

    def test_x_rotation_matches_existing_acquisition_frame(self):
        u, v, valid = GEOMETRY.project_points([[2, 3, 4]], camera("x"), view(90))
        # Rx(-90) maps (2,3,4) to (2,4,-3).
        self.assertAlmostEqual(u[0], 12 + 2 * 89 / (64 * .5))
        self.assertAlmostEqual(v[0], 15 - 3 * 89 / (64 * .75))
        self.assertTrue(valid[0])

    def test_scan_z_translates_source_and_isocenter_together(self):
        calibrated_camera, calibrated_view = camera(), view(90, 7)
        u, v, valid = GEOMETRY.project_points([[0, 0, 7]], calibrated_camera, calibrated_view)
        np.testing.assert_allclose([u[0], v[0]], [12, 15])
        self.assertTrue(valid[0])
        source, _ = GEOMETRY.detector_rays(calibrated_camera, calibrated_view)
        np.testing.assert_allclose(source, [60, 0, 7], atol=1e-12)

    def test_detector_rays_and_point_projection_are_inverse(self):
        for axis, angle, scan_z in (("z", 33, 7), ("z", -90, -3), ("x", 47, 0)):
            with self.subTest(axis=axis, angle=angle):
                calibrated_camera, calibrated_view = camera(axis), view(angle, scan_z)
                source, rays = GEOMETRY.detector_rays(calibrated_camera, calibrated_view)
                u, v, _ = GEOMETRY.project_points(source + .4 * rays, calibrated_camera, calibrated_view)
                rows, columns = np.mgrid[:31, :25]
                np.testing.assert_allclose(u, columns, atol=1e-11)
                np.testing.assert_allclose(v, rows, atol=1e-11)

    def test_coverage_rejects_outside_detector_source_and_entrance(self):
        points = [[0, 0, 0], [1e4, 0, 0], [0, -61, 0], [0, 30, 0], [0, 0, 1e4]]
        _, _, valid = GEOMETRY.project_points(points, camera(), view())
        np.testing.assert_array_equal(valid, [True, False, False, False, False])

    def test_sampling_grid_center_and_singleton_detector_are_finite(self):
        grid = GEOMETRY.Grid((1, 1, 1), [1, 1, 1], [0, 0, 0])
        for size in ((25, 31), (1, 1)):
            group = dict(camera=camera(size=size), views=[view()])
            samples, coverage = GEOMETRY.sampling_grids(group, grid)
            np.testing.assert_allclose(samples, 0)
            np.testing.assert_array_equal(coverage, 1)
            self.assertTrue(np.isfinite(samples).all())

    def test_unsupported_axis_scan_and_nonfinite_camera_are_rejected(self):
        cases = [(camera("y"), view()), (camera("x"), view(scan_z=2)),
                 (camera(), view(float("nan"))), (camera(), view(scan_z=float("nan"))),
                 (camera(pitch=(0, 1)), view()), (camera(sod=90), view())]
        for calibrated_camera, calibrated_view in cases:
            with self.subTest(camera=calibrated_camera, view=calibrated_view):
                with self.assertRaises(ValueError):
                    GEOMETRY.project_points([[0, 0, 0]], calibrated_camera, calibrated_view)
                with self.assertRaises(ValueError):
                    GEOMETRY.detector_rays(calibrated_camera, calibrated_view)


class ReconstructionGridTests(unittest.TestCase):
    def test_source_grid_rescale_preserves_world_cell_boundaries(self):
        metadata = dict(size=[8, 6, 4], spacing_mm=[2, 3, 4], origin_mm=[-7, -7.5, -6])
        group = dict(metadata=metadata, camera=camera(), views=[view()])
        grid = GEOMETRY.feature_grid(group, [4, 3, 2], "source_grid")
        np.testing.assert_allclose(grid.spacing, [4, 6, 8])
        np.testing.assert_allclose(grid.origin, [-6, -6, -4])
        np.testing.assert_allclose(grid.origin - grid.spacing / 2, [-8, -9, -8])
        self.assertEqual(grid.points().shape, (2, 3, 4, 3))
        np.testing.assert_allclose(grid.points()[0, 0, 1] - grid.points()[0, 0, 0], [4, 0, 0])

    def test_detector_fov_uses_entrance_magnification_and_scan_center(self):
        group = dict(metadata=dict(size=[3, 3, 3], spacing_mm=[1, 1, 1]),
                     camera=camera(), views=[view(0, 7), view(90, 7)])
        grid = GEOMETRY.feature_grid(group, [5, 5, 3], "detector_fov")
        extent = np.array([25 * .5, 25 * .5, 31 * .75]) * 60 / 89
        np.testing.assert_allclose(grid.spacing * grid.size, extent)
        np.testing.assert_allclose(grid.origin + (np.array(grid.size) - 1) * grid.spacing / 2, [0, 0, 7])

    def test_detector_fov_rejects_mixed_scans_and_x_rotation(self):
        group = dict(metadata=dict(size=[3, 3, 3], spacing_mm=[1, 1, 1]),
                     camera=camera(), views=[view(0, 1), view(90, 2)])
        with self.assertRaises(ValueError):
            GEOMETRY.feature_grid(group, [3, 3, 3], "detector_fov")
        group.update(camera=camera("x"), views=[view()])
        with self.assertRaises(ValueError):
            GEOMETRY.feature_grid(group, [3, 3, 3], "detector_fov")

    def test_grid_validation_rejects_rotations_nonfinite_and_fractional_sizes(self):
        invalid = [dict(size=[3, 3, 3], spacing_mm=[1, 1, 1], direction_vectors=[[0, -1, 0], [1, 0, 0], [0, 0, 1]]),
                   dict(size=[3, 3, 3], spacing_mm=[1, 1, 1], origin_mm=[0, 0, float("nan")]),
                   dict(size=[3, 3, 3], spacing_mm=[1, 1]),
                   dict(size=[3.5, 3, 3], spacing_mm=[1, 1, 1]),
                   dict(size=[3, 0, 3], spacing_mm=[1, 1, 1])]
        for metadata in invalid:
            with self.subTest(metadata=metadata), self.assertRaises(ValueError):
                GEOMETRY.source_grid(metadata)


class GroundTruthGeometryTests(unittest.TestCase):
    def test_rotated_ellipsoid_mask_and_analytic_box_bounds(self):
        grid = GEOMETRY.Grid((11, 11, 11), [1, 1, 1], [-5, -5, -5])
        defect = dict(id="rotated", shape="ellipsoid", center_mm=[0, 0, 0], diameter_mm=6,
                      axis_diameters_mm=[6, 2, 4], rotation_deg=[0, 0, 90])
        boxes, masks, excluded = GEOMETRY.targets_on_grid([defect], grid)
        np.testing.assert_allclose(boxes[0], [4.5, 2.5, 3.5, 6.5, 8.5, 7.5])
        points = grid.points()
        expected = points[..., 0]**2 + points[..., 1]**2 / 9 + points[..., 2]**2 / 4 <= 1
        np.testing.assert_array_equal(masks[0], expected)
        self.assertEqual(excluded, [])

    def test_outside_defect_excluded_but_subvoxel_box_is_retained(self):
        grid = GEOMETRY.Grid((3, 3, 3), [1, 1, 1], [-1, -1, -1])
        outside = dict(id="outside", shape="sphere", center_mm=[10, 0, 0], diameter_mm=1)
        subvoxel = dict(id="small", shape="sphere", center_mm=[.4, .4, .4], diameter_mm=.1)
        boxes, masks, excluded = GEOMETRY.targets_on_grid([outside, subvoxel], grid)
        self.assertEqual(excluded, ["outside"])
        self.assertEqual(boxes.shape, (1, 6))
        self.assertFalse(masks.any())  # Explicit resolution limitation, not a fabricated box mask.

    def test_projected_ellipsoid_matches_independent_closest_approach(self):
        defect = dict(id="oblique", shape="ellipsoid", center_mm=[.8, -.6, 2.7], diameter_mm=4.6,
                      axis_diameters_mm=[4.6, 1.8, 3.1], rotation_deg=[17, 29, 43])
        for axis, angle, scan_z in (("z", 37, 2), ("z", -121, 2), ("x", 57, 0)):
            calibrated_camera, calibrated_view = camera(axis), view(angle, scan_z)
            with self.subTest(axis=axis, angle=angle):
                actual = GEOMETRY.projected_truth([defect], calibrated_camera, calibrated_view)[0]
                expected = reference_truth(defect, calibrated_camera, calibrated_view)
                np.testing.assert_array_equal(actual, expected)
                self.assertGreater(np.count_nonzero(actual), 0)

    def test_sphere_uses_diameter_and_invalid_gt_is_rejected(self):
        defect = dict(shape="sphere", center_mm=[0, 0, 0], diameter_mm=2,
                      axis_diameters_mm=[10, 20, 30])
        _, inverse, extent = GEOMETRY.ellipsoid(defect)
        np.testing.assert_allclose(inverse, np.eye(3))
        np.testing.assert_allclose(extent, 1)
        for change in (dict(diameter_mm=float("nan")), dict(rotation_deg=[0, 0]),
                       dict(rotation_deg=[0, float("inf"), 0]), dict(shape="cylindrical_sector")):
            with self.subTest(change=change), self.assertRaises(ValueError):
                GEOMETRY.ellipsoid({**defect, **change})


class InstanceProjectionTests(unittest.TestCase):
    def test_parallel_ray_axes_respect_slabs_and_segment_bounds(self):
        source = np.array([0, -10, 0])
        rays = np.array([[0, 20, 0], [10, 20, 0], [0, 0, 20], [0, -20, 0]], dtype=float)
        near, far, hit = GEOMETRY.ray_box(source, rays, np.array([-1, -1, -1]), np.array([1, 1, 1]))
        np.testing.assert_array_equal(hit, [True, False, False, False])
        self.assertAlmostEqual(near[0], .45)
        self.assertAlmostEqual(far[0], .55)
        _, _, outside = GEOMETRY.ray_box(np.array([2, -10, 0]), rays[:1],
                                         np.array([-1, -1, -1]), np.array([1, 1, 1]))
        self.assertFalse(outside[0])

    def test_method4_projects_actual_mask_instead_of_detection_box(self):
        grid = GEOMETRY.Grid((5, 5, 5), [1, 1, 1], [-2, -2, -2])
        boxes = np.array([[0, 0, 0, 5, 5, 5]], dtype=float)
        masks = np.zeros((1, 5, 5, 5), dtype=float)
        masks[0, 2, 2, 2] = 1
        calibrated_camera = camera(size=(21, 21), pitch=(.5, .5), sod=20, entrance_sdd=30)
        box_projection = GEOMETRY.project_instances(boxes, None, grid, calibrated_camera, view())[0]
        mask_projection = GEOMETRY.project_instances(boxes, masks, grid, calibrated_camera, view())[0]
        self.assertTrue(mask_projection[10, 10])
        self.assertTrue(np.all(~mask_projection | box_projection))
        self.assertLess(mask_projection.sum(), box_projection.sum())
        empty = GEOMETRY.project_instances(boxes, np.zeros_like(masks), grid, calibrated_camera, view())[0]
        self.assertFalse(empty.any())

    def test_source_rasterization_uses_world_positions_and_mask_probabilities(self):
        grid = GEOMETRY.Grid((3, 3, 3), [1, 1, 1], [-1, -1, -1])
        output = GEOMETRY.Grid((7, 7, 7), [1, 1, 1], [-3, -3, -3])
        boxes = np.array([[0, 0, 0, 3, 3, 3]], dtype=float)
        masks = np.zeros((1, 3, 3, 3), dtype=float)
        masks[0, 1, 1, 1] = .75
        scores, binary = GEOMETRY.rasterize_instances(boxes, masks, [.8], grid, output)
        self.assertAlmostEqual(float(scores[3, 3, 3]), .6, places=6)
        self.assertEqual(int(binary.sum()), 1)
        self.assertEqual(int(np.count_nonzero(scores)), 1)
        box_scores, box_binary = GEOMETRY.rasterize_instances(boxes, None, [.8], grid, output)
        self.assertEqual(int(box_binary.sum()), 27)
        self.assertTrue(np.all(box_scores[2:5, 2:5, 2:5] == np.float32(.8)))

    def test_empty_instances_produce_zero_source_volume(self):
        grid = GEOMETRY.Grid((2, 3, 4), [1, 2, 3], [0, 0, 0])
        scores, binary = GEOMETRY.rasterize_instances(np.empty((0, 6)), None, [], grid, grid)
        self.assertEqual(scores.shape, (4, 3, 2))
        self.assertFalse(scores.any())
        self.assertFalse(binary.any())


if __name__ == "__main__":
    unittest.main()
