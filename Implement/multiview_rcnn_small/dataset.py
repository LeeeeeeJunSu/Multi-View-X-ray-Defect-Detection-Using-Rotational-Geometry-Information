"""Read completed repository acquisition manifests, with volume-level splits."""
import json
import errno
from collections import OrderedDict
from functools import lru_cache
from pathlib import Path
import random
import tempfile
import time
import numpy as np
from PIL import Image
from .geometry import ellipsoid, feature_grid, sampling_grids, source_grid, targets_on_grid


def read_json(path):
    with Path(path).open(encoding="utf-8-sig") as stream:
        return json.load(stream)


def replace_file_with_retry(source, target):
    """Atomically replace a file, retrying brief Windows reader/share locks.

    The caller owns the source file and its cleanup. Eight attempts allow at
    most 2.25 seconds of backoff; permanent or unrelated errors are raised.
    """
    source, target = Path(source), Path(target)
    for attempt in range(8):
        try:
            source.replace(target)
            return
        except OSError as error:
            transient = (isinstance(error, PermissionError) or error.errno == errno.EACCES
                         or getattr(error, "winerror", None) in (5, 32, 33))
            if not transient or attempt == 7:
                raise
            time.sleep(min(0.05 * 2**attempt, 0.5))


def write_json(path, value):
    """Publish complete JSON through a private same-directory temporary file."""
    path = Path(path)
    encoded = json.dumps(value, ensure_ascii=False, indent=2, allow_nan=False)
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", newline="\n", delete=False,
                                         prefix=path.name + ".", suffix=".tmp", dir=path.parent) as stream:
            temporary = Path(stream.name)
            stream.write(encoded)
        # Close our file handle before replacement: Windows does not permit
        # replacing an open file unless its handles allow delete sharing.
        replace_file_with_retry(temporary, path)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def resolve(parent, value):
    if not isinstance(value, str) or not value:
        raise ValueError("A required input path is missing")
    path = Path(value)
    return (path if path.is_absolute() else Path(parent) / path).resolve()


def completed_run(path):
    path = Path(path).resolve()
    manifest = path / "dataset.json"
    if not manifest.exists():
        latest = read_json(path / "latest.json")
        if latest.get("status") != "complete":
            raise ValueError("latest.json does not identify a completed run")
        manifest = resolve(path, latest.get("dataset_path"))
    data = read_json(manifest)
    if data.get("status") != "complete":
        raise ValueError(f"Input run is not complete: {manifest}")
    return manifest.parent, data


def _integer(value, low, high, field):
    if isinstance(value, bool) or not isinstance(value, (int, float)) or not np.isfinite(value):
        raise ValueError(f"{field} must be an integer")
    if value != int(value) or not low <= value <= high:
        raise ValueError(f"{field} must be in [{low}, {high}]")
    return int(value)


