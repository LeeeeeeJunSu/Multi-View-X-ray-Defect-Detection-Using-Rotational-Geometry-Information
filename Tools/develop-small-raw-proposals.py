"""TRAIN/VAL-only native-statistic candidates for learned small-object heads."""
import argparse
import hashlib
import json
from pathlib import Path
import sys
import time
import numpy as np
from PIL import Image
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import cached_sampling_grids,read_json,write_json
from multiview_rcnn.geometry import feature_grid,source_grid,ellipsoid
from multiview_rcnn.reference import NormalReference
from multiview_rcnn.signals import raw_view_statistics
from segmentation.data import load_development_groups
from multiview_rcnn_small.raw_candidates import find_candidates,context_patches


def center_evaluation(defects,centers):
    centers=np.asarray(centers,dtype=float).reshape(-1,3);pairs=[]
    for left,defect in enumerate(defects):
        center,inverse,_=ellipsoid(defect);delta=centers-center
        distance=np.sqrt(np.maximum(0,np.einsum("ni,ij,nj->n",delta,inverse,delta)))
        pairs.extend((float(distance[index]),left,int(index)) for index in np.flatnonzero(distance<=1))
    pairs.sort();used_truth=set();used_prediction=set();matches=[]
    for distance,left,right in pairs:
        if left in used_truth or right in used_prediction:continue
        used_truth.add(left);used_prediction.add(right);matches.append(dict(truth_index=left,prediction_index=right,normalized_ellipsoid_distance=distance))
    return dict(tp=len(matches),fp=len(centers)-len(matches),fn=len(defects)-len(matches),matches=matches)


def refine_centers(statistics,coverage,grid,view_count,centers,noise_floor=.630760837346316,radius_mm=2.,maximum_shift_mm=1.):
    """Prediction-only local mean-z centroid; do not use target locations."""
    from scipy import ndimage
    field=ndimage.gaussian_filter(np.asarray(statistics[0],np.float32),.335/grid.spacing[::-1],mode="nearest")
    output=[]
    for center in centers:
        center=np.asarray(center,dtype=float)
        low=np.maximum(0,np.floor((center-radius_mm-grid.origin)/grid.spacing).astype(int))
        high=np.minimum(grid.size,np.ceil((center+radius_mm-grid.origin)/grid.spacing).astype(int)+1)
        part=tuple(slice(int(a),int(b)) for a,b in zip(low[::-1],high[::-1]))
        local=field[part];observed=np.asarray(coverage[part])>=view_count
        z,y,x=np.meshgrid(np.arange(low[2],high[2]),np.arange(low[1],high[1]),np.arange(low[0],high[0]),indexing="ij")
        points=np.stack((x,y,z),axis=-1)*grid.spacing+grid.origin
        search=observed&(((points-center)**2).sum(axis=-1)<=maximum_shift_mm**2)
        if not search.any():output.append(center);continue
        peak=np.unravel_index(np.argmax(np.where(search,local,-np.inf)),local.shape)
        level=max(noise_floor,.5*float(local[peak]))
        labels,_=ndimage.label((local>level)&observed,structure=np.ones((3,3,3),np.uint8));label=labels[peak]
        if not label:output.append(center);continue
        inside=labels==label;refined=np.average(points[inside],axis=0,weights=np.maximum(local[inside]-level,1e-6))
        delta=refined-center;length=np.linalg.norm(delta)
        if length>maximum_shift_mm:refined=center+delta*maximum_shift_mm/length
        output.append(refined)
    return np.asarray(output,dtype=np.float32).reshape(-1,3)


