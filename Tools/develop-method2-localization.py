#!/usr/bin/env python
"""Named posthoc Method2 study: validation-only object/localization selection.

Frozen v1 TEST exports and settings are preserved. v1 TEST was historically
reported before this study, so these are explicitly posthoc development
results, never a new unseen-test claim. No test image, annotation, prediction,
or metric file is opened by this program.
"""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
import time

import numpy as np
from scipy import ndimage

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.evaluation import aggregate_evaluations,evaluate_instances
from multiview_rcnn.geometry import Grid,detector_rays,feature_grid,project_points,projected_truth,source_grid,targets_on_grid
from multiview_rcnn.sparse_projection import project_sparse_mask
from segmentation.data import load_development_groups
from segmentation.fusion import fuse_probabilities

_SPEC=importlib.util.spec_from_file_location("common2d_metrics",ROOT/"Tools"/"compare-improved-methods.py")
COMMON=importlib.util.module_from_spec(_SPEC);_SPEC.loader.exec_module(COMMON)
_FAST_SPEC=importlib.util.spec_from_file_location("localization_semantic_metrics",ROOT/"Tools"/"develop-method1-localization.py")
FAST=importlib.util.module_from_spec(_FAST_SPEC);_FAST_SPEC.loader.exec_module(FAST)


def sha256(path):
    return COMMON.sha256(path)


def load_inputs(protocol_path,predictions_path):
    protocol,groups,_=load_development_groups(protocol_path,include_test=False)
    validation=[group for group in groups if group["split"]=="validation"]
    if {group["volume_id"] for group in validation}!=set(protocol["validation_volume_ids"]):
        raise ValueError("Validation partition is incomplete")
    manifest=read_json(predictions_path)
    if manifest.get("status")!="complete" or any(row.get("split")!="validation" for row in manifest["rows"]):
        raise ValueError("Only complete native VALIDATION probability exports are accepted")
    indices={}
    for index,row in enumerate(manifest["rows"]):
        key=row["volume_id"],int(row["photons"]),int(row["view_index"])
        if key in indices or row["volume_id"] not in protocol["validation_volume_ids"]:
            raise ValueError("Probability rows contain duplicate or non-validation IDs")
        indices[key]=index
    probabilities_path=Path(manifest["probabilities"])
    probability_sha=sha256(probabilities_path)
    values=np.load(probabilities_path,mmap_mode="r")
    if values.shape!=(len(indices),1,256,256) or not np.isfinite(values).all() or ((values<0)|(values>1)).any():
        raise ValueError("Expected native [validation views,1,256,256] finite probabilities")
    records=[]
    for group in validation:
        rows=[indices[(group["volume_id"],group["photons"],view["view_index"])] for view in group["views"]]
        records.append({"group":group,"probabilities":np.asarray(values[rows,0]),"probabilities_sha256":probability_sha,
                        "truth_views":[projected_truth(group["defects"],group["camera"],view) for view in group["views"]]})
    if sum(len(record["group"]["views"]) for record in records)!=len(indices):
        raise ValueError("Probability rows do not exactly cover validation acquisition views")
    training_shapes=[defect for group in groups if group["split"]=="train" for defect in group["defects"]]
    sphere_prior=sorted({float(defect["diameter_mm"]) for defect in training_shapes if defect["shape"]=="sphere"})
    prior={"source_split":"train","source_volume_ids":protocol["train_volume_ids"],
           "sphere_diameters_mm":sphere_prior,"training_defect_count":len(training_shapes),
           "training_shapes":sorted({defect["shape"] for defect in training_shapes})}
    separations=[]
    for group in groups:
        if group["split"]!="train":continue
        defects=group["defects"]
        for right,second in enumerate(defects):
            for first in defects[:right]:
                if first["shape"]==second["shape"]=="sphere":
                    separations.append(float(np.linalg.norm(np.asarray(first["center_mm"])-second["center_mm"])
                                             -(first["diameter_mm"]+second["diameter_mm"])/2))
    prior.update(training_sphere_pairs=len(separations),training_overlapping_sphere_pairs=sum(value<0 for value in separations),
                 minimum_training_sphere_surface_gap_mm=min(separations) if separations else None)
    return protocol,records,prior,probabilities_path


def probability_size_audit(records,output):
    """VAL GT used only for an explicitly labeled diagnostic, not prediction."""
    rows=[];buckets={}
    for record in records:
        group=record["group"]
        for index,(view,masks) in enumerate(zip(group["views"],record["truth_views"])):
            for defect,mask in zip(group["defects"],masks):
                if not mask.any():continue
                values=record["probabilities"][index][mask]
                row=dict(volume_id=group["volume_id"],view_index=view["view_index"],defect_id=defect.get("id"),
                         diameter_mm=float(defect["diameter_mm"]),gt_pixels=int(mask.sum()),
                         mean_probability=float(values.mean()),maximum_probability=float(values.max()),
                         fraction_above_05=float(np.mean(values>.5)),fraction_above_095=float(np.mean(values>.95)))
                rows.append(row);buckets.setdefault(str(row["diameter_mm"]),[]).append(row)
    summaries={}
    for diameter,items in buckets.items():
        summaries[diameter]={"object_views":len(items)}
        for field in ("gt_pixels","mean_probability","maximum_probability","fraction_above_05","fraction_above_095"):
            values=np.asarray([row[field] for row in items])
            summaries[diameter][field]={"mean":float(values.mean()),"quantiles_0_10_50_90_100":np.quantile(values,[0,.1,.5,.9,1]).tolist()}
    report=dict(status="validation_only_diagnostic",gt_used_for="report only; never a prediction crop or seed",
                by_diameter_mm=summaries,rows=rows)
    write_json(output/"native_probability_by_size.json",report)
    return report


def nominal_union(record,grid):
    """Cache assessment-only nominal GT; never supplied to any predictor."""
    key=(grid.size,tuple(grid.spacing),tuple(grid.origin))
    cache=record.setdefault("_assessment_nominal_grids",{})
    if key not in cache:
        if record["group"]["defects"]:
            _,truth,excluded=targets_on_grid(record["group"]["defects"],grid)
            truth=truth.astype(bool)
            cache[key]=np.any(truth,axis=0)
        else:
            truth=np.empty((0,*grid.size[::-1]),bool);excluded=[]
            cache[key]=np.zeros(grid.size[::-1],bool)
        record.setdefault("_assessment_nominal_instances",{})[key]=(truth,excluded)
    return cache[key]


