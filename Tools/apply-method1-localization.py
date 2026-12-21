"""Freeze/apply the reviewed posthoc Method1 CAM-local raw-z localization v2.

Prediction reads completed CAM/image inputs only. TEST evaluation is separate,
guarded once per selection, and explicitly follows prior v1 TEST exposure.
"""
import argparse
import datetime
import importlib.util
from pathlib import Path
import sys
import numpy as np
from PIL import Image
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.geometry import projected_truth,source_grid
from multiview_rcnn.sparse_projection import project_sparse_mask
from multiview_rcnn.reference import NormalReference
from segmentation.evaluation import sha256,load_inference_groups

spec=importlib.util.spec_from_file_location("method1_localization_math",ROOT/"Tools/develop-method1-localization.py")
localization=importlib.util.module_from_spec(spec);spec.loader.exec_module(localization)
SCHEMA="method1_cam_local_raw_posthoc_v2"


def file_record(path):
    path=Path(path).resolve()
    return {"path":str(path),"sha256":sha256(path)}


def verify(record):
    if sha256(record["path"])!=record["sha256"]:raise ValueError(f"Frozen asset hash changed: {record['path']}")


def fresh(path):
    path=Path(path).resolve()
    if path.exists() and (not path.is_dir() or any(path.iterdir())):raise ValueError("Output must be new or empty; existing results are preserved")
    path.mkdir(parents=True,exist_ok=True)
    return path


def choose_ids(protocol,partition,volume_ids):
    if partition not in ("train","validation","test","all"):raise ValueError("Unknown partition")
    splits={name:set(protocol[name+"_volume_ids"]) for name in ("train","validation","test")}
    if any(splits[a]&splits[b] for a,b in (("train","validation"),("train","test"),("validation","test"))):raise ValueError("Frozen partitions overlap")
    allowed=set().union(*splits.values()) if partition=="all" else splits[partition]
    selected=set(volume_ids) if volume_ids is not None else allowed
    if not selected or not selected.issubset(allowed):raise ValueError("IDs must belong to the selected partition")
    return sorted(selected)