def audit(manifest_path):
    manifest=read_json(manifest_path)
    if manifest.get("status")!="complete" or any(g["split"] not in ("train","validation") for g in manifest["groups"]):raise ValueError("Complete TRAIN/VAL-only cache required")
    configurations=[("canonical_top16",dict(canonical=True,cap=16)),("canonical_top32",dict(canonical=True,cap=32)),
                    ("canonical_top64",dict(canonical=True,cap=64)),("canonical_top128",dict(canonical=True,cap=128)),
                    ("combined_top512",dict(source="combined",cap=512)),("mean_top256",dict(source="mean",cap=256)),
                    ("dog_top256",dict(source="dog",cap=256)),("centroid_top128",dict(canonical=True,cap=128,refine=True))]
    buckets={name:{split:dict(tp=0,fp=0,fn=0,normal_false_proposals=0,normal_volumes=0,volumes=0,by_diameter_mm={},groups=[]) for split in ("train","validation")} for name,_ in configurations}
    output=Path(manifest_path).parent;thresholds=manifest["contract"]["candidate_thresholds"]
    for index,group in enumerate(manifest["groups"],1):
        stats=np.load(group["stats_npy"],mmap_mode="r");coverage=np.load(group["coverage_npy"],mmap_mode="r");dog=np.load(group["dog_npy"],mmap_mode="r")
        grid=source_grid(group["grid"]);defects=read_json(group["defects_path"])["defects"]
        with np.load(group["candidates_npz"]) as values:canonical=values["centers_world_mm"].copy()
        for name,config in configurations:
            if config.get("canonical"):centers=canonical[:config["cap"]]
            else:
                proposal=find_candidates(stats,coverage,grid,group["view_count"],thresholds,source=config["source"],top_k=config["cap"],dog=dog)
                centers=proposal["centers_world_mm"]
                path=Path(group["candidates_npz"]).with_name(name+".npz")
                np.savez(path,**{key:value for key,value in proposal.items() if isinstance(value,np.ndarray)})
            if config.get("refine"):
                centers=refine_centers(stats,coverage,grid,group["view_count"],centers)
                np.savez(Path(group["candidates_npz"]).with_name(name+".npz"),centers_world_mm=centers)
            metric=center_evaluation(defects,centers);row=buckets[name][group["split"]]
            for key in ("tp","fp","fn"):row[key]+=metric[key]
            row["volumes"]+=1
            if not defects:row["normal_false_proposals"]+=len(centers);row["normal_volumes"]+=1
            hits={item["truth_index"] for item in metric["matches"]}
            for position,defect in enumerate(defects):
                size=row["by_diameter_mm"].setdefault(str(float(defect["diameter_mm"])),dict(truth=0,matched=0))
                size["truth"]+=1;size["matched"]+=int(position in hits)
            row["groups"].append(dict(volume_id=group["volume_id"],candidate_count=len(centers),**metric))
        if index%10==0 or index==len(manifest["groups"]):print("Candidate audit",index,"/",len(manifest["groups"]),flush=True)
    for splits in buckets.values():
        for row in splits.values():
            tp,fp,fn=(row[key] for key in ("tp","fp","fn"))
            row.update(precision=tp/(tp+fp) if tp+fp else 0.,recall=tp/(tp+fn) if tp+fn else 0.,f1=2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.,
                       mean_normal_false_proposals=row["normal_false_proposals"]/row["normal_volumes"])
            for size in row["by_diameter_mm"].values():size["recall"]=size["matched"]/size["truth"]
    report=dict(status="train_validation_candidate_audit_complete",test_opened=False,model_training_performed=False,
                candidate_module="multiview_rcnn_small.raw_candidates; prediction-only raw statistics",manifest_sha256=sha(manifest_path),
                matching_rule="one-to-one ascending original-ellipsoid normalized center distance<=1; all false proposals including normals retained",
                thresholds=thresholds,profiles=buckets)
    path=output/"candidate_audit.json";write_json(path,report)
    for name,splits in buckets.items():
        row=splits["validation"];print(name,"VAL",row["tp"],row["fp"],row["fn"],"sizes",row["by_diameter_mm"],"normalFP",row["normal_false_proposals"],flush=True)
    return path


