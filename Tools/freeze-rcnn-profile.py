"""Freeze a common-VALIDATION RCNN selection before one fixed TEST evaluation."""
from __future__ import annotations
import argparse
import datetime
import hashlib
import io
import math
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.pipeline import SCHEMA,RESUME_SCHEMA,_input_contract


def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()


def inference_payload(saved,method,epoch):
    """Keep CURRENT resume weights; its embedded best can be a different epoch."""
    if saved.get("method")!=method:raise ValueError("Selected checkpoint method differs")
    schema=saved.get("schema")
    if schema==SCHEMA:
        if saved.get("best_epoch")!=epoch:raise ValueError("Selected inference epoch differs")
        return dict(saved)
    if schema!=RESUME_SCHEMA or saved.get("completed_epoch")!=epoch:
        raise ValueError("Selected checkpoint schema or completed epoch differs")
    history=saved.get("history",[])
    if not history or history[-1].get("epoch")!=epoch:raise ValueError("Selected resume history differs")
    keys=("method","model_config","state_dict","input_contract","splits","source_data_generation_directory","initialization")
    return {"schema":SCHEMA,"best_epoch":epoch,"validation_loss":history[-1]["validation_loss"],
            **{key:saved[key] for key in keys if key in saved}}


def freeze_profile(report_path,method,configuration_path,output,min_detection_f1=.5,min_presence_ba=.8):
    import torch
    if any(not math.isfinite(value) or not 0<=value<=1 for value in (min_detection_f1,min_presence_ba)):
        raise ValueError("Validation gates must be finite 0..1 scores")
    report_path=Path(report_path).resolve();report=read_json(report_path)
    if report.get("status")!="complete" or not report.get("scope","").startswith("common validation only"):
        raise ValueError("Freeze requires a completed common-VALIDATION-only report")
    protocol_path=Path(report["protocol"]);protocol=read_json(protocol_path)
    if digest(protocol_path)!=report["protocol_sha256"]:raise ValueError("Protocol changed since validation")
    if protocol.get("status")!="frozen_development_protocol" or protocol.get("split_unit")!="whole_volume":
        raise ValueError("Expected frozen whole-volume protocol")
    partitions=[protocol[key] for key in ("train_volume_ids","validation_volume_ids","test_volume_ids")]
    if any(len(ids)!=len(set(ids)) for ids in partitions) or any(set(a)&set(b) for i,a in enumerate(partitions) for b in partitions[i+1:]):
        raise ValueError("Protocol volume partitions overlap or contain duplicates")
    results=report["methods"][str(method)];selected=results["selected"]
    if set(results["calibration_volume_ids"])!=set(protocol["validation_volume_ids"]) or results["test_overlap_in_historical_model_training"]:
        raise ValueError("Validation IDs or checkpoint training/test separation differs")
    metric="bbox_f1" if method==3 else "f1"
    if (selected["metrics"][metric]<min_detection_f1
            or selected["metrics"]["presence_balanced_accuracy"]<min_presence_ba):
        raise ValueError("Selected validation detection/presence gates were not met")
    checkpoint=Path(selected["checkpoint"]).resolve();checkpoint_bytes=checkpoint.read_bytes()
    checkpoint_sha=hashlib.sha256(checkpoint_bytes).hexdigest()
    candidates=[row for row in results["candidates"] if Path(row["checkpoint"]).resolve()==checkpoint]
    if len(candidates)!=1 or candidates[0]["checkpoint_sha256"]!=checkpoint_sha:
        raise ValueError("Selected immutable checkpoint hash differs")
    source=torch.load(io.BytesIO(checkpoint_bytes),map_location="cpu",weights_only=True)
    payload=inference_payload(source,method,selected["epoch"])
    expected={"train":protocol["train_volume_ids"],"validation":protocol["validation_volume_ids"],"test":protocol["test_volume_ids"]}
    if any(set(payload["splits"][key])!=set(value) for key,value in expected.items()):
        raise ValueError("Checkpoint whole-volume splits differ from the common protocol")
    configuration=read_json(configuration_path)
    if (payload["input_contract"]!=_input_contract(configuration)
            or payload["source_data_generation_directory"]!=protocol["source_data_generation_directory"]):
        raise ValueError("Input/source contract differs from validation checkpoint")
    output=Path(output).resolve()
    if output.exists() and any(output.iterdir()):raise ValueError("Freeze output must be new or empty")
    output.mkdir(parents=True,exist_ok=True)
    model_path=output/"model.pt";torch.save(payload,model_path)
    selection_path=output/"frozen_selection.json"
    configuration.update(execution_mode="infer",model_path=str(model_path),volume_ids=protocol["test_volume_ids"],
                         inference_score_threshold=selected["score_threshold"],mask_threshold=selected["mask_threshold"],
                         output_directory=str(output/"test_exports"))
    configuration["model"]={key:value for key,value in payload["model_config"].items() if key!="method"}
    configuration["training"]={"protocol_path":str(protocol_path)}
    configuration.pop("training_initialization",None)
    config_path=output/"test_configuration.json";write_json(config_path,configuration)
    implementation={str(path.relative_to(ROOT)):digest(path) for path in (ROOT/"Implement/multiview_rcnn").glob("*.py")}
    selection={"status":"frozen_before_test","schema":"frozen_common_rcnn_profile_v1","method":method,"frozen_at":now(),
        "protocol":str(protocol_path),"protocol_sha256":digest(protocol_path),"checkpoint":str(model_path),"checkpoint_sha256":digest(model_path),
        "source_selected_checkpoint":str(checkpoint),"source_selected_checkpoint_sha256":checkpoint_sha,"source_selected_epoch":selected["epoch"],
        "selected_resume_uses_current_state_not_embedded_best":source["schema"]==RESUME_SCHEMA,
        "validation_report":str(report_path),"validation_report_sha256":digest(report_path),"validation_selection":selected,
        "validation_gates":{"metric":metric,"minimum_detection_f1":min_detection_f1,"minimum_presence_ba":min_presence_ba},
        "input_contract":payload["input_contract"],"inference_score_threshold":selected["score_threshold"],"mask_threshold":selected["mask_threshold"],
        "configuration":str(config_path),"configuration_sha256":digest(config_path),"implementation_sha256":implementation,
        "test_used_for_selection":False,"test_predictions_during_freeze":0,"posthoc_development_after_prior_test_seen":True,
        "test_reuse_disclosure":"Existing acquisitions were reported before this development. This is not a new blinded external cohort.",
        "native_mask_representation":"fine continuous ROI occupied cells" if payload["model_config"].get("mask_roi_align") else "legacy mask/box projection",
        "coarse_mask_dice_note":"Dense80 compatibility artifacts are distinct from native continuous-ROI mask projections."}
    write_json(selection_path,selection)
    return selection_path


