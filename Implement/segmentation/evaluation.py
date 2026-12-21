"""Independent SEG volume validation and frozen, once-only test evaluation."""
import datetime
import hashlib
from pathlib import Path
import numpy as np
import torch
from PIL import Image

from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.geometry import projected_truth,targets_on_grid
from multiview_rcnn.reference import NormalReference
from .data import input_channels,load_development_groups,resolve
from .fusion import fuse_probabilities,calibrate_volume_thresholds
from .model import ResidualUNet
from .training import SCHEMA,counts,validation_prediction


def sha256(path):
    digest=hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda:stream.read(1024*1024),b""):
            digest.update(chunk)
    return digest.hexdigest()


def load_inference_groups(protocol_path,volume_ids):
    """Load completed camera/image inputs without opening any GT annotations."""
    protocol_path=Path(protocol_path).resolve();protocol=read_json(protocol_path)
    selected=set(volume_ids)
    known=set().union(*(set(protocol[name+"_volume_ids"]) for name in ("train","validation","test")))
    if not selected or not selected.issubset(known):
        raise ValueError("Inference IDs must belong to the frozen source protocol")
    source=resolve(protocol_path.parent,protocol["source_data_generation_directory"])
    preprocessing=resolve(protocol_path.parent,protocol["source_preprocessing_directory"])
    for path,expected in ((source/"dataset.json",protocol.get("source_dataset_sha256")),
                          (preprocessing/"dataset.json",protocol.get("source_preprocessing_dataset_sha256"))):
        if expected and sha256(path)!=expected:
            raise ValueError("Frozen source manifest hash changed")
    source_data=read_json(source/"dataset.json");prepared=read_json(preprocessing/"dataset.json")
    if source_data.get("status")!="complete" or prepared.get("status")!="complete" or prepared.get("geometry_preserved") is not True or resolve(preprocessing,prepared["source_data_generation_directory"])!=source:
        raise ValueError("Completed, geometry-preserving source/preprocessing inputs are required")
    projection_path=resolve(preprocessing,prepared["projections_manifest"])
    projections=read_json(projection_path)
    if projections.get("status")!="complete":
        raise ValueError("Source projections are incomplete")
    volumes={v["id"]:v for v in source_data["volumes"]};groups={}
    for view in projections["projections"]:
        identifier=view["volume_id"]
        if identifier not in selected:continue
        key=(identifier,int(view["photons"]))
        if key not in groups:
            volume=volumes[identifier]
            configuration_path=resolve(source,volume["configuration"])
            configuration=read_json(configuration_path)
            detector,geometry=configuration["detector"],configuration["geometry"]
            metadata_path=resolve(source,volume["metadata_path"])
            groups[key]={"volume_id":identifier,"photons":key[1],"metadata":read_json(metadata_path),
                "metadata_path":str(metadata_path),"configuration_path":str(configuration_path),
                "expected_view_count":int(configuration["acquisition"]["view_count"]),
                "camera":{"size":[int(v) for v in detector["size"]],"pitch":detector["pixel_pitch_mm"],
                    "sod":float(geometry["sdo_mm"]),"entrance_sdd":float(geometry["sdd_mm"])-float(detector.get("thickness_mm",1))/2,
                    "axis":configuration["acquisition"].get("rotation_axis","z")},"views":[]}
        group=groups[key]
        if view.get("status")!="complete" or view.get("rotation_axis",group["camera"]["axis"])!=group["camera"]["axis"]:
            raise ValueError("An inference projection is incomplete or mismatches the camera")
        group["views"].append({"view_index":int(view["view_index"]),"gantry_angle_deg":float(view["gantry_angle_deg"]),
            "scan_z_mm":float(view["scan_z_mm"]),"image":str(resolve(projection_path.parent,view["preprocessed_image_path"]))})
    if {key[0] for key in groups}!=selected:
        raise ValueError("Selected inference volumes are incomplete")
    for group in groups.values():
        group["views"].sort(key=lambda v:v["view_index"])
        if len(group["views"])!=group["expected_view_count"] or len({v["view_index"] for v in group["views"]})!=len(group["views"]):
            raise ValueError("Inference requires every source view exactly once")
    return sorted(groups.values(),key=lambda g:(g["volume_id"],g["photons"]))