def freeze(review_path,output_directory):
    review_path=Path(review_path).resolve();review=read_json(review_path)
    if review.get("status")!="validation_only_complete_pending_parent_review" or review.get("test_used_for_current_selection") is not False or review["selected_candidate"]!="cam_local_raw_fraction_0.5_centroid":
        raise ValueError("Only the reviewed validation-selected v2 profile may be frozen")
    selected=review["comparison"]["selected_ancillary_validation"]
    if selected["metrics"]["volume_presence"]["balanced_accuracy"]<.8 or selected["metrics"]["strict_contour_iou07"]["f1"]<.4:
        raise ValueError("Reviewed localization/presence gates are not met")
    provenance=read_json(review["provenance"]["path"]);verify(review["provenance"])
    v1_record=provenance["selection"];verify(v1_record);v1=read_json(v1_record["path"])
    if v1.get("status")!="frozen_before_test" or v1.get("test_used_for_selection") is not False:raise ValueError("The original v1 selection must remain frozen")
    protocol=read_json(provenance["protocol"]["path"]);verify(provenance["protocol"])
    if sha256(v1["protocol"])!=v1["protocol_sha256"]:raise ValueError("Frozen v1 protocol differs")
    reference_record=provenance["normal_image_reference"];verify(reference_record)
    reference=read_json(reference_record["path"])
    if not set(reference["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):raise ValueError("Reference contains a non-TRAIN normal")
    source_path=Path(v1["source_run"])/"dataset.json"
    if sha256(source_path)!=v1["source_dataset_sha256"]:raise ValueError("Frozen source CAM manifest changed")
    source=read_json(source_path)
    audit=read_json(Path(provenance["audit"]["path"]))
    raw_audit_path=Path(v1["protocol"]).parent/"raw_multiview_signal_audit.json"
    priors=sorted(float(key) for key in audit["train_spherical_diameter_prior_mm"])
    if priors!=[2.,4.,6.]:raise ValueError("This reviewed profile uses TRAIN nominal2/4/6mm spheres")
    assets=[v1_record,provenance["protocol"],provenance["source_cam_manifest"],reference_record,file_record(raw_audit_path),
            file_record(review_path),review["provenance"],file_record(review_path.parent/"candidates"/(review["selected_candidate"]+".json"))]
    assets.extend(v1["templates"].values())
    assets.extend({"path":str(Path(reference_record["path"]).parent/item["path"]),"sha256":item["sha256"]} for item in reference["conditions"].values())
    runtime=[ROOT/"Tools/apply-method1-localization.py",ROOT/"Tools/develop-method1-localization.py",ROOT/"Tools/develop-method1.py",
        *[ROOT/"Implement/multiview_rcnn"/name for name in ("geometry.py","signals.py","sparse_projection.py","evaluation.py","reference.py","dataset.py")],
        ROOT/"Implement/segmentation/data.py",ROOT/"Implement/segmentation/evaluation.py"]
    assets.extend(file_record(path) for path in runtime)
    backbones=sorted({view["model_path"] for group in source["groups"] for view in group.get("views",[]) if view.get("model_path")})
    assets.extend(file_record(path) for path in backbones)
    assets=list({str(Path(item["path"]).resolve()):item for item in assets}.values())
    for item in assets:verify(item)
    output=fresh(output_directory)
    selection={"schema":SCHEMA,"status":"frozen_before_test","version":2,
        "frozen_at":datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "posthoc_development_after_previous_test_results_seen":True,"test_used_for_v2_selection":False,
        "test_had_prior_v1_exposure":True,"nominal_ground_truth_changed":False,
        "selection_scope":"VALIDATION20 strict native contour IoU>=.7 F1; TRAIN-only normal reference and2/4/6mm prior",
        "source_v1_selection":v1_record,"protocol":v1["protocol"],"protocol_sha256":v1["protocol_sha256"],
        "source_cam_manifest":file_record(source_path),"normal_reference":reference_record,
        "profile":review["selected_profile"],"diameter_prior_mm":priors,
        "TRAIN_diameter_prior_counts":audit["train_spherical_diameter_prior_mm"],
        "TRAIN_raw_normal_statistics":read_json(raw_audit_path)["summary"]["mean_z"],
        "validation":selected,"review":file_record(review_path),"assets":assets,
        "libraries":provenance["libraries"],"runtime_code":[file_record(path) for path in runtime],
        "prediction_contract":"v1 CAM gate/proposals; native TRAIN-normal z only refines predicted5mm neighborhoods; center shift<=2mm; semantic sphere union"}
    path=output/"frozen_selection.json";write_json(path,selection)
    write_json(output/"freeze_receipt.json",{"selection":str(path),"selection_sha256":sha256(path),
        "profile":review["selected_candidate"],"frozen_before_v2_test":True,"posthoc_prior_v1_test_seen":True})
    return path


class FrozenLocalizer:
    def __init__(self,selection_path,expected_sha256=None):
        torch.set_num_threads(4)
        self.path=Path(selection_path).resolve();self.sha=sha256(self.path)
        receipt=read_json(self.path.parent/"freeze_receipt.json")
        if self.sha!=receipt["selection_sha256"] or (expected_sha256 is not None and self.sha!=expected_sha256.lower()):raise ValueError("Frozen v2 selection hash changed")
        self.selection=read_json(self.path)
        if self.selection.get("schema")!=SCHEMA or self.selection.get("status")!="frozen_before_test" or self.selection.get("test_used_for_v2_selection") is not False:raise ValueError("An explicitly frozen posthoc v2 selection is required")
        for item in self.selection["assets"]:verify(item)
        self.v1=read_json(self.selection["source_v1_selection"]["path"])
        self.protocol=read_json(self.selection["protocol"])
        self.entries={(g["volume_id"],int(g["photons"])):g for g in read_json(self.selection["source_cam_manifest"]["path"])["groups"]}
        self.mean,self.std,self.upper=[np.load(self.v1["templates"][key]["path"]) for key in ("mean","std","upper")]
        self.deviation=np.maximum(self.std,self.v1["std_floor"])
        self.reference=NormalReference(self.selection["normal_reference"]["path"])

    def predict(self,group):
        """Camera/CAM/image inputs only; no annotation file or target is read."""
        entry=self.entries[group["volume_id"],int(group["photons"])]
        if entry.get("status")!="complete":raise ValueError("A selected source CAM group is incomplete")
        metadata=read_json(entry["normalized_volume_metadata"])
        localization.anc.volume_tools.grid_contract(metadata);grid=source_grid(metadata)
        raw=np.fromfile(entry["normalized_volume"],dtype="<f4").reshape(grid.size[::-1])
        coverage=np.fromfile(entry["normalization_coverage"],dtype="<f4").reshape(grid.size[::-1])
        if raw.shape!=self.mean.shape or not np.isfinite(raw).all() or not np.isfinite(coverage).all():raise ValueError("Source CAM/reference dimensions or finite data changed")
        support=coverage>=coverage.max()*.999
        score=localization.anc.transform(raw,self.mean,self.deviation,self.upper,support,self.v1["kind"])
        bins=self.v1["histogram_bins"];histogram=np.bincount(np.minimum((score*(bins-1)).astype(np.int32),bins-1).ravel(),minlength=bins)
        feature=self.v1["selected"]["presence_feature"]
        value=float(score.max()) if feature=="maximum" else localization.anc.top_mean(histogram,int(feature[3:feature.index("_")]))
        accepted=bool(value>np.float32(self.v1["selected"]["presence_threshold"]))
        objects=[];proposals=[]
        if accepted:
            _,proposals=localization.candidate_mask(score,grid,support,self.selection["profile"],self.selection["diameter_prior_mm"])
            images=[]
            for view in group["views"]:
                with Image.open(view["image"]) as image:pixels=np.array(image,dtype=np.float32)
                images.append(self.reference.standardize(pixels,group,view))
            mask,objects=localization.refine_with_raw_local(np.asarray(images,dtype=np.float32)[:,None],group,proposals,
                grid,support,self.selection["profile"],self.selection["diameter_prior_mm"])
        else:mask=np.zeros(grid.size[::-1],dtype=bool)
        decision={"presence_gate_accepted":accepted,"presence_feature":feature,"presence_feature_value":value,
            "presence_threshold":self.v1["selected"]["presence_threshold"],"predicted_defect":bool(mask.any()),
            "CAM_proposals":len(proposals),"fitted_spheres":len(objects)}
        return {"grid":grid,"score":score,"mask":mask,"coverage":coverage,"objects":objects,"decision":decision,"source":entry,"metadata":metadata}

    def export(self,output_directory,partition="test",volume_ids=None):
        identifiers=choose_ids(self.protocol,partition,volume_ids);output=fresh(output_directory)
        groups=load_inference_groups(self.selection["protocol"],identifiers)
        manifest={"status":"running","schema":SCHEMA,"method":"method1_v2","partition":partition,
            "execution_mode":"frozen_prediction_only","inference_gt_annotations_opened":False,
            "training_or_calibration_performed":False,"posthoc_development_after_previous_test_results_seen":True,
            "frozen_selection":str(self.path),"frozen_selection_sha256":self.sha,
            "source_data_generation_directory":self.protocol["source_data_generation_directory"],
            "groups_expected":len(groups),"groups_completed":0,"groups":[]}
        write_json(output/"dataset.json",manifest)
        for index,group in enumerate(groups,1):
            result=self.predict(group);folder=output/group["volume_id"]/f"photons_{group['photons']}";folder.mkdir(parents=True)
            for name,array in (("fused_score",result["score"]),("fused_mask",result["mask"])):
                np.asarray(array,dtype="<f4").tofile(folder/(name+".raw"))
                write_json(folder/(name+".json"),{**result["metadata"],"result_stage":name,"threshold_applied":name=="fused_mask",
                    "frozen_selection_sha256":self.sha,"profile_schema":SCHEMA,"posthoc_prior_v1_test_seen":True,
                    "score_semantics":"v1 bounded CAM envelope residual for proposals; final mask uses frozen local raw-z sphere refinement",
                    "inference_gt_annotations_opened":False,**result["decision"]})
            write_json(folder/"fitted_spheres.json",{"grid":result["grid"].metadata(),"objects":result["objects"],"profile":self.selection["profile"]})
            entry=result["source"]
            manifest["groups"].append({"status":"complete","volume_id":group["volume_id"],"photons":group["photons"],
                "fused_score":str(folder/"fused_score.raw"),"fused_mask":str(folder/"fused_mask.raw"),
                "fused_volume_metadata":str(folder/"fused_mask.json"),"fitted_spheres":str(folder/"fitted_spheres.json"),
                "normalization_coverage":file_record(entry["normalization_coverage"]),"decision":result["decision"],
                "predicted_voxels":int(result["mask"].sum()),"source_volume_metadata":entry["source_volume_metadata"],
                "source_inputs":{"CAM":file_record(entry["normalized_volume"]),"CAM_metadata":file_record(entry["normalized_volume_metadata"]),
                    "native_images":[{"view_index":view["view_index"],**file_record(view["image"])} for view in group["views"]] if result["decision"]["presence_gate_accepted"] else []}})
            manifest["groups_completed"]=index;write_json(output/"dataset.json",manifest)
            print(f"Frozen M1v2 apply {index}/{len(groups)}: {group['volume_id']}",flush=True)
        if sha256(self.path)!=self.sha:raise ValueError("Frozen selection changed during prediction")
        manifest["status"]="complete";write_json(output/"dataset.json",manifest)
        return output/"dataset.json"


def center_matches(defects,objects):
    candidates=[]
    for left,defect in enumerate(defects):
        radius=float(defect["diameter_mm"])/2
        for right,item in enumerate(objects):
            distance=float(np.linalg.norm(np.asarray(defect["center_mm"])-np.asarray(item["center_mm"])))
            if distance<=radius:candidates.append((distance/radius,left,right,distance))
    candidates.sort();used_truth=set();used_prediction=set();matches=[]
    for normalized,left,right,distance in candidates:
        if left in used_truth or right in used_prediction:continue
        used_truth.add(left);used_prediction.add(right)
        matches.append({"truth_index":left,"prediction_index":right,"distance_mm":distance,"distance_over_nominal_radius":normalized})
    tp=len(matches);fp=len(objects)-tp;fn=len(defects)-tp
    return {"tp":tp,"fp":fp,"fn":fn,"matches":matches}


def evaluate_frozen(selection_path,export_directory):
    predictor=FrozenLocalizer(selection_path);directory=predictor.path.parent
    report_path=directory/"frozen_test_evaluation.json"
    if report_path.exists() or (directory/"test_evaluation_started.json").exists():raise ValueError("Posthoc TEST evaluation already started/completed; never use it to tune this profile")
    write_json(directory/"test_evaluation_started.json",{"selection_sha256":predictor.sha,"started_at":datetime.datetime.now(datetime.timezone.utc).isoformat(),"posthoc_v1_test_previously_seen":True})
    export_path=predictor.export(export_directory,"test")
    exported=read_json(export_path);groups=load_inference_groups(predictor.selection["protocol"],predictor.protocol["test_volume_ids"])
    groups={(g["volume_id"],g["photons"]):g for g in groups}
    rows=[];volumes=[];presence=np.zeros(4,np.int64);voxel=np.zeros(4,np.int64);centers=np.zeros(3,np.int64)
    for entry in exported["groups"]:
        group=groups[entry["volume_id"],entry["photons"]]
        source=predictor.entries[entry["volume_id"],entry["photons"]]
        annotations=read_json(source["source_defects"])
        if annotations.get("coordinate_system")!="volume_centered_mm":raise ValueError("Original nominal GT must remain in world coordinates")
        group["defects"]=annotations["defects"]
        grid=source_grid(read_json(entry["fused_volume_metadata"]));mask=np.fromfile(entry["fused_mask"],dtype="<f4").reshape(grid.size[::-1]).astype(bool)
        objects=read_json(entry["fitted_spheres"])["objects"]
        current=localization.validate_mask(group,mask,grid);rows.extend(current)
        truth=bool(group["defects"]);predicted=bool(mask.any());presence+=np.array([truth and predicted,not truth and predicted,truth and not predicted,not truth and not predicted],np.int64)
        full_truth,_=localization.anc.volume_tools.ground_truth({"id":group["volume_id"],"size":np.asarray(grid.size),"matrix":np.diag(grid.spacing),"origin":grid.origin,"defects":group["defects"]})
        tp=int(np.count_nonzero(mask&full_truth));fp=int(mask.sum())-tp;fn=int(full_truth.sum())-tp;tn=mask.size-tp-fp-fn;voxel+=np.array([tp,fp,fn,tn],np.int64)
        physical=localization.physical_hits(group,mask,grid,objects);matched=center_matches(group["defects"],objects)
        centers+=np.array([matched[key] for key in ("tp","fp","fn")],np.int64)
        volumes.append({"volume_id":group["volume_id"],"photons":group["photons"],"has_defect":truth,"predicted_defect":predicted,
            "foreground_voxel_metrics":localization.metric_counts(tp,fp,fn,tn),"physical_defects":physical,"additional_3d_center_matching":matched})
        print(f"Posthoc M1v2 fixed TEST measurement: {group['volume_id']}",flush=True)
    metrics=localization.aggregate(rows,presence)
    metrics["foreground_voxel_metrics"]=localization.metric_counts(*voxel)
    metrics["strict_recall_by_nominal_diameter_mm"]=localization.size_recall(rows,{g["volume_id"]:g for g in groups.values()})
    a,b,c=(int(v) for v in centers)
    metrics["additional_3d_center_matching"]={"tp":a,"fp":b,"fn":c,"precision":a/(a+b) if a+b else 0.,"recall":a/(a+c) if a+c else 0.,"f1":2*a/(2*a+b+c) if 2*a+b+c else 0.,
        "rule":"one-to-one ascending normalized center distance; eligible if distance <= original nominal GT radius; includes all nominal defects",
        "is_strict_contour_benchmark":False}
    metrics["physical_defect_hits"]=sum(d["voxel_hit"] for v in volumes for d in v["physical_defects"])
    metrics["nominal_defects"]=sum(len(v["physical_defects"]) for v in volumes)
    metrics["physical_hit_definition"]="at least one positive reconstruction-grid center within each original nominal GT sphere; all nominal defects in denominator"
    report={"status":"complete","schema":SCHEMA,"selection":str(predictor.path),"selection_sha256":predictor.sha,
        "protocol_sha256":predictor.selection["protocol_sha256"],"posthoc_development_after_previous_test_results_seen":True,
        "test_used_for_v2_selection":False,"test_had_prior_v1_exposure":True,"nominal_ground_truth_changed":False,
        "evaluation_scope":"fixed common TEST20 once after v2 freeze; explicitly posthoc, not a blind new cohort",
        "metrics":metrics,"volumes":volumes,"views":rows,"export_manifest":str(export_path),"assets":predictor.selection["assets"]}
    if sha256(predictor.path)!=predictor.sha:raise ValueError("Selection changed during evaluation")
    write_json(report_path,report);exported["evaluation"]=str(report_path);write_json(export_path,exported)
    return report_path


def register(selection_path,deployment_path):
    predictor=FrozenLocalizer(selection_path);report_path=predictor.path.parent/"frozen_test_evaluation.json"
    report=read_json(report_path)
    if report.get("status")!="complete" or report.get("selection_sha256")!=predictor.sha:raise ValueError("The fixed posthoc evaluation must complete before registration")
    path=Path(deployment_path).resolve();deployment=read_json(path) if path.exists() else {"schema":"improved_frozen_methods_v1","methods":{}}
    if deployment.get("schema")!="improved_frozen_methods_v1":raise ValueError("Unknown deployment schema")
    deployment["methods"]["method1_v2"]={"selection":file_record(predictor.path),"accepted_evaluation":file_record(report_path),
        "backend":"existing ANC CAM proposals + TRAIN-normal native raw-z local sphere refinement",
        "posthoc_prior_v1_test_seen":True,"original_method1_entry_preserved":True,"assets":predictor.selection["assets"],
        "test_export":file_record(report["export_manifest"]),"prediction_gt_annotations_opened":False,
        "application_command":f'python Tools/apply-method1-localization.py apply --selection "{predictor.path}" --partition test --output <NEW_OUTPUT_DIRECTORY>'}
    deployment["updated_at"]=datetime.datetime.now(datetime.timezone.utc).isoformat();write_json(path,deployment)
    return path


def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest="command",required=True)
    frozen=sub.add_parser("freeze");frozen.add_argument("--review",required=True);frozen.add_argument("--output",required=True)
    apply=sub.add_parser("apply");apply.add_argument("--selection",required=True);apply.add_argument("--output",required=True)
    apply.add_argument("--partition",choices=("test","train","validation","all"),default="test");apply.add_argument("--volume-ids",nargs="+");apply.add_argument("--selection-sha256")
    evaluate=sub.add_parser("evaluate-frozen");evaluate.add_argument("--selection",required=True);evaluate.add_argument("--export",required=True)
    deployment=sub.add_parser("register");deployment.add_argument("--selection",required=True);deployment.add_argument("--manifest",required=True)
    args=parser.parse_args()
    if args.command=="freeze":print(freeze(args.review,args.output))
    elif args.command=="apply":print(FrozenLocalizer(args.selection,args.selection_sha256).export(args.output,args.partition,args.volume_ids))
    elif args.command=="evaluate-frozen":print(evaluate_frozen(args.selection,args.export))
    else:print(register(args.selection,args.manifest))


if __name__=="__main__":main()
