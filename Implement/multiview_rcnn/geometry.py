"""Differentiable-feature camera coordinates and independent geometric GT.

GGEMS uses a world-Y beam, detector U=+X/V=+Z and phantom R(-angle).
The learned grid samples voxel centers with bilinear detector interpolation;
this is an explicit approximation of the paper's beam/voxel-volume pooling.
"""
from dataclasses import dataclass
import numpy as np


def _size(values, dimensions):
    values = np.asarray(values, dtype=float)
    if (values.shape != (dimensions,) or not np.isfinite(values).all()
            or (values < 1).any() or (values != np.floor(values)).any()):
        raise ValueError(f"Grid/detector size must contain {dimensions} positive integers")
    return tuple(int(value) for value in values)


@dataclass
class Grid:
    size: tuple  # XYZ; arrays on disk/in memory are ZYX, X fastest
    spacing: np.ndarray
    origin: np.ndarray  # center of voxel (0,0,0), in world millimeters

    def __post_init__(self):
        self.size = _size(self.size, 3)
        self.spacing = np.asarray(self.spacing, dtype=float)
        self.origin = np.asarray(self.origin, dtype=float)
        if (self.spacing.shape != (3,) or self.origin.shape != (3,)
                or not np.isfinite(self.spacing).all() or (self.spacing <= 0).any()
                or not np.isfinite(self.origin).all()):
            raise ValueError("Grid spacing must be positive and grid coordinates finite XYZ vectors")

    def points(self):
        z, y, x = np.meshgrid(*(np.arange(n) for n in self.size[::-1]), indexing="ij")
        return np.stack((x, y, z), -1) * self.spacing + self.origin

    def metadata(self):
        return {"size": list(self.size), "spacing_mm": self.spacing.tolist(),
                "origin_mm": self.origin.tolist(), "direction_vectors": np.eye(3).tolist(),
                "dtype": "float32", "byte_order": "little_endian",
                "axis_order": "x-fastest, then y, then z"}


def rotation(axis, angle):
    if not np.isfinite(angle):
        raise ValueError("Rotation angle must be finite")
    a = np.deg2rad(float(angle) % 360)
    c, s = np.cos(a), np.sin(a)
    if axis == "x":
        return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])
    if axis == "y":
        return np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    if axis == "z":
        return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])
    raise ValueError("rotation_axis must be x, y or z")


def _validate_camera(camera, view=None):
    # Match AcquisitionGeometry.h and DefectProjection.cpp, including the
    # detector solid's entrance plane and axial-scan restrictions.
    if camera["axis"] not in ("x", "z"):
        raise ValueError("Acquisition rotation_axis must be x or z")
    _size(camera["size"], 2)
    pitch = np.asarray(camera["pitch"], dtype=float)
    if pitch.shape != (2,) or not np.isfinite(pitch).all() or (pitch <= 0).any():
        raise ValueError("Detector pitch must contain two positive finite values")
    sod, sdd = camera["sod"], camera["entrance_sdd"]
    if not np.isfinite([sod, sdd]).all() or not 0 < sod < sdd:
        raise ValueError("Projection geometry requires 0 < SOD < detector entrance SDD")
    if view is not None:
        angle, scan_z = view["gantry_angle_deg"], view["scan_z_mm"]
        if not np.isfinite([angle, scan_z]).all() or (scan_z != 0 and camera["axis"] != "z"):
            raise ValueError("Acquisition angle/scan-Z must be finite; scan-Z requires Z-axis rotation")


def source_grid(metadata):
    directions = np.asarray(metadata.get("direction_vectors", np.eye(3)), dtype=float)
    if directions.shape != (3, 3) or not np.allclose(directions, np.eye(3), atol=1e-6, rtol=0):
        raise ValueError("Learning methods currently require world-aligned source volume directions")
    size = _size(metadata["size"], 3)
    spacing = np.asarray(metadata["spacing_mm"], dtype=float)
    if spacing.shape != (3,):
        raise ValueError("Source volume spacing must contain three XYZ values")
    origin = np.asarray(metadata.get("origin_mm", -(np.asarray(size) - 1) * spacing / 2), dtype=float)
    return Grid(size, spacing, origin)