def predict_source_images(model,reference,group,input_contract,device="cuda"):
    """Image-only model forward: geometry chooses input channels, never targets."""
    features=[]
    for view in group["views"]:
        with Image.open(view["image"]) as image:
            pixels=np.array(image,dtype=np.float32)
        features.append(input_channels(pixels,reference,group,view,input_contract["intensity_window"],input_contract["clip_z"]))
    # Keep the frozen native-image/cache precision contract exactly paired.
    return validation_prediction(model,np.asarray(features,dtype=np.float16),list(range(len(features))),torch.device(device))


def presence_counts(tp,fp,fn,tn):
    result=counts(tp,fp,fn,tn)
    result["balanced_accuracy"]=(tp/(tp+fn)+tn/(tn+fp))/2
    result["accuracy"]=(tp+tn)/(tp+fp+fn+tn)
    result["specificity"]=tn/(tn+fp)
    return result


def supported_score(score,coverage,view_count,minimum_fraction):
    """Camera-only support policy; GT and metric domain are never cropped."""
    if not 0<minimum_fraction<=1 or view_count<1:
        raise ValueError("Coverage fraction must be in (0,1] and view count positive")
    score=np.asarray(score,dtype=np.float32)
    coverage=np.asarray(coverage,dtype=np.float32)
    if score.shape!=coverage.shape:
        raise ValueError("Score and coverage shapes differ")
    return np.where(coverage>=view_count*minimum_fraction-1e-6,score,0).astype(np.float32)


def evaluate_policy(records,presence_threshold,localization_threshold,minimum_fraction,physical_hits=False):
    voxel=np.zeros(4,dtype=np.int64);presence=np.zeros(4,dtype=np.int64)
    rows=[];total_hits=total_defects=0
    for record in records:
        score=supported_score(record["score"],record["coverage"],record["view_count"],minimum_fraction)
        accepted=bool(score.max()>np.float32(presence_threshold))
        prediction=(score>np.float32(localization_threshold))&accepted
        truth=record["truth"]
        tp=int(np.count_nonzero(prediction&truth));fp=int(prediction.sum())-tp
        fn=int(truth.sum())-tp;tn=truth.size-tp-fp-fn
        voxel+=np.array([tp,fp,fn,tn],dtype=np.int64)
        predicted=bool(prediction.any());actual=record["has_defect"]
        presence+=np.array([predicted and actual,predicted and not actual,
                            not predicted and actual,not predicted and not actual],dtype=np.int64)
        row={"volume_id":record["volume_id"],"has_defect":actual,"predicted_defect":predicted,
             "presence_gate_accepted":accepted,"maximum_supported_score":float(score.max()),
             "voxel_metrics":counts(tp,fp,fn,tn),"predicted_voxels":int(prediction.sum())}
        if physical_hits:
            defects=record["group"]["defects"]
            _,masks,excluded=targets_on_grid(defects,record["grid"])
            hits=[bool(np.count_nonzero(prediction&mask.astype(bool))) for mask in masks]
            row.update(nominal_defects=len(defects),defect_hits=sum(hits),
                       sampled_defects=len(masks),excluded_defect_ids=excluded)
            total_hits+=sum(hits);total_defects+=len(defects)
        rows.append(row)
    result={"presence_metrics":presence_counts(*(int(v) for v in presence)),
            "voxel_metrics":counts(*(int(v) for v in voxel)),"volumes":rows,
            "metric_domain":"entire detector-FOV reconstruction grid; all GT retained outside predictor support",
            "coverage_policy":{"minimum_fraction":minimum_fraction,"denominator":"all acquired source views"},
            "presence_threshold":float(presence_threshold),"localization_threshold":float(localization_threshold),
            "normal_mean_false_positive_voxels":float(np.mean([r["predicted_voxels"] for r in rows if not r["has_defect"]])),
            "defective_macro_dice":float(np.mean([r["voxel_metrics"]["dice"] for r in rows if r["has_defect"]]))}
    if physical_hits:
        result.update(physical_defects=total_defects,physical_defect_hits=total_hits,
                      physical_defect_hit_rate=total_hits/total_defects if total_defects else None,
                      physical_hit_definition="at least one predicted-positive sampled GT voxel; all nominal defects in denominator")
    return result


