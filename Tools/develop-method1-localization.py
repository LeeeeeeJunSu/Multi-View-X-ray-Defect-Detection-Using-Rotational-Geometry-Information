"""Posthoc Method1 object-localization development on VALIDATION only.

Previously reported TEST cases have been seen. This named development experiment
does not refreeze, evaluate TEST, or modify the accepted v1 model/selection.
"""
import argparse
import importlib.metadata
import importlib.util
from pathlib import Path
import sys
import time
import numpy as np
from scipy import ndimage
from PIL import Image
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.geometry import Grid,projected_truth,source_grid,sampling_grids
from multiview_rcnn.sparse_projection import project_sparse_mask
from multiview_rcnn.evaluation import aggregate_evaluations,evaluate_boxes2d,boxes_from_masks
from segmentation.data import load_development_groups
from segmentation.evaluation import sha256
from multiview_rcnn.reference import NormalReference
from multiview_rcnn.signals import raw_view_statistics

spec=importlib.util.spec_from_file_location("anc_v1",ROOT/"Tools/develop-method1.py")
anc=importlib.util.module_from_spec(spec);spec.loader.exec_module(anc)


def metric_counts(tp,fp,fn,tn):
    return {"tp":int(tp),"fp":int(fp),"fn":int(fn),"tn":int(tn),
        "precision":float(tp/(tp+fp)) if tp+fp else 0.,"recall":float(tp/(tp+fn)) if tp+fn else 0.,
        "dice":float(2*tp/(2*tp+fp+fn)) if 2*tp+fp+fn else 0.,
        "iou":float(tp/(tp+fp+fn)) if tp+fp+fn else 0.}


def semantic_metrics(truth_masks,prediction):
    """Exact 8-connected semantic objects and descending-IoU>=.7 matching."""
    prediction=np.asarray(prediction,dtype=bool)
    visible=[(index,np.asarray(mask,dtype=bool)) for index,mask in enumerate(truth_masks) if np.asarray(mask).any()]
    truth=[item[1] for item in visible]
    labels,count=ndimage.label(prediction,structure=np.ones((3,3),np.uint8))
    sizes=np.bincount(labels.ravel(),minlength=count+1)[1:]
    truth_union=np.any(truth,axis=0) if truth else np.zeros_like(prediction)
    candidates=[]
    for truth_index,mask in enumerate(truth):
        intersection=np.bincount(labels[mask],minlength=count+1)[1:]
        overlap=intersection/(int(mask.sum())+sizes-intersection)
        candidates.extend((float(overlap[index]),truth_index,int(index)) for index in np.flatnonzero(overlap>=.7))
    candidates.sort(key=lambda value:(-value[0],value[1],value[2]))
    used_truth=set();used_prediction=set();matches=[]
    for overlap,left,right in candidates:
        if left in used_truth or right in used_prediction:continue
        used_truth.add(left);used_prediction.add(right);matches.append((left,right,overlap))
    strict={"tp":len(matches),"fp":count-len(matches),"fn":len(truth)-len(matches),
        "presence_tp":int(bool(truth) and count>0),"presence_tn":int(not truth and count==0),
        "presence_fp":int(not truth and count>0),"presence_fn":int(bool(truth) and count==0),
        "image_count":1,"truth_instances":len(truth),"predicted_instances":count,
        "matches":[{"truth_index":visible[left][0],"predicted_index":right,"iou":overlap} for left,right,overlap in matches]}
    predicted_boxes=np.asarray([[part[1].start,part[0].start,part[1].stop,part[0].stop]
        for part in ndimage.find_objects(labels)],dtype=float).reshape(-1,4)
    bbox=evaluate_boxes2d(boxes_from_masks(truth),predicted_boxes,.5)
    tp=int(np.count_nonzero(truth_union&prediction));fp=int(prediction.sum())-tp
    fn=int(truth_union.sum())-tp;tn=prediction.size-tp-fp-fn
    return {"strict_contour_iou07":strict,"additional_bbox_iou05":bbox,
            "pixels":metric_counts(tp,fp,fn,tn),"predicted_component_areas":sizes.tolist()}


def aggregate(rows,presence):
    pixel=np.sum([[r["pixels"][key] for key in ("tp","fp","fn","tn")] for r in rows],axis=0)
    tp,fp,fn,tn=(int(v) for v in presence)
    return {"strict_contour_iou07":aggregate_evaluations(r["strict_contour_iou07"] for r in rows),
        "additional_bbox_iou05":aggregate_evaluations(r["additional_bbox_iou05"] for r in rows),
        "native_union_pixels":metric_counts(*pixel),
        "volume_presence":{**metric_counts(tp,fp,fn,tn),"balanced_accuracy":.5*(tp/(tp+fn)+tn/(tn+fp))}}