def assess(records,predict,metadata,volume_masks=None):
    """Fixed nominal GT, strict original matcher, full native image domain."""
    started=time.perf_counter();objects=[];pixels=[];volumes=[]
    presence=dict.fromkeys(("tp","fp","fn","tn"),0)
    by_diameter={}
    for record in records:
        group=record["group"];present=False;group_objects=[];group_pixels=[]
        for index,(view,truth) in enumerate(zip(group["views"],record["truth_views"])):
            predicted=predict(record,index)
            truth_union=COMMON.union(truth,(256,256));pred_union=COMMON.union(predicted,(256,256))
            counts=COMMON.pixel_counts(truth_union,pred_union)
            metric=(FAST.semantic_metrics(truth,pred_union)["strict_contour_iou07"]
                    if metadata.get("instance_policy")=="8-connected projected semantic union"
                    or metadata["representation"]=="native_2d_components" else evaluate_instances(truth,predicted,.7))
            objects.append(metric);pixels.append(counts);group_objects.append(metric);group_pixels.append(counts)
            present|=bool(pred_union.any())
            matched={item["truth_index"] for item in metric["matches"]}
            for truth_index,(defect,mask) in enumerate(zip(group["defects"],truth)):
                if not mask.any():continue
                diameter=str(float(defect["diameter_mm"]))
                row=by_diameter.setdefault(diameter,dict(truth=0,matched=0))
                row["truth"]+=1;row["matched"]+=int(truth_index in matched)
        COMMON.add_presence(bool(group["defects"]),present,presence)
        volumes.append(dict(volume_id=group["volume_id"],has_defect=bool(group["defects"]),predicted_present=present,
                            strict_contour_iou07=aggregate_evaluations(group_objects),
                            native_union_pixels=COMMON.sum_pixels(group_pixels)))
    result=dict(candidate=metadata,status="validation_only_complete",strict_contour_iou07=aggregate_evaluations(objects),
                native_union_pixels=COMMON.sum_pixels(pixels),volume_presence=COMMON.presence_metrics(presence),
                object_recall_by_nominal_diameter_mm={key:{**value,"recall":value["matched"]/value["truth"]} for key,value in by_diameter.items()},
                volumes=volumes,elapsed_seconds=time.perf_counter()-started)
    if volume_masks is not None:
        voxel_counts=[]
        physical_rows=[];physical_by_size={}
        for record in records:
            group=record["group"];pred,grid=volume_masks[group["volume_id"]]
            truth_union=nominal_union(record,grid)
            voxel_counts.append(COMMON.pixel_counts(truth_union,pred))
            key=(grid.size,tuple(grid.spacing),tuple(grid.origin))
            truth_masks,excluded=record["_assessment_nominal_instances"][key]
            visible=iter(truth_masks)
            for defect in group["defects"]:
                mask=None if defect.get("id","unknown") in excluded else next(visible)
                overlap=int(np.count_nonzero(mask&pred)) if mask is not None else 0
                row=dict(volume_id=group["volume_id"],defect_id=defect.get("id"),diameter_mm=float(defect["diameter_mm"]),
                         nominal_gt_voxels=int(mask.sum()) if mask is not None else 0,
                         predicted_overlap_voxels=overlap,hit=bool(overlap))
                physical_rows.append(row)
                bucket=physical_by_size.setdefault(str(float(defect["diameter_mm"])),dict(truth=0,hits=0))
                bucket["truth"]+=1;bucket["hits"]+=int(overlap>0)
        result["same_grid_voxel_pixels"]=COMMON.sum_pixels(voxel_counts)
        result["physical_defects"]=len(physical_rows)
        result["physical_defect_hits"]=sum(row["hit"] for row in physical_rows)
        result["physical_defect_hit_rate"]=result["physical_defect_hits"]/len(physical_rows) if physical_rows else 0.
        result["physical_hit_definition"]="at least one predicted-positive sampled nominal-GT voxel; every source defect remains in denominator, including zero-sampled/excluded defects"
        result["physical_hits_by_nominal_diameter_mm"]={key:{**value,"hit_rate":value["hits"]/value["truth"]} for key,value in physical_by_size.items()}
        result["physical_defect_rows"]=physical_rows
    return result


def native_candidate(records,threshold,minimum_area=0,gate=None,gate_threshold=None):
    def project(record,index):
        mask=record["probabilities"][index]>np.float32(threshold)
        if gate is not None and not gate[record["group"]["volume_id"]]:mask=np.zeros_like(mask)
        objects=COMMON.semantic_instances(mask)
        return [obj for obj in objects if int(obj.sum())>=minimum_area]
    metadata=dict(representation="native_2d_components",probability_threshold=threshold,
                  minimum_component_area_pixels=minimum_area,connectivity=8)
    if gate is not None:metadata["geometry_presence_gate_threshold"]=gate_threshold
    return assess(records,project,metadata)


def load_or_fuse(records,grid_size,cache,baseline):
    scores={}
    contract={"validation_probabilities_sha256":records[0]["probabilities_sha256"],"grid_size":grid_size,
              "projection":"native detector soft mean; all calibrated valid observations"}
    contract_path=cache/f"grid_{grid_size}"/"input_contract.json"
    if contract_path.exists() and read_json(contract_path)!=contract:
        raise ValueError("Cached fusion probabilities/grid contract changed")
    if not contract_path.exists():write_json(contract_path,contract)
    baseline_manifest=read_json(baseline/"calibration.json") if (baseline/"calibration.json").exists() else {}
    baseline_matches=baseline_manifest.get("probabilities_sha256")==records[0]["probabilities_sha256"]
    for record in records:
        group=record["group"];identifier=group["volume_id"]
        directory=cache/f"grid_{grid_size}"/identifier;directory.mkdir(parents=True,exist_ok=True)
        score_path=directory/"score.npy";coverage_path=directory/"coverage.npy";grid_path=directory/"grid.json"
        if score_path.exists() and coverage_path.exists() and grid_path.exists():
            score=np.load(score_path);coverage=np.load(coverage_path);grid=source_grid(read_json(grid_path))
        elif grid_size==80 and baseline_matches:
            existing=baseline/identifier/f"photons_{group['photons']}"
            score=np.load(existing/"fused_score.npy");coverage=np.load(existing/"coverage.npy")
            grid=source_grid(read_json(existing/"grid.json"))
            np.save(score_path,score);np.save(coverage_path,coverage);write_json(grid_path,grid.metadata())
        else:
            start=time.perf_counter()
            score,coverage,grid=fuse_probabilities(group,record["probabilities"],(grid_size,)*3,device="cpu")
            np.save(score_path,score);np.save(coverage_path,coverage);write_json(grid_path,grid.metadata())
            print(f"Fuse CPU grid{grid_size} {identifier}: {time.perf_counter()-start:.2f}s",flush=True)
        scores[identifier]=(score,coverage,grid)
    return scores