def validate_3d(prediction_manifest,output_directory,grid_size=(80,80,80),coverage_fractions=(.5,.75,1.0)):
    torch.set_num_threads(4)
    prediction_manifest=Path(prediction_manifest).resolve();predictions=read_json(prediction_manifest)
    if predictions.get("status")!="complete" or not predictions.get("2d_threshold_not_applied"):
        raise ValueError("Complete raw soft validation predictions are required")
    contract=predictions["input_contract"]
    if sha256(contract["protocol"])!=contract["protocol_sha256"] or sha256(contract["reference"])!=contract["reference_sha256"]:
        raise ValueError("Frozen protocol/reference provenance changed")
    protocol,groups,_=load_development_groups(contract["protocol"])
    selected=sorted([g for g in groups if g["split"]=="validation"],key=lambda g:(g["volume_id"],g["photons"]))
    rows=predictions["rows"]
    if any(r["split"]!="validation" for r in rows) or {r["volume_id"] for r in rows}!=set(protocol["validation_volume_ids"]):
        raise ValueError("Volume calibration accepts the complete frozen validation set only")
    checkpoint=Path(predictions["checkpoint"]);checkpoint_sha=sha256(checkpoint)
    saved=torch.load(checkpoint,map_location="cpu",weights_only=True)
    if saved.get("schema")!=SCHEMA or saved["epoch"]!=predictions["epoch"] or saved["contract"]["input_contract"]!=contract:
        raise ValueError("Probability maps and checkpoint provenance differ")
    probability_path=Path(predictions["probabilities"])
    probability_sha=sha256(probability_path)
    probabilities=np.load(probability_path,mmap_mode="r")
    if list(probabilities.shape)!=predictions["shape"] or probabilities.shape[:2]!=(len(rows),1):
        raise ValueError("Validation probability shape differs from manifest")
    output=Path(output_directory).resolve();output.mkdir(parents=True,exist_ok=True)
    records=[];exports=[]
    for index,group in enumerate(selected,1):
        matches=[i for i,r in enumerate(rows) if (r["volume_id"],r["photons"])==(group["volume_id"],group["photons"])]
        if [rows[i]["view_index"] for i in matches]!=[v["view_index"] for v in group["views"]]:
            raise ValueError("Every view must occur exactly once, in acquisition order")
        score,coverage,grid=fuse_probabilities(group,np.asarray(probabilities[matches,0]),grid_size=grid_size)
        _,masks,_=targets_on_grid(group["defects"],grid)
        truth=np.any(masks.astype(bool),axis=0) if len(masks) else np.zeros(score.shape,dtype=bool)
        folder=output/group["volume_id"]/f"photons_{group['photons']}";folder.mkdir(parents=True,exist_ok=True)
        np.save(folder/"fused_score.npy",score);np.save(folder/"coverage.npy",coverage)
        np.save(folder/"truth.npy",truth)
        write_json(folder/"grid.json",grid.metadata())
        records.append({"volume_id":group["volume_id"],"score":score,"coverage":coverage,"truth":truth,
                        "view_count":len(group["views"]),"has_defect":bool(group["defects"]),"split":"validation",
                        "group":group,"grid":grid})
        exports.append({"volume_id":group["volume_id"],"photons":group["photons"],"directory":str(folder),
                        "source_defects":group["defects_path"],"view_count":len(group["views"])})
        print(f"SEG VALIDATION fusion {index}/{len(selected)}: {group['volume_id']}",flush=True)
    probabilities._mmap.close()
    candidates={}
    for fraction in coverage_fractions:
        source=[{**r,"score":supported_score(r["score"],r["coverage"],r["view_count"],fraction)} for r in records]
        calibration=calibrate_volume_thresholds(source)
        profiles=calibration["profiles"]
        combined=evaluate_policy(records,profiles["presence"]["threshold"],profiles["localization"]["threshold"],fraction)
        candidates[str(float(fraction))]={"minimum_coverage_fraction":fraction,"calibration":calibration,"combined":combined}
    selected_key=max(candidates,key=lambda key:(candidates[key]["combined"]["presence_metrics"]["balanced_accuracy"]>=.8,
                    candidates[key]["combined"]["voxel_metrics"]["dice"],
                    candidates[key]["combined"]["presence_metrics"]["balanced_accuracy"],float(key)))
    chosen=candidates[selected_key]
    chosen["combined"]=evaluate_policy(records,chosen["combined"]["presence_threshold"],
        chosen["combined"]["localization_threshold"],chosen["minimum_coverage_fraction"],physical_hits=True)
    if sha256(checkpoint)!=checkpoint_sha or sha256(probability_path)!=probability_sha:
        raise ValueError("Training changed the selected checkpoint/probabilities during calibration")
    report={"status":"validation_only_complete","schema":SCHEMA,"backend_migration":saved["contract"]["backend_migration"],
            "prediction_manifest":str(prediction_manifest),"checkpoint":str(checkpoint),"checkpoint_sha256":checkpoint_sha,
            "probabilities_sha256":probability_sha,"epoch":saved["epoch"],"input_contract":contract,
            "grid_size_xyz":list(grid_size),"fusion":"calibrated bilinear soft probabilities, normalized by all valid source-view observations; no 2D threshold",
            "test_images_or_annotations_opened":False,"validation_volume_ids":protocol["validation_volume_ids"],
            "selection_scope":"validation-only coverage fraction, presence threshold, localization threshold",
            "selection_rule":"among presence BA >= 0.8 choose largest gated foreground micro Dice; otherwise best gated Dice",
            "selected_candidate":selected_key,"selected":chosen["combined"],"candidates":candidates,"exports":exports,
            "validation_2d":saved["validation"]}
    write_json(output/"calibration.json",report)
    return output/"calibration.json"