def validate_mask(group,mask,grid):
    rows=[]
    for view in group["views"]:
        truth=projected_truth(group["defects"],group["camera"],view)
        projected=project_sparse_mask(mask,grid,group["camera"],view)
        row=semantic_metrics(truth,projected)
        row.update(volume_id=group["volume_id"],view_index=view["view_index"])
        rows.append(row)
    return rows


def component_audit(mask,score,grid,defects):
    labels,count=ndimage.label(mask,structure=np.ones((3,3,3),np.uint8))
    sizes=np.bincount(labels.ravel(),minlength=count+1)[1:]
    centers=ndimage.center_of_mass(score,labels,range(1,count+1)) if count else []
    voxel_volume=float(np.prod(grid.spacing));rows=[]
    gt_centers=np.asarray([d["center_mm"] for d in defects],dtype=float).reshape(-1,3)
    for index in np.argsort(sizes)[::-1][:200]:
        center=np.asarray(centers[index])[::-1]*grid.spacing+grid.origin
        nearest=float(np.linalg.norm(gt_centers-center,axis=1).min()) if len(gt_centers) else None
        rows.append({"label":int(index+1),"voxels":int(sizes[index]),"volume_mm3":float(sizes[index]*voxel_volume),
            "equivalent_diameter_mm":float((6*sizes[index]*voxel_volume/np.pi)**(1/3)),
            "score_weighted_center_mm":center.tolist(),"nearest_val_gt_center_mm_diagnostic_only":nearest})
    return {"component_count":int(count),"positive_voxels":int(mask.sum()),
        "size_voxels_quantiles":np.quantile(sizes,[0,.25,.5,.75,.9,.95,.99,1]).tolist() if count else [],
        "counts_by_min_voxels":{str(n):int((sizes>=n).sum()) for n in (1,3,10,30,60,100,300,1000)},
        "largest_components":rows}


def prepare(args):
    output=Path(args.output).resolve();output.mkdir(parents=True,exist_ok=True)
    selection_path=Path(args.selection).resolve();selection=read_json(selection_path);selection_sha=sha256(selection_path)
    if selection.get("status")!="frozen_before_test" or selection.get("test_used_for_selection") is not False:
        raise ValueError("An immutable accepted Method1 selection is required")
    if sha256(selection["protocol"])!=selection["protocol_sha256"] or sha256(Path(selection["source_run"])/"dataset.json")!=selection["source_dataset_sha256"]:
        raise ValueError("Frozen source/protocol hashes changed")
    protocol,groups,_=load_development_groups(selection["protocol"])
    if any(g["split"]=="test" for g in groups):raise ValueError("TEST cannot enter object development")
    train=[g for g in groups if g["split"]=="train"]
    validation=[g for g in groups if g["split"]=="validation"]
    diameters=[float(d["diameter_mm"]) for g in train for d in g["defects"] if d["shape"]=="sphere"]
    if not diameters or any(d["shape"]!="sphere" for g in train for d in g["defects"]):
        raise ValueError("This named experiment requires TRAIN nominal spherical defects")
    priors={str(value):diameters.count(value) for value in sorted(set(diameters))}
    source=read_json(Path(selection["source_run"])/"dataset.json")
    entries={e["volume_id"]:e for e in source["groups"]}
    references=[]
    for key in ("mean","std","upper"):
        item=selection["templates"][key]
        if sha256(item["path"])!=item["sha256"]:raise ValueError("Frozen template hash changed")
        references.append(np.load(item["path"]))
    mean,std,upper=references;deviation=np.maximum(std,selection["std_floor"])
    rows=[];presence=np.zeros(4,np.int64);audit=[];cache=[]
    for index,group in enumerate(validation,1):
        began=time.perf_counter();identifier=group["volume_id"];entry=entries[identifier]
        metadata=read_json(entry["normalized_volume_metadata"]);grid=source_grid(metadata)
        shape=grid.size[::-1]
        raw=np.fromfile(entry["normalized_volume"],dtype="<f4").reshape(shape)
        coverage=np.fromfile(entry["normalization_coverage"],dtype="<f4").reshape(shape)
        support=coverage>=float(coverage.max())*.999
        score=anc.transform(raw,mean,deviation,upper,support,selection["kind"])
        bins=selection["histogram_bins"]
        histogram=np.bincount(np.minimum((score*(bins-1)).astype(np.int32),bins-1).ravel(),minlength=bins)
        feature=selection["selected"]["presence_feature"]
        value=float(score.max()) if feature=="maximum" else anc.top_mean(histogram,int(feature[3:feature.index("_")]))
        accepted=bool(value>np.float32(selection["selected"]["presence_threshold"]))
        mask=(score>np.float32(selection["selected"]["localization_threshold"]))&accepted
        part=output/identifier;part.mkdir(exist_ok=True)
        # Only accepted volumes need continuous-score caches for object fits.
        if accepted:np.save(part/"score.npy",score)
        write_json(part/"grid.json",metadata)
        current=validate_mask(group,mask,grid);rows.extend(current)
        actual=bool(group["defects"]);predicted=bool(mask.any())
        presence+=np.array([actual and predicted,not actual and predicted,actual and not predicted,not actual and not predicted],np.int64)
        components=component_audit(mask,score,grid,group["defects"])
        audit.append({"volume_id":identifier,"has_defect":actual,"presence_gate_accepted":accepted,**components})
        cache.append({"volume_id":identifier,"photons":group["photons"],"accepted":accepted,"presence_feature_value":value,
            "score":str(part/"score.npy") if accepted else None,"grid":str(part/"grid.json"),
            "source_cam":entry["normalized_volume"],"source_cam_sha256":sha256(entry["normalized_volume"])})
        print(f"M1 VAL audit {index}/{len(validation)} {identifier}: components={components['component_count']} voxels={int(mask.sum())} {time.perf_counter()-began:.1f}s",flush=True)
    if sha256(selection_path)!=selection_sha:raise ValueError("Accepted v1 selection changed")
    report={"status":"validation_only_prepared","experiment":"method1_localization_v2_posthoc",
        "posthoc_development_after_previous_test_results_seen":True,"test_used_for_current_selection":False,
        "test_scores_images_or_annotations_opened":False,"selection":str(selection_path),"selection_sha256":selection_sha,
        "protocol":selection["protocol"],"protocol_sha256":selection["protocol_sha256"],
        "train_spherical_diameter_prior_mm":priors,"train_volume_ids":protocol["train_volume_ids"],
        "validation_volume_ids":protocol["validation_volume_ids"],"baseline":aggregate(rows,presence),
        "component_audit":audit,"cache":cache,"baseline_views":rows}
    write_json(output/"audit.json",report)
    print({"audit":str(output/"audit.json"),"baseline":report["baseline"]},flush=True)
    return output/"audit.json"


