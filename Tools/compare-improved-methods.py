#!/usr/bin/env python
"""Measure frozen TEST exports in one native detector domain; never calibrate.

Default inputs are the explicitly frozen Method1/2 exports. Future Method3/4
exports must be supplied as CLI arguments after their selections are frozen.
Semantic Method1/2 projections become 8-connected components without any area
filter. RCNN exports preserve predicted instances. Nominal analytic source GT
and the original strict contour IoU >= .7 matcher remain unchanged.
"""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import hashlib
from pathlib import Path
import sys
import time

import numpy as np
from scipy import ndimage

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.dataset import read_json, resolve, write_json
from multiview_rcnn.evaluation import aggregate_evaluations, evaluate_bounding_boxes, evaluate_instances
from multiview_rcnn.geometry import detector_rays, projected_truth, ray_box, source_grid
from multiview_rcnn.sparse_projection import project_sparse_mask


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024*1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def semantic_instances(mask):
    """Every 8-connected projected component is an object, even one pixel."""
    mask = np.asarray(mask)
    if mask.ndim != 2 or mask.dtype != np.bool_:
        raise ValueError("Semantic projection must be a 2D boolean mask")
    labels, count = ndimage.label(mask, structure=np.ones((3,3),dtype=np.uint8))
    return [labels == index for index in range(1,count+1)]


def pixel_counts(truth, predicted):
    truth, predicted = np.asarray(truth), np.asarray(predicted)
    if truth.dtype != np.bool_ or predicted.dtype != np.bool_ or truth.shape != predicted.shape:
        raise ValueError("Pixel masks must be equally shaped boolean arrays")
    tp = int(np.count_nonzero(truth & predicted))
    return dict(tp=tp, fp=int(predicted.sum())-tp, fn=int(truth.sum())-tp,
                tn=int(truth.size-truth.sum()-predicted.sum()+tp))


def pixel_metrics(counts):
    tp,fp,fn,tn = (counts[k] for k in ("tp","fp","fn","tn"))
    return {**counts, "precision":tp/(tp+fp) if tp+fp else 0.,
            "recall":tp/(tp+fn) if tp+fn else 0.,
            "dice":2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.,
            "iou":tp/(tp+fp+fn) if tp+fp+fn else 0.,
            "specificity":tn/(tn+fp) if tn+fp else 0.}


def sum_pixels(rows):
    counts = dict.fromkeys(("tp","fp","fn","tn"),0)
    for row in rows:
        for key in counts:
            counts[key] += row[key]
    return pixel_metrics(counts)


def presence_metrics(counts):
    tp,fp,fn,tn = (counts[key] for key in ("tp","fp","fn","tn"))
    recall, specificity = (tp/(tp+fn) if tp+fn else 0.), (tn/(tn+fp) if tn+fp else 0.)
    return {**counts, "recall":recall,"specificity":specificity,
            "precision":tp/(tp+fp) if tp+fp else 0.,
            "balanced_accuracy":(recall+specificity)/2,
            "accuracy":(tp+tn)/(tp+fp+fn+tn) if tp+fp+fn+tn else 0.}


def add_presence(truth, predicted, counts):
    counts[("tp" if predicted else "fn") if truth else ("fp" if predicted else "tn")] += 1


def union(instances, shape):
    output = np.zeros(shape, dtype=bool)
    for mask in instances:
        output |= mask
    return output