def freeze(calibration_path,selection_path,min_presence_ba=.8,min_voxel_dice=.427):
    selection_path=Path(selection_path).resolve()
    if selection_path.exists():
        raise ValueError("Frozen selection already exists; never replace it after test evaluation")
    calibration_path=Path(calibration_path).resolve();calibration=read_json(calibration_path)
    selected=calibration["selected"]
    if calibration.get("status")!="validation_only_complete" or calibration.get("test_images_or_annotations_opened") is not False:
        raise ValueError("Complete validation-only calibration is required")
    if selected["presence_metrics"]["balanced_accuracy"]<min_presence_ba or selected["voxel_metrics"]["dice"]<min_voxel_dice:
        raise ValueError("Validation gates not met; test data must remain unopened")
    contract=calibration["input_contract"]
    if sha256(contract["protocol"])!=contract["protocol_sha256"] or sha256(contract["reference"])!=contract["reference_sha256"] or sha256(calibration["checkpoint"])!=calibration["checkpoint_sha256"]:
        raise ValueError("Frozen input/model provenance changed")
    selection={"status":"frozen_before_test","schema":SCHEMA,
               "frozen_at":datetime.datetime.now(datetime.timezone.utc).isoformat(),
               "calibration":str(calibration_path),"calibration_sha256":sha256(calibration_path),
               "checkpoint":calibration["checkpoint"],"checkpoint_sha256":calibration["checkpoint_sha256"],
               "input_contract":contract,"grid_size_xyz":calibration["grid_size_xyz"],
               "selected":selected,"validation_2d":calibration["validation_2d"],
               "test_used_for_selection":False,"backend_migration":calibration["backend_migration"],
               "working_gates":{"presence_balanced_accuracy":min_presence_ba,"foreground_voxel_dice":min_voxel_dice}}
    write_json(selection_path,selection)
    return selection_path