def validate_settings(settings):
    if not isinstance(settings, dict):
        raise ValueError("Method settings must be a JSON object")
    mode = settings.get("execution_mode", "train_infer")
    if mode not in ("train_infer", "train_prepare", "infer", "validate"):
        raise ValueError("Unknown execution_mode")
    if settings.get("device", "cuda") not in ("cuda", "cpu"):
        raise ValueError("device must be cuda or cpu")
    for key, dimensions, low, high in (("input_size", 2, 16, 2048), ("feature_grid_size", 3, 4, 128)):
        values = settings.get(key, [256, 256] if dimensions == 2 else [80] * 3)
        if not isinstance(values, list) or len(values) != dimensions:
            raise ValueError(f"{key} must have {dimensions} dimensions")
        for v in values:
            _integer(v, low, high, key)
    if settings.get("feature_grid", "detector_fov") not in ("source_grid", "detector_fov"):
        raise ValueError("Invalid feature_grid policy")
    threshold = settings.get("mask_threshold", .5)
    if not isinstance(threshold, (int, float)) or not np.isfinite(threshold) or not 0 < threshold < 1:
        raise ValueError("mask_threshold must be between 0 and 1")
    training = settings.get("training", {})
    if not isinstance(training, dict):
        raise ValueError("training must be an object")
    _integer(training.get("epochs", 100), 1, 100000, "training.epochs")
    _integer(training.get("seed", 1729), 0, 2**32-1, "training.seed")
    for key, default in (("learning_rate", 1e-4), ("weight_decay", 1e-4)):
        value = training.get(key, default)
        if not isinstance(value, (float, int)) or not np.isfinite(value) or value < 0 or (key == "learning_rate" and value == 0):
            raise ValueError(f"training.{key} must be finite and positive (weight_decay may be zero)")
    valid, test = training.get("validation_fraction", .2), training.get("test_fraction", .2)
    if not all(isinstance(v, (int, float)) and np.isfinite(v) and 0 < v < .5 for v in (valid, test)) or valid+test >= 1:
        raise ValueError("Validation/test fractions must be positive, below .5, and sum below 1")
    if ("input_min" in settings) != ("input_max" in settings):
        raise ValueError("Specify input_min and input_max together")
    for key in ("input_min", "input_max"):
        if key in settings and (isinstance(settings[key], bool) or
                not isinstance(settings[key], (int, float)) or not np.isfinite(settings[key])):
            raise ValueError("Input window must contain finite numbers")
    if "input_min" in settings and settings["input_max"] <= settings["input_min"]:
        raise ValueError("Input window must be nonconstant and increasing")
    model = settings.get("model", {})
    if not isinstance(model, dict):
        raise ValueError("model must be an object")
    if model.get("backbone", "resnet50") not in ("resnet50", "tiny"):
        raise ValueError("model.backbone must be resnet50 or tiny")
    for key, default, minimum in (("feature_channels", 32, 4), ("proposals", 32, 1), ("mask_size", 8, 2)):
        _integer(model.get(key, default), minimum, 4096, f"model.{key}")
    if not isinstance(model.get("pretrained", True), bool):
        raise ValueError("model.pretrained must be boolean")
    if not isinstance(model.get("mask_roi_align",False),bool):
        raise ValueError("model.mask_roi_align must be boolean")
    if not isinstance(model.get("raw_signal_features",False),bool):
        raise ValueError("model.raw_signal_features must be boolean")
    if not isinstance(model.get("instance_balanced_rpn",False),bool):
        raise ValueError("model.instance_balanced_rpn must be boolean")
    for key, default in (("score_threshold", .5), ("nms_threshold", .3)):
        value = model.get(key, default)
        if isinstance(value, bool) or not isinstance(value, (int, float)) or not np.isfinite(value) or not 0 <= value <= 1:
            raise ValueError(f"model.{key} must lie in [0,1]")
    anchors = model.get("anchor_sizes", [2, 4, 8])
    if not isinstance(anchors, (list, tuple)) or not anchors or any(
            isinstance(v, bool) or not isinstance(v, (int, float)) or not np.isfinite(v) or v <= 0 for v in anchors):
        raise ValueError("model.anchor_sizes must contain finite positive sizes")
    if "volume_ids" in settings:
        ids = settings["volume_ids"]
        if not isinstance(ids, list) or not ids or any(not isinstance(v, str) or not v for v in ids) or len(set(ids)) != len(ids):
            raise ValueError("volume_ids must be a nonempty array of unique source volume IDs")
    # JSON permits 1.0; convert validated integer-valued numbers before passing
    # them to range(), NumPy seeding and torch layer dimensions.
    for key in ("epochs", "seed"):
        if key in training:
            training[key] = int(training[key])
    for key in ("feature_channels", "proposals", "mask_size"):
        if key in model:
            model[key] = int(model[key])
    for key in ("input_size", "feature_grid_size"):
        if key in settings:
            settings[key] = [int(value) for value in settings[key]]