def compact_prediction(mask,grid):
    """Losslessly omit zero border cells, using predicted support only."""
    positions=np.argwhere(mask)
    if not len(positions):
        return np.zeros((1,1,1),bool),Grid((1,1,1),grid.spacing,grid.origin)
    low,high=positions.min(axis=0),positions.max(axis=0)+1
    part=tuple(slice(int(left),int(right)) for left,right in zip(low,high))
    local=mask[part]
    return local,Grid(local.shape[::-1],grid.spacing,grid.origin+low[::-1]*grid.spacing)


def voxel_candidate(records,scores,threshold,presence_threshold=.0,coverage_fraction=1.,separate_3d=False,canonical=False):
    masks={};projections={}
    for record in records:
        group=record["group"];score,coverage,grid=scores[group["volume_id"]]
        supported=coverage>=len(group["views"])*coverage_fraction
        accepted=bool(np.max(np.where(supported,score,0))>np.float32(presence_threshold))
        mask=(score>np.float32(threshold))&supported&accepted
        masks[group["volume_id"]]=(mask,grid)
        if separate_3d:
            labels,count=ndimage.label(mask,structure=np.ones((3,3,3),np.uint8))
            instances=[]
            for label,part in enumerate(ndimage.find_objects(labels),1):
                if canonical:
                    local=labels==label;local_grid=grid
                else:
                    local=labels[part]==label
                    start=np.asarray([section.start for section in part])[::-1]
                    local_grid=Grid(local.shape[::-1],grid.spacing,grid.origin+start*grid.spacing)
                instances.append((local,local_grid))
        else:instances=[(mask,grid)] if canonical else [compact_prediction(mask,grid)]
        views=[]
        for view in group["views"]:
            projected=[project_sparse_mask(instance,local_grid,group["camera"],view) for instance,local_grid in instances]
            views.append(projected if separate_3d else COMMON.semantic_instances(COMMON.union(projected,(256,256))))
        projections[group["volume_id"]]=views
    size=list(next(iter(scores.values()))[2].size)
    metadata=dict(representation="exact_sparse_voxel_cells",grid_size_xyz=size,localization_threshold=threshold,
                       presence_threshold=presence_threshold,minimum_coverage_fraction=coverage_fraction,
                       instance_policy="preserved 3D components" if separate_3d else "8-connected projected semantic union")
    if canonical:metadata["grid_coordinate_arithmetic"]="original unreindexed grid"
    return assess(records,lambda record,index:projections[record["group"]["volume_id"]][index],metadata,masks)


def sphere_seeds(score,coverage,grid,threshold,view_count,split=False):
    """Prediction-only centers; no GT input, crop, location, or object count."""
    mask=(score>np.float32(threshold))&(coverage>=view_count)
    labels,count=ndimage.label(mask,structure=np.ones((3,3,3),np.uint8))
    seeds=[]
    slices=ndimage.find_objects(labels)
    for label,part in enumerate(slices,1):
        local=labels[part]==label
        shift=np.asarray([section.start for section in part])
        coordinates=np.argwhere(local)+shift
        weights=np.maximum(score[tuple(coordinates.T)]-threshold,.001)
        center_zyx=np.average(coordinates,axis=0,weights=weights)
        candidates=[center_zyx]
        if split and int(local.sum())>1:
            distance=ndimage.distance_transform_edt(np.pad(local,1),sampling=grid.spacing[::-1])[1:-1,1:-1,1:-1]
            peaks=(distance==ndimage.maximum_filter(distance,size=3))&local&(distance>=.5*distance.max())
            peak_labels,peak_count=ndimage.label(peaks,structure=np.ones((3,3,3),np.uint8))
            if peak_count>1:
                candidates=[]
                for peak in range(1,peak_count+1):
                    positions=np.argwhere(peak_labels==peak)
                    candidates.append(positions.mean(axis=0)+shift)
        for position in candidates:
            seeds.append({"center_mm":(position[::-1]*grid.spacing+grid.origin).tolist(),
                          "seed_component_volume_mm3":float(local.sum()*np.prod(grid.spacing)),
                          "seed_peak_score":float(score[tuple(coordinates.T)].max())})
    return seeds


def sphere_fit_context(record,center,maximum_radius,search_margin=1.5):
    """Native probability/ray neighborhoods derived solely from a seed."""
    group=record["group"];camera=group["camera"]
    corners=np.asarray(center)+np.asarray([(x,y,z) for x in (-1,1) for y in (-1,1) for z in (-1,1)])*(maximum_radius+search_margin)
    parts=[]
    for index,view in enumerate(group["views"]):
        u,v,_=project_points(corners,camera,view)
        left,right=max(0,int(np.floor(u.min()))-1),min(256,int(np.ceil(u.max()))+2)
        top,bottom=max(0,int(np.floor(v.min()))-1),min(256,int(np.ceil(v.max()))+2)
        if left>=right or top>=bottom:
            parts.append(None);continue
        source,rays=detector_rays(camera,view)
        rays=rays[top:bottom,left:right].reshape(-1,3)
        lengths=np.linalg.norm(rays,axis=1)
        probabilities=record["probabilities"][index,top:bottom,left:right].reshape(-1).astype(float)
        parts.append(dict(source=source,unit=rays/lengths[:,None],lengths=lengths,
                          probabilities=probabilities,probability_mass=float(probabilities.sum())))
    return parts


