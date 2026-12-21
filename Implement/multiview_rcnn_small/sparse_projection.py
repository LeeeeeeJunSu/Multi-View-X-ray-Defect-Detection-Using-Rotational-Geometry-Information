"""Exact detector-center silhouettes of a union of occupied voxel cells.

Each positive voxel represents its complete world-space AABB, including half
a pitch on either side of its center. Corner projections only bound candidate
pixels; the final decision is a source-to-detector ray/AABB intersection. No
sampling step, target region, or minimum projected object area is involved.
"""

from __future__ import annotations

import numpy as np

from .geometry import Grid, _validate_camera, detector_rays, project_points, ray_box, rotation


_CORNERS = np.asarray([(x, y, z) for x in (0, 1) for y in (0, 1) for z in (0, 1)])


def project_sparse_mask(maskZYX, grid: Grid, camera: dict, view: dict, *, rays_pair=None) -> np.ndarray:
    """Return the exact boolean HW silhouette of a binary ZYX voxel mask.

    Arrays must match ``grid.size[::-1]`` and contain only finite zero/one
    values. Detector coordinates and X/Z gantry rotation follow geometry.py.
    Temporary corner arrays are chunked; ray tests visit only the clipped
    projected bounding rectangle of each occupied cell. Cells crossing the
    source plane conservatively visit the entire detector before exact tests.
    """
    _validate_camera(camera, view)
    if not isinstance(grid, Grid):
        raise ValueError("grid must be a calibrated Grid")
    mask = np.asarray(maskZYX)
    if mask.ndim != 3 or mask.shape != grid.size[::-1]:
        raise ValueError("Binary mask must have ZYX shape matching the Grid")
    if mask.dtype != np.bool_ and (mask.dtype.kind not in "ufi" or not np.isfinite(mask).all()
                                  or not ((mask == 0) | (mask == 1)).all()):
        raise ValueError("Mask must contain only finite binary zero/one values")
    width, height = map(int, camera["size"])
    output = np.zeros((height, width), dtype=bool)
    occupied = np.argwhere(mask)
    if not len(occupied):
        return output
    source, rays = detector_rays(camera, view) if rays_pair is None else rays_pair
    lower_edge = grid.origin - grid.spacing / 2
    orient = rotation(camera["axis"], -view["gantry_angle_deg"])
    scan = np.asarray([0, 0, view["scan_z_mm"]])
    for offset in range(0, len(occupied), 2048):
        low = lower_edge + occupied[offset:offset + 2048, ::-1] * grid.spacing
        high = low + grid.spacing
        corners = low[:, None, :] + _CORNERS[None] * grid.spacing
        depth = ((corners - scan) @ orient.T)[..., 1] + camera["sod"]
        u, v, _ = project_points(corners, camera, view)
        # A positive-depth convex cell has perspective extrema at vertices.
        # Round outwards (one extra boundary pixel is harmless), then clip
        # floats before integer conversion to avoid overflow off the detector.
        x0 = np.floor(np.clip(u.min(axis=1), -1, width)).astype(np.int64)
        x1 = np.ceil(np.clip(u.max(axis=1), -1, width)).astype(np.int64)
        y0 = np.floor(np.clip(v.min(axis=1), -1, height)).astype(np.int64)
        y1 = np.ceil(np.clip(v.max(axis=1), -1, height)).astype(np.int64)
        crossing = (depth.min(axis=1) <= 0) & (depth.max(axis=1) >= 0)
        x0[crossing], x1[crossing] = 0, width - 1
        y0[crossing], y1[crossing] = 0, height - 1
        x0, x1 = np.maximum(x0, 0), np.minimum(x1, width - 1)
        y0, y1 = np.maximum(y0, 0), np.minimum(y1, height - 1)
        lengths_x = np.maximum(0, x1 - x0 + 1)
        lengths_y = np.maximum(0, y1 - y0 + 1)
        lengths_x[depth.max(axis=1) < 0] = 0
        counts = lengths_x * lengths_y
        # Bound pair memory even for a pathological source-plane cell. The
        # usual tiny projected rectangles fit in one pair batch per chunk.
        total = int(counts.sum())
        cumulative = np.cumsum(counts)
        starts = cumulative - counts
        for pair_start in range(0, total, 262144):
            pair_ids = np.arange(pair_start, min(total, pair_start + 262144))
            cell = np.searchsorted(cumulative, pair_ids, side="right")
            within = pair_ids - starts[cell]
            x = x0[cell] + within % lengths_x[cell]
            y = y0[cell] + within // lengths_x[cell]
            pending = ~output[y, x]
            if not pending.any():
                continue
            cell, x, y = cell[pending], x[pending], y[pending]
            _, _, hit = ray_box(source, rays[y, x], low[cell], high[cell])
            output[y[hit], x[hit]] = True
    return output