def rasterize_spheres(grid,objects):
    mask=np.zeros(grid.size[::-1],dtype=bool)
    for item in objects:
        center=np.asarray(item["center_mm"],dtype=float);radius=float(item["diameter_mm"])/2
        low=np.maximum(0,np.ceil((center-radius-grid.origin)/grid.spacing).astype(int))
        high=np.minimum(grid.size,np.floor((center+radius-grid.origin)/grid.spacing).astype(int)+1)
        if np.any(high<=low):continue
        z,y,x=np.meshgrid(np.arange(low[2],high[2]),np.arange(low[1],high[1]),np.arange(low[0],high[0]),indexing="ij")
        inside=((x*grid.spacing[0]+grid.origin[0]-center[0])**2+
                (y*grid.spacing[1]+grid.origin[1]-center[1])**2+
                (z*grid.spacing[2]+grid.origin[2]-center[2])**2)<=radius**2
        mask[low[2]:high[2],low[1]:high[1],low[0]:high[0]]|=inside
    return mask


def candidate_mask(score,grid,support,profile,diameter_prior):
    """Predicted-score/geometry-only postprocessing; no targets are accepted."""
    if score.shape!=grid.size[::-1] or support.shape!=score.shape:
        raise ValueError("Candidate score/support geometry differs")
    sigma=float(profile.get("sigma_mm",0))
    field=ndimage.gaussian_filter(score,sigma=sigma/grid.spacing[::-1],mode="constant") if sigma else score
    binary=(field>np.float32(profile["threshold"]))&support
    labels,count=ndimage.label(binary,structure=np.ones((3,3,3),np.uint8))
    sizes=np.bincount(labels.ravel(),minlength=count+1)
    minimum=max(1,int(np.ceil(profile["minimum_volume_mm3"]/np.prod(grid.spacing))))
    selected=np.flatnonzero(sizes>=minimum);selected=selected[selected>0]
    retained=np.zeros(count+1,bool);retained[selected]=True
    if profile["shape"]=="components":
        return retained[labels],[]
    if profile["shape"]!="spheres":raise ValueError("Unknown predicted shape model")
    slices=ndimage.find_objects(labels);objects=[]
    priors=np.asarray(diameter_prior,dtype=float)
    for label in selected:
        part=slices[label-1]
        points=np.argwhere(labels[part]==label)
        offset=np.asarray([s.start for s in part]);points=points+offset
        values=field[tuple(points.T)]
        if profile.get("center","excess")=="excess":
            weights=np.maximum(values-profile["threshold"],1e-6)
        else:weights=np.ones(len(points))
        center=(np.average(points,axis=0,weights=weights)[::-1]*grid.spacing+grid.origin)
        equivalent=(6*len(points)*np.prod(grid.spacing)/np.pi)**(1/3)
        diameter=float(priors[np.argmin(abs(priors-equivalent*profile.get("diameter_scale",1.)))])
        objects.append({"center_mm":center.tolist(),"diameter_mm":diameter,"source_component_voxels":len(points),
                        "equivalent_diameter_mm":float(equivalent)})
    return rasterize_spheres(grid,objects)&support,objects