def fit_sphere(record,seed,diameters,refine_center=True):
    """Fit a TRAIN-prior sphere to soft native SEG maps, never to source GT."""
    center=np.asarray(seed["center_mm"],dtype=float)
    context=sphere_fit_context(record,center,max(diameters)/2)
    def objective(position):
        scores=np.zeros(len(diameters),dtype=float)
        for part in context:
            if part is None:continue
            delta=position-part["source"]
            along=part["unit"]@delta
            squared=np.maximum(0,float(delta@delta)-along**2)
            inside_segment=(along>=0)&(along<=part["lengths"])
            for index,diameter in enumerate(diameters):
                projected=(squared<=(diameter/2)**2)&inside_segment
                denominator=float(projected.sum())+part["probability_mass"]
                if denominator:scores[index]+=2*float(part["probabilities"][projected].sum())/denominator
        index=int(np.argmax(scores))
        return float(scores[index]/len(context)),float(diameters[index])
    best,diameter=objective(center)
    if refine_center:
        for step in (.5,.25,.125):
            for _ in range(2):
                proposals=[center+np.eye(3)[axis]*sign*step for axis in range(3) for sign in (-1,1)]
                scored=[(objective(position),position) for position in proposals]
                (score,size),position=max(scored,key=lambda item:item[0][0])
                if score<=best+1e-9:break
                best,diameter,center=score,size,position
    return {**seed,"shape":"sphere","center_mm":center.tolist(),"diameter_mm":diameter,
            "fit_soft_dice":best,"rotation_deg":[0,0,0]}


def sphere_candidate(records,fitted,seed_threshold,split,refine,fit_threshold,grid_size=80,presence_threshold=.0):
    predictions={};volume_masks={}
    for record in records:
        group=record["group"]
        candidates=sorted([item for item in fitted[group["volume_id"]] if item["fit_soft_dice"]>=fit_threshold],
                          key=lambda item:-item["fit_soft_dice"])
        selected=[]
        for candidate in candidates:
            if any(np.linalg.norm(np.asarray(candidate["center_mm"])-other["center_mm"])
                   <.25*(candidate["diameter_mm"]+other["diameter_mm"]) for other in selected):continue
            selected.append(candidate)
        predictions[group["volume_id"]]=[projected_truth(selected,group["camera"],view) for view in group["views"]]
        grid=feature_grid(group,(grid_size,)*3,"detector_fov")
        binary=FAST.rasterize_spheres(grid,selected)
        volume_masks[group["volume_id"]]=(binary,grid)
    return assess(records,lambda record,index:predictions[record["group"]["volume_id"]][index],
                  dict(representation="train_prior_analytic_spheres",seed_grid_size=grid_size,
                       seed_threshold=seed_threshold,split_distance_peaks=split,refine_center=refine,
                       minimum_fit_soft_dice=fit_threshold,presence_threshold=presence_threshold,
                       instance_policy="preserved fitted 3D spheres"),volume_masks)


def raw_ancillary_candidate(records,scores,diameters,seed_threshold,profile,reference,presence_threshold=.785,analytic=False):
    """SEG-only proposals/gate; raw z refines those predicted neighborhoods."""
    from PIL import Image
    predictions={};volume_masks={};all_objects={}
    for record in records:
        group=record["group"];identifier=group["volume_id"]
        score,coverage,grid=scores[identifier];support=coverage>=len(group["views"])
        accepted=bool(np.max(np.where(support,score,0))>np.float32(presence_threshold))
        seeds=sphere_seeds(score,coverage,grid,seed_threshold,len(group["views"]),True) if accepted else []
        objects=[]
        for seed in seeds:
            equivalent=(6*seed["seed_component_volume_mm3"]/np.pi)**(1/3)
            objects.append(dict(center_mm=seed["center_mm"],diameter_mm=min(diameters,key=lambda value:abs(value-equivalent)),
                                source_component_voxels=max(1,int(round(seed["seed_component_volume_mm3"]/np.prod(grid.spacing))))))
        if objects:
            if "_raw_native_z" not in record:
                images=[]
                for view in group["views"]:
                    with Image.open(view["image"]) as image:pixels=np.asarray(image,dtype=np.float32)
                    images.append(reference.standardize(pixels,group,view))
                record["_raw_native_z"]=np.asarray(images,dtype=np.float32)[:,None]
            # The refiner receives camera/views only, never a defects field.
            camera_group={"camera":group["camera"],"views":group["views"]}
            mask,refined=FAST.refine_with_raw_local(record["_raw_native_z"],camera_group,objects,grid,support,profile,diameters)
        else:mask=np.zeros(grid.size[::-1],bool);refined=[]
        spheres=[{**item,"shape":"sphere","rotation_deg":[0,0,0]} for item in refined]
        if analytic:views=[projected_truth(spheres,group["camera"],view) for view in group["views"]]
        else:views=[COMMON.semantic_instances(project_sparse_mask(mask,grid,group["camera"],view)) for view in group["views"]]
        if analytic:mask=FAST.rasterize_spheres(grid,spheres)
        predictions[identifier]=views;volume_masks[identifier]=(mask,grid);all_objects[identifier]=refined
        print("SEG-proposal raw refinement",seed_threshold,profile["raw_peak_fraction"],identifier,len(seeds),"->",len(refined),flush=True)
    metadata=dict(representation="seg_proposal_native_z_ancillary_spheres",seed_grid_size=list(next(iter(scores.values()))[2].size),
                  seed_threshold=seed_threshold,presence_threshold=presence_threshold,raw_profile=profile,
                  instance_policy="preserved analytic fitted spheres" if analytic else "8-connected projected semantic union",
                  output_projection="analytic sphere extent; may extend beyond seed full-view support" if analytic else "exact supported voxel-cell union")
    result=assess(records,lambda record,index:predictions[record["group"]["volume_id"]][index],metadata,volume_masks)
    result["predicted_fitted_spheres"]=all_objects
    result["proposal_source"]="SEG probability components and SEG-only volume gate; no raw whole-volume detector"
    return result