def feature_grid(group, size, policy):
    size = _size(size, 3)
    camera = group["camera"]
    _validate_camera(camera)
    if not group["views"]:
        raise ValueError("Feature grids require at least one calibrated view")
    for view in group["views"]:
        _validate_camera(camera, view)
    source = source_grid(group["metadata"])
    if policy == "source_grid":
        extent = np.asarray(source.size) * source.spacing
        center = source.origin + (np.asarray(source.size) - 1) * source.spacing / 2
    elif policy == "detector_fov":
        if camera["axis"] != "z" or len({v["scan_z_mm"] for v in group["views"]}) != 1:
            raise ValueError("detector_fov learning grid requires Z rotation at a single scan-Z")
        width, height = camera["size"]
        pitch_x, pitch_y = camera["pitch"]
        scale = camera["sod"] / camera["entrance_sdd"]
        extent = np.array([width * pitch_x, width * pitch_x, height * pitch_y]) * scale
        center = np.array([0, 0, group["views"][0]["scan_z_mm"]], dtype=float)
    else:
        raise ValueError("feature_grid must be source_grid or detector_fov")
    spacing = extent / np.asarray(size)
    return Grid(size, spacing, center - extent / 2 + spacing / 2)


def project_points(points, camera, view):
    _validate_camera(camera, view)
    points = np.asarray(points, dtype=float).copy()
    if points.shape[-1:] != (3,) or not np.isfinite(points).all():
        raise ValueError("Projection points must have finite XYZ coordinates")
    points[..., 2] -= view["scan_z_mm"]
    local = points @ rotation(camera["axis"], -view["gantry_angle_deg"]).T
    depth = local[..., 1] + camera["sod"]
    scale = camera["entrance_sdd"] / np.maximum(depth, 1e-12)
    width, height = camera["size"]
    u = local[..., 0] * scale / camera["pitch"][0] + (width - 1) / 2
    v = local[..., 2] * scale / camera["pitch"][1] + (height - 1) / 2
    valid = (depth > 0) & (depth < camera["entrance_sdd"]) & (u >= 0) & (u <= width - 1)
    valid &= (v >= 0) & (v <= height - 1)
    return u, v, valid


def sampling_grids(group, grid):
    points = grid.points()
    samples, coverage = [], []
    width, height = group["camera"]["size"]
    for view in group["views"]:
        u, v, valid = project_points(points, group["camera"], view)
        # A singleton detector axis has only its center; grid_sample uses zero.
        norm_u = 2 * u / (width - 1) - 1 if width > 1 else np.zeros_like(u)
        norm_v = 2 * v / (height - 1) - 1 if height > 1 else np.zeros_like(v)
        samples.append(np.stack((norm_u, norm_v), -1))
        coverage.append(valid)
    return np.asarray(samples, dtype=np.float32), np.asarray(coverage, dtype=np.float32)


def ellipsoid(defect):
    if defect.get("shape") not in ("sphere", "ellipsoid"):
        raise ValueError("Learning-method GT supports sphere/ellipsoid defects only")
    center = np.asarray(defect["center_mm"], dtype=float)
    # Defect.h ignores axis_diameters_mm for spheres and uses diameter_mm.
    diameters = ([defect.get("diameter_mm", 0)] * 3 if defect["shape"] == "sphere"
                 else defect.get("axis_diameters_mm", []))
    radii = np.asarray(diameters, dtype=float) / 2
    if (center.shape != (3,) or radii.shape != (3,) or not np.isfinite(center).all()
            or not np.isfinite(radii).all() or (radii <= 0).any()):
        raise ValueError("Invalid ellipsoid GT")
    angles = np.asarray(defect.get("rotation_deg", [0, 0, 0]), dtype=float)
    if angles.shape != (3,) or not np.isfinite(angles).all():
        raise ValueError("Ellipsoid rotations must contain three finite XYZ angles")
    squared = radii**2
    if not np.isfinite(squared).all() or (squared == 0).any() or not np.isfinite(1 / squared).all():
        raise ValueError("Ellipsoid axes exceed the supported numeric range")
    orient = rotation("z", angles[2]) @ rotation("y", angles[1]) @ rotation("x", angles[0])
    inverse = orient @ np.diag(1 / radii**2) @ orient.T
    extent = np.sqrt((orient**2) @ radii**2)
    return center, inverse, extent


def targets_on_grid(defects, grid):
    points = grid.points()
    boxes, masks = [], []
    lower_edge = grid.origin - grid.spacing / 2
    excluded = []
    for defect in defects:
        center, inverse, extent = ellipsoid(defect)
        low = np.maximum(0, (center - extent - lower_edge) / grid.spacing)
        high = np.minimum(grid.size, (center + extent - lower_edge) / grid.spacing)
        if np.any(high <= low):
            excluded.append(defect.get("id", "unknown"))
            continue
        delta = points - center
        masks.append(np.einsum("...i,ij,...j->...", delta, inverse, delta) <= 1)
        boxes.append(np.concatenate((low, high)))
    return (np.asarray(boxes, dtype=np.float32).reshape(-1, 6),
            np.asarray(masks, dtype=np.float32).reshape(-1, *grid.size[::-1]), excluded)


