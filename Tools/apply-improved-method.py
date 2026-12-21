"""Apply accepted frozen Method1/2 policies; no training, calibration or GT reads."""
import argparse
import datetime
import importlib.util
from pathlib import Path
import sys
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.reference import NormalReference
from segmentation.evaluation import sha256,load_inference_groups,predict_source_images,supported_score
from segmentation.fusion import fuse_probabilities
from segmentation.model import ResidualUNet
from segmentation.training import SCHEMA

DEVELOPMENT=ROOT/"Data/output/development_20261112"


def file_record(path):
    path=Path(path).resolve()
    return {"path":str(path),"sha256":sha256(path)}


def verify_file(path,expected):
    record=file_record(path)
    if record["sha256"]!=expected:
        raise ValueError(f"Frozen file hash changed: {path}")
    return record


def selected_ids(protocol,partition,volume_ids=None):
    splits={key:set(protocol[key+"_volume_ids"]) for key in ("train","validation","test")}
    if any(splits[a]&splits[b] for a,b in (("train","validation"),("train","test"),("validation","test"))):
        raise ValueError("Frozen protocol partitions overlap")
    if partition not in ("train","validation","test","all"):
        raise ValueError("Unknown application partition")
    allowed=set().union(*splits.values()) if partition=="all" else splits[partition]
    result=set(volume_ids) if volume_ids is not None else allowed
    if not result or not result.issubset(allowed):
        raise ValueError("Requested volume IDs must belong to the selected partition")
    return sorted(result)


def verified_selection(method,path,expected_sha256=None):
    if method not in (1,2):raise ValueError("Only Method1 and Method2 are implemented by this apply tool")
    path=Path(path).resolve();selection=read_json(path);record=file_record(path)
    report_path=path.parent/"frozen_test_evaluation.json"
    accepted_report=read_json(report_path) if report_path.exists() else None
    report_sha=accepted_report.get("selection_sha256") if accepted_report else None
    if expected_sha256 is None and report_sha is None:
        raise ValueError("Supply --selection-sha256 for a frozen selection without a completed evaluation report")
    if any(expected is not None and record["sha256"]!=expected.lower() for expected in (expected_sha256,report_sha)):
        raise ValueError("Frozen selection hash changed")
    if selection.get("status")!="frozen_before_test" or selection.get("test_used_for_selection") is not False:
        raise ValueError("Only frozen, validation-selected policies may be applied")
    if accepted_report and accepted_report.get("status")!="complete":
        raise ValueError("Accepted model evaluation is incomplete")
    if method==1:
        if "templates" not in selection or "source_run" not in selection:
            raise ValueError("Method1 requires a frozen ANC reference selection")
        protocol=verify_file(selection["protocol"],selection["protocol_sha256"])
        references={key:verify_file(value["path"],value["sha256"]) for key,value in selection["templates"].items()}
        source=verify_file(Path(selection["source_run"])/"dataset.json",selection["source_dataset_sha256"])
        models=[]
    else:
        if selection.get("schema")!=SCHEMA:
            raise ValueError("Method2 requires a shared PyTorch SEG selection")
        contract=selection["input_contract"]
        protocol=verify_file(contract["protocol"],contract["protocol_sha256"])
        references={"normal_image_reference":verify_file(contract["reference"],contract["reference_sha256"])}
        metadata=read_json(contract["reference"])
        references["condition_arrays"]=[verify_file(Path(contract["reference"]).parent/value["path"],value["sha256"])
                                         for value in metadata["conditions"].values()]
        verify_file(selection["calibration"],selection["calibration_sha256"])
        models=[verify_file(selection["checkpoint"],selection["checkpoint_sha256"])]
        source=None
    protocol_data=read_json(protocol["path"])
    if protocol_data.get("status")!="frozen_development_protocol" or protocol_data.get("split_unit")!="whole_volume":
        raise ValueError("A frozen whole-volume protocol is required")
    provenance={"selection":record,"protocol":protocol,"references":references,"models":models,
                "source_method_manifest":source,"accepted_evaluation":file_record(report_path) if accepted_report else None}
    return selection,protocol_data,provenance


def fresh_output(path):
    path=Path(path).resolve()
    if path.exists() and (not path.is_dir() or any(path.iterdir())):
        raise ValueError("Application output must be new or empty; existing results are never overwritten")
    path.mkdir(parents=True,exist_ok=True)
    return path


def partition_for(protocol,identifier):
    return next(key for key in ("train","validation","test") if identifier in protocol[key+"_volume_ids"])


def write_group(output,identifier,photons,score,prediction,coverage,metadata,decision):
    folder=output/identifier/f"photons_{photons}";folder.mkdir(parents=True,exist_ok=False)
    for name,values in (("fused_score",score),("fused_mask",prediction),("coverage",coverage)):
        np.asarray(values,dtype="<f4").tofile(folder/(name+".raw"))
        write_json(folder/(name+".json"),{**metadata,"result_stage":name,"threshold_applied":name=="fused_mask",**decision})
    return {"fused_score":str(folder/"fused_score.raw"),"fused_mask":str(folder/"fused_mask.raw"),
            "fused_volume_metadata":str(folder/"fused_mask.json"),"coverage":str(folder/"coverage.raw")}