def nonoverlap_spheres(objects):
    """TRAIN-supported nonoverlap, without using the observed minimum gap."""
    retained=[]
    for item in sorted(objects,key=lambda value:-value["raw_peak_mean_z"]):
        if any(np.linalg.norm(np.asarray(item["center_mm"])-other["center_mm"])
               <(item["diameter_mm"]+other["diameter_mm"])/2 for other in retained):continue
        retained.append(item)
    return retained


def raw_nonoverlap_candidate(records,scores,source_result,analytic):
    predictions={};volume_masks={};all_objects={}
    for record in records:
        group=record["group"];identifier=group["volume_id"]
        _,coverage,grid=scores[identifier];support=coverage>=len(group["views"])
        selected=nonoverlap_spheres(source_result["predicted_fitted_spheres"][identifier])
        spheres=[{**item,"shape":"sphere","rotation_deg":[0,0,0]} for item in selected]
        mask=FAST.rasterize_spheres(grid,spheres)
        if analytic:views=[projected_truth(spheres,group["camera"],view) for view in group["views"]]
        else:
            mask&=support
            views=[COMMON.semantic_instances(project_sparse_mask(mask,grid,group["camera"],view)) for view in group["views"]]
        predictions[identifier]=views;volume_masks[identifier]=(mask,grid);all_objects[identifier]=selected
    source_profile={key:value for key,value in source_result["candidate"].items() if key not in ("instance_policy","output_projection")}
    metadata=dict(representation="seg_proposal_raw_local_nonoverlap_spheres",source_raw_profile=source_profile,
                  nms_geometry_prior="TRAIN sphere nonoverlap: center_distance >=radius1+radius2; no extra gap",
                  instance_policy="preserved analytic fitted spheres" if analytic else "8-connected projected semantic union",
                  output_projection="analytic sphere extent" if analytic else "exact supported voxel-cell union")
    result=assess(records,lambda record,index:predictions[record["group"]["volume_id"]][index],metadata,volume_masks)
    result["predicted_fitted_spheres"]=all_objects
    return result


def choose_primary(results):
    eligible=[]
    for result in results:
        candidate=result["candidate"]
        size=(candidate.get("grid_size_xyz") or candidate.get("seed_grid_size")
              or candidate.get("source_raw_profile",{}).get("seed_grid_size"))
        if (result["volume_presence"]["balanced_accuracy"]>=.8
                and candidate.get("instance_policy")=="8-connected projected semantic union" and size==[160]*3):
            eligible.append(result)
    return max(eligible,key=lambda result:(result["strict_contour_iou07"]["f1"],result["native_union_pixels"]["dice"],
                                          result["volume_presence"]["balanced_accuracy"])) if eligible else None


def publish(output,results,provenance):
    selected=choose_primary(results)
    eligible=[result for result in results if result["volume_presence"]["balanced_accuracy"]>=.8]
    additional=max(eligible,key=lambda result:result["strict_contour_iou07"]["f1"]) if eligible else None
    report={**provenance,"status":"validation_only_complete","updated_at":datetime.now(timezone.utc).isoformat(),
            "selection_rule":"primary: exact160-grid voxel semantic union, 8-connected objects, presence BA>=.8; maximize unchanged strict contour IoU>=.7 F1; native union Dice then BA tie-break",
            "selected_candidate":selected["candidate"] if selected else None,
            "selected_metrics":{key:value for key,value in selected.items() if key not in ("candidate","volumes")} if selected else None,
            "best_additional_profile":additional["candidate"] if additional else None,
            "additional_profile_is_not_primary":True,"candidate_count":len(results),"results":results}
    write_json(output/"study.json",report)
    print("SELECTED",report["selected_candidate"],
          "F1",selected["strict_contour_iou07"]["f1"] if selected else None,flush=True)