def load_test_groups(protocol_path):
    """Read only TEST annotations and geometry, never detector image pixels."""
    protocol_path = Path(protocol_path).resolve()
    protocol = read_json(protocol_path)
    if protocol.get("status") != "frozen_development_protocol" or protocol.get("split_unit") != "whole_volume":
        raise ValueError("Expected frozen whole-volume development protocol")
    test_ids = protocol["test_volume_ids"]
    if len(test_ids) != len(set(test_ids)) or set(test_ids)&(set(protocol["train_volume_ids"])|set(protocol["validation_volume_ids"])):
        raise ValueError("TEST IDs are duplicated or overlap development volumes")
    source = resolve(protocol_path.parent, protocol["source_data_generation_directory"])
    source_path = source/"dataset.json"
    if sha256(source_path) != protocol["source_dataset_sha256"]:
        raise ValueError("Frozen acquisition dataset hash changed")
    source_manifest = read_json(source_path)
    projections_path = resolve(source,source_manifest["projections_manifest"])
    projections = read_json(projections_path)
    if source_manifest.get("status") != "complete" or projections.get("status") != "complete":
        raise ValueError("Acquisition is incomplete")
    entries = {entry["id"]:entry for entry in source_manifest["volumes"]}
    groups = {}
    for item in projections["projections"]:
        identifier = item["volume_id"]
        if identifier not in test_ids:
            continue
        key = identifier,int(item["photons"])
        if key not in groups:
            entry = entries[identifier]
            config = read_json(resolve(source,entry["configuration"]))
            detector, geometry = config["detector"],config["geometry"]
            annotation_path = resolve(source,entry["defects_path"])
            annotations = read_json(annotation_path)
            if annotations.get("coordinate_system") != "volume_centered_mm":
                raise ValueError("Source nominal GT coordinates are not world millimeters")
            camera = dict(size=[int(value) for value in detector["size"]],pitch=detector["pixel_pitch_mm"],sod=geometry["sdo_mm"],
                          entrance_sdd=geometry["sdd_mm"]-detector.get("thickness_mm",1)/2,
                          axis=config["acquisition"].get("rotation_axis","z"))
            if camera["size"] != [256,256]:
                raise ValueError("Common comparison requires the native 256x256 detector")
            groups[key] = dict(volume_id=identifier,photons=key[1],camera=camera,
                               defects=annotations["defects"],defects_path=str(annotation_path),views=[])
        group = groups[key]
        if item.get("status") != "complete" or item.get("rotation_axis") != group["camera"]["axis"]:
            raise ValueError("Selected acquisition view is incomplete or has inconsistent rotation")
        group["views"].append({key:item[key] for key in ("view_index","gantry_angle_deg","scan_z_mm")})
    if {key[0] for key in groups} != set(test_ids):
        raise ValueError("Frozen TEST acquisition groups are missing")
    for group in groups.values():
        group["views"].sort(key=lambda item:item["view_index"])
        if len({item["view_index"] for item in group["views"]}) != len(group["views"]):
            raise ValueError("Duplicate acquisition view")
    return protocol,source,groups


def load_export(path, protocol_path, source, expected_groups):
    path = Path(path).resolve()
    manifest = read_json(path)
    if manifest.get("status") != "complete":
        raise ValueError(f"Frozen prediction export is incomplete: {path}")
    selection_path = resolve(path.parent,manifest["frozen_selection"])
    if sha256(selection_path) != manifest["frozen_selection_sha256"]:
        raise ValueError("Frozen selection hash changed")
    selection = read_json(selection_path)
    if selection.get("status") != "frozen_before_test":
        raise ValueError("Selection must have been explicitly frozen before test")
    protocol_sha = selection.get("protocol_sha256",selection.get("input_contract",{}).get("protocol_sha256"))
    if protocol_sha != sha256(protocol_path):
        raise ValueError("Frozen export refers to a different development protocol")
    if resolve(path.parent,manifest["source_data_generation_directory"]) != source:
        raise ValueError("Prediction/GT acquisition sources differ")
    groups = {}
    for item in manifest["groups"]:
        key = item["volume_id"],int(item["photons"])
        if key in groups or key not in expected_groups or item.get("status") != "complete":
            raise ValueError("Export contains duplicate, non-TEST, or incomplete groups")
        groups[key] = item
    if groups.keys() != expected_groups.keys():
        raise ValueError("Frozen export must cover precisely every common TEST group")
    return manifest,groups,selection_path


def read_volume(raw_path, metadata_path):
    metadata = read_json(metadata_path)
    grid = source_grid(metadata)
    if metadata.get("dtype") != "float32" or metadata.get("byte_order") != "little_endian":
        raise ValueError("Expected explicit little-endian float32 export")
    values = np.fromfile(raw_path,dtype="<f4")
    if values.size != np.prod(grid.size) or not np.isfinite(values).all():
        raise ValueError("Export volume size or finite-value contract failed")
    return values.reshape(grid.size[::-1]),grid