def apply_method1(selection,protocol,provenance,identifiers,output):
    spec=importlib.util.spec_from_file_location("method1_application",ROOT/"Tools/develop-method1.py")
    method1=importlib.util.module_from_spec(spec);spec.loader.exec_module(method1)
    source=read_json(provenance["source_method_manifest"]["path"])
    if source.get("status")!="complete":raise ValueError("Source ANC CAM run is incomplete")
    groups=[entry for entry in source["groups"] if entry["volume_id"] in identifiers]
    if {e["volume_id"] for e in groups}!=set(identifiers):raise ValueError("Selected CAM groups are incomplete")
    arrays=[np.load(selection["templates"][key]["path"]) for key in ("mean","std","upper")]
    mean,std,upper=arrays;deviation=np.maximum(std,selection["std_floor"])
    provenance["models"]=[file_record(path) for path in sorted({view["model_path"] for entry in groups for view in entry.get("views",[]) if view.get("model_path")})]
    rows=[]
    for entry in sorted(groups,key=lambda e:(e["volume_id"],e["photons"])):
        if entry.get("status")!="complete":raise ValueError("A selected CAM group is incomplete")
        metadata=read_json(entry["normalized_volume_metadata"])
        size,_,_=method1.volume_tools.grid_contract(metadata);shape=tuple(int(n) for n in size[::-1])
        raw=np.fromfile(entry["normalized_volume"],dtype="<f4").reshape(shape)
        coverage=np.fromfile(entry["normalization_coverage"],dtype="<f4").reshape(shape)
        if mean.shape!=shape or not np.isfinite(raw).all() or not np.isfinite(coverage).all():
            raise ValueError("CAM/reference geometry or finite input contract differs")
        support=coverage>0 if selection["support"]=="covered" else coverage>=float(coverage.max())*.999
        score=method1.transform(raw,mean,deviation,upper,support,selection["kind"])
        bins=selection["histogram_bins"]
        histogram=np.bincount(np.minimum((score*(bins-1)).astype(np.int32),bins-1).ravel(),minlength=bins)
        feature=selection["selected"]["presence_feature"]
        value=float(score.max()) if feature=="maximum" else method1.top_mean(histogram,int(feature[3:feature.index("_")]))
        accepted=bool(value>np.float32(selection["selected"]["presence_threshold"]))
        prediction=(score>np.float32(selection["selected"]["localization_threshold"]))&accepted
        decision={"presence_gate_accepted":accepted,"predicted_defect":bool(prediction.any()),"presence_feature":feature,
                  "presence_feature_value":value,"presence_threshold":selection["selected"]["presence_threshold"],
                  "localization_threshold":selection["selected"]["localization_threshold"]}
        metadata={**metadata,"frozen_selection_sha256":provenance["selection"]["sha256"],
                  "score_semantics":"bounded normal-TRAIN CAM envelope residual divided by TRAIN std; not a probability",
                  "support_rule":selection["support_rule"],"inference_gt_annotations_opened":False}
        paths=write_group(output,entry["volume_id"],entry["photons"],score,prediction,coverage,metadata,decision)
        rows.append({"status":"complete","volume_id":entry["volume_id"],"photons":entry["photons"],
            "partition":partition_for(protocol,entry["volume_id"]),"source_volume_metadata":entry["source_volume_metadata"],
            "source_inputs":{"normalized_cam":file_record(entry["normalized_volume"]),
                "coverage":file_record(entry["normalization_coverage"]),"metadata":file_record(entry["normalized_volume_metadata"])},
            "decision":decision,"predicted_voxels":int(prediction.sum()),**paths})
        print(f"Apply frozen METHOD1: {entry['volume_id']}",flush=True)
    return rows


