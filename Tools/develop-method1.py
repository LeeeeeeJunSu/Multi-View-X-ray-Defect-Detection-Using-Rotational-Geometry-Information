"""Validation-only normal-template calibration of existing ANC CAM volumes.

The ANC predictor remains unchanged. Learn a spatial normal reference using only
normal TRAIN volumes, evaluate score transforms/thresholds on VALIDATION, and do
not open any TEST score or annotation files. Entire-grid GT is retained; optional
coverage support is determined by acquisition geometry rather than defect labels.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
from pathlib import Path
import time
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("volume_thresholds", ROOT / "Tools/sweep-volume-thresholds.py")
volume_tools = importlib.util.module_from_spec(spec)
spec.loader.exec_module(volume_tools)


def read(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def write(path, value):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_suffix(path.suffix + ".tmp")
    temp.write_text(json.dumps(value, indent=2, allow_nan=False), encoding="utf-8")
    temp.replace(path)


def metrics(tp, fp, fn, tn):
    result = volume_tools.metric_counts(tp, fp, fn, tn)
    if tp + fn and tn + fp:
        result.update(balanced_accuracy=.5*(tp/(tp+fn)+tn/(tn+fp)),
                      specificity=tn/(tn+fp), accuracy=(tp+tn)/(tp+fp+fn+tn))
    return result


def presence_fit(values, labels):
    values, labels = np.asarray(values, dtype=np.float32), np.asarray(labels,dtype=bool)
    candidates = np.unique(np.r_[np.float32(0), values, np.nextafter(values,np.float32(-np.inf)), np.float32(1)])
    rows = []
    for threshold in candidates:
        prediction = values > threshold
        tp, fp = int((prediction & labels).sum()), int((prediction & ~labels).sum())
        fn, tn = int((~prediction & labels).sum()), int((~prediction & ~labels).sum())
        rows.append({"threshold":float(threshold),**metrics(tp,fp,fn,tn)})
    return max(rows,key=lambda r:(r["balanced_accuracy"],-r["fp"],r["tp"],r["threshold"]))


def top_mean(histogram, count):
    """Top-k mean of the quantized score histogram (same train/validation rule)."""
    total, amount = 0.0, 0
    for index in np.flatnonzero(histogram)[::-1]:
        n = min(int(histogram[index]), count-amount)
        total += n*index/(len(histogram)-1)
        amount += n
        if amount == count:
            break
    return total/amount if amount else 0.0


def gated_profiles(candidates):
    rows=[]
    for name,c in candidates.items():
        if "exact_localization" not in c:
            continue
        statistics={r["volume_id"]:r for r in c["volume_statistics"]}
        for feature,gate in c["presence"].items():
            totals=np.zeros(4,np.int64)
            presence=np.zeros(4,np.int64)
            for row in c["exact_localization"]["volumes"]:
                counts=[row["voxel_metrics"][key] for key in ("tp","fp","fn","tn")]
                accepted=statistics[row["volume_id"]][feature]>np.float32(gate["threshold"])
                if not accepted:
                    counts=[0,0,counts[0]+counts[2],counts[1]+counts[3]]
                totals+=counts
                predicted=counts[0]+counts[1]>0
                truth=row["has_defect"]
                presence+=np.asarray([predicted and truth,predicted and not truth,
                                      not predicted and truth,not predicted and not truth],dtype=np.int64)
            rows.append({"candidate":name,"presence_feature":feature,"presence_threshold":gate["threshold"],
                "localization_threshold":c["exact_localization"]["threshold"],
                "voxel_metrics":metrics(*totals),"presence_metrics":metrics(*presence)})
    return sorted(rows,key=lambda r:(r["presence_metrics"]["balanced_accuracy"]>=.8,
                                    r["voxel_metrics"]["dice"],r["presence_metrics"]["balanced_accuracy"]),reverse=True)


def freeze(args):
    output=Path(args.output).resolve()
    calibration=read(output/"calibration.json")
    gates=gated_profiles(calibration["candidates"])
    selected=gates[0]
    assert selected["presence_metrics"]["balanced_accuracy"]>=.9
    assert selected["voxel_metrics"]["dice"]>=.427
    protocol=Path(args.protocol).resolve()
    assert hashlib.sha256(protocol.read_bytes()).hexdigest()==calibration["protocol_sha256"]
    source=Path(calibration["source_run"])
    dataset=read(source/"dataset.json")
    templates={name:{"path":str(output/file),"sha256":hashlib.sha256((output/file).read_bytes()).hexdigest()}
               for name,file in (("mean","normal_mean.npy"),("std","normal_std.npy"),("upper","normal_max.npy"))}
    selection={"schema_version":1,"status":"frozen_before_test","frozen_at":datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).isoformat(),
        "source_run":str(source),"source_dataset_sha256":hashlib.sha256((source/"dataset.json").read_bytes()).hexdigest(),
        "source_data_generation_directory":dataset["source_data_generation_directory"],"protocol":str(protocol),
        "protocol_sha256":calibration["protocol_sha256"],"normal_training_volume_ids":calibration["normal_training_volume_ids"],
        "validation_volume_ids":calibration["validation_volume_ids"],"templates":templates,
        "std_floor":calibration["std_floor"],"histogram_bins":calibration["histogram_bins"],
        "support_rule":"coverage >= 0.999 * maximum coverage" if selected["candidate"].endswith(":all_views") else "coverage > 0",
        "kind":calibration["candidates"][selected["candidate"]]["kind"],"support":calibration["candidates"][selected["candidate"]]["support"],
        "selected":selected,"selection_scope":"normal TRAIN reference; VALIDATION-only variant/gate/threshold selection",
        "test_used_for_selection":False,"primary_metric_domain":"entire reconstruction grid; never a GT region mask",
        "presence_statistic":"floor(score*(bins-1))/(bins-1) quantization, then top-k mean; strict > float32 threshold",
        "localization_statistic":"unquantized float32 transformed score > float32 threshold, gated by volume presence"}
    path=Path(args.selection) if args.selection else output/"frozen_selection.json"
    if path.exists():
        raise ValueError("Frozen selection already exists; choose a new --selection path for a new version")
    write(path,selection)
    write(output/"gated_calibration.json",{"status":"validation_only_complete","test_scores_or_annotations_opened":False,"selected":selected,"candidates":gates})
    print(json.dumps({"selection":str(path),"selection_sha256":hashlib.sha256(path.read_bytes()).hexdigest(),"selected":selected}),flush=True)


def evaluate_frozen(args):
    output=Path(args.output).resolve()
    selection_path=Path(args.selection).resolve() if args.selection else output/"frozen_selection.json"
    selection=read(selection_path)
    assert selection["status"]=="frozen_before_test" and selection["test_used_for_selection"] is False
    report_path=output/"frozen_test_evaluation.json"
    if report_path.exists():
        raise ValueError("The frozen test was already evaluated; do not use it as a development loop")
    frozen_sha=hashlib.sha256(selection_path.read_bytes()).hexdigest()
    protocol_path=Path(selection["protocol"])
    assert hashlib.sha256(protocol_path.read_bytes()).hexdigest()==selection["protocol_sha256"]
    protocol=read(protocol_path)
    test=set(protocol["test_volume_ids"])
    assert not test&set(selection["normal_training_volume_ids"]+selection["validation_volume_ids"])
    source=Path(selection["source_run"])
    assert hashlib.sha256((source/"dataset.json").read_bytes()).hexdigest()==selection["source_dataset_sha256"]
    dataset=read(source/"dataset.json")
    entries={entry["volume_id"]:entry for entry in dataset["groups"]}
    arrays=[]
    for key in ("mean","std","upper"):
        reference=selection["templates"][key];path=Path(reference["path"])
        assert hashlib.sha256(path.read_bytes()).hexdigest()==reference["sha256"]
        arrays.append(np.load(path,mmap_mode="r"))
    mean,std,upper=arrays
    deviation=np.maximum(std,selection["std_floor"])
    export=Path(args.export_directory).resolve() if args.export_directory else output/"frozen_test_results"
    export.mkdir(parents=True,exist_ok=True)
    write(export/"selection_reference.json",{"selection":str(selection_path),"sha256":frozen_sha})
    rows=[]
    manifest={"status":"running","method":"method1_anomaly_normal_reference_v1","evaluation_scope":"frozen common TEST only",
              "source_method_run":str(source),"source_data_generation_directory":selection["source_data_generation_directory"],
              "frozen_selection":str(selection_path),"frozen_selection_sha256":frozen_sha,"groups_expected":len(test),"groups_completed":0,"groups":[]}
    write(export/"dataset.json",manifest)
    for index,identifier in enumerate(sorted(test),1):
        entry=entries[identifier];metadata=read(entry["normalized_volume_metadata"])
        size,matrix,origin=volume_tools.grid_contract(metadata)
        shape=tuple(int(value) for value in size[::-1])
        group={"id":identifier,"size":size,"matrix":matrix,"origin":origin,"defects":read(entry["source_defects"])["defects"]}
        raw=np.fromfile(entry["normalized_volume"],dtype="<f4").reshape(shape)
        coverage=np.fromfile(entry["normalization_coverage"],dtype="<f4").reshape(shape)
        support=coverage>0 if selection["support"]=="covered" else coverage>=float(coverage.max())*.999
        score=transform(raw,mean,deviation,upper,support,selection["kind"])
        bins=selection["histogram_bins"]
        histogram=np.bincount(np.minimum((score*(bins-1)).astype(np.int32),bins-1).ravel(),minlength=bins)
        feature=selection["selected"]["presence_feature"]
        value=float(score.max()) if feature=="maximum" else top_mean(histogram,int(feature[3:feature.index("_")]))
        accepted=value>np.float32(selection["selected"]["presence_threshold"])
        prediction=(score>np.float32(selection["selected"]["localization_threshold"])) if accepted else np.zeros(shape,dtype=bool)
        truth,rois=volume_tools.ground_truth(group)
        tp=int((truth&prediction).sum());count=int(prediction.sum());positive=int(truth.sum());fp=count-tp;fn=positive-tp;tn=truth.size-tp-fp-fn
        hits=[]
        for defect,slices,inside,fully_inside in rois:
            hit=int(prediction[slices][inside].sum()) if slices is not None else 0
            hits.append({"id":defect.get("id"),"sampled_gt_voxels":int(inside.sum()) if inside is not None else 0,
                         "positive_gt_voxels":hit,"hit":bool(hit),"whole_sphere_inside_grid_cell_extent":fully_inside})
        folder=export/identifier/f"photons_{entry['photons']}";folder.mkdir(parents=True,exist_ok=True)
        np.asarray(score,dtype="<f4").tofile(folder/"fused_score.raw")
        np.asarray(prediction,dtype="<f4").tofile(folder/"fused_mask.raw")
        for name in ("fused_score","fused_mask"):
            meta={**metadata,"result_stage":"normal_reference_score" if name=="fused_score" else "detection_mask",
                  "threshold_applied":name=="fused_mask","score_semantics":"bounded normal-TRAIN envelope residual divided by TRAIN std; not a probability",
                  "presence_gate_applied":name=="fused_mask","presence_gate_accepted":bool(accepted),"frozen_selection_sha256":frozen_sha}
            write(folder/(name+".json"),meta)
        rows.append({"volume_id":identifier,"photons":entry["photons"],"partition":"test","has_defect":bool(group["defects"]),
                     "predicted_defect":count>0,"presence_feature_value":value,"presence_gate_accepted":bool(accepted),
                     "maximum_score":float(score.max()),"minimum_score":float(score.min()),"voxel_metrics":metrics(tp,fp,fn,tn),
                     "nominal_defects":len(rois),"defect_hits":sum(h["hit"] for h in hits),"defects":hits})
        manifest["groups"].append({"status":"complete","volume_id":identifier,"photons":entry["photons"],
                                  "source_volume_metadata":entry["source_volume_metadata"],"source_defects":entry["source_defects"],
                                  "fused_score":str(folder/"fused_score.raw"),"fused_mask":str(folder/"fused_mask.raw"),
                                  "fused_volume_metadata":str(folder/"fused_mask.json")})
        manifest["groups_completed"]=index;write(export/"dataset.json",manifest)
        print(f"Frozen TEST evaluation {index}/{len(test)}: {identifier}",flush=True)
    assert hashlib.sha256(selection_path.read_bytes()).hexdigest()==frozen_sha
    report={"status":"complete","selection":str(selection_path),"selection_sha256":frozen_sha,
            "protocol_sha256":selection["protocol_sha256"],"evaluation_scope":"common frozen TEST20, one evaluation after selection",
            "test_used_for_selection":False,"limitation":"These existing test cases were previously reported in baseline analyses; not newly unseen acquisition data.",
            "metrics":volume_tools.aggregate(rows),"volumes":rows,"export_manifest":str(export/"dataset.json")}
    write(report_path,report);manifest["status"]="complete";manifest["evaluation"]=str(report_path);write(export/"dataset.json",manifest)
    print(json.dumps({"report":str(report_path),"metrics":report["metrics"]}),flush=True)


def transform(raw, mean, deviation, upper, support, kind):
    if kind == "raw":
        return np.where(support,raw,0).astype(np.float32)
    difference = raw-mean
    if kind in ("centered_z", "centered_abs_z"):
        difference -= np.median(difference[support])
    if kind == "envelope_z":
        difference = raw-upper
    z = np.abs(difference) if kind == "centered_abs_z" else np.maximum(difference,0)
    z /= deviation
    score = z/(1+z)
    score[~support] = 0
    return score.astype(np.float32)


def fit_reference(normal_groups, shape, output, cache_key):
    manifest = output / "normal_reference.json"
    if manifest.exists() and read(manifest).get("cache_key") == cache_key:
        return tuple(np.load(output/name,mmap_mode="r") for name in ("normal_mean.npy","normal_std.npy","normal_max.npy"))
    mean = np.zeros(shape,dtype=np.float64)
    m2 = np.zeros(shape,dtype=np.float64)
    upper = np.full(shape,-np.inf,dtype=np.float32)
    for index, group in enumerate(normal_groups,1):
        raw = np.fromfile(group["score_path"],dtype="<f4").reshape(shape)
        if not np.isfinite(raw).all():
            raise ValueError("Nonfinite normal reference score")
        delta = raw-mean
        mean += delta/index
        m2 += delta*(raw-mean)
        np.maximum(upper,raw,out=upper)
        print(f"Fit normal TRAIN template {index}/{len(normal_groups)}: {group['id']}",flush=True)
    deviation = np.sqrt(m2/max(1,len(normal_groups)-1)).astype(np.float32)
    for name, array in (("normal_mean.npy",mean.astype(np.float32)),("normal_std.npy",deviation),("normal_max.npy",upper)):
        np.save(output/name,array)
    write(manifest,{"cache_key":cache_key,"normal_training_volume_ids":[g["id"] for g in normal_groups],
                   "count":len(normal_groups),"shape_zyx":list(shape)})
    return tuple(np.load(output/name,mmap_mode="r") for name in ("normal_mean.npy","normal_std.npy","normal_max.npy"))


def run(args):
    began=time.perf_counter()
    output=Path(args.output).resolve();output.mkdir(parents=True,exist_ok=True)
    protocol_path=Path(args.protocol).resolve();protocol=read(protocol_path)
    train,valid,test=(set(protocol[k+"_volume_ids"]) for k in ("train","validation","test"))
    assert not (train&valid or train&test or valid&test)
    source=Path(args.run).resolve();dataset=read(source/"dataset.json")
    assert dataset["status"]=="complete"
    assert Path(dataset["source_data_generation_directory"]).resolve()==Path(protocol["source_data_generation_directory"]).resolve()
    entries={e["volume_id"]:e for e in dataset["groups"]}
    assert set(entries)==train|valid|test
    groups=[]
    for identifier in sorted(train|valid):
        e=entries[identifier]
        metadata=read(e["normalized_volume_metadata"])
        size,matrix,origin=volume_tools.grid_contract(metadata)
        defects=read(e["source_defects"])["defects"]
        groups.append({"id":identifier,"score_path":Path(e["normalized_volume"]),"defects":defects,
                       "size":size,"matrix":matrix,"origin":origin,"coverage":e["normalization_coverage"]})
    assert not set(g["id"] for g in groups)&test
    normal=[g for g in groups if g["id"] in train and not g["defects"]]
    validation=[g for g in groups if g["id"] in valid]
    assert len(normal)>=3 and len(validation)==len(valid)
    shape=tuple(int(n) for n in normal[0]["size"][::-1])
    fingerprint={"run":str(source),"ids":[g["id"] for g in normal],"files":[(str(g["score_path"]),g["score_path"].stat().st_size,g["score_path"].stat().st_mtime_ns) for g in normal]}
    cache_key=hashlib.sha256(json.dumps(fingerprint,sort_keys=True).encode()).hexdigest()
    mean,std,upper=fit_reference(normal,shape,output,cache_key)
    coverage=np.fromfile(normal[0]["coverage"],dtype="<f4").reshape(shape)
    all_support=coverage>0
    floor=max(.001,float(np.percentile(std[all_support],25)))
    deviation=np.maximum(std,floor)
    supports={"covered":all_support,"all_views":coverage>=float(coverage.max())*.999}
    kinds=("raw","positive_z","centered_z","centered_abs_z","envelope_z")
    candidates={f"{kind}:{support}":{"kind":kind,"support":support,"positive_hist":np.zeros(args.bins,dtype=np.int64),
                                  "total_hist":np.zeros(args.bins,dtype=np.int64),"volume_statistics":[]}
                for kind in kinds for support in supports}
    for index,group in enumerate(validation,1):
        raw=np.fromfile(group["score_path"],dtype="<f4").reshape(shape)
        truth,_=volume_tools.ground_truth(group)
        for name,c in candidates.items():
            score=transform(raw,mean,deviation,upper,supports[c["support"]],c["kind"])
            quantized=np.minimum((score*(args.bins-1)).astype(np.int32),args.bins-1)
            total=np.bincount(quantized.ravel(),minlength=args.bins)
            positive=np.bincount(quantized[truth],minlength=args.bins)
            c["total_hist"]+=total;c["positive_hist"]+=positive
            c["volume_statistics"].append({"volume_id":group["id"],"has_defect":bool(group["defects"]),
                "maximum":float(score.max()),"top100_mean":top_mean(total,100),"top1000_mean":top_mean(total,1000)})
        print(f"Validation calibration {index}/{len(validation)}: {group['id']}",flush=True)
    results={}
    for name,c in candidates.items():
        # Histograms are only a coarse calibration search; the chosen scalar
        # threshold is evaluated again on the unquantized float32 scores below.
        positives=c["positive_hist"].sum()
        tp=positives-np.cumsum(c["positive_hist"])
        predicted=c["total_hist"].sum()-np.cumsum(c["total_hist"])
        dice=2*tp/np.maximum(predicted+positives,1)
        best=int(np.flatnonzero(dice==dice.max())[-1])
        threshold=best/(args.bins-1)
        presence={feature:presence_fit([v[feature] for v in c["volume_statistics"]],
                                      [v["has_defect"] for v in c["volume_statistics"]])
                  for feature in ("maximum","top100_mean","top1000_mean")}
        results[name]={"kind":c["kind"],"support":c["support"],"coarse_localization_threshold":threshold,
                       "coarse_calibration_dice":float(dice[best]),"presence":presence,
                       "volume_statistics":c["volume_statistics"]}
    # Re-evaluate the strongest transforms on exact float scores. Whole-grid
    # denominators include uncovered/support-rejected GT voxels as false negatives.
    ranked=sorted(results,key=lambda k:results[k]["coarse_calibration_dice"],reverse=True)
    exact_names=list(dict.fromkeys(ranked[:4]+["raw:covered"]))
    for name in exact_names:
        c=results[name];threshold=np.float32(c["coarse_localization_threshold"]);totals=np.zeros(4,dtype=np.int64)
        rows=[]
        for group in validation:
            raw=np.fromfile(group["score_path"],dtype="<f4").reshape(shape)
            truth,_=volume_tools.ground_truth(group)
            score=transform(raw,mean,deviation,upper,supports[c["support"]],c["kind"])
            prediction=score>threshold
            tp=int((truth&prediction).sum());fp=int(prediction.sum())-tp;fn=int(truth.sum())-tp;tn=truth.size-tp-fp-fn
            totals+=np.array([tp,fp,fn,tn]);rows.append({"volume_id":group["id"],"voxel_metrics":metrics(tp,fp,fn,tn),"has_defect":bool(group["defects"])})
        c["exact_localization"]={"threshold":float(threshold),"voxel_metrics":metrics(*totals),"volumes":rows}
        print(f"Exact validation {name}: Dice={c['exact_localization']['voxel_metrics']['dice']:.5f}",flush=True)
    best_name=max(exact_names,key=lambda k:results[k]["exact_localization"]["voxel_metrics"]["dice"])
    best_presence=max(((name,feature,stats) for name,c in results.items() for feature,stats in c["presence"].items()),
                      key=lambda row:(row[2]["balanced_accuracy"],row[2]["f1"],-row[2]["fp"]))
    report={"status":"validation_calibration_complete","source_run":str(source),"protocol":str(protocol_path),
        "protocol_sha256":hashlib.sha256(protocol_path.read_bytes()).hexdigest(),"test_scores_or_annotations_opened":False,
        "normal_training_volume_ids":[g["id"] for g in normal],"validation_volume_ids":sorted(valid),
        "template_cache_key":cache_key,"std_floor":floor,"grid_shape_zyx":list(shape),"histogram_bins":args.bins,
        "support_fractions":{k:float(v.mean()) for k,v in supports.items()},"primary_metric_domain":"entire saved grid",
        "selected_localization_candidate":best_name,"selected_presence_candidate":best_presence[0],
        "selected_presence_feature":best_presence[1],"selected_presence":best_presence[2],"candidates":results,
        "elapsed_seconds":time.perf_counter()-began}
    write(output/"calibration.json",report)
    print(json.dumps({"report":str(output/"calibration.json"),"best_localization":best_name,
        "validation_voxel_metrics":results[best_name]["exact_localization"]["voxel_metrics"],
        "best_presence":best_presence},ensure_ascii=False),flush=True)


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run",default=str(ROOT/"Data/output/method_1_by_angle_fov_normalized/run_20261026_150952_37052_0000"))
    parser.add_argument("--protocol",default=str(ROOT/"Data/output/development_20261112/protocol.json"))
    parser.add_argument("--output",default=str(ROOT/"Data/output/development_20261112/method1"))
    parser.add_argument("--bins",type=int,default=4096)
    parser.add_argument("--freeze-calibration",action="store_true")
    parser.add_argument("--evaluate-frozen",action="store_true")
    parser.add_argument("--selection")
    parser.add_argument("--export-directory")
    arguments=parser.parse_args()
    if arguments.freeze_calibration:
        freeze(arguments)
    elif arguments.evaluate_frozen:
        evaluate_frozen(arguments)
    else:
        run(arguments)