def prepare_review(records,protocol,prior,provenance,study_paths,output,fusion_cache,baseline,predictions_path):
    """Export the reviewable VAL result; never freeze or open TEST inputs."""
    sources=[(path,read_json(path)) for path in study_paths]
    results=[]
    for path,study in sources:
        if study["validation_probabilities_sha256"]!=provenance["validation_probabilities_sha256"]:
            raise ValueError("Review studies use different validation probabilities")
        results.extend(study["results"])
    selected=choose_primary(results)
    if selected is None or selected["candidate"]["representation"]!="seg_proposal_raw_local_nonoverlap_spheres":
        raise ValueError("Review exporter requires the selected SEG/raw-local/nonoverlap profile")
    source_path=next(path for path,study in sources if any(item is selected for item in study["results"]))
    scores=load_or_fuse(records,160,fusion_cache,baseline)
    original_gt_hashes={record["group"]["defects_path"]:sha256(record["group"]["defects_path"]) for record in records}
    objects=selected["predicted_fitted_spheres"];object_rows=[];pixel_rows=[];bbox_rows=[];physical=[];groups=[]
    for record in records:
        group=record["group"];identifier=group["volume_id"]
        _,coverage,grid=scores[identifier]
        mask=FAST.rasterize_spheres(grid,objects[identifier])&(coverage>=len(group["views"]))
        part=output/"validation_exports"/identifier;part.mkdir(parents=True,exist_ok=True)
        np.savez_compressed(part/"mask3d.npz",mask=mask)
        write_json(part/"grid.json",grid.metadata())
        write_json(part/"fitted_objects.json",objects[identifier])
        predictions=[];truths=[];rows=[]
        for index,view in enumerate(group["views"]):
            projection=project_sparse_mask(mask,grid,group["camera"],view)
            instances=COMMON.semantic_instances(projection)
            truth=record["truth_views"][index]
            # Independently use the original full-mask matcher, not the
            # optimized bincount helper used in candidate enumeration.
            metric=evaluate_instances(truth,instances,.7)
            bbox=COMMON.evaluate_bounding_boxes(truth,instances,.5)
            pixels=COMMON.pixel_counts(COMMON.union(truth,(256,256)),projection)
            object_rows.append(metric);bbox_rows.append(bbox);pixel_rows.append(pixels)
            rows.append(dict(view_index=view["view_index"],strict_contour_iou07=metric,native_union_pixels=pixels))
            predictions.append(projection);truths.append(COMMON.union(truth,(256,256)))
        np.savez_compressed(part/"native_projections.npz",prediction=np.asarray(predictions),truth=np.asarray(truths),
                            view_indices=np.asarray([view["view_index"] for view in group["views"]]))
        current=FAST.physical_hits(group,mask,grid,objects[identifier]);physical.extend(current)
        groups.append(dict(volume_id=identifier,photons=group["photons"],views=rows,
                           mask3d=str(part/"mask3d.npz"),grid=str(part/"grid.json"),
                           native_projections=str(part/"native_projections.npz"),physical_defects=current))
        print("Review VAL export",identifier,flush=True)
    strict=aggregate_evaluations(object_rows);pixels=COMMON.sum_pixels(pixel_rows)
    for key in ("tp","fp","fn","presence_tp","presence_tn","presence_fp","presence_fn","image_count","truth_instances","predicted_instances"):
        if strict[key]!=selected["strict_contour_iou07"][key]:raise ValueError("Original-matcher reproduction changed strict counts")
    for key in ("tp","fp","fn","tn"):
        if pixels[key]!=selected["native_union_pixels"][key]:raise ValueError("Export reproduction changed native pixel counts")
    if len(physical)!=selected["physical_defects"] or sum(row["voxel_hit"] for row in physical)!=selected["physical_defect_hits"]:
        raise ValueError("Independent compact nominal GT reproduction changed physical hits")
    if any(sha256(path)!=digest for path,digest in original_gt_hashes.items()):raise ValueError("Original validation GT files changed")
    prediction_manifest=read_json(predictions_path)
    artifact_paths=[Path(predictions_path),Path(prediction_manifest["probabilities"]),Path(prediction_manifest["checkpoint"]),
                    Path(prediction_manifest["checkpoint"]).parent/"configuration.json",Path(__file__),
                    ROOT/"Tools/develop-method1-localization.py",ROOT/"Implement/multiview_rcnn/sparse_projection.py",
                    ROOT/"Implement/segmentation/fusion.py",ROOT/"Implement/multiview_rcnn/geometry.py",
                    ROOT/"Tests/test_method2_localization.py"]
    reference_path=ROOT/"Data/output/development_20261112/normal_reference/reference.json"
    audit_path=ROOT/"Data/output/development_20261112/raw_multiview_signal_audit.json"
    artifact_paths.extend([reference_path,audit_path,*[Path(path) for path in study_paths]])
    repeated=[]
    for _,study in sources:
        pairs={}
        for result in study["results"]:
            candidate=result["candidate"]
            if candidate["representation"]!="seg_proposal_native_z_ancillary_spheres":continue
            identity=json.dumps({key:value for key,value in candidate.items() if key not in ("instance_policy","output_projection")},sort_keys=True)
            encoded=json.dumps(result["predicted_fitted_spheres"],sort_keys=True,allow_nan=False).encode("utf-8")
            pairs.setdefault(identity,[]).append(hashlib.sha256(encoded).hexdigest())
        repeated.extend(dict(profile=json.loads(identity),prediction_object_sha256=digests[0],independent_repetitions=len(digests),
                             bit_identical=all(value==digests[0] for value in digests)) for identity,digests in pairs.items())
    if any(not row["bit_identical"] for row in repeated):raise ValueError("Raw-local repeated predictions are not reproducible")
    tradeoffs=[dict(candidate=result["candidate"],strict_contour_iou07=result["strict_contour_iou07"],
                    native_union_pixels=result["native_union_pixels"],same_grid_voxel_pixels=result.get("same_grid_voxel_pixels"),
                    volume_presence=result["volume_presence"],physical_hits_by_nominal_diameter_mm=result.get("physical_hits_by_nominal_diameter_mm"),
                    physical_defects=result.get("physical_defects"),physical_defect_hits=result.get("physical_defect_hits"))
               for result in results if result["candidate"].get("instance_policy")=="8-connected projected semantic union"]
    review={**provenance,"status":"ready_for_parent_review_not_frozen","selected_source_study":str(source_path.resolve()),
            "selected_candidate":selected["candidate"],"primary_metric":"original strict contour IoU>=.7, 8-connected exact160-grid voxel semantic projections",
            "validation_metrics":{key:value for key,value in selected.items() if key not in ("candidate","volumes","predicted_fitted_spheres")},
            "independent_original_matcher_reproduction":dict(passed=True,strict_contour_iou07=strict,native_union_pixels=pixels,
                                                              additional_bbox_iou05=aggregate_evaluations(bbox_rows)),
            "repeated_raw_predictions":repeated,"gt_hashes_unchanged_during_reproduction":original_gt_hashes,
            "source_artifacts_sha256":{str(path.resolve()):sha256(path) for path in artifact_paths},
            "normal_reference":str(reference_path),"train_only_shape_prior":prior,
            "validation_volume_ids":protocol["validation_volume_ids"],"tradeoffs":tradeoffs,"groups":groups,
            "test_files_opened":False,"test_used_for_current_parameter_selection":False,
            "previous_v1_test_results_seen":True,"unseen_test_claim":False,"frozen_v1_modified":False}
    write_json(output/"review_candidate.json",review)
    print("FROZEN-READY REVIEW",output/"review_candidate.json","F1",strict["f1"],flush=True)
    return review