def apply_method2(selection,protocol,provenance,identifiers,output,device):
    torch.set_num_threads(4);device=torch.device(device)
    groups=load_inference_groups(provenance["protocol"]["path"],identifiers)
    saved=torch.load(selection["checkpoint"],map_location="cpu",weights_only=True)
    contract=selection["input_contract"]
    if saved.get("schema")!=SCHEMA or saved["contract"]["input_contract"]!=contract:
        raise ValueError("Frozen SEG checkpoint input contract differs")
    model=ResidualUNet(**saved["contract"]["model_config"]).to(device);model.load_state_dict(saved["state_dict"])
    reference=NormalReference(contract["reference"]);selected=selection["selected"]
    fraction=selected["coverage_policy"]["minimum_fraction"];rows=[]
    for group in groups:
        probabilities=predict_source_images(model,reference,group,contract,device)
        score,coverage,grid=fuse_probabilities(group,probabilities[:,0],grid_size=tuple(selection["grid_size_xyz"]))
        score=supported_score(score,coverage,len(group["views"]),fraction)
        accepted=bool(score.max()>np.float32(selected["presence_threshold"]))
        prediction=(score>np.float32(selected["localization_threshold"]))&accepted
        decision={"presence_gate_accepted":accepted,"predicted_defect":bool(prediction.any()),
                  "maximum_supported_score":float(score.max()),"presence_threshold":selected["presence_threshold"],
                  "localization_threshold":selected["localization_threshold"]}
        metadata={**grid.metadata(),"coordinate_system":"volume_centered_mm","coverage_policy":selected["coverage_policy"],
            "frozen_selection_sha256":provenance["selection"]["sha256"],"inference_gt_annotations_opened":False,
            "score_semantics":"mean foreground probability over every valid calibrated view, then camera-only support"}
        paths=write_group(output,group["volume_id"],group["photons"],score,prediction,coverage,metadata,decision)
        probability_path=Path(paths["fused_score"]).parent/"probabilities_2d.npy";np.save(probability_path,probabilities)
        rows.append({"status":"complete","volume_id":group["volume_id"],"photons":group["photons"],
            "partition":partition_for(protocol,group["volume_id"]),"source_volume_metadata":group["metadata_path"],
            "source_inputs":{"metadata":file_record(group["metadata_path"]),"camera":file_record(group["configuration_path"]),
                "images":[{"view_index":v["view_index"],"gantry_angle_deg":v["gantry_angle_deg"],**file_record(v["image"])} for v in group["views"]]},
            "decision":decision,"predicted_voxels":int(prediction.sum()),"probabilities_2d":str(probability_path),**paths})
        print(f"Apply frozen METHOD2: {group['volume_id']}",flush=True)
    return rows


def register_application(path,method,provenance,manifest_path,partition,identifiers):
    path=Path(path).resolve()
    deployment=read_json(path) if path.exists() else {"schema":"improved_frozen_methods_v1","methods":{}}
    if deployment.get("schema")!="improved_frozen_methods_v1":raise ValueError("Unexpected deployment manifest schema")
    deployment.update(status="accepted_frozen_methods",updated_at=datetime.datetime.now(datetime.timezone.utc).isoformat())
    previous=deployment["methods"].get(f"method{method}",{})
    applications=previous.get("applications",[])
    applications.append({"manifest":file_record(manifest_path),"partition":partition,"volume_ids":identifiers})
    deployment["methods"][f"method{method}"]={**provenance,"backend":"existing ANC CAM + normal-TRAIN reference" if method==1 else "shared PyTorch residual U-Net + calibrated soft fusion",
        "application_command":f"python Tools/apply-improved-method.py --method {method} --selection \"{provenance['selection']['path']}\" --partition test --output <NEW_OUTPUT_DIRECTORY>",
        "applications":applications,"inference_gt_annotations_opened":False}
    write_json(path,deployment)
    return path


def apply(method,selection_path,output_directory,partition="test",volume_ids=None,device="cuda",expected_sha256=None,deployment_manifest=None):
    selection,protocol,provenance=verified_selection(method,selection_path,expected_sha256)
    identifiers=selected_ids(protocol,partition,volume_ids)
    output=fresh_output(output_directory)
    rows=(apply_method1(selection,protocol,provenance,identifiers,output) if method==1 else
          apply_method2(selection,protocol,provenance,identifiers,output,device))
    verify_file(selection_path,provenance["selection"]["sha256"])
    manifest={"status":"complete","method":f"method{method}","execution_mode":"frozen_prediction_only",
        "partition":partition,"volume_ids":identifiers,"default_partition_is_heldout_test":True,
        "training_or_calibration_performed":False,"inference_gt_annotations_opened":False,
        "evaluation_metrics_computed":False,"provenance":provenance,
        "source_data_generation_directory":protocol["source_data_generation_directory"],
        "source_preprocessing_directory":protocol.get("source_preprocessing_directory"),
        "device":str(device) if method==2 else "cpu; existing CAMs reused",
        "groups_expected":len(rows),"groups_completed":len(rows),"groups":rows}
    path=output/"dataset.json";write_json(path,manifest)
    if deployment_manifest is not None:register_application(deployment_manifest,method,provenance,path,partition,identifiers)
    return path


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    methods=parser.add_mutually_exclusive_group(required=True)
    methods.add_argument("--method",type=int,choices=(1,2))
    methods.add_argument("--method1",dest="method",action="store_const",const=1)
    methods.add_argument("--method2",dest="method",action="store_const",const=2)
    parser.add_argument("--selection",required=True)
    parser.add_argument("--selection-sha256")
    parser.add_argument("--output",required=True)
    parser.add_argument("--partition",choices=("test","train","validation","all"),default="test")
    parser.add_argument("--volume-ids",nargs="+")
    parser.add_argument("--device",choices=("cuda","cpu"),default="cuda")
    parser.add_argument("--deployment-manifest",default=str(DEVELOPMENT/"improved_methods.json"))
    args=parser.parse_args()
    print(apply(args.method,args.selection,args.output,args.partition,args.volume_ids,args.device,
                args.selection_sha256,args.deployment_manifest))


if __name__=="__main__":main()