def load_groups(config_path):
    config_path = Path(config_path).resolve()
    settings = read_json(config_path)
    validate_settings(settings)
    parent = config_path.parent
    preprocessing = None
    if "preprocessing_directory" in settings:
        prep_root, preprocessing = completed_run(resolve(parent, settings["preprocessing_directory"]))
        if (preprocessing.get("stage") != "preprocessing" or preprocessing.get("filter") != "Rigel.AIE"
                or preprocessing.get("geometry_preserved") is not True):
            raise ValueError("Expected a geometry-preserving completed Rigel.AIE run")
        source_root, source = completed_run(resolve(prep_root, preprocessing["source_data_generation_directory"]))
        if "data_generation_directory" in settings:
            explicit_root, _ = completed_run(resolve(parent, settings["data_generation_directory"]))
            if explicit_root != source_root:
                raise ValueError("Source run differs from preprocessing provenance")
        image_field = settings.get("projection_image", "preprocessed_image_path")
        if image_field != "preprocessed_image_path":
            raise ValueError("Preprocessed input must select preprocessed_image_path")
        projection_path = resolve(prep_root, preprocessing["projections_manifest"])
    else:
        prep_root = None
        source_root, source = completed_run(resolve(parent, settings.get("data_generation_directory")))
        image_field = settings.get("projection_image", "normalized_image_path")
        if image_field not in ("image_path", "normalized_image_path"):
            raise ValueError("Unsupported source projection_image")
        projection_path = resolve(source_root, source["projections_manifest"])
    source_projection_path = resolve(source_root, source["projections_manifest"])
    source_projections = read_json(source_projection_path)
    projections = read_json(projection_path)
    if source_projections.get("status") != "complete" or projections.get("status") != "complete":
        raise ValueError("Projection manifests must be complete")
    key = lambda v: (v["volume_id"], _integer(v["photons"], 1, 2**63-1, "photons"),
                     _integer(v["view_index"], 0, 2**31-1, "view_index"))
    original = {}
    for view in source_projections.get("projections", []):
        if key(view) in original or view.get("status") != "complete":
            raise ValueError("Source projection is duplicated or incomplete")
        original[key(view)] = view
    selected = {}
    for view in projections.get("projections", []):
        view_key = key(view)
        if view_key in selected or view_key not in original or view.get("status") != "complete":
            raise ValueError("Selected projection is duplicated, unknown or incomplete")
        raw = original[view_key]
        source_field = preprocessing["source_projection_image"] if preprocessing else image_field
        if not resolve(source_projection_path.parent, raw[source_field]).is_file():
            raise ValueError("An original source projection image is missing")
        for field in ("gantry_angle_deg", "scan_z_mm", "rotation_axis", "has_defect_annotations"):
            if view.get(field) != raw.get(field):
                raise ValueError(f"Preprocessing altered {field}")
        if preprocessing:
            source_field = preprocessing["source_projection_image"]
            if resolve(projection_path.parent, view["source_image_path"]) != resolve(source_projection_path.parent, raw[source_field]):
                raise ValueError("Preprocessing source image provenance differs")
            if resolve(projection_path.parent, view["defects_path"]) != resolve(source_projection_path.parent, raw["defects_path"]):
                raise ValueError("Preprocessing defect annotation provenance differs")
        selected[view_key] = view
    if not original or selected.keys() != original.keys():
        raise ValueError("The selected views must exactly cover all completed source projections")
    expected = source.get("acquisitions_expected", len(original))
    if expected != len(original) or source.get("acquisitions_completed", len(original)) != len(original):
        raise ValueError("Source acquisition completion totals differ")
    if preprocessing and (preprocessing.get("images_expected") != len(original) or preprocessing.get("images_completed") != len(original)):
        raise ValueError("Preprocessing image completion totals differ")
    groups, seen_volumes = {}, set()
    for volume in source.get("volumes", []):
        volume_id = volume["id"]
        if volume_id in seen_volumes:
            raise ValueError("Duplicate source volume id")
        seen_volumes.add(volume_id)
        metadata_path = resolve(source_root, volume["metadata_path"])
        defects_path = resolve(source_root, volume["defects_path"])
        capture_config = read_json(resolve(source_root, volume["configuration"]))
        metadata, annotations = read_json(metadata_path), read_json(defects_path)
        source_grid(metadata)
        if annotations.get("coordinate_system") != "volume_centered_mm" or not isinstance(annotations.get("defects"), list):
            raise ValueError("Explicit world-coordinate defects (including [] for normal volumes) are required")
        for defect in annotations["defects"]:
            ellipsoid(defect)
        detector, geometry = capture_config["detector"], capture_config["geometry"]
        size = [_integer(v, 2, 65536, "detector.size") for v in detector["size"]]
        pitch = np.asarray(detector["pixel_pitch_mm"], dtype=float)
        sod = float(geometry["sdo_mm"])
        thickness = float(detector.get("thickness_mm", 1))
        sdd = float(geometry["sdd_mm"]) - thickness / 2
        axis = capture_config["acquisition"].get("rotation_axis", "z")
        if len(size) != 2 or pitch.shape != (2,) or not np.isfinite(pitch).all() or (pitch <= 0).any() or not np.isfinite([sod,sdd,thickness]).all() or not 0 < sod < sdd or thickness <= 0:
            raise ValueError("Invalid detector/camera geometry")
        if axis not in ("x", "z"):
            raise ValueError("Acquisition rotation_axis must be x or z")
        expected_views = _integer(volume.get("view_count", capture_config["acquisition"].get("view_count")),
                                  2, 2**31-1, "volume.view_count")
        acquisition = capture_config["acquisition"]
        angles_per_z = _integer(volume.get("angles_per_z_position", acquisition["view_count"]),
                                2, expected_views, "angles_per_z_position")
        z_positions = volume.get("z_positions_mm", acquisition.get("z_scan",{}).get("positions_mm",[0.0]))
        start_angle, angle_span = acquisition.get("start_angle_deg",0.0), acquisition.get("angle_span_deg",360.0)
        if (not isinstance(z_positions,list) or not z_positions or not np.isfinite(z_positions).all()
                or not np.isfinite([start_angle,angle_span]).all() or angle_span <= 0
                or angles_per_z * len(z_positions) != expected_views):
            raise ValueError("Invalid declared acquisition angle/scan-Z schedule")
        photon_counts = capture_config["acquisition"].get("photon_counts")
        if not isinstance(photon_counts, list) or not photon_counts:
            raise ValueError("Source acquisition must explicitly declare photon_counts")
        photon_counts = [_integer(v, 1, 2**63-1, "acquisition.photon_counts") for v in photon_counts]
        if len(set(photon_counts)) != len(photon_counts):
            raise ValueError("Source photon_counts are duplicated")
        for view_key, view in selected.items():
            if view_key[0] != volume_id:
                continue
            if view.get("rotation_axis", axis) != axis or not np.isfinite([view["gantry_angle_deg"], view["scan_z_mm"]]).all():
                raise ValueError("Projection rotation/position differs from its source geometry")
            index = view_key[2]
            expected_angle = start_angle + (index % angles_per_z) * angle_span / angles_per_z
            angle_error = (view["gantry_angle_deg"] - expected_angle + 180) % 360 - 180
            if (index >= expected_views or abs(angle_error) > 1e-4
                    or abs(view["scan_z_mm"] - z_positions[index // angles_per_z]) > 1e-5):
                raise ValueError("Projection angle/scan-Z does not match declared acquisition schedule")
            path = resolve(projection_path.parent, view[image_field])
            with Image.open(path) as image:
                if image.size != tuple(size) or len(image.getbands()) != 1:
                    raise ValueError(f"Expected detector-sized scalar input: {path}")
                if not np.isfinite(np.asarray(image, dtype=np.float32)).all():
                    raise ValueError(f"An input X-ray contains nonfinite pixels: {path}")
            raw = original[view_key]
            if raw.get("has_defect_annotations") is not True or not resolve(source_projection_path.parent, raw["defects_path"]).is_file():
                raise ValueError("Explicit source projection defect annotations are required")
            group_key = (volume_id, view_key[1])
            if group_key not in groups:
                groups[group_key] = {"volume_id": volume_id, "photons": view_key[1], "metadata": metadata,
                    "metadata_path": str(metadata_path), "defects_path": str(defects_path),
                    "defects": annotations["defects"], "camera": {"size": size, "pitch": pitch.tolist(),
                    "sod": sod, "entrance_sdd": sdd, "axis": axis}, "views": []}
            groups[group_key]["views"].append({"view_index": view_key[2], "image": str(path),
                    "source_image": str(resolve(source_projection_path.parent, original[view_key][preprocessing["source_projection_image"] if preprocessing else image_field])),
                    "gantry_angle_deg": float(view["gantry_angle_deg"]), "scan_z_mm": float(view["scan_z_mm"]),
                    "defects_path": str(resolve(source_projection_path.parent, original[view_key]["defects_path"]))})
        volume_groups = [g for (identifier, _), g in groups.items() if identifier == volume_id]
        if set(g["photons"] for g in volume_groups) != set(photon_counts):
            raise ValueError("Source volume photon groups do not match declared photon_counts")
        for group in volume_groups:
            if len(group["views"]) != expected_views or {v["view_index"] for v in group["views"]} != set(range(expected_views)):
                raise ValueError("Source volume views are incomplete or have unexpected indices")
    if set(v[0] for v in selected) != seen_volumes or not groups:
        raise ValueError("Unknown source volumes or volumes without acquisitions")
    window = [settings.get("input_min", preprocessing["output_range"][0] if preprocessing else 0),
              settings.get("input_max", preprocessing["output_range"][1] if preprocessing else 65535)]
    if not np.isfinite(window).all() or window[1] <= window[0]:
        raise ValueError("Input window must be finite and nonconstant")
    settings["input_min"], settings["input_max"] = window
    settings["output_directory"] = str(resolve(parent, settings["output_directory"]))
    if settings.get("normal_reference_path"):
        settings["normal_reference_path"] = str(resolve(parent,settings["normal_reference_path"]))
        if not Path(settings["normal_reference_path"]).is_file():
            raise ValueError("normal_reference_path must identify a fitted training-only reference")
    if settings.get("model_path"):
        settings["model_path"] = str(resolve(parent, settings["model_path"]))
    settings["source_data_generation_directory"] = str(source_root)
    settings["source_dataset"] = str(source_root / "dataset.json")
    settings["source_projections"] = str(source_projection_path)
    if prep_root:
        settings["source_preprocessing_directory"] = str(prep_root)
    selected_ids = set(settings.get("volume_ids", seen_volumes))
    if not selected_ids.issubset(seen_volumes):
        raise ValueError("volume_ids contains an unknown source volume ID")
    settings["selected_volume_ids"] = sorted(selected_ids)
    result = sorted((g for g in groups.values() if g["volume_id"] in selected_ids),
                    key=lambda g: (g["volume_id"],g["photons"]))
    for group in result:
        group["views"].sort(key=lambda v: v["view_index"])
        if len(group["views"]) < 2:
            raise ValueError("A multi-view sample requires at least two views")
        grid = feature_grid(group, settings.get("feature_grid_size", [80]*3), settings.get("feature_grid", "detector_fov"))
        group["feature_grid"] = grid
    return settings, result


def split_volumes(groups, training):
    """Stratify normal/defective volumes, keeping every photon variant together."""
    by_id = {g["volume_id"]: bool(g["defects"]) for g in groups}
    rng = random.Random(training.get("seed",1729))
    split = {"train": [], "validation": [], "test": []}
    for defective in (False, True):
        ids = sorted(k for k,v in by_id.items() if v == defective)
        if len(ids) < 3:
            raise ValueError("Independent stratified splits require at least 3 normal and 3 defective volumes")
        rng.shuffle(ids)
        valid = max(1, round(len(ids)*training.get("validation_fraction",.2)))
        test = max(1, round(len(ids)*training.get("test_fraction",.2)))
        if valid+test >= len(ids):
            raise ValueError("Not enough volumes for a nonempty independent training split")
        split["validation"].extend(ids[:valid]); split["test"].extend(ids[valid:valid+test])
        split["train"].extend(ids[valid+test:])
    return {k:sorted(v) for k,v in split.items()}


_sampling_cache = OrderedDict()


def cached_sampling_grids(group):
    """Share camera-only coordinates across volumes; never cache image/GT values."""
    grid = group["feature_grid"]
    key = json.dumps({"camera":group["camera"],"size":grid.size,
        "spacing":grid.spacing.tolist(),"origin":grid.origin.tolist(),
        "views":[(v["gantry_angle_deg"],v["scan_z_mm"]) for v in group["views"]]},sort_keys=True)
    if key not in _sampling_cache:
        _sampling_cache[key] = sampling_grids(group,grid)
        while len(_sampling_cache)>4:
            _sampling_cache.popitem(last=False)
    _sampling_cache.move_to_end(key)
    return _sampling_cache[key]


@lru_cache(maxsize=4)
def _normal_reference(path):
    # Lazy import prevents a cycle with reference fitting's shared JSON I/O.
    from .reference import NormalReference
    return NormalReference(path)


def group_tensors(group, settings, device):
    import torch
    import torch.nn.functional as F
    images = []
    for view in group["views"]:
        with Image.open(view["image"]) as image:
            pixels = np.array(image, dtype=np.float32)
        if not np.isfinite(pixels).all():
            raise ValueError("An input X-ray contains nonfinite pixels")
        if settings.get("normal_reference_path"):
            pixels = _normal_reference(settings["normal_reference_path"]).input_image(pixels,group,view)
        else:
            pixels = np.clip((pixels-settings["input_min"])/(settings["input_max"]-settings["input_min"]),0,1)
        # Match method1/2's fixed linear uint8 input transformation.
        images.append(np.rint(pixels*255).astype(np.float32)/255)
    images = torch.from_numpy(np.asarray(images)).unsqueeze(1).to(device)
    images = F.interpolate(images, size=tuple(settings.get("input_size",[256,256])[::-1]), mode="bilinear", align_corners=True).repeat(1,3,1,1)
    samples, valid = cached_sampling_grids(group)
    boxes, masks, excluded = targets_on_grid(group["defects"], group["feature_grid"])
    targets = {"boxes": torch.from_numpy(boxes).to(device), "masks": torch.from_numpy(masks).to(device)}
    if settings.get("model",{}).get("mask_roi_align",False):
        from .continuous_masks import analytic_ellipsoids_on_grid
        centers,inverses=analytic_ellipsoids_on_grid(group["defects"],group["feature_grid"])
        assert len(centers)==len(boxes)
        targets.update(mask_ellipsoid_centers=torch.from_numpy(centers).to(device),
                       mask_ellipsoid_inverses=torch.from_numpy(inverses).to(device))
    # CPU callers must not be able to mutate arrays shared by another group.
    return images, torch.from_numpy(samples).to(device,copy=True), torch.from_numpy(valid).to(device,copy=True), targets, excluded
