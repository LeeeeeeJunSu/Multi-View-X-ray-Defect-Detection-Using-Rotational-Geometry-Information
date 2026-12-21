"""Report common fixed-model native detector metrics and real training traces.

This tool reads completed results only. It does not infer, train, calibrate,
select checkpoints, modify frozen assets, or update the deployment manifest.
"""
import argparse
import datetime
import hashlib
import json
import math
from pathlib import Path
import tempfile
import numpy as np

ROOT=Path(__file__).resolve().parents[1]
METHODS={1:"ANC CAM + local shape",2:"Shared SEG + local shape",3:"R-CNN projected boxes",4:"Mask R-CNN masks"}


def read(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def record(path):
    path=Path(path).resolve()
    return {"path":str(path),"sha256":digest(path)}


def write(path,value):
    path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.NamedTemporaryFile(mode="w",encoding="utf-8",dir=path.parent,delete=False,suffix=".tmp") as stream:
        json.dump(value,stream,indent=2,ensure_ascii=False,allow_nan=False);temporary=Path(stream.name)
    try:temporary.replace(path)
    finally:temporary.unlink(missing_ok=True)


def resolve(path,base):
    path=Path(path)
    return path.resolve() if path.is_absolute() else (Path(base)/path).resolve()


def score(value):
    if isinstance(value,bool) or not isinstance(value,(int,float)) or not math.isfinite(value) or not 0<=value<=1:
        raise ValueError("Metric scores must be finite numbers in [0,1]")
    return float(value)


def comparison_rows(summary):
    rows=[];missing=[];truth_counts=set();protocol=summary.get("protocol_sha256")
    for method in range(1,5):
        item=summary.get("methods",{}).get(f"method{method}")
        if not item or item.get("status")!="complete":missing.append(method);continue
        if item.get("volume_count")!=20 or item.get("view_count")!=360:
            raise ValueError(f"Method {method} must use the same 20 volumes / 360 views")
        if protocol and item.get("protocol_sha256")!=protocol:
            raise ValueError("Methods refer to different frozen protocols")
        strict=item["strict_contour_iou07"];truth_counts.add(strict["truth_instances"])
        rows.append({"method":method,"representation":METHODS[method],"volume_count":20,"view_count":360,
            "strict_tp":strict["tp"],"strict_fp":strict["fp"],"strict_fn":strict["fn"],
            "strict_precision":score(strict["precision"]),"strict_recall":score(strict["recall"]),
            "strict_f1":score(strict["f1"]),"bbox_f1":score(item["additional_bbox_iou05"]["f1"]),
            "pixel_dice":score(item["native_union_pixels"]["dice"]),
            "volume_presence_ba":score(item["volume_presence"]["balanced_accuracy"]),
            "frozen_selection":item.get("frozen_selection"),"frozen_selection_sha256":item.get("frozen_selection_sha256")})
    if len(truth_counts)>1:raise ValueError("Common comparison has different visible nominal GT counts")
    return rows,missing


def frozen_epoch(info,base):
    """Use the final native 2D frozen source epoch, never a loss/proxy minimum."""
    path=info.get("selected_frozen_selection")
    if not path:return None
    path=resolve(path,base)
    if not path.exists():return None
    frozen=read(path);epoch=frozen.get("source_selected_epoch")
    if epoch is None:epoch=frozen.get("validation_selection",{}).get("epoch")
    if not isinstance(epoch,int) or isinstance(epoch,bool):return None
    return {"epoch":epoch,"source":"final native 2D validation frozen selection",**record(path),
            "checkpoint":frozen.get("source_selected_checkpoint",frozen.get("checkpoint"))}


def training_sources(directory,status):
    output={};study=directory/"method1_localization_v2_posthoc/review_summary.json"
    if study.exists():
        comparison=read(study)["comparison"];roles=("accepted_v1_validation","best_CAM_only_validation","selected_ancillary_validation")
        output["1"]={"kind":"validation_calibration_not_loss","source":record(study),"labels":["Baseline CAM","CAM spheres","CAM + local raw-z"],
            "values":[score(comparison[role]["metrics"]["strict_contour_iou07"]["f1"]) for role in roles],
            "additional_gradient_training":False}
    else:output["1"]={"kind":"unavailable","reason":"M1 validation calibration report missing; no loss invented"}
    path=directory/"method2/component64_trial/history.json"
    if path.exists():
        history=read(path);epochs=history["epochs"]
        item={"kind":"gradient_training","source":record(path),"epochs":[row["epoch"] for row in epochs],
            "train_loss":[float(row["training"]["loss"]) for row in epochs],
            "validation_pixel_dice":[score(row["validation"]["foreground_pixel_metrics"]["dice"]) for row in epochs],
            "validation_axis":"secondary; foreground native pixel Dice","completed_epochs":len(epochs)}
        source=path.parent/"best_validation_predictions.json"
        if source.exists():item["selected"]={"epoch":int(read(source)["epoch"]),"source":"source checkpoint export selected by validation pixel Dice",**record(source)}
        output["2"]=item
    else:output["2"]={"kind":"unavailable","reason":"component64_trial history missing"}
    for method,warmstart in ((3,37),(4,40)):
        info=status.get("methods",{}).get(str(method),{});job_path=info.get("job");job=None;run=None
        if job_path:
            job_file=resolve(job_path,directory)/"status.json"
            if job_file.exists():
                job=read(job_file);run=resolve(job["run_directory"],job_file.parent)
        if run is None and info.get("run_directory"):run=resolve(info["run_directory"],directory)
        path=run/"training/history.json" if run else None
        if path is None or not path.exists():
            output[str(method)]={"kind":"unavailable","reason":"Current v3 job/run history missing"};continue
        history=read(path);epochs=history["epochs"]
        output[str(method)]={"kind":"gradient_training","source":record(path),"run_directory":str(run),
            "job_status":job.get("status") if job else None,"epochs":[row["epoch"] for row in epochs],
            "train_loss":[float(row["train_loss"]) for row in epochs],
            "validation_loss":[float(row["validation_loss"]) for row in epochs],"completed_epochs":len(epochs),
            "warm_start":f"v2 epoch {warmstart}","warm_start_source":"reviewed development initialization; v3 history resets to 1",
            "selected":frozen_epoch(info,directory),"checkpoint_selection_is_loss_or_3d_proxy":False}
    return output


def aligned_diagnostics(item,status_info,base):
    expected=item.get("frozen_selection_sha256");paths=[]
    if item.get("frozen_selection"):
        parent=resolve(item["frozen_selection"],base).parent
        paths.extend([parent/"test_size_and_center_diagnostics.json",parent/"frozen_test_evaluation.json",parent/"test_evaluation.json"])
    if status_info.get("selected_test_report"):paths.append(resolve(status_info["selected_test_report"],base))
    for path in paths:
        if not path.exists():continue
        report=read(path);actual=report.get("selection_sha256",report.get("frozen_selection_sha256"))
        if expected and actual!=expected:continue
        if "native_2d" in report:
            normalize=lambda values:{str(float(key)):{"visible_truth_instances":value["truth_instances"],
                "matched_instances":value["tp"],"strict_recall":value["recall"]} for key,value in values.items()}
            strict=normalize(report["native_2d"]["strict_contour_iou_0_7"]["size_buckets"])
            boxes=normalize(report["native_2d"]["bbox_iou_0_5"]["size_buckets"])
            center=report["physical_center_inside_original_ellipsoid"]
            return {"source":record(path),"two_mm_strict":strict.get("2.0"),"two_mm_bbox":boxes.get("2.0"),
                "strict_recall_by_nominal_diameter_mm":strict,"bbox_recall_by_nominal_diameter_mm":boxes,
                "additional_center_matching":center["metrics"],"center_criterion":center["criterion"],
                "center_matching_by_nominal_diameter_mm":center["size_buckets"],"nominal_defects":report["physical_defects"],
                "physical_hits":None,"physical_hit_reason":"This report measures matched centers, not any-positive-voxel hits"}
        metrics=report.get("metrics",report)
        buckets=metrics.get("strict_recall_by_nominal_diameter_mm",report.get("strict_recall_by_nominal_diameter_mm",{}))
        return {"source":record(path),"two_mm_strict":buckets.get("2.0"),
            "physical_hits":metrics.get("physical_defect_hits",metrics.get("physical_defect_hit_count")),
            "nominal_defects":metrics.get("nominal_defects",metrics.get("physical_defects")),
            "additional_center_matching":metrics.get("additional_3d_center_matching",metrics.get("additional_original_ellipsoid_center_matching")),
            "strict_recall_by_nominal_diameter_mm":buckets}
    return {"available":False,"reason":"No aligned size/physical diagnostic report found; no values inferred"}


def build_report(summary_path,directory,require_final=False,preview=False):
    summary_path=Path(summary_path).resolve();directory=Path(directory).resolve();summary=read(summary_path)
    rows,missing=comparison_rows(summary)
    if not rows:raise ValueError("No completed common native-detector results")
    status_path=directory/"status.json";status=read(status_path) if status_path.exists() else {}
    traces=training_sources(directory,status)
    training_ready=all(traces[str(method)]["kind"]!="unavailable" for method in range(1,5))
    training_ready=training_ready and all(traces[str(method)].get("epochs")==list(range(1,21)) and traces[str(method)].get("selected") is not None for method in (3,4))
    complete=summary.get("status")=="complete" and not missing and training_ready
    if require_final and not complete:raise ValueError("Final report requires all 4 completed 20-volume/360-view results, v3 histories 1..20, and final native 2D selections")
    if complete:
        for method in (3,4):
            expected=summary["methods"][f"method{method}"].get("frozen_selection_sha256")
            if expected and traces[str(method)]["selected"]["sha256"]!=expected:raise ValueError("Frozen comparison and final training marker select different models")
    prefix="final" if complete and not preview else "preview"
    diagnostics={str(row["method"]):aligned_diagnostics(summary["methods"][f"method{row['method']}"],status.get("methods",{}).get(str(row["method"]),{}),summary_path.parent) for row in rows}
    report={"status":"final_complete" if prefix=="final" else "preview_not_final","created_at":datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "summary":record(summary_path),"status_source":record(status_path) if status_path.exists() else None,
        "code":record(__file__),"missing_methods":missing,"common_domain":"same 20 volumes / 360 native 256 x 256 detector views; unchanged nominal GT",
        "posthoc_not_new_blind_cohort":True,"methods":rows,"training":traces,"diagnostics":diagnostics,
        "caveats":["Existing TEST acquisitions appeared in prior analyses; this is posthoc, not a new blind cohort.",
            "Method 3 predicts boxes: strict contour IoU>=.7 evaluates box silhouettes against nominal contours; bbox IoU>=.5 is a separate diagnostic.",
            "High volume presence BA does not mean every defect is found. Report strict recall and 2 mm results separately.",
            "M1 shows validation calibration, not gradient loss. Loss scales/objectives differ; M3/M4 markers come from final native 2D validation selections, not minimum loss or a 3D proxy best.",
            "No cross-grid 3D Dice ranking is plotted."]}
    output=directory/"reports";output.mkdir(parents=True,exist_ok=True)
    verification=output/"final_application_verification.json"
    if verification.exists():report["application_verification"]=record(verification)
    launcher=ROOT/"Tools/run-improved-method.py"
    if launcher.exists():report["unified_launcher"]=record(launcher)
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.rcParams.update({"font.size":10,"axes.spines.top":False,"axes.spines.right":False,"figure.facecolor":"white"})
    title="Final comparison of four methods" if prefix=="final" else f"PREVIEW: {len(rows)}/4 supplied methods; final comparison pending"
    fig,ax=plt.subplots(figsize=(12,5.7),constrained_layout=True);x=np.arange(len(rows));width=.19
    series=(("strict_f1","Strict contour F1 (IoU>=.7)","#3f6f9d"),("bbox_f1","BBox F1 (IoU>=.5)","#348c7c"),
            ("pixel_dice","Foreground pixel Dice","#d99842"),("volume_presence_ba","Volume presence BA","#8b72a7"))
    for index,(key,label,color) in enumerate(series):
        bars=ax.bar(x+(index-1.5)*width,[row[key] for row in rows],width,label=label,color=color)
        ax.bar_label(bars,fmt="%.3f",padding=3,fontsize=8)
    ax.set(xticks=x,xticklabels=[f"M{row['method']}\n{METHODS[row['method']]}" for row in rows],ylim=(0,1.12),ylabel="Score",
        title="Same 20 volumes / 360 native 256 x 256 views; M3 emits projected boxes")
    ax.grid(axis="y",alpha=.18);ax.set_axisbelow(True)
    fig.suptitle(title+"\nFixed existing TEST; posthoc, not a new blind cohort",fontsize=14)
    fig.legend(*ax.get_legend_handles_labels(),loc="outside lower center",ncol=2,frameon=False)
    for suffix in ("png","svg"):fig.savefig(output/f"{prefix}_metrics.{suffix}",dpi=180)
    plt.close(fig)
    fig,axes=plt.subplots(2,2,figsize=(13,8.7),constrained_layout=True)
    for method,ax in enumerate(axes.flat,1):
        trace=traces[str(method)]
        if trace["kind"]=="unavailable":
            ax.text(.5,.5,trace["reason"],ha="center",va="center",wrap=True,transform=ax.transAxes);ax.set_title(f"M{method}: unavailable");continue
        if method==1:
            bars=ax.bar(np.arange(3),trace["values"],color=["#71808c","#5b8eaf","#218b7d"])
            ax.bar_label(bars,fmt="%.3f",padding=3);ax.set(xticks=np.arange(3),xticklabels=trace["labels"],ylim=(0,.6),
                ylabel="VALIDATION strict object F1",title="M1: calibration stages; no new gradient training")
        elif method==2:
            ax.plot(trace["epochs"],trace["train_loss"],color="#3f6f9d",label="Train BCE + Dice loss")
            right=ax.twinx();right.plot(trace["epochs"],trace["validation_pixel_dice"],color="#348c7c",label="VAL foreground pixel Dice")
            right.set(ylim=(0,1.05),ylabel="VAL foreground pixel Dice");right.spines["top"].set_visible(False)
            selected=trace.get("selected")
            if selected:ax.axvline(selected["epoch"],color="#8b72a7",ls="--",lw=1,label=f"Source checkpoint e{selected['epoch']}")
            handles,labels=ax.get_legend_handles_labels();other,text=right.get_legend_handles_labels();ax.legend(handles+other,labels+text,fontsize=8,loc="best")
            ax.set(xlabel="Completed epoch",ylabel="Mean training loss",title=f"M2: component64 trial, {trace['completed_epochs']} epochs")
        else:
            ax.plot(trace["epochs"],trace["train_loss"],color="#3f6f9d",label="Train loss")
            ax.plot(trace["epochs"],trace["validation_loss"],color="#d38a35",label="Validation loss")
            selected=trace.get("selected")
            if selected and selected["epoch"] in trace["epochs"]:ax.axvline(selected["epoch"],color="#8b72a7",ls="--",lw=1,label=f"Frozen native 2D VAL e{selected['epoch']}")
            elif selected:ax.text(.03,.96,f"Frozen source e{selected['epoch']} is outside this v3 phase",va="top",transform=ax.transAxes,fontsize=8)
            else:ax.text(.03,.96,"Final native 2D checkpoint selection pending",va="top",transform=ax.transAxes,fontsize=8)
            ax.set(xlabel="Current v3 completed epoch (1..20)",ylabel="Mean loss",title=f"M{method}: v3 only; warm start from {trace['warm_start']}")
            ax.set_xlim(.5,20.5);ax.set_xticks([1,5,10,15,20]);ax.legend(fontsize=8,loc="best")
        ax.grid(axis="y",alpha=.18);ax.set_axisbelow(True)
    fig.suptitle(("Final" if prefix=="final" else "PREVIEW")+" training and calibration traces\nDifferent loss definitions; frozen checkpoint markers use actual native 2D VAL selection",fontsize=14)
    for suffix in ("png","svg"):fig.savefig(output/f"{prefix}_training_curves.{suffix}",dpi=180)
    plt.close(fig)
    report["artifacts"]={name:str(output/f"{prefix}_{name}.png") for name in ("metrics","training_curves")}
    write(output/f"{prefix}_report.json",report)
    lines=[f"# {title}","",report["common_domain"]+". Existing TEST has prior exposure; this is not a new blind cohort.","",
        "| Method | Strict TP/FP/FN | Strict P | Strict R | Strict F1 >=.7 | Bbox F1 >=.5 | Pixel Dice | Volume BA |",
        "|---|---:|---:|---:|---:|---:|---:|---:|"]
    for row in rows:lines.append(f"| M{row['method']} {row['representation']} | {row['strict_tp']}/{row['strict_fp']}/{row['strict_fn']} | {row['strict_precision']:.4f} | {row['strict_recall']:.4f} | {row['strict_f1']:.4f} | {row['bbox_f1']:.4f} | {row['pixel_dice']:.4f} | {row['volume_presence_ba']:.4f} |")
    lines.extend(["",f"![Common metrics]({Path(report['artifacts']['metrics']).as_posix()})","","## Representation and remaining misses",""])
    lines.extend("- "+note for note in report["caveats"])
    for method,diagnostic in diagnostics.items():
        small=diagnostic.get("two_mm_strict")
        if small:lines.append(f"- M{method} nominal 2 mm strict recall: {small['matched_instances']}/{small['visible_truth_instances']} = {small['strict_recall']:.4f}.")
        boxes=diagnostic.get("two_mm_bbox")
        if boxes:lines.append(f"- M{method} additional nominal 2 mm bbox recall (IoU>=.5): {boxes['matched_instances']}/{boxes['visible_truth_instances']} = {boxes['strict_recall']:.4f}.")
        if diagnostic.get("physical_hits") is not None:lines.append(f"- M{method} additional any-positive-voxel physical hits: {diagnostic['physical_hits']}/{diagnostic.get('nominal_defects')}; this is not strict object matching.")
    lines.extend(["","Additional one-to-one 3D center matching is a separate localization diagnostic, not contour IoU or any-voxel hit recall.","",
        "| Method | Center TP/FP/FN | Center precision | Center recall | Center F1 |", "|---|---:|---:|---:|---:|"])
    for method,diagnostic in diagnostics.items():
        center=diagnostic.get("additional_center_matching")
        if center:lines.append(f"| M{method} | {center['tp']}/{center['fp']}/{center['fn']} | {center['precision']:.4f} | {center['recall']:.4f} | {center['f1']:.4f} |")
    lines.extend(["","## Training and calibration", "",f"![Training and calibration]({Path(report['artifacts']['training_curves']).as_posix()})", "",
        "M1 bars are VALIDATION calibration stages, not a loss curve. M2 shows its actual component64 trial with foreground pixel Dice on the secondary axis. M3/M4 show only the current 20-epoch v3 phase, initialized from v2 epochs 37/40; final markers come from their frozen native 2D selections.","",
        "| Method | Trace | Completed epochs | Frozen/source epoch |", "|---|---|---:|---:|"])
    for method,trace in traces.items():
        selected=trace["selected"]["epoch"] if trace.get("selected") else "N/A (calibration)" if method=="1" else "pending"
        label={"validation_calibration_not_loss":"VALIDATION calibration","gradient_training":"Gradient training","unavailable":"Unavailable"}[trace["kind"]]
        lines.append(f"| M{method} | {label} | {trace.get('completed_epochs','not gradient-trained')} | {selected} |")
    lines.extend(["","## Prediction-only application", "", "Use a new output directory. The unified launcher preserves accepted selections and performs no recalibration.","","```powershell"])
    lines.extend(f"python Tools/run-improved-method.py --method {method} --output <NEW_M{method}_OUTPUT_DIRECTORY>" for method in range(1,5))
    lines.extend(["```","",f"Source summary: `{summary_path.as_posix()}`. Full paths and SHA provenance are in `{(output/f'{prefix}_report.json').as_posix()}`."])
    if "application_verification" in report:
        evidence=Path(report["application_verification"]["path"])
        lines.extend(["",f"Prediction-only application verification evidence: [verification JSON]({evidence.as_posix()})."])
    (output/f"{prefix}_report.md").write_text("\n".join(lines)+"\n",encoding="utf-8")
    return output/f"{prefix}_report.json"


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--summary",required=True);parser.add_argument("--directory",required=True)
    parser.add_argument("--require-final",action="store_true");parser.add_argument("--preview",action="store_true")
    args=parser.parse_args();print(build_report(args.summary,args.directory,args.require_final,args.preview))


if __name__=="__main__":main()