def main(argv=None):
    base=ROOT/"Data/output/development_20261112"
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol",type=Path,default=base/"protocol.json")
    parser.add_argument("--predictions",type=Path,default=base/"method2/pilot_20/best_validation_predictions.json")
    parser.add_argument("--baseline-cache",type=Path,default=base/"method2/pilot_20/validation_3d")
    parser.add_argument("--output",type=Path,default=base/"method2/posthoc_localization_v2")
    parser.add_argument("--fusion-cache",type=Path,help="Reuse only source-SHA-verified validation fusion arrays")
    parser.add_argument("--stages",nargs="+",choices=("native","grids","shapes","lowgrids","raw-ancillary","raw-nonoverlap","review-export"),default=["native","grids"])
    parser.add_argument("--grids",nargs="+",type=int,default=[80,128,160])
    parser.add_argument("--thresholds",nargs="+",type=float,default=[.8,.85,.9,.918,.95])
    parser.add_argument("--native-thresholds",nargs="+",type=float)
    parser.add_argument("--sphere-seed-thresholds",nargs="+",type=float,default=[.6,.7,.8,.9])
    parser.add_argument("--sphere-fit-thresholds",nargs="+",type=float,default=[0.,.4,.6,.75])
    parser.add_argument("--sphere-grid",type=int,default=80)
    parser.add_argument("--sphere-split-only",action="store_true")
    parser.add_argument("--presence-threshold",type=float,default=.0)
    parser.add_argument("--canonical-grid-projection",action="store_true")
    parser.add_argument("--preserve-3d-only",action="store_true")
    parser.add_argument("--raw-fractions",nargs="+",type=float,default=[.5,.67])
    parser.add_argument("--source-refinement-study",type=Path)
    parser.add_argument("--review-studies",nargs="+",type=Path)
    parser.add_argument("--cpu-threads",type=int,default=4)
    args=parser.parse_args(argv)
    import torch
    torch.set_num_threads(args.cpu_threads)
    output=args.output.resolve();output.mkdir(parents=True,exist_ok=True)
    fusion_cache=args.fusion_cache.resolve() if args.fusion_cache else output/"cache"
    protocol,records,prior,probabilities_path=load_inputs(args.protocol,args.predictions)
    probability_size_audit(records,output)
    provenance=dict(study="method2_posthoc_localization_v2",development_scope="posthoc validation only; v1 TEST was already reported",
                    test_used_for_selection=False,test_files_opened=False,frozen_v1_modified=False,
                    protocol_sha256=sha256(args.protocol),prediction_manifest_sha256=sha256(args.predictions),
                    validation_probabilities_sha256=sha256(probabilities_path),code_sha256=sha256(__file__),
                    validation_volume_ids=protocol["validation_volume_ids"],train_only_shape_prior=prior)
    if "review-export" in args.stages:
        if not args.review_studies:raise ValueError("Review export requires completed validation study paths")
        prepare_review(records,protocol,prior,provenance,args.review_studies,output,fusion_cache,args.baseline_cache,args.predictions)
        return
    prior_report=read_json(output/"study.json") if (output/"study.json").exists() else {}
    for key in ("protocol_sha256","prediction_manifest_sha256","validation_probabilities_sha256"):
        if prior_report and prior_report.get(key)!=provenance[key]:
            raise ValueError("Existing named study uses different frozen validation inputs")
    results=prior_report.get("results",[])
    completed={str(result["candidate"]) for result in results}
    if "native" in args.stages:
        for threshold in (args.native_thresholds or (.3,.5,.7,.8,.9,.95)):
            for area in ((0,12) if args.native_thresholds else (0,4,12)):
                metadata=dict(representation="native_2d_components",probability_threshold=threshold,
                              minimum_component_area_pixels=area,connectivity=8)
                if str(metadata) in completed:continue
                result=native_candidate(records,threshold,area);results.append(result)
                print("Native",threshold,area,"F1",result["strict_contour_iou07"]["f1"],
                      "Dice",result["native_union_pixels"]["dice"],flush=True)
                publish(output,results,provenance)
        scores=load_or_fuse(records,80,fusion_cache,args.baseline_cache)
        gate={record["group"]["volume_id"]:bool(np.max(np.where(scores[record["group"]["volume_id"]][1]>=len(record["group"]["views"]),
             scores[record["group"]["volume_id"]][0],0))>np.float32(.785)) for record in records}
        for threshold in (args.native_thresholds or (.1,.2,.3,.4,.5,.6,.7,.8,.9,.95,.98,.99,.995)):
            for area in (0,12):
                metadata=dict(representation="native_2d_components",probability_threshold=threshold,
                              minimum_component_area_pixels=area,connectivity=8,geometry_presence_gate_threshold=.785)
                if str(metadata) in completed:continue
                result=native_candidate(records,threshold,area,gate,.785);results.append(result)
                print("Native gated",threshold,area,"F1",result["strict_contour_iou07"]["f1"],flush=True)
                publish(output,results,provenance)
        del scores
    if "grids" in args.stages:
        for grid_size in args.grids:
            scores=load_or_fuse(records,grid_size,fusion_cache,args.baseline_cache)
            for threshold in args.thresholds:
                for separate in ((True,) if args.preserve_3d_only else (False,True)):
                    metadata=dict(representation="exact_sparse_voxel_cells",grid_size_xyz=[grid_size]*3,localization_threshold=threshold,
                                  presence_threshold=args.presence_threshold,minimum_coverage_fraction=1.,
                                  instance_policy="preserved 3D components" if separate else "8-connected projected semantic union")
                    if args.canonical_grid_projection:metadata["grid_coordinate_arithmetic"]="original unreindexed grid"
                    if str(metadata) in completed:continue
                    result=voxel_candidate(records,scores,threshold,presence_threshold=args.presence_threshold,
                                           separate_3d=separate,canonical=args.canonical_grid_projection);results.append(result)
                    print("Grid",grid_size,threshold,separate,"F1",result["strict_contour_iou07"]["f1"],
                          "Dice",result["native_union_pixels"]["dice"],flush=True)
                    publish(output,results,provenance)
    if "raw-ancillary" in args.stages:
        from multiview_rcnn.reference import NormalReference
        reference_path=args.protocol.resolve().parent/"normal_reference/reference.json"
        audit_path=args.protocol.resolve().parent/"raw_multiview_signal_audit.json"
        reference=NormalReference(reference_path)
        if not set(reference.metadata["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):
            raise ValueError("Ancillary reference includes a non-TRAIN volume")
        audit=read_json(audit_path)["summary"]["mean_z"]
        provenance["ancillary_provenance"]=dict(normal_reference_sha256=sha256(reference_path),
            train_raw_audit_sha256=sha256(audit_path),helper_sha256=sha256(ROOT/"Tools/develop-method1-localization.py"),
            proposal_source="SEG probability components plus SEG-only presence gate; raw normal-z is local ancillary refinement only")
        scores=load_or_fuse(records,args.sphere_grid,fusion_cache,args.baseline_cache)
        for threshold in args.sphere_seed_thresholds:
            for fraction in args.raw_fractions:
                profile=dict(local_radius_mm=5.,maximum_center_shift_mm=2.,raw_sigma_mm=.335,
                             minimum_peak_mean_z=audit["normal_worst_maximum"],normal_mean_z_q999=audit["normal_median_q999"],
                             raw_peak_fraction=fraction,raw_center="centroid")
                for analytic in (False,True):
                    metadata=dict(representation="seg_proposal_native_z_ancillary_spheres",seed_grid_size=[args.sphere_grid]*3,
                                  seed_threshold=threshold,presence_threshold=args.presence_threshold,raw_profile=profile,
                                  instance_policy="preserved analytic fitted spheres" if analytic else "8-connected projected semantic union",
                                  output_projection="analytic sphere extent; may extend beyond seed full-view support" if analytic else "exact supported voxel-cell union")
                    if str(metadata) in completed:continue
                    result=raw_ancillary_candidate(records,scores,prior["sphere_diameters_mm"],threshold,profile,reference,
                                                  args.presence_threshold,analytic);results.append(result)
                    print("RAW ANCILLARY",threshold,fraction,analytic,"F1",result["strict_contour_iou07"]["f1"],flush=True)
                    publish(output,results,provenance)
        del scores
    if "raw-nonoverlap" in args.stages:
        if args.source_refinement_study is None or prior["training_overlapping_sphere_pairs"]:
            raise ValueError("Raw nonoverlap stage requires a source study and TRAIN-supported nonoverlap")
        source_study=read_json(args.source_refinement_study)
        if source_study["validation_probabilities_sha256"]!=provenance["validation_probabilities_sha256"]:
            raise ValueError("Refined object source belongs to different SEG probabilities")
        provenance["source_refinement_study_sha256"]=sha256(args.source_refinement_study)
        provenance["source_refinement_study"]=str(args.source_refinement_study.resolve())
        provenance["ancillary_provenance"]=source_study.get("ancillary_provenance")
        scores=load_or_fuse(records,args.sphere_grid,fusion_cache,args.baseline_cache)
        seen=set()
        for source_result in source_study["results"]:
            if source_result["candidate"]["representation"]!="seg_proposal_native_z_ancillary_spheres":continue
            source_profile={key:value for key,value in source_result["candidate"].items() if key not in ("instance_policy","output_projection")}
            identity=str(source_profile)
            if identity in seen:continue
            seen.add(identity)
            for analytic in (False,True):
                metadata=dict(representation="seg_proposal_raw_local_nonoverlap_spheres",source_raw_profile=source_profile,
                              nms_geometry_prior="TRAIN sphere nonoverlap: center_distance >=radius1+radius2; no extra gap",
                              instance_policy="preserved analytic fitted spheres" if analytic else "8-connected projected semantic union",
                              output_projection="analytic sphere extent" if analytic else "exact supported voxel-cell union")
                if str(metadata) in completed:continue
                result=raw_nonoverlap_candidate(records,scores,source_result,analytic);results.append(result)
                print("RAW NONOVERLAP",source_profile["seed_threshold"],source_profile["raw_profile"]["raw_peak_fraction"],analytic,
                      "F1",result["strict_contour_iou07"]["f1"],flush=True)
                publish(output,results,provenance)
    if "lowgrids" in args.stages:
        scores=load_or_fuse(records,80,fusion_cache,args.baseline_cache)
        for threshold in (.1,.2,.3,.4,.5,.6,.7):
            metadata=dict(representation="exact_sparse_voxel_cells",grid_size_xyz=[80]*3,localization_threshold=threshold,
                          presence_threshold=.785,minimum_coverage_fraction=1.,instance_policy="preserved 3D components")
            if str(metadata) in completed:continue
            result=voxel_candidate(records,scores,threshold,presence_threshold=.785,separate_3d=True);results.append(result)
            print("Low grid80",threshold,"F1",result["strict_contour_iou07"]["f1"],
                  "Dice",result["native_union_pixels"]["dice"],flush=True)
            publish(output,results,provenance)
    if "shapes" in args.stages:
        if prior["training_shapes"]!=["sphere"] or not prior["sphere_diameters_mm"]:
            raise ValueError("Analytic sphere candidate requires an explicit TRAIN-only spherical prior")
        scores=load_or_fuse(records,args.sphere_grid,fusion_cache,args.baseline_cache)
        for threshold in args.sphere_seed_thresholds:
            for split in ((True,) if args.sphere_split_only else (False,True)):
                cache_path=output/"cache"/f"sphere_fits_v2_grid_{args.sphere_grid}_threshold_{threshold}_split_{split}_gate_{args.presence_threshold}.json"
                if cache_path.exists():fitted=read_json(cache_path)
                else:
                    fitted={}
                    for record in records:
                        group=record["group"];score,coverage,grid=scores[group["volume_id"]]
                        accepted=bool(np.max(np.where(coverage>=len(group["views"]),score,0))>np.float32(args.presence_threshold))
                        seeds=sphere_seeds(score,coverage,grid,threshold,len(group["views"]),split) if accepted else []
                        began=time.perf_counter()
                        fitted[group["volume_id"]]=[fit_sphere(record,seed,prior["sphere_diameters_mm"],True) for seed in seeds]
                        print("Sphere fits",threshold,split,group["volume_id"],len(seeds),f"{time.perf_counter()-began:.2f}s",flush=True)
                    write_json(cache_path,fitted)
                for fit_threshold in args.sphere_fit_thresholds:
                    metadata=dict(representation="train_prior_analytic_spheres",seed_grid_size=args.sphere_grid,seed_threshold=threshold,
                                  split_distance_peaks=split,refine_center=True,minimum_fit_soft_dice=fit_threshold,
                                  presence_threshold=args.presence_threshold,
                                  instance_policy="preserved fitted 3D spheres")
                    if str(metadata) in completed:continue
                    result=sphere_candidate(records,fitted,threshold,split,True,fit_threshold,grid_size=args.sphere_grid,
                                            presence_threshold=args.presence_threshold);results.append(result)
                    print("Spheres",threshold,split,fit_threshold,"F1",result["strict_contour_iou07"]["f1"],
                          "Dice",result["native_union_pixels"]["dice"],flush=True)
                    publish(output,results,provenance)
    publish(output,results,provenance)


if __name__=="__main__":main()