def verify_selection(selection_path):
    selection=read_json(selection_path)
    if selection.get("status")!="frozen_before_test" or selection.get("schema")!="frozen_common_rcnn_profile_v1":
        raise ValueError("Expected frozen common RCNN profile")
    for name in ("checkpoint","configuration","protocol","validation_report"):
        if digest(selection[name])!=selection[name+"_sha256"]:raise ValueError(f"Frozen {name} hash changed")
    for relative,expected in selection["implementation_sha256"].items():
        if digest(ROOT/relative)!=expected:raise ValueError(f"Frozen inference implementation changed: {relative}")
    configuration=read_json(selection["configuration"]);protocol=read_json(selection["protocol"])
    if (set(configuration["volume_ids"])!=set(protocol["test_volume_ids"])
            or configuration["inference_score_threshold"]!=selection["inference_score_threshold"]
            or configuration["mask_threshold"]!=selection["mask_threshold"]):
        raise ValueError("Frozen inference scope or thresholds changed")
    return selection,configuration


def evaluate_frozen(selection_path):
    from multiview_rcnn.pipeline import run
    selection_path=Path(selection_path).resolve();selection,configuration=verify_selection(selection_path)
    report_path=selection_path.parent/"test_evaluation.json"
    if report_path.exists() and read_json(report_path).get("status")=="complete":
        raise ValueError("This frozen profile already has a completed TEST evaluation")
    lock_path=selection_path.parent/"test_started.lock"
    try:
        with lock_path.open("x",encoding="utf-8") as stream:stream.write(digest(selection_path))
    except FileExistsError as error:
        raise ValueError("This frozen TEST evaluation has already started; duplicate execution refused") from error
    write_json(report_path,{"status":"running","started_at":now(),"frozen_selection_sha256":digest(selection_path),"test_reuse_disclosure":selection["test_reuse_disclosure"]})
    try:
        directory=run(selection["configuration"],selection["method"])
        manifest=read_json(directory/"dataset.json")
        protocol=read_json(selection["protocol"])
        if manifest["status"]!="complete" or {g["volume_id"] for g in manifest["groups"]}!=set(protocol["test_volume_ids"]):
            raise ValueError("TEST export scope/completion differs")
        manifest.update(frozen_selection=str(selection_path),frozen_selection_sha256=digest(selection_path),
                        protocol_sha256=selection["protocol_sha256"],test_reuse_disclosure=selection["test_reuse_disclosure"])
        write_json(directory/"dataset.json",manifest)
        evaluation=read_json(directory/"evaluation.json")
        report={"status":"complete","completed_at":now(),"frozen_selection":str(selection_path),"frozen_selection_sha256":digest(selection_path),
                "dataset":str(directory/"dataset.json"),"pipeline_evaluation":str(directory/"evaluation.json"),
                "original_native_contour_metrics":evaluation["metrics"],"test_volume_count":len(manifest["groups"]),
                "test_used_for_selection":False,"test_reuse_disclosure":selection["test_reuse_disclosure"]}
        write_json(report_path,report)
    except BaseException as error:
        write_json(report_path,{"status":"failed","error":str(error),"frozen_selection_sha256":digest(selection_path)})
        raise
    return report_path


def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest="command",required=True)
    freeze=sub.add_parser("freeze");freeze.add_argument("--validation-report",type=Path,required=True)
    freeze.add_argument("--method",type=int,choices=(3,4),required=True);freeze.add_argument("--configuration",type=Path,required=True)
    freeze.add_argument("--output",type=Path,required=True);freeze.add_argument("--min-detection-f1",type=float,default=.5)
    evaluate=sub.add_parser("evaluate-frozen");evaluate.add_argument("--selection",type=Path,required=True)
    args=parser.parse_args()
    print(freeze_profile(args.validation_report,args.method,args.configuration,args.output,args.min_detection_f1) if args.command=="freeze" else evaluate_frozen(args.selection))


if __name__=="__main__":main()