def predictor(method, item, manifest_parent):
    """Prepare one frozen result without modifying any score or threshold."""
    if method in (1,2):
        raw = resolve(manifest_parent,item["fused_mask"])
        metadata_path = resolve(manifest_parent,item["fused_volume_metadata"])
        mask, grid = read_volume(raw,metadata_path)
        if not ((mask==0)|(mask==1)).all():
            raise ValueError("Frozen semantic mask is not binary")
        mask = mask.astype(bool)
        return lambda camera,view:semantic_instances(project_sparse_mask(mask,grid,camera,view)), {
            "mask":str(raw),"mask_sha256":sha256(raw),"grid_metadata":str(metadata_path),
            "grid_metadata_sha256":sha256(metadata_path),"grid_size_xyz":list(grid.size),
            "positive_voxels":int(mask.sum()),"prediction_objects":"8-connected projected semantic components; no area filtering"}
    instances_path = resolve(manifest_parent,item["instances"])
    instance_data = read_json(instances_path)
    grid = source_grid(instance_data["feature_grid"])
    entries = instance_data["instances"]
    provenance = {"instances":str(instances_path),"instances_sha256":sha256(instances_path),
                  "prediction_objects":"preserved frozen RCNN instances","grid_size_xyz":list(grid.size)}
    if method == 3:
        boxes = [np.asarray(entry["box_world_mm"],dtype=float) for entry in entries]
        if any(box.shape != (6,) or not np.isfinite(box).all() or (box[3:]<box[:3]).any() for box in boxes):
            raise ValueError("Invalid frozen world-coordinate RCNN boxes")
        def project_boxes(camera,view):
            source,rays = detector_rays(camera,view)
            return [ray_box(source,rays,box[:3],box[3:])[2] for box in boxes]
        return project_boxes,provenance
    threshold = float(instance_data["mask_threshold"])
    if not np.isfinite(threshold) or not 0<threshold<1:
        raise ValueError("Invalid frozen Mask RCNN mask threshold")
    masks = []
    provenance["mask_threshold"] = threshold
    provenance["mask_sha256"] = []
    provenance["mask_grids"] = []
    for entry in entries:
        local="roi_mask_probability" in entry
        if local:
            metadata=entry["roi_mask_grid"]
            if metadata.get("dtype")!="float32" or metadata.get("byte_order")!="little_endian":
                raise ValueError("Expected explicit little-endian float32 ROI mask export")
            mask_grid=source_grid(metadata)
        else:
            if "continuous predicted-box ROI bins" in instance_data.get("mask_representation",""):
                raise ValueError("Continuous ROI instance is missing its local mask artifact")
            mask_grid=grid
        raw = resolve(instances_path.parent,entry["roi_mask_probability"] if local else entry["mask_probability"])
        values = np.fromfile(raw,dtype="<f4")
        if values.size != np.prod(mask_grid.size) or not np.isfinite(values).all() or ((values<0)|(values>1)).any():
            raise ValueError("Invalid frozen instance mask probabilities")
        masks.append((values.reshape(mask_grid.size[::-1])>=threshold,mask_grid))
        provenance["mask_sha256"].append(sha256(raw))
        provenance["mask_grids"].append({"grid":mask_grid.metadata(),"representation":"continuous ROI cells" if local else "coarse feature-grid cells"})
    def project_masks(camera,view):
        rays_pair=detector_rays(camera,view)
        return [project_sparse_mask(mask,mask_grid,camera,view,rays_pair=rays_pair) for mask,mask_grid in masks]
    return project_masks,provenance