def candidate_profiles(selection,prior):
    threshold=selection["selected"]["localization_threshold"]
    smallest_volume=np.pi/6*min(prior)**3
    profiles={"baseline_v1":{"shape":"components","sigma_mm":0.,"threshold":threshold,"minimum_volume_mm3":0.}}
    for fraction in (.25,.5,1.,2.):
        profiles[f"prune_sphere_volume_{fraction}"]={"shape":"components","sigma_mm":0.,"threshold":threshold,
            "minimum_volume_mm3":smallest_volume*fraction}
    for sigma,lower in ((.335,.8),(.335,.87),(.67,.75),(.67,.85)):
        profiles[f"smooth_{sigma}_threshold_{lower}"]={"shape":"components","sigma_mm":sigma,
            "threshold":lower,"minimum_volume_mm3":smallest_volume*.5}
    for center in ("binary","excess"):
        for scale in (.8,1.):
            profiles[f"spheres_{center}_diameter_scale_{scale}"]={"shape":"spheres","sigma_mm":0.,
                "threshold":threshold,"minimum_volume_mm3":smallest_volume*.5,"center":center,"diameter_scale":scale}
    return profiles


def refine_with_raw_local(images,group,objects,output_grid,support,profile,diameter_prior):
    """Refine existing CAM proposals using image-only local normal-z geometry.

    Every local box is centered on a predicted CAM component. No full-volume
    raw detector is substituted, and no nominal GT location defines an ROI.
    """
    images=torch.as_tensor(np.asarray(images,dtype=np.float32))
    if images.ndim!=4 or images.shape[:2]!=(len(group["views"]),1):
        raise ValueError("Native standardized detector images must be Vx1xHxW")
    priors=np.asarray(diameter_prior,dtype=float);refined=[]
    spacing=float(min(output_grid.spacing));radius=float(profile["local_radius_mm"])
    cells=2*int(np.ceil(radius/spacing))+1
    for proposal in objects:
        original=np.asarray(proposal["center_mm"],dtype=float)
        local=Grid((cells,)*3,np.full(3,spacing),original-(cells//2)*spacing)
        samples,valid=sampling_grids(group,local)
        with torch.no_grad():
            stats,coverage=raw_view_statistics(images,torch.from_numpy(samples),torch.from_numpy(valid).bool())
        field=stats[0,0].numpy();coverage=coverage.numpy()
        field=ndimage.gaussian_filter(field,sigma=profile["raw_sigma_mm"]/spacing,mode="nearest")
        points=local.points();distance=np.sum((points-original)**2,axis=-1)
        search=(distance<=profile["maximum_center_shift_mm"]**2)&(coverage==len(group["views"]))
        if not search.any():continue
        seed=np.unravel_index(np.argmax(np.where(search,field,-np.inf)),field.shape)
        peak=float(field[seed])
        if peak<profile["minimum_peak_mean_z"]:continue
        level=max(profile["normal_mean_z_q999"],profile["raw_peak_fraction"]*peak)
        labels,_=ndimage.label((field>level)&(coverage==len(group["views"])),structure=np.ones((3,3,3),np.uint8))
        label=int(labels[seed])
        if not label:continue
        selected=labels==label
        equivalent=(6*int(selected.sum())*spacing**3/np.pi)**(1/3)
        diameter=float(priors[np.argmin(abs(priors-equivalent))])
        if profile["raw_center"]=="peak":center=points[seed]
        else:center=np.average(points[selected],axis=0,weights=np.maximum(field[selected]-level,1e-6))
        shift=center-original;length=float(np.linalg.norm(shift));maximum=profile["maximum_center_shift_mm"]
        if length>maximum:center=original+shift*maximum/length
        refined.append({"center_mm":center.tolist(),"diameter_mm":diameter,"raw_peak_mean_z":peak,
            "source_cam_center_mm":original.tolist(),"source_component_voxels":proposal["source_component_voxels"],
            "raw_component_equivalent_diameter_mm":float(equivalent),"raw_level":float(level)})
    retained=[]
    for item in sorted(refined,key=lambda r:-r["raw_peak_mean_z"]):
        if any(np.linalg.norm(np.asarray(item["center_mm"])-np.asarray(other["center_mm"]))<min(item["diameter_mm"],other["diameter_mm"])/2 for other in retained):continue
        retained.append(item)
    return rasterize_spheres(output_grid,retained)&support,retained


def raw_profiles(selection,prior,normal_audit):
    smallest_volume=np.pi/6*min(prior)**3
    summary=normal_audit["summary"]["mean_z"]
    profiles={}
    for fraction in (.5,.67):
        for center in ("centroid","peak"):
            profiles[f"cam_local_raw_fraction_{fraction}_{center}"]={"shape":"spheres","sigma_mm":0.,
                "threshold":selection["selected"]["localization_threshold"],"minimum_volume_mm3":smallest_volume*.5,
                "center":"binary","diameter_scale":1.,"raw_peak_fraction":fraction,"raw_center":center,
                "raw_sigma_mm":.335,"maximum_center_shift_mm":2.,"local_radius_mm":max(prior)/2+2.,
                "minimum_peak_mean_z":summary["normal_worst_maximum"],"normal_mean_z_q999":summary["normal_median_q999"],
                "ancillary_source":"native unclipped signed z, TRAIN-normal reference; mean of all valid views in CAM-defined local boxes"}
    return profiles


def size_recall(rows,groups):
    result={}
    for row in rows:
        group=groups[row["volume_id"]]
        view=next(v for v in group["views"] if v["view_index"]==row["view_index"])
        masks=projected_truth(group["defects"],group["camera"],view)
        matched={m["truth_index"] for m in row["strict_contour_iou07"]["matches"]}
        for index,(defect,mask) in enumerate(zip(group["defects"],masks)):
            if not mask.any():continue
            key=str(float(defect["diameter_mm"]));bucket=result.setdefault(key,{"visible_truth_instances":0,"matched_instances":0})
            bucket["visible_truth_instances"]+=1;bucket["matched_instances"]+=index in matched
    for bucket in result.values():bucket["strict_recall"]=bucket["matched_instances"]/bucket["visible_truth_instances"]
    return result


def physical_hits(group,mask,grid,objects):
    matrix=np.diag(grid.spacing);size=np.asarray(grid.size);rows=[]
    centers=np.asarray([item["center_mm"] for item in objects],dtype=float).reshape(-1,3)
    for defect in group["defects"]:
        part=anc.volume_tools.sphere_roi(defect,size,matrix,grid.origin)
        slices,inside=part[0],part[1]
        # sphere_roi returns the calibrated compact ROI; no GT enters prediction.
        hit=bool(np.any(mask[slices]&inside)) if slices is not None else False
        distance=float(np.linalg.norm(centers-np.asarray(defect["center_mm"]),axis=1).min()) if len(centers) else None
        rows.append({"id":defect.get("id"),"diameter_mm":defect["diameter_mm"],"voxel_hit":hit,
            "nearest_fitted_center_distance_mm":distance,
            "fitted_center_within_nominal_radius":distance is not None and distance<=defect["diameter_mm"]/2})
    return rows


def sweep(args):
    output=Path(args.output).resolve();audit=read_json(output/"audit.json")
    selection=read_json(audit["selection"])
    if sha256(audit["selection"])!=audit["selection_sha256"]:raise ValueError("Accepted v1 selection changed")
    protocol,groups,_=load_development_groups(audit["protocol"])
    groups={g["volume_id"]:g for g in groups if g["split"]=="validation"}
    entries={g["volume_id"]:g for g in read_json(Path(selection["source_run"])/"dataset.json")["groups"]}
    prior=sorted(float(value) for value in audit["train_spherical_diameter_prior_mm"])
    use_raw=args.phase=="raw"
    normal_audit_path=Path(audit["protocol"]).parent/"raw_multiview_signal_audit.json"
    reference_path=Path(audit["protocol"]).parent/"normal_reference/reference.json"
    profiles=(raw_profiles(selection,prior,read_json(normal_audit_path)) if use_raw else candidate_profiles(selection,prior))
    reference=NormalReference(reference_path) if use_raw else None
    if reference and not set(reference.metadata["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):
        raise ValueError("Ancillary raw reference contains a non-TRAIN volume")
    if use_raw:torch.set_num_threads(4)
    records=[]
    for cached in audit["cache"]:
        identifier=cached["volume_id"];grid=source_grid(read_json(cached["grid"]))
        score=np.load(cached["score"],mmap_mode="r") if cached["accepted"] else None
        coverage=np.fromfile(entries[identifier]["normalization_coverage"],dtype="<f4").reshape(grid.size[::-1]) if cached["accepted"] else None
        support=coverage>=float(coverage.max())*.999 if coverage is not None else None
        raw_images=None
        if use_raw and cached["accepted"]:
            images=[]
            for view in groups[identifier]["views"]:
                with Image.open(view["image"]) as image:pixels=np.array(image,dtype=np.float32)
                images.append(reference.standardize(pixels,groups[identifier],view))
            raw_images=np.asarray(images,dtype=np.float32)[:,None]
        records.append({"cache":cached,"group":groups[identifier],"grid":grid,"score":score,"support":support,"raw_images":raw_images})
    candidates={}
    for name,profile in profiles.items():
        target=output/"candidates"/(name+".json")
        if target.exists():
            previous=read_json(target)
            if previous.get("profile")!=profile or previous.get("selection_sha256")!=audit["selection_sha256"]:
                raise ValueError("Candidate provenance changed; choose a new named experiment")
            candidates[name]=previous;continue
        began=time.perf_counter();rows=[];presence=np.zeros(4,np.int64);physical=[];predicted_objects={}
        for record in records:
            cached,group,grid=record["cache"],record["group"],record["grid"]
            if cached["accepted"]:
                mask,objects=candidate_mask(record["score"],grid,record["support"],profile,prior)
                if use_raw:mask,objects=refine_with_raw_local(record["raw_images"],group,objects,grid,record["support"],profile,prior)
            else:mask=np.zeros(grid.size[::-1],bool);objects=[]
            rows.extend(validate_mask(group,mask,grid))
            truth=bool(group["defects"]);predicted=bool(mask.any())
            presence+=np.array([truth and predicted,not truth and predicted,truth and not predicted,not truth and not predicted],np.int64)
            hits=physical_hits(group,mask,grid,objects)
            physical.append({"volume_id":group["volume_id"],"defects":hits})
            predicted_objects[group["volume_id"]]=objects
        result={"status":"validation_only_candidate","selection_sha256":audit["selection_sha256"],"profile":profile,
            "posthoc_development_after_previous_test_results_seen":True,"test_used_for_current_selection":False,
            "metrics":aggregate(rows,presence),"strict_recall_by_nominal_diameter_mm":size_recall(rows,groups),
            "physical_hit_count":sum(d["voxel_hit"] for v in physical for d in v["defects"]),
            "nominal_defect_count":sum(len(v["defects"]) for v in physical),
            "physical_defects":physical,"predicted_fitted_spheres":predicted_objects,"views":rows,
            "elapsed_seconds":time.perf_counter()-began}
        if use_raw:result["ancillary_provenance"]={"normal_reference":str(reference_path),"normal_reference_sha256":sha256(reference_path),
            "TRAIN_raw_audit":str(normal_audit_path),"TRAIN_raw_audit_sha256":sha256(normal_audit_path),
            "proposal_source":"accepted Method1 CAM envelope residual components; unchanged v1 volume gate"}
        write_json(target,result);candidates[name]=result
        print(f"M1 VAL candidate {name}: strictF1={result['metrics']['strict_contour_iou07']['f1']:.4f} bboxF1={result['metrics']['additional_bbox_iou05']['f1']:.4f} pixelDice={result['metrics']['native_union_pixels']['dice']:.4f} volumeBA={result['metrics']['volume_presence']['balanced_accuracy']:.2f} {result['elapsed_seconds']:.1f}s",flush=True)
        write_json(output/("raw_progress.json" if use_raw else "sweep_progress.json"),{"status":"validation_only_running","candidates":{k:v["metrics"] for k,v in candidates.items()}})
    selected=max(candidates,key=lambda name:(candidates[name]["metrics"]["volume_presence"]["balanced_accuracy"]>=.8,
        candidates[name]["metrics"]["strict_contour_iou07"]["f1"],candidates[name]["metrics"]["native_union_pixels"]["dice"]))
    report={"status":"validation_only_complete_pending_parent_review","experiment":audit["experiment"],
        "posthoc_development_after_previous_test_results_seen":True,"test_used_for_current_selection":False,
        "test_scores_images_or_annotations_opened":False,"selection":audit["selection"],"selection_sha256":audit["selection_sha256"],
        "protocol_sha256":audit["protocol_sha256"],"train_spherical_diameter_prior_mm":audit["train_spherical_diameter_prior_mm"],
        "validation_volume_ids":protocol["validation_volume_ids"],"candidate_count":len(candidates),"selected_candidate":selected,
        "selection_objective":"strict native semantic contour IoU>=.7 F1 subject to volume presence BA>=.8; full GT retained",
        "selected":{k:v for k,v in candidates[selected].items() if k!="views"},
        "candidates":{name:{"profile":value["profile"],"metrics":value["metrics"],
            "strict_recall_by_nominal_diameter_mm":value["strict_recall_by_nominal_diameter_mm"],"physical_hit_count":value["physical_hit_count"]}
            for name,value in candidates.items()}}
    target=output/("validation_selection_raw_ancillary.json" if use_raw else "validation_selection.json")
    write_json(target,report)
    for record in records:
        if record["score"] is not None:record["score"]._mmap.close()
    return target


def review(args):
    """Assemble existing VAL candidates and provenance; never run TEST."""
    output=Path(args.output).resolve();audit=read_json(output/"audit.json")
    selection=read_json(audit["selection"])
    if sha256(audit["selection"])!=audit["selection_sha256"]:raise ValueError("Accepted v1 selection changed")
    candidates={path.stem:read_json(path) for path in (output/"candidates").glob("*.json")}
    for candidate in candidates.values():
        if candidate.get("selection_sha256")!=audit["selection_sha256"] or candidate.get("test_used_for_current_selection") is not False:
            raise ValueError("Candidate is not from this validation-only experiment")
    choose=lambda names:max(names,key=lambda name:(candidates[name]["metrics"]["volume_presence"]["balanced_accuracy"]>=.8,
        candidates[name]["metrics"]["strict_contour_iou07"]["f1"],candidates[name]["metrics"]["native_union_pixels"]["dice"]))
    selected=choose(candidates);cam=choose([name for name in candidates if not name.startswith("cam_local_raw")])
    protocol,groups,_=load_development_groups(audit["protocol"])
    groups={g["volume_id"]:g for g in groups}
    record=lambda path:{"path":str(Path(path).resolve()),"sha256":sha256(path)}
    used=[ROOT/"Tools/develop-method1-localization.py",ROOT/"Tools/develop-method1.py",
        *[ROOT/"Implement/multiview_rcnn"/name for name in ("geometry.py","signals.py","sparse_projection.py","evaluation.py","reference.py","dataset.py")],
        ROOT/"Implement/segmentation/data.py",ROOT/"Tests/test_method1_localization.py"]
    source_files=[]
    for cached in audit["cache"]:
        source_files.append({"volume_id":cached["volume_id"],"cam":record(cached["source_cam"]),
            "grid":record(cached["grid"]),"transformed_score":record(cached["score"]) if cached["score"] else None})
    reference=Path(audit["protocol"]).parent/"normal_reference/reference.json"
    reference_metadata=read_json(reference)
    provenance={"scope":"posthoc TRAIN/VALIDATION development; prior TEST results seen; TEST not accessed by this experiment",
        "selection":record(audit["selection"]),"protocol":record(audit["protocol"]),"audit":record(output/"audit.json"),
        "source_cam_manifest":record(Path(selection["source_run"])/"dataset.json"),"normal_CAM_templates":selection["templates"],
        "normal_image_reference":record(reference),"normal_image_reference_conditions":reference_metadata["conditions"],
        "normal_image_reference_fit_ids":reference_metadata["normal_training_volume_ids"],"source_CAM_files":source_files,
        "TRAIN_annotation_files":[record(g["defects_path"]) for g in groups.values() if g["split"]=="train"],
        "VALIDATION_annotation_files":[record(g["defects_path"]) for g in groups.values() if g["split"]=="validation"],
        "ancillary_prediction_images":[{"volume_id":cached["volume_id"],"views":[record(v["image"]) for v in groups[cached["volume_id"]]["views"]]}
            for cached in audit["cache"] if cached["accepted"]],
        "code":[record(path) for path in used],"python":sys.version,
        "libraries":{name:importlib.metadata.version(name) for name in ("numpy","scipy","torch","Pillow")},
        "candidate_reports":{name:record(output/"candidates"/(name+".json")) for name in candidates},
        "reproduction_commands":["python Tools/develop-method1-localization.py --phase "+phase+" --output <NEW_EXPERIMENT_DIRECTORY>" for phase in ("audit","sweep","raw","review")]}
    write_json(output/"provenance.json",provenance)
    def physical_summary(candidate):
        buckets={}
        for volume in candidate["physical_defects"]:
            for defect in volume["defects"]:
                key=str(float(defect["diameter_mm"]));bucket=buckets.setdefault(key,{"nominal_defects":0,"voxel_hits":0,"nearest_fitted_center_within_radius":0,"center_distances_mm":[],"within_radius_distances_mm":[]})
                bucket["nominal_defects"]+=1;bucket["voxel_hits"]+=defect["voxel_hit"]
                bucket["nearest_fitted_center_within_radius"]+=defect["fitted_center_within_nominal_radius"]
                if defect["nearest_fitted_center_distance_mm"] is not None:bucket["center_distances_mm"].append(defect["nearest_fitted_center_distance_mm"])
                if defect["fitted_center_within_nominal_radius"]:bucket["within_radius_distances_mm"].append(defect["nearest_fitted_center_distance_mm"])
        for bucket in buckets.values():
            values=bucket.pop("center_distances_mm");bucket["defects_with_available_fitted_centers"]=len(values)
            bucket["median_nearest_center_distance_mm"]=float(np.median(values)) if values else None
            inside=bucket.pop("within_radius_distances_mm")
            bucket["median_center_distance_within_nominal_radius_mm"]=float(np.median(inside)) if inside else None
        return buckets
    display={}
    for label,name in (("accepted_v1_validation","baseline_v1"),("best_CAM_only_validation",cam),("selected_ancillary_validation",selected)):
        candidate=candidates[name]
        display[label]={"candidate":name,"metrics":candidate["metrics"],"strict_recall_by_nominal_diameter_mm":candidate["strict_recall_by_nominal_diameter_mm"],
            "physical_hit_count":candidate["physical_hit_count"],"nominal_defect_count":candidate["nominal_defect_count"],"physical_by_size":physical_summary(candidate)}
    manifest={"status":"posthoc_validation_predictions_only","selected_candidate":selected,"groups":[]}
    entries={e["volume_id"]:e for e in read_json(Path(selection["source_run"])/"dataset.json")["groups"]}
    for cached in audit["cache"]:
        identifier=cached["volume_id"];grid=source_grid(read_json(cached["grid"]))
        objects=candidates[selected]["predicted_fitted_spheres"][identifier]
        mask=rasterize_spheres(grid,objects)
        coverage=np.fromfile(entries[identifier]["normalization_coverage"],dtype="<f4").reshape(grid.size[::-1])
        mask&=coverage>=float(coverage.max())*.999
        folder=output/"selected_validation_predictions"/identifier;folder.mkdir(parents=True,exist_ok=True)
        np.savez_compressed(folder/"fused_mask.npz",mask=mask)
        write_json(folder/"prediction.json",{"volume_id":identifier,"grid":grid.metadata(),"fitted_spheres":objects,
            "posthoc_validation_only":True,"selected_profile":candidates[selected]["profile"],"frozen_v1_selection_sha256":audit["selection_sha256"]})
        manifest["groups"].append({"volume_id":identifier,"mask":str(folder/"fused_mask.npz"),"metadata":str(folder/"prediction.json"),"positive_voxels":int(mask.sum())})
    write_json(output/"selected_validation_predictions/dataset.json",manifest)
    report={"status":"validation_only_complete_pending_parent_review","experiment":audit["experiment"],
        "posthoc_development_after_previous_test_results_seen":True,"test_used_for_current_selection":False,
        "test_scores_images_or_annotations_opened":False,"frozen_v1_selection_unchanged_sha256":audit["selection_sha256"],
        "provenance":record(output/"provenance.json"),"candidate_count":len(candidates),"selected_candidate":selected,
        "selected_profile":candidates[selected]["profile"],"comparison":display,
        "selection_rule":"largest native semantic strict IoU>=.7 F1 with volume presence BA>=.8; all nominal GT retained",
        "prediction_only_contract":"CAM v1 volume gate and 3D components define every proposal; native TRAIN-normal z refines shape/center locally; no GT ROI",
        "center_diagnostic":"nearest fitted center within nominal radius is additional, not one-to-one strict detection matching",
        "source_material_warning":"TRAIN material voxels are about2mm; nominal2mm source contours differ strongly from voxelized appearance. Nominal GT remains unchanged; no absolute learned upper-bound claim.",
        "review_exports":str(output/"selected_validation_predictions/dataset.json"),
        "all_candidates":{name:{"profile":candidate["profile"],"metrics":candidate["metrics"]} for name,candidate in candidates.items()}}
    write_json(output/"review_summary.json",report)
    return output/"review_summary.json"


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--selection",default=str(ROOT/"Data/output/development_20261112/method1/frozen_selection.json"))
    parser.add_argument("--output",default=str(ROOT/"Data/output/development_20261112/method1_localization_v2_posthoc"))
    parser.add_argument("--phase",choices=("audit","sweep","raw","review"),default="audit")
    args=parser.parse_args();print(prepare(args) if args.phase=="audit" else review(args) if args.phase=="review" else sweep(args))