def evaluate_frozen(selection_path,export_directory,device="cuda"):
    """Open TEST only after a frozen, validation-qualified selection exists."""
    torch.set_num_threads(4)
    selection_path=Path(selection_path).resolve();selection_sha=sha256(selection_path)
    selection=read_json(selection_path)
    if selection.get("status")!="frozen_before_test" or selection.get("test_used_for_selection") is not False:
        raise ValueError("A validation-qualified selection frozen before test is required")
    report_path=selection_path.parent/"frozen_test_evaluation.json"
    if report_path.exists():
        raise ValueError("This frozen model already evaluated TEST; never use TEST as a development loop")
    contract=selection["input_contract"]
    if sha256(contract["protocol"])!=contract["protocol_sha256"] or sha256(contract["reference"])!=contract["reference_sha256"] or sha256(selection["checkpoint"])!=selection["checkpoint_sha256"] or sha256(selection["calibration"])!=selection["calibration_sha256"]:
        raise ValueError("Frozen protocol/reference/model/calibration provenance changed")
    export=Path(export_directory).resolve();export.mkdir(parents=True,exist_ok=True)
    write_json(export/"selection_reference.json",{"selection":str(selection_path),"sha256":selection_sha})
    # This audit artifact is written before opening any held-out annotations.
    write_json(export/"evaluation_started.json",{"status":"started","selection_sha256":selection_sha,
        "started_at":datetime.datetime.now(datetime.timezone.utc).isoformat(),"scope":"frozen common TEST once"})
    protocol,groups,window=load_development_groups(contract["protocol"],include_test=True)
    groups=[g for g in groups if g["split"]=="test"]
    if {g["volume_id"] for g in groups}!=set(protocol["test_volume_ids"]):
        raise ValueError("Common held-out test set is incomplete")
    if set(protocol["test_volume_ids"])&(set(protocol["train_volume_ids"])|set(protocol["validation_volume_ids"])):
        raise ValueError("Test overlaps development volumes")
    saved=torch.load(selection["checkpoint"],map_location="cpu",weights_only=True)
    if saved.get("schema")!=SCHEMA or saved["contract"]["input_contract"]!=contract:
        raise ValueError("Frozen model input contract differs")
    reference=NormalReference(contract["reference"])
    device=torch.device(device)
    model=ResidualUNet(**saved["contract"]["model_config"]).to(device)
    model.load_state_dict(saved["state_dict"]);model.eval()
    selected=selection["selected"]
    fraction=selected["coverage_policy"]["minimum_fraction"]
    presence_threshold=selected["presence_threshold"];localization_threshold=selected["localization_threshold"]
    pixel_threshold=selection["validation_2d"]["threshold"]
    records=[];entries=[];pixel_counts=np.zeros(4,dtype=np.int64)
    manifest={"status":"running","method":"method2_pytorch_shared_seg_v1","backend_migration":selection["backend_migration"],
        "evaluation_scope":"common frozen TEST only","frozen_selection":str(selection_path),"frozen_selection_sha256":selection_sha,
        "source_data_generation_directory":protocol["source_data_generation_directory"],
        "groups_expected":len(groups),"groups_completed":0,"groups":[]}
    write_json(export/"dataset.json",manifest)
    for index,group in enumerate(groups,1):
        features=[];pixel_truth=[]
        for view in group["views"]:
            with Image.open(view["image"]) as image:
                pixels=np.array(image,dtype=np.float32)
            features.append(input_channels(pixels,reference,group,view,window,contract["clip_z"]))
            instances=projected_truth(group["defects"],group["camera"],view)
            pixel_truth.append(np.any(np.asarray(instances),axis=0) if instances else np.zeros(pixels.shape,dtype=bool))
        # Match the prepared development cache's float16 storage precision.
        images=np.asarray(features,dtype=np.float16)
        probabilities=validation_prediction(model,images,list(range(len(images))),device)
        pixel_truth=np.asarray(pixel_truth,dtype=bool)[:,None]
        pixel_prediction=probabilities>np.float32(pixel_threshold)
        tp=int(np.count_nonzero(pixel_prediction&pixel_truth));fp=int(pixel_prediction.sum())-tp
        fn=int(pixel_truth.sum())-tp;tn=pixel_truth.size-tp-fp-fn
        pixel_counts+=np.array([tp,fp,fn,tn],dtype=np.int64)
        score,coverage,grid=fuse_probabilities(group,probabilities[:,0],grid_size=tuple(selection["grid_size_xyz"]))
        _,masks,_=targets_on_grid(group["defects"],grid)
        truth=np.any(masks.astype(bool),axis=0) if len(masks) else np.zeros(score.shape,dtype=bool)
        records.append({"volume_id":group["volume_id"],"score":score,"coverage":coverage,"truth":truth,
            "view_count":len(group["views"]),"has_defect":bool(group["defects"]),"split":"test","group":group,"grid":grid})
        supported=supported_score(score,coverage,len(group["views"]),fraction)
        accepted=bool(supported.max()>np.float32(presence_threshold))
        prediction=(supported>np.float32(localization_threshold))&accepted
        folder=export/group["volume_id"]/f"photons_{group['photons']}";folder.mkdir(parents=True,exist_ok=True)
        np.save(folder/"probabilities_2d.npy",probabilities)
        np.asarray(supported,dtype="<f4").tofile(folder/"fused_score.raw")
        np.asarray(prediction,dtype="<f4").tofile(folder/"fused_mask.raw")
        np.asarray(coverage,dtype="<f4").tofile(folder/"coverage.raw")
        metadata={**grid.metadata(),"coordinate_system":"volume_centered_mm","coverage_policy":selected["coverage_policy"],
            "metric_domain":"entire reconstruction grid; unsupported GT remains false-negative",
            "frozen_selection_sha256":selection_sha,"foreground_probability_fusion":"mean of all valid calibrated view probabilities"}
        for name in ("fused_score","fused_mask","coverage"):
            write_json(folder/(name+".json"),{**metadata,"result_stage":name,
                "threshold_applied":name=="fused_mask","presence_gate_accepted":accepted})
        entries.append({"status":"complete","volume_id":group["volume_id"],"photons":group["photons"],
            "source_volume_metadata":group["metadata_path"],"source_defects":group["defects_path"],
            "fused_score":str(folder/"fused_score.raw"),"fused_mask":str(folder/"fused_mask.raw"),
            "fused_volume_metadata":str(folder/"fused_mask.json"),"normalization_coverage":str(folder/"coverage.raw"),
            "probabilities_2d":str(folder/"probabilities_2d.npy"),"pixel_metrics":counts(tp,fp,fn,tn)})
        manifest.update(groups_completed=index,groups=entries);write_json(export/"dataset.json",manifest)
        print(f"Frozen SEG TEST evaluation {index}/{len(groups)}: {group['volume_id']}",flush=True)
    if sha256(selection_path)!=selection_sha:
        raise ValueError("Selection changed during frozen test evaluation")
    result=evaluate_policy(records,presence_threshold,localization_threshold,fraction,physical_hits=True)
    report={"status":"complete","schema":SCHEMA,"selection":str(selection_path),"selection_sha256":selection_sha,
        "checkpoint":selection["checkpoint"],"checkpoint_sha256":selection["checkpoint_sha256"],
        "protocol_sha256":contract["protocol_sha256"],"evaluation_scope":"common frozen TEST, once after validation selection",
        "test_used_for_selection":False,"backend_migration":selection["backend_migration"],"grid_size_xyz":selection["grid_size_xyz"],
        "limitation":"Existing test cases previously appeared in baseline analyses; not newly acquired unseen data.",
        "metrics":result,"foreground_pixel_metrics":counts(*(int(v) for v in pixel_counts)),
        "pixel_threshold":pixel_threshold,"pixel_threshold_selection":"frozen validation-only foreground Dice",
        "export_manifest":str(export/"dataset.json")}
    write_json(report_path,report)
    manifest.update(status="complete",evaluation=str(report_path));write_json(export/"dataset.json",manifest)
    return report_path