def evaluate_method(method,manifest_path,protocol_path,source,truth_groups,output):
    manifest,export_groups,selection_path = load_export(manifest_path,protocol_path,source,truth_groups)
    rows,volumes = [],[]
    volume_presence = dict.fromkeys(("tp","fp","fn","tn"),0)
    output.mkdir(parents=True,exist_ok=True)
    for key,group in sorted(truth_groups.items()):
        start = time.perf_counter()
        project,provenance = predictor(method,export_groups[key],Path(manifest_path).resolve().parent)
        group_rows,predictions,truth_unions = [],[],[]
        for view in group["views"]:
            truth = projected_truth(group["defects"],group["camera"],view)
            predicted = project(group["camera"],view)
            shape = tuple(group["camera"]["size"][::-1])
            truth_union,predicted_union = union(truth,shape),union(predicted,shape)
            row = dict(volume_id=key[0],photons=key[1],**view,
                       strict_contour_iou07=evaluate_instances(truth,predicted,.7),
                       additional_bbox_iou05=evaluate_bounding_boxes(truth,predicted,.5),
                       native_union_pixels=pixel_counts(truth_union,predicted_union))
            rows.append(row);group_rows.append(row)
            predictions.append(predicted_union);truth_unions.append(truth_union)
        np.savez_compressed(output/f"{key[0]}_photons_{key[1]}_projections.npz",
                            prediction=np.asarray(predictions),truth=np.asarray(truth_unions),
                            view_indices=np.asarray([view["view_index"] for view in group["views"]]))
        truth_present,predicted_present = bool(group["defects"]),bool(np.any(predictions))
        add_presence(truth_present,predicted_present,volume_presence)
        volumes.append(dict(volume_id=key[0],photons=key[1],has_defect=truth_present,predicted_present=predicted_present,
                            strict_contour_iou07=aggregate_evaluations(row["strict_contour_iou07"] for row in group_rows),
                            native_union_pixels=sum_pixels(row["native_union_pixels"] for row in group_rows),
                            prediction_provenance=provenance,elapsed_seconds=time.perf_counter()-start))
        print(f"Method{method} {key[0]}: {len(group_rows)} views, {time.perf_counter()-start:.3f}s",flush=True)
    strict = aggregate_evaluations(row["strict_contour_iou07"] for row in rows)
    image_presence = presence_metrics({key:strict[f"presence_{key}"] for key in ("tp","fp","fn","tn")})
    report = dict(status="complete",method=method,evaluation_scope="additional measurement of frozen common TEST only",
                  source_manifest=str(Path(manifest_path).resolve()),source_manifest_sha256=sha256(manifest_path),
                  frozen_selection=str(selection_path),frozen_selection_sha256=sha256(selection_path),
                  protocol_sha256=sha256(protocol_path),view_count=len(rows),volume_count=len(volumes),
                  strict_contour_iou07=strict,
                  additional_bbox_iou05=aggregate_evaluations(row["additional_bbox_iou05"] for row in rows),
                  native_union_pixels=sum_pixels(row["native_union_pixels"] for row in rows),
                  image_presence=image_presence,volume_presence=presence_metrics(volume_presence),
                  volumes=volumes,views=rows)
    write_json(output/"evaluation.json",report)
    return {key:value for key,value in report.items() if key not in ("volumes","views")}


def main(argv=None):
    default = ROOT/"Data"/"output"/"development_20261112"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol",type=Path,default=default/"protocol.json")
    parser.add_argument("--output",type=Path,default=default/"common_2d_evaluation")
    parser.add_argument("--method1-manifest",type=Path,default=default/"method1"/"frozen_test_results"/"dataset.json")
    parser.add_argument("--method2-manifest",type=Path,default=default/"method2"/"frozen_test_results"/"dataset.json")
    parser.add_argument("--method3-manifest",type=Path,help="Explicitly supplied frozen Method3 TEST export only")
    parser.add_argument("--method4-manifest",type=Path,help="Explicitly supplied frozen Method4 TEST export only")
    args = parser.parse_args(argv)
    protocol,source,groups = load_test_groups(args.protocol)
    output = args.output.resolve();output.mkdir(parents=True,exist_ok=True)
    summary = dict(status="complete",created_at=datetime.now(timezone.utc).isoformat(),
                   protocol=str(args.protocol.resolve()),protocol_sha256=sha256(args.protocol),
                   test_volume_ids=protocol["test_volume_ids"],
                   metric_domain="native 256x256 detector pixel centers, all source views, full image",
                   projection="exact source-to-detector segment / occupied voxel AABB union; full half-pitch cells",
                   semantic_instances="8-connectivity; no pixel-area filter",
                   primary_object_metric="unchanged nominal analytic source GT; strict contour IoU >=0.7",
                   additional_metric="bounding-rectangle IoU >=0.5 is separately labeled diagnostic",
                   test_used_for_selection=False,thresholds_changed=False,
                   cross_grid_3d_dice_compared=False,
                   code_sha256={str(Path(__file__).resolve()):sha256(__file__),
                                str(ROOT/"Implement"/"multiview_rcnn"/"sparse_projection.py"):
                                    sha256(ROOT/"Implement"/"multiview_rcnn"/"sparse_projection.py")},methods={})
    for method in (1,2,3,4):
        manifest = getattr(args,f"method{method}_manifest")
        if manifest is not None:
            summary["methods"][f"method{method}"] = evaluate_method(method,manifest,args.protocol,source,groups,output/f"method{method}")
    write_json(output/"summary.json",summary)
    for name,result in summary["methods"].items():
        print(f"{name}: strict object F1={result['strict_contour_iou07']['f1']:.6f}; "
              f"native union Dice={result['native_union_pixels']['dice']:.6f}; "
              f"volume presence BA={result['volume_presence']['balanced_accuracy']:.6f}",flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
