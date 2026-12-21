"""Apply the reviewed posthoc M2 SEG-proposal/local-z profile without targets.

Prediction completes before evaluation opens original nominal annotations.
The frozen TEST measurement is guarded once; v1 remains untouched.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
import numpy as np
from PIL import Image
import scipy
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json,resolve
from multiview_rcnn.geometry import ellipsoid,source_grid
from multiview_rcnn.reference import NormalReference
from segmentation.evaluation import load_inference_groups,predict_source_images,sha256
from segmentation.fusion import fuse_probabilities
from segmentation.model import ResidualUNet

def import_file(name,path):
    spec=importlib.util.spec_from_file_location(name,path);module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module);return module

STUDY=import_file("m2_localization_math",ROOT/"Tools/develop-method2-localization.py")
M1=import_file("m1_frozen_utilities",ROOT/"Tools/apply-method1-localization.py")
SCHEMA="method2_seg_proposal_raw_local_nonoverlap_posthoc_v3"


def profile_sha(profile):
    return hashlib.sha256(json.dumps(profile,sort_keys=True,allow_nan=False).encode()).hexdigest()


def libraries():
    return dict(python=sys.version,numpy=np.__version__,torch=torch.__version__,scipy=scipy.__version__)


def approved_profile(review):
    candidate=review["selected_candidate"];source=candidate["source_raw_profile"]
    if (review.get("status")!="ready_for_parent_review_not_frozen" or review.get("test_files_opened") is not False
            or candidate["representation"]!="seg_proposal_raw_local_nonoverlap_spheres"
            or candidate["instance_policy"]!="8-connected projected semantic union"
            or source["seed_grid_size"]!=[160]*3 or source["seed_threshold"]!=.5
            or source["presence_threshold"]!=.785 or source["raw_profile"]["raw_peak_fraction"]!=.5
            or source["raw_profile"]["raw_center"]!="centroid"):
        raise ValueError("Only the exact parent-reviewed primary semantic profile is approved")
    return dict(grid_size_xyz=source["seed_grid_size"],seed_threshold=source["seed_threshold"],
                presence_threshold=source["presence_threshold"],raw_profile=source["raw_profile"],
                diameter_prior_mm=review["train_only_shape_prior"]["sphere_diameters_mm"],
                seed_split_distance_peaks=True,minimum_coverage_fraction=1.,
                nonoverlap_rule="center_distance >= radius1+radius2",primary_objects="8-connected exact voxel semantic union")


def freeze(review_path,output_directory,network_device="cuda"):
    review_path=Path(review_path).resolve();review=read_json(review_path);profile=approved_profile(review)
    for path,digest in review["source_artifacts_sha256"].items():M1.verify(dict(path=path,sha256=digest))
    checkpoint=next(Path(path) for path in review["source_artifacts_sha256"] if Path(path).name=="best.pt")
    saved=torch.load(checkpoint,map_location="cpu",weights_only=True);contract=saved["contract"]["input_contract"]
    protocol=read_json(contract["protocol"]);reference=read_json(contract["reference"])
    if not set(reference["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):raise ValueError("Reference includes non-TRAIN normals")
    runtime=[Path(__file__),ROOT/"Tools/develop-method2-localization.py",ROOT/"Tools/develop-method1-localization.py",
             ROOT/"Tools/apply-method1-localization.py",ROOT/"Tools/develop-method1.py",ROOT/"Tools/sweep-volume-thresholds.py",
             ROOT/"Tools/compare-improved-methods.py",
             *[ROOT/"Implement/multiview_rcnn"/name for name in ("geometry.py","signals.py","sparse_projection.py","evaluation.py","reference.py","dataset.py")],
             *[ROOT/"Implement/segmentation"/name for name in ("model.py","data.py","training.py","evaluation.py","fusion.py")]]
    assets=[M1.file_record(path) for path in runtime]+[M1.file_record(checkpoint),M1.file_record(contract["protocol"]),
            M1.file_record(contract["reference"]),M1.file_record(review_path)]
    assets.extend(dict(path=str(Path(contract["reference"]).parent/item["path"]),sha256=item["sha256"]) for item in reference["conditions"].values())
    assets=list({str(Path(item["path"]).resolve()):item for item in assets}.values())
    for item in assets:M1.verify(item)
    output=M1.fresh(output_directory)
    selection=dict(schema=SCHEMA,status="frozen_before_test",version=3,
        frozen_at=datetime.datetime.now(datetime.timezone.utc).isoformat(),profile=profile,profile_sha256=profile_sha(profile),
        protocol=contract["protocol"],protocol_sha256=sha256(contract["protocol"]),input_contract=contract,
        checkpoint=M1.file_record(checkpoint),normal_reference=M1.file_record(contract["reference"]),
        network_device=network_device,network_autocast_float16=network_device=="cuda",geometry_device="cpu",libraries=libraries(),
        assets=assets,review=M1.file_record(review_path),validation=review["validation_metrics"],validation_tradeoffs=review["tradeoffs"],
        test_used_for_selection=False,test_had_prior_v1_exposure=True,posthoc_development_after_previous_test_results_seen=True,
        nominal_ground_truth_changed=False,prediction_contract="SEG-only proposals/gate; native TRAIN-normal z in prediction-defined local neighborhoods; radius-sum NMS; no target inputs")
    path=output/"frozen_selection.json";write_json(path,selection)
    write_json(output/"freeze_receipt.json",dict(selection=str(path),selection_sha256=sha256(path),profile_sha256=selection["profile_sha256"]))
    return path


def localize_predictions(group,score,coverage,grid,raw_images,profile):
    """Pure prediction: no annotation path, label, or defect argument exists."""
    support=coverage>=len(group["views"])
    accepted=bool(np.max(np.where(support,score,0))>np.float32(profile["presence_threshold"]))
    objects=[];seeds=[]
    if accepted:
        seeds=STUDY.sphere_seeds(score,coverage,grid,profile["seed_threshold"],len(group["views"]),True)
        priors=profile["diameter_prior_mm"];proposals=[]
        for seed in seeds:
            equivalent=(6*seed["seed_component_volume_mm3"]/np.pi)**(1/3)
            proposals.append(dict(center_mm=seed["center_mm"],diameter_mm=min(priors,key=lambda value:abs(value-equivalent)),
                                  source_component_voxels=max(1,int(round(seed["seed_component_volume_mm3"]/np.prod(grid.spacing))))))
        camera_group={"camera":group["camera"],"views":group["views"]}
        _,objects=STUDY.FAST.refine_with_raw_local(raw_images,camera_group,proposals,grid,support,profile["raw_profile"],priors)
        objects=STUDY.nonoverlap_spheres(objects)
    mask=STUDY.FAST.rasterize_spheres(grid,objects)&support
    return mask,objects,dict(presence_gate_accepted=accepted,maximum_supported_seg_probability=float(np.max(np.where(support,score,0))),
                             SEG_proposals=len(seeds),fitted_spheres=len(objects),predicted_defect=bool(mask.any()))


class FrozenLocalizer:
    def __init__(self,selection_path):
        torch.set_num_threads(4);self.path=Path(selection_path).resolve();self.sha=sha256(self.path)
        if self.sha!=read_json(self.path.parent/"freeze_receipt.json")["selection_sha256"]:raise ValueError("Frozen selection hash changed")
        self.selection=read_json(self.path)
        if self.selection.get("schema")!=SCHEMA or self.selection.get("status")!="frozen_before_test":raise ValueError("Explicit frozen M2v3 selection required")
        if profile_sha(self.selection["profile"])!=self.selection["profile_sha256"]:raise ValueError("Frozen profile hash changed")
        if libraries()!=self.selection["libraries"]:raise ValueError("Frozen runtime libraries changed")
        for item in self.selection["assets"]:M1.verify(item)
        self.protocol=read_json(self.selection["protocol"]);self.reference=NormalReference(self.selection["normal_reference"]["path"])
        saved=torch.load(self.selection["checkpoint"]["path"],map_location="cpu",weights_only=True)
        if saved["contract"]["input_contract"]!=self.selection["input_contract"]:raise ValueError("Frozen model input contract changed")
        self.device=torch.device(self.selection["network_device"])
        if self.device.type=="cuda":torch.cuda.reset_peak_memory_stats(self.device)
        self.model=ResidualUNet(**saved["contract"]["model_config"]).to(self.device);self.model.load_state_dict(saved["state_dict"]);self.model.eval()

    def predict(self,group):
        probabilities=predict_source_images(self.model,self.reference,group,self.selection["input_contract"],str(self.device))
        score,coverage,grid=fuse_probabilities(group,probabilities[:,0],self.selection["profile"]["grid_size_xyz"],device="cpu")
        images=[]
        for view in group["views"]:
            with Image.open(view["image"]) as image:pixels=np.array(image,dtype=np.float32)
            images.append(self.reference.standardize(pixels,group,view))
        mask,objects,decision=localize_predictions(group,score,coverage,grid,np.asarray(images)[:,None],self.selection["profile"])
        return dict(probabilities=probabilities,score=score,coverage=coverage,grid=grid,mask=mask,objects=objects,decision=decision)

    def export(self,output_directory,partition="test",volume_ids=None):
        identifiers=M1.choose_ids(self.protocol,partition,volume_ids);output=M1.fresh(output_directory)
        groups=load_inference_groups(self.selection["protocol"],identifiers)
        manifest=dict(status="running",method="method2_v3",schema=SCHEMA,partition=partition,
                      frozen_selection=str(self.path),frozen_selection_sha256=self.sha,
                      source_data_generation_directory=self.protocol["source_data_generation_directory"],
                      inference_gt_annotations_opened=False,training_or_calibration_performed=False,
                      groups_expected=len(groups),groups_completed=0,groups=[])
        write_json(output/"dataset.json",manifest)
        for index,group in enumerate(groups,1):
            result=self.predict(group);folder=output/group["volume_id"]/f"photons_{group['photons']}";folder.mkdir(parents=True)
            metadata={**result["grid"].metadata(),"coordinate_system":"volume_centered_mm","frozen_selection_sha256":self.sha,
                      "profile_schema":SCHEMA,"posthoc_prior_v1_test_seen":True,"inference_gt_annotations_opened":False,
                      "metric_domain":"entire reconstruction grid; all nominal GT retained outside predictor support",
                      "coverage_policy":{"minimum_fraction":1.},**result["decision"]}
            for name,array in (("fused_score",result["score"]),("fused_mask",result["mask"]),("coverage",result["coverage"])):
                np.asarray(array,dtype="<f4").tofile(folder/(name+".raw"));write_json(folder/(name+".json"),{**metadata,"result_stage":name,"threshold_applied":name=="fused_mask"})
            np.save(folder/"probabilities_2d.npy",result["probabilities"])
            write_json(folder/"fitted_spheres.json",{"objects":result["objects"],"grid":result["grid"].metadata()})
            manifest["groups"].append(dict(status="complete",volume_id=group["volume_id"],photons=group["photons"],
                fused_score=str(folder/"fused_score.raw"),fused_mask=str(folder/"fused_mask.raw"),fused_volume_metadata=str(folder/"fused_mask.json"),
                normalization_coverage=str(folder/"coverage.raw"),probabilities_2d=str(folder/"probabilities_2d.npy"),
                fitted_spheres=str(folder/"fitted_spheres.json"),source_volume_metadata=group["metadata_path"],decision=result["decision"],
                source_inputs=[dict(view_index=view["view_index"],**M1.file_record(view["image"])) for view in group["views"]]))
            manifest["groups_completed"]=index;write_json(output/"dataset.json",manifest)
            print(f"Frozen M2v3 prediction {index}/{len(groups)} {group['volume_id']}",flush=True)
        if sha256(self.path)!=self.sha:raise ValueError("Selection changed during prediction")
        manifest["network_peak_gpu_allocated_mib"]=(torch.cuda.max_memory_allocated(self.device)/1024**2 if self.device.type=="cuda" else 0.)
        manifest["status"]="complete";write_json(output/"dataset.json",manifest);return output/"dataset.json"


def claim_test_once(directory,selection_sha256):
    directory=Path(directory)
    if (directory/"frozen_test_evaluation.json").exists():raise ValueError("TEST already started/completed")
    try:
        with (directory/"test_evaluation_started.json").open("x",encoding="utf-8") as stream:
            json.dump(dict(selection_sha256=selection_sha256,started_at=datetime.datetime.now(datetime.timezone.utc).isoformat()),stream)
    except FileExistsError as error:raise ValueError("TEST already started/completed") from error


def center_matches(defects,objects):
    candidates=[]
    for left,defect in enumerate(defects):
        center,inverse,_=ellipsoid(defect)
        for right,item in enumerate(objects):
            delta=np.asarray(item["center_mm"])-center;normalized=float(np.sqrt(max(0,delta@inverse@delta)))
            if normalized<=1:candidates.append((normalized,left,right,float(np.linalg.norm(delta))))
    candidates.sort();used_truth=set();used_prediction=set();matches=[]
    for normalized,left,right,distance in candidates:
        if left in used_truth or right in used_prediction:continue
        used_truth.add(left);used_prediction.add(right);matches.append(dict(truth_index=left,prediction_index=right,distance_mm=distance,normalized_ellipsoid_distance=normalized))
    return dict(tp=len(matches),fp=len(objects)-len(matches),fn=len(defects)-len(matches),matches=matches)


def evaluate_frozen(selection_path,export_directory):
    predictor=FrozenLocalizer(selection_path);directory=predictor.path.parent;claim_test_once(directory,predictor.sha)
    exported_path=predictor.export(export_directory,"test");exported=read_json(exported_path)
    # Every TEST prediction is now complete. Only this evaluator opens GT.
    source=Path(predictor.protocol["source_data_generation_directory"]);volumes={v["id"]:v for v in read_json(source/"dataset.json")["volumes"]}
    groups=load_inference_groups(predictor.selection["protocol"],predictor.protocol["test_volume_ids"]);groups={(g["volume_id"],g["photons"]):g for g in groups}
    rows=[];per_volume=[];presence=np.zeros(4,np.int64);voxels=np.zeros(4,np.int64);centers=np.zeros(3,np.int64);center_sizes={}
    for entry in exported["groups"]:
        group=groups[entry["volume_id"],entry["photons"]]
        annotations=read_json(resolve(source,volumes[entry["volume_id"]]["defects_path"]))
        if annotations.get("coordinate_system")!="volume_centered_mm":raise ValueError("Original nominal world GT required")
        group["defects"]=annotations["defects"];grid=source_grid(read_json(entry["fused_volume_metadata"]))
        mask=np.fromfile(entry["fused_mask"],dtype="<f4").reshape(grid.size[::-1]).astype(bool)
        objects=read_json(entry["fitted_spheres"])["objects"]
        rows.extend(STUDY.FAST.validate_mask(group,mask,grid))
        truth=bool(group["defects"]);predicted=bool(mask.any());presence+=np.array([truth and predicted,not truth and predicted,truth and not predicted,not truth and not predicted],np.int64)
        full_truth,_=STUDY.FAST.anc.volume_tools.ground_truth(dict(id=group["volume_id"],size=np.asarray(grid.size),matrix=np.diag(grid.spacing),origin=grid.origin,defects=group["defects"]))
        tp=int((mask&full_truth).sum());fp=int(mask.sum())-tp;fn=int(full_truth.sum())-tp;tn=mask.size-tp-fp-fn;voxels+=np.array([tp,fp,fn,tn],np.int64)
        physical=STUDY.FAST.physical_hits(group,mask,grid,objects);matched=center_matches(group["defects"],objects)
        centers+=np.array([matched[key] for key in ("tp","fp","fn")],np.int64)
        hits={item["truth_index"] for item in matched["matches"]}
        for index,defect in enumerate(group["defects"]):
            bucket=center_sizes.setdefault(str(float(defect["diameter_mm"])),dict(truth=0,matched=0));bucket["truth"]+=1;bucket["matched"]+=int(index in hits)
        per_volume.append(dict(volume_id=group["volume_id"],photons=group["photons"],has_defect=truth,predicted_defect=predicted,
                               physical_defects=physical,additional_original_ellipsoid_center_matching=matched,
                               foreground_voxel_metrics=STUDY.FAST.metric_counts(tp,fp,fn,tn)))
        print("Fixed M2v3 TEST measurement",group["volume_id"],flush=True)
    metrics=STUDY.FAST.aggregate(rows,presence);metrics["foreground_voxel_metrics"]=STUDY.FAST.metric_counts(*voxels)
    metrics["strict_recall_by_nominal_diameter_mm"]=STUDY.FAST.size_recall(rows,{g["volume_id"]:g for g in groups.values()})
    metrics["physical_defect_hits"]=sum(d["voxel_hit"] for v in per_volume for d in v["physical_defects"])
    metrics["nominal_defects"]=sum(len(v["physical_defects"]) for v in per_volume)
    sizes={}
    for volume in per_volume:
        for row in volume["physical_defects"]:
            bucket=sizes.setdefault(str(float(row["diameter_mm"])),dict(truth=0,hits=0));bucket["truth"]+=1;bucket["hits"]+=int(row["voxel_hit"])
    metrics["physical_hits_by_nominal_diameter_mm"]={key:{**value,"hit_rate":value["hits"]/value["truth"]} for key,value in sizes.items()}
    a,b,c=map(int,centers);metrics["additional_original_ellipsoid_center_matching"]=dict(tp=a,fp=b,fn=c,precision=a/(a+b) if a+b else 0.,recall=a/(a+c) if a+c else 0.,f1=2*a/(2*a+b+c) if 2*a+b+c else 0.,
        rule="one-to-one ascending original ellipsoid quadric normalized center distance <=1; all nominal defects in denominator; supplemental, not strict contour benchmark",by_diameter_mm=center_sizes)
    report=dict(status="complete",schema=SCHEMA,selection=str(predictor.path),selection_sha256=predictor.sha,
        protocol_sha256=predictor.selection["protocol_sha256"],test_used_for_selection=False,test_had_prior_v1_exposure=True,
        posthoc_development_after_previous_test_results_seen=True,nominal_ground_truth_changed=False,
        evaluation_scope="fixed common TEST20 once after exact reviewed profile freeze; not a new unseen cohort",
        inference_gt_annotations_opened=False,metrics=metrics,volumes=per_volume,views=rows,export_manifest=str(exported_path),
        validation_only_tradeoffs=predictor.selection["validation_tradeoffs"],assets=predictor.selection["assets"])
    path=directory/"frozen_test_evaluation.json";write_json(path,report)
    exported["evaluation"]=str(path);write_json(exported_path,exported);return path


def register(selection_path,manifest_path):
    predictor=FrozenLocalizer(selection_path);report_path=predictor.path.parent/"frozen_test_evaluation.json";report=read_json(report_path)
    if report.get("status")!="complete" or report["selection_sha256"]!=predictor.sha:raise ValueError("Completed fixed evaluation required")
    path=Path(manifest_path).resolve();manifest=read_json(path)
    if manifest.get("schema")!="improved_frozen_methods_v1":raise ValueError("Unknown accepted-method manifest")
    manifest["methods"]["method2_v3"]=dict(selection=M1.file_record(predictor.path),accepted_evaluation=M1.file_record(report_path),
        backend="shared PyTorch SEG proposals + local TRAIN-normal-z sphere refinement + TRAIN nonoverlap prior",assets=predictor.selection["assets"],
        posthoc_prior_v1_test_seen=True,original_method2_entry_preserved=True,prediction_gt_annotations_opened=False,
        test_export=M1.file_record(report["export_manifest"]),application_command=f'python Tools/apply-method2-localization.py apply --selection "{predictor.path}" --partition test --output <NEW_OUTPUT_DIRECTORY>')
    manifest["updated_at"]=datetime.datetime.now(datetime.timezone.utc).isoformat();write_json(path,manifest);return path


def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest="command",required=True)
    f=sub.add_parser("freeze");f.add_argument("--review",required=True);f.add_argument("--output",required=True);f.add_argument("--network-device",choices=("cuda","cpu"),default="cuda")
    a=sub.add_parser("apply");a.add_argument("--selection",required=True);a.add_argument("--output",required=True);a.add_argument("--partition",choices=("train","validation","test","all"),default="test");a.add_argument("--volume-ids",nargs="+")
    e=sub.add_parser("evaluate-frozen");e.add_argument("--selection",required=True);e.add_argument("--export",required=True)
    r=sub.add_parser("register");r.add_argument("--selection",required=True);r.add_argument("--manifest",required=True)
    args=parser.parse_args()
    if args.command=="freeze":print(freeze(args.review,args.output,args.network_device))
    elif args.command=="apply":print(FrozenLocalizer(args.selection).export(args.output,args.partition,args.volume_ids))
    elif args.command=="evaluate-frozen":print(evaluate_frozen(args.selection,args.export))
    else:print(register(args.selection,args.manifest))


if __name__=="__main__":main()