def detector_rays(camera, view):
    _validate_camera(camera, view)
    width, height = camera["size"]
    v, u = np.mgrid[:height, :width]
    local = np.stack(((u - (width - 1) / 2) * camera["pitch"][0],
                      np.full_like(u, camera["entrance_sdd"], dtype=float),
                      (v - (height - 1) / 2) * camera["pitch"][1]), -1)
    orient = rotation(camera["axis"], view["gantry_angle_deg"])
    source = np.array([0, -camera["sod"], 0]) @ orient.T
    source[2] += view["scan_z_mm"]
    return source, local @ orient.T


def projected_truth(defects, camera, view):
    source, rays = detector_rays(camera, view)
    result = []
    for defect in defects:
        center, inverse, _ = ellipsoid(defect)
        delta = source - center
        a = np.einsum("...i,ij,...j->...", rays, inverse, rays)
        b = np.einsum("...i,ij,j->...", rays, inverse, delta)
        c = delta @ inverse @ delta - 1
        discriminant = b*b - a*c
        root = np.sqrt(np.maximum(discriminant, 0))
        near, far = (-b-root)/a, (-b+root)/a
        result.append((discriminant >= 0) & (far >= 0) & (near <= 1))
    return result


def box_world(box, grid):
    edge = grid.origin - grid.spacing / 2
    return edge + np.asarray(box[:3]) * grid.spacing, edge + np.asarray(box[3:]) * grid.spacing


def ray_box(source, rays, low, high):
    nonzero = np.abs(rays) > 1e-12
    safe = np.where(nonzero, rays, 1)
    a, b = (low-source)/safe, (high-source)/safe
    entry = np.where(nonzero, np.minimum(a,b), -np.inf)
    exit = np.where(nonzero, np.maximum(a,b), np.inf)
    outside = (~nonzero & ((source < low) | (source > high))).any(-1)
    near = np.maximum(0, entry.max(-1))
    far = np.minimum(1, exit.min(-1))
    return near, far, (far >= near) & ~outside


def project_instances(boxes, masks, grid, camera, view, threshold=0.5):
    """Exact analytic box projection, or nearest-voxel ray traversal for masks.

    For masks the ray step is at most half the smallest voxel pitch. This is
    a sampled projection; the output reports this numerical approximation.
    """
    source, rays = detector_rays(camera, view)
    result = []
    for index, box in enumerate(boxes):
        low, high = box_world(box, grid)
        near, far, hit = ray_box(source, rays, low, high)
        if masks is None:
            result.append(hit)
            continue
        output = np.zeros(hit.shape, dtype=bool)
        mask = masks[index] >= threshold
        if not mask.any() or not hit.any():
            result.append(output)
            continue
        yy, xx = np.where(hit)
        selected = rays[yy, xx]
        start, end = near[yy, xx], far[yy, xx]
        lengths = (end-start) * np.linalg.norm(selected, axis=-1)
        steps = max(1, int(np.ceil(lengths.max() / (grid.spacing.min() / 2))))
        found = np.zeros(len(yy), dtype=bool)
        edge = grid.origin - grid.spacing / 2
        for step in range(steps + 1):
            t = start + (end-start) * step / steps
            voxel = np.floor((source + selected*t[:,None] - edge) / grid.spacing).astype(int)
            inside = ((voxel >= 0) & (voxel < np.asarray(grid.size))).all(-1)
            vx = voxel[inside]
            found[inside] |= mask[vx[:,2], vx[:,1], vx[:,0]]
        output[yy,xx] = found
        result.append(output)
    return result


def rasterize_instances(boxes, masks, scores, grid, output_grid, threshold=0.5):
    points = output_grid.points()
    score = np.zeros(output_grid.size[::-1], dtype=np.float32)
    binary = np.zeros_like(score, dtype=bool)
    for index, box in enumerate(boxes):
        low, high = box_world(box, grid)
        inside = ((points >= low) & (points <= high)).all(-1)
        probability = inside.astype(np.float32)
        if masks is not None:
            coords = np.floor((points-grid.origin)/grid.spacing + .5).astype(int)
            valid = ((coords >= 0) & (coords < grid.size)).all(-1) & inside
            probability.fill(0)
            vx = coords[valid]
            probability[valid] = masks[index][vx[:,2],vx[:,1],vx[:,0]]
        score = np.maximum(score, probability * scores[index])
        binary |= probability >= threshold
    return score, binary.astype(np.float32)