def classifier_feasibility(manifest_path):
    """CPU-only compact raw-ROI classifier, TRAIN fit/VAL reporting only."""
    from sklearn.linear_model import LogisticRegression
    from sklearn.preprocessing import StandardScaler
    from sklearn.metrics import average_precision_score,roc_auc_score
    manifest=read_json(manifest_path)
    if manifest.get("status")!="complete" or any(g["split"] not in ("train","validation") for g in manifest["groups"]):raise ValueError("TRAIN/VAL-only complete manifest required")
    features=[];labels=[];weights=[];splits=[];centers_all=[];identifiers=[];groups_data={}
    fractions=(np.arange(17)+.5)/17-.5;z,y,x=np.meshgrid(fractions,fractions,fractions,indexing="ij")
    radii=np.sqrt(x*x+y*y+z*z)*8
    regions=[radii<=.5,radii<=1.,(radii>1)&(radii<=2),(radii>2)&(radii<=3.5)]
    names=[]
    for channel in ("mean_z","dog_z","view_std_z","max_z"):
        names.extend(channel+"_"+item for item in ("center_mean","inner_mean","middle_mean","outer_mean","inner_max","inner_std","outer_std","inner_outer_contrast"))
    names.extend(("coverage_center","coverage_inner","coverage_outer","coverage_min"))
    for number,group in enumerate(manifest["groups"],1):
        stats=np.load(group["stats_npy"],mmap_mode="r");coverage=np.load(group["coverage_npy"],mmap_mode="r");dog=np.load(group["dog_npy"],mmap_mode="r");grid=source_grid(group["grid"])
        with np.load(group["candidates_npz"]) as values:centers=values["centers_world_mm"].copy()
        patches=context_patches(stats,coverage,grid,group["view_count"],centers,context_mm=8.,patch_size=17,dog=dog)
        columns=[]
        for channel in range(4):
            values=patches[:,channel];means=[values[:,region].mean(axis=1) for region in regions]
            columns.extend([*means,values[:,regions[1]].max(axis=1),values[:,regions[1]].std(axis=1),values[:,regions[3]].std(axis=1),means[1]-means[3]])
        cov=patches[:,4];columns.extend([cov[:,regions[0]].mean(axis=1),cov[:,regions[1]].mean(axis=1),cov[:,regions[3]].mean(axis=1),cov.reshape(len(cov),-1).min(axis=1)])
        matrix=np.stack(columns,axis=1);defects=read_json(group["defects_path"])["defects"]
        y=np.zeros(len(centers),np.int64);assigned=np.full(len(centers),-1,np.int32);weight=np.ones(len(centers))
        if defects:
            distance=[];surface=[]
            for defect in defects:
                center,inverse,_=ellipsoid(defect);delta=centers-center
                distance.append(np.sqrt(np.maximum(0,np.einsum("ni,ij,nj->n",delta,inverse,delta))))
                surface.append(np.linalg.norm(delta,axis=1)-float(defect["diameter_mm"])/2)
            distances=np.asarray(distance);assigned=distances.argmin(axis=0)
            positive=distances.min(axis=0)<=1;y[positive]=1
            ambiguous=(~positive)&(np.min(surface,axis=0)<=1.0);y[ambiguous]=-1
            for index in range(len(defects)):
                positions=(assigned==index)&positive;weight[positions]=1/max(1,int(positions.sum()))
        features.append(matrix);labels.append(y);weights.append(weight);splits.extend([group["split"]]*len(y));centers_all.append(centers);identifiers.extend([group["volume_id"]]*len(y))
        groups_data[group["volume_id"]]=dict(defects=defects,split=group["split"],candidate_count=len(y))
        if number%10==0:print("CPU raw feature extraction",number,"/",len(manifest["groups"]),flush=True)
    X=np.concatenate(features);y=np.concatenate(labels);w=np.concatenate(weights);centers=np.concatenate(centers_all);splits=np.asarray(splits);identifiers=np.asarray(identifiers)
    train=(splits=="train")&(y>=0);valid=(splits=="validation")&(y>=0)
    for positive in (False,True):
        mask=train&(y==int(positive));w[mask]*=.5*int(train.sum())/w[mask].sum()
    scaler=StandardScaler().fit(X[train]);model=LogisticRegression(C=.1,solver="liblinear",max_iter=500,random_state=1729)
    model.fit(scaler.transform(X[train]),y[train],sample_weight=w[train]);probability=model.predict_proba(scaler.transform(X))[:,1]
    profiles={}
    for threshold in (.2,.5,.7,.9,.95):
        profiles[str(threshold)]={}
        for split in ("train","validation"):
            totals=dict(tp=0,fp=0,fn=0,normal_false_proposals=0,normal_volumes=0,by_diameter_mm={})
            for identifier,group in groups_data.items():
                if group["split"]!=split:continue
                selected=(identifiers==identifier)&(probability>=threshold);metric=center_evaluation(group["defects"],centers[selected])
                for key in ("tp","fp","fn"):totals[key]+=metric[key]
                if not group["defects"]:totals["normal_false_proposals"]+=int(selected.sum());totals["normal_volumes"]+=1
                hits={item["truth_index"] for item in metric["matches"]}
                for index,defect in enumerate(group["defects"]):
                    bucket=totals["by_diameter_mm"].setdefault(str(float(defect["diameter_mm"])),dict(truth=0,matched=0));bucket["truth"]+=1;bucket["matched"]+=int(index in hits)
            a,b,c=(totals[key] for key in ("tp","fp","fn"));totals.update(precision=a/(a+b) if a+b else 0.,recall=a/(a+c),f1=2*a/(2*a+b+c),mean_normal_false_proposals=totals["normal_false_proposals"]/totals["normal_volumes"])
            for row in totals["by_diameter_mm"].values():row["recall"]=row["matched"]/row["truth"]
            profiles[str(threshold)][split]=totals
    output=Path(manifest_path).parent
    np.savez(output/"cpu_raw_classifier_features.npz",features=X.astype(np.float32),labels=y,probabilities=probability.astype(np.float32),centers_world_mm=centers,volume_ids=identifiers,splits=splits)
    report=dict(status="cpu_train_only_classifier_feasibility_complete",test_opened=False,gpu_training_performed=False,
                source_manifest=dict(path=str(Path(manifest_path).resolve()),sha256=sha(manifest_path)),
                model="36 raw8mm context summaries; standardized L2 logistic,C=.1; no absolute world/voxel coordinates or volume identity features",
                training_scope="TRAIN candidates only; per-GT positive-count weights; balanced foreground/background; ignore outside-GT surface shell1mm in TRAIN loss only",
                benchmark_scope="all predicted candidates and original GT, including ignored-label zones, count as VAL detections/false proposals",
                feature_names=names,coefficients=model.coef_[0].tolist(),intercept=float(model.intercept_[0]),scaler_mean=scaler.mean_.tolist(),scaler_scale=scaler.scale_.tolist(),
                candidate_training_rows=int(train.sum()),train_positive_rows=int(((y==1)&train).sum()),train_ignored_rows=int(((splits=="train")&(y<0)).sum()),
                point_classification=dict(train_average_precision=float(average_precision_score(y[train],probability[train])),validation_average_precision=float(average_precision_score(y[valid],probability[valid])),
                                          validation_roc_auc=float(roc_auc_score(y[valid],probability[valid]))),profiles=profiles,
                limitation="Proposal-score feasibility only; no learned box/center regression or masks. A genuinely learned head must resolve duplicate and off-center candidates.")
    path=output/"cpu_classifier_feasibility.json";write_json(path,report)
    for threshold,rows in profiles.items():print("CPU classifier",threshold,"VAL",rows["validation"],flush=True)
    return path


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def prepare(protocol_path,reference_path,output,device="cuda"):
    output=Path(output).resolve();output.mkdir(parents=True,exist_ok=True)
    protocol,groups,_=load_development_groups(protocol_path,include_test=False)
    reference=NormalReference(reference_path)
    if not set(reference.metadata["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):raise ValueError("Reference contains non-TRAIN volumes")
    prior_path=Path(protocol_path).resolve().parent/"raw_multiview_signal_audit.json"
    prior=read_json(prior_path)["summary"]
    thresholds=dict(mean_z=prior["mean_z"]["normal_median_q999"],dog_z=prior["dog_z"]["normal_median_q999"])
    contract=dict(protocol_sha256=sha(protocol_path),normal_reference_sha256=sha(reference_path),
                  grid_size_xyz=[160]*3,statistics_channels=["mean_z","variance_z","max_z"],statistics_dtype="float16",
                  coverage_dtype="uint8",candidate_thresholds=thresholds,candidate_source="combined",candidate_top_k=128,
                  candidate_minimum_distance_mm=1.5,candidate_local_maximum_radius_mm=.8,
                  threshold_source_train_only=dict(path=str(prior_path),sha256=sha(prior_path)),
                  context_recommendation=dict(extent_mm=8.,bins=17,channels=["mean_z","dog_z","view_std_z","max_z","coverage_fraction"]))
    entries=[]
    for group in groups:
        directory=output/group["volume_id"]/f"photons_{group['photons']}";directory.mkdir(parents=True,exist_ok=True)
        grid=feature_grid(group,(160,)*3,"detector_fov");write_json(directory/"grid.json",grid.metadata())
        entries.append(dict(volume_id=group["volume_id"],photons=group["photons"],split=group["split"],view_count=len(group["views"]),
            stats_npy=str(directory/"statistics.npy"),coverage_npy=str(directory/"coverage.npy"),dog_npy=str(directory/"dog.npy"),
            candidates_npz=str(directory/"candidates.npz"),grid=grid.metadata(),grid_metadata=str(directory/"grid.json"),
            defects_path=group["defects_path"],annotation_usage="TRAIN supervision/VAL assessment only; never proposal generation",status="pending"))
    manifest_path=output/"cache_manifest.json"
    manifest=dict(status="preparing",contract=contract,groups_expected=len(groups),groups_completed=0,
                  test_opened=False,model_training_performed=False,statistics_device=device,groups=entries)
    write_json(manifest_path,manifest)
    # Publish a positive TRAIN and positive VAL example early for smoke tests.
    early=[next(g["volume_id"] for g in groups if g["split"]==split and bool(g["defects"])==positive)
           for split,positive in (("train",False),("train",True),("validation",False),("validation",True))]
    order=sorted(range(len(groups)),key=lambda i:(early.index(groups[i]["volume_id"]) if groups[i]["volume_id"] in early else 99,groups[i]["volume_id"]))
    camera_cache={};device=torch.device(device)
    if device.type=="cuda":torch.cuda.reset_peak_memory_stats(device)
    for index in order:
        group=groups[index];entry=entries[index];began=time.perf_counter()
        if all(Path(entry[key]).exists() for key in ("stats_npy","coverage_npy","dog_npy","candidates_npz")):
            entry["status"]="complete";manifest["groups_completed"]+=1;write_json(manifest_path,manifest);continue
        grid=feature_grid(group,(160,)*3,"detector_fov")
        key=json.dumps(dict(camera=group["camera"],views=[(v["gantry_angle_deg"],v["scan_z_mm"]) for v in group["views"]]),sort_keys=True)
        if key not in camera_cache:
            samples,valid=cached_sampling_grids({**group,"feature_grid":grid})
            camera_cache[key]=(torch.from_numpy(samples).to(device),torch.from_numpy(valid.astype(bool)).to(device))
        samples,valid=camera_cache[key];images=[]
        for view in group["views"]:
            with Image.open(view["image"]) as image:pixels=np.array(image,dtype=np.float32)
            images.append(reference.standardize(pixels,group,view))
        with torch.no_grad():
            statistics,coverage=raw_view_statistics(torch.from_numpy(np.asarray(images)[:,None]).to(device),samples,valid)
        stats=statistics[0].cpu().numpy().astype(np.float16);covered=coverage.cpu().numpy().astype(np.uint8)
        from scipy import ndimage
        mean=stats[0].astype(np.float32)
        dog=(ndimage.gaussian_filter(mean,.335/grid.spacing[::-1],mode="nearest")-
             ndimage.gaussian_filter(mean,1.5/grid.spacing[::-1],mode="nearest")).astype(np.float16)
        np.save(entry["stats_npy"],stats);np.save(entry["coverage_npy"],covered);np.save(entry["dog_npy"],dog)
        candidates=find_candidates(stats,covered,grid,len(group["views"]),thresholds,dog=dog)
        np.savez(entry["candidates_npz"],centers_world_mm=candidates["centers_world_mm"],center_mm=candidates["centers_world_mm"],
                 scores=candidates["scores"],signal=candidates["raw_strengths"],raw_strengths=candidates["raw_strengths"],
                 voxel_indices_zyx=candidates["voxel_indices_zyx"])
        entry.update(status="complete",candidate_count=len(candidates["scores"]),elapsed_seconds=time.perf_counter()-began)
        manifest["groups_completed"]+=1
        if device.type=="cuda":manifest["peak_gpu_allocated_mib"]=torch.cuda.max_memory_allocated(device)/1024**2
        write_json(manifest_path,manifest)
        print(f"Raw cache {manifest['groups_completed']}/{len(groups)} {group['split']} {group['volume_id']} candidates={entry['candidate_count']} {entry['elapsed_seconds']:.2f}s",flush=True)
    manifest["status"]="complete";write_json(manifest_path,manifest);return manifest_path


def main():
    base=ROOT/"Data/output/development_20261112"
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--protocol",type=Path,default=base/"protocol.json");parser.add_argument("--reference",type=Path,default=base/"normal_reference/reference.json")
    parser.add_argument("--output",type=Path,default=ROOT/"Data/output/small_defect_20261112/raw_candidate_audit")
    parser.add_argument("--device",choices=("cpu","cuda"),default="cuda");parser.add_argument("--threads",type=int,default=4)
    parser.add_argument("--stage",choices=("prepare","audit","classify"),default="prepare")
    parser.add_argument("--manifest",type=Path)
    args=parser.parse_args();torch.set_num_threads(args.threads)
    if args.stage=="prepare":print(prepare(args.protocol,args.reference,args.output,args.device))
    elif args.stage=="audit":print(audit(args.manifest or args.output/"cache_manifest.json"))
    else:print(classifier_feasibility(args.manifest or args.output/"cache_manifest_centroid_top128.json"))


if __name__=="__main__":main()
