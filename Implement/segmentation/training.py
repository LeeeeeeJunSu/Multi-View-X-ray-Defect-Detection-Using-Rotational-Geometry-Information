"""Shared-angle SEG optimization and validation-only model selection."""
import hashlib
import math
from pathlib import Path
import random
import time
import numpy as np
import torch
from torch.utils.data import DataLoader
from multiview_rcnn.dataset import read_json,replace_file_with_retry,write_json
from .data import PatchDataset
from .model import ResidualUNet,segmentation_loss


SCHEMA="method2_pytorch_residual_unet_v1"


def counts(tp,fp,fn,tn):
    return {"tp":int(tp),"fp":int(fp),"fn":int(fn),"tn":int(tn),
            "precision":float(tp/(tp+fp)) if tp+fp else None,
            "recall":float(tp/(tp+fn)) if tp+fn else None,
            "dice":float(2*tp/(2*tp+fp+fn)) if 2*tp+fp+fn else 1.0,
            "f1":float(2*tp/(2*tp+fp+fn)) if 2*tp+fp+fn else 1.0,
            "iou":float(tp/(tp+fp+fn)) if tp+fp+fn else 1.0}


def calibrate_pixels(probabilities,truth,bins=512):
    """Foreground micro Dice over every validation pixel, including normals."""
    probabilities=np.asarray(probabilities,dtype=np.float32)
    truth=np.asarray(truth,dtype=bool)
    if probabilities.shape!=truth.shape or not np.isfinite(probabilities).all() or (probabilities<0).any() or (probabilities>1).any():
        raise ValueError("Finite0..1 probabilities and matching binary GT are required")
    if not isinstance(bins,int) or bins<2:
        raise ValueError("At least two calibration bins are required")
    # Ceil-bin labels preserve the comparison p > threshold at each bin edge.
    # searchsorted also handles exact float32 edge values without rounding a
    # probability onto the wrong side of the strict decision threshold.
    thresholds=np.linspace(0,1,bins,dtype=np.float32)
    quantized=np.searchsorted(thresholds,probabilities,side="left").astype(np.int32)
    total=np.bincount(quantized.ravel(),minlength=bins)
    positive=np.bincount(quantized[truth],minlength=bins)
    tp=int(truth.sum())-np.cumsum(positive)
    predicted=probabilities.size-np.cumsum(total)
    denominator=predicted+int(truth.sum())
    dice=np.divide(2*tp,denominator,out=np.zeros_like(tp,dtype=float),where=denominator>0)
    index=int(np.flatnonzero(dice==dice.max())[-1])
    threshold=thresholds[index]
    prediction=probabilities>threshold
    a=int((prediction&truth).sum());b=int(prediction.sum())-a;c=int(truth.sum())-a;d=truth.size-a-b-c
    return {"threshold":float(threshold),"foreground_pixel_metrics":counts(a,b,c,d),
            "threshold_selection_scope":"validation only; foreground-only microDice; no background-inclusive headline F1",
            "quantized_search_bins":bins}


def save_checkpoint(path,payload):
    path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    temporary=path.with_suffix(path.suffix+".tmp")
    torch.save(payload,temporary)
    replace_file_with_retry(temporary,path)


def validation_prediction(model,images,indices,device,batch_size=8):
    model.eval()
    output=np.empty((len(indices),1,*images.shape[-2:]),dtype=np.float32)
    with torch.no_grad():
        for start in range(0,len(indices),batch_size):
            selected=indices[start:start+batch_size]
            batch=torch.from_numpy(np.asarray(images[selected],dtype=np.float32)).to(device)
            with torch.amp.autocast(device.type,enabled=device.type=="cuda"):
                prediction=model(batch).sigmoid()
            output[start:start+len(selected)]=prediction.float().cpu().numpy()
    return output


def train(cache_path,output_directory,epochs=20,device="cuda",batch_size=16,patch_size=128,
          learning_rate=.001,pos_weight=64.,base_channels=16,levels=3,seed=1729,resume=None,
          checkpoint_every=5,positive_sampling="pixel"):
    device=torch.device(device)
    if epochs<1 or batch_size<1 or learning_rate<=0 or checkpoint_every<0:
        raise ValueError("Positive epochs, batch size, learning rate and nonnegative checkpoint interval required")
    if device.type=="cuda" and not torch.cuda.is_available():
        raise ValueError("CUDA unavailable")
    torch.set_num_threads(4)
    random.seed(seed);np.random.seed(seed);torch.manual_seed(seed)
    if device.type=="cuda":torch.cuda.manual_seed_all(seed)
    cache_path=Path(cache_path).resolve();manifest=read_json(cache_path)
    if manifest.get("status")!="complete":raise ValueError("Prepared cache is incomplete")
    output=Path(output_directory).resolve();output.mkdir(parents=True,exist_ok=True)
    dataset=PatchDataset(cache_path,patch_size=patch_size,seed=seed,positive_sampling=positive_sampling)
    images=np.load(manifest["images"],mmap_mode="r");masks=np.load(manifest["masks"],mmap_mode="r")
    validation_indices=[r["index"] for r in manifest["rows"] if r["split"]=="validation"]
    validation_rows=[r for r in manifest["rows"] if r["split"]=="validation"]
    if not validation_indices:raise ValueError("Validation images required")
    loader=DataLoader(dataset,batch_size=batch_size,shuffle=False,num_workers=0,pin_memory=device.type=="cuda")
    model=ResidualUNet(base_channels=base_channels,levels=levels).to(device)
    optimizer=torch.optim.AdamW(model.parameters(),lr=learning_rate,weight_decay=.0001)
    scaler=torch.amp.GradScaler(device.type,enabled=device.type=="cuda")
    contract={"cache_key":manifest["cache_key"],"input_contract":manifest["input_contract"],
              "model_config":model.get_config(),"seed":seed,"patch_size":patch_size,"batch_size":batch_size,
              "learning_rate":learning_rate,"pos_weight":pos_weight,"backend_migration":"Neuro-T/NeuroR SEG -> shared PyTorch residual U-Net; original baselines preserved"}
    if positive_sampling!="pixel":contract["positive_sampling"]=positive_sampling
    write_json(output/"configuration.json",{**contract,"epochs":epochs,"device":str(device)})
    start_epoch=0;history=[];best=-1.;elapsed_before=0.
    if resume:
        saved=torch.load(resume,map_location="cpu",weights_only=True)
        if saved.get("schema")!=SCHEMA or saved.get("contract")!=contract or "optimizer_state" not in saved:
            raise ValueError("Resume checkpoint contract differs")
        model.load_state_dict(saved["state_dict"]);optimizer.load_state_dict(saved["optimizer_state"])
        scaler.load_state_dict(saved["scaler_state"])
        start_epoch=saved["epoch"];history=saved["history"];best=saved["best_validation_dice"];elapsed_before=saved["elapsed_seconds"]
        torch.set_rng_state(saved["rng_cpu"].cpu())
        if device.type=="cuda":torch.cuda.set_rng_state_all([v.cpu() for v in saved["rng_cuda"]])
        save_checkpoint(output/"best.pt",saved["best_checkpoint"])
    began=time.perf_counter()
    for epoch in range(start_epoch,epochs):
        dataset.set_epoch(epoch);model.train();totals={"loss":0.,"loss_bce":0.,"loss_dice":0.};seen=0
        epoch_start=time.perf_counter()
        if device.type=="cuda":torch.cuda.reset_peak_memory_stats(device)
        for index,(features,target) in enumerate(loader):
            features=features.to(device,non_blocking=True);target=target.to(device,non_blocking=True)
            optimizer.zero_grad(set_to_none=True)
            with torch.amp.autocast(device.type,enabled=device.type=="cuda"):
                losses=segmentation_loss(model(features),target,pos_weight=pos_weight)
            if not torch.isfinite(losses["loss"]):raise ValueError("Nonfinite segmentation loss")
            scaler.scale(losses["loss"]).backward();scaler.unscale_(optimizer)
            torch.nn.utils.clip_grad_norm_(model.parameters(),10.)
            scaler.step(optimizer);scaler.update()
            count=len(features);seen+=count
            for key in totals:totals[key]+=float(losses[key].detach())*count
            if (index+1)%20==0 or index+1==len(loader):
                print(f"SEG epoch {epoch+1}/{epochs} train {index+1}/{len(loader)} loss={float(losses['loss'].detach()):.5f}",flush=True)
        probabilities=validation_prediction(model,images,validation_indices,device)
        validation_truth=np.asarray(masks[validation_indices],dtype=bool)
        calibration=calibrate_pixels(probabilities,validation_truth)
        score=calibration["foreground_pixel_metrics"]["dice"]
        row={"epoch":epoch+1,"training":{k:v/seen for k,v in totals.items()},"validation":calibration,
             "epoch_seconds":time.perf_counter()-epoch_start,
             "peak_allocated_gpu_bytes":torch.cuda.max_memory_allocated(device) if device.type=="cuda" else 0}
        history.append(row)
        payload={"schema":SCHEMA,"epoch":epoch+1,"state_dict":model.state_dict(),"contract":contract,
                 "validation":calibration,"best_validation_dice":max(best,score)}
        if score>best:
            best=score;save_checkpoint(output/"best.pt",payload)
            np.save(output/"best_validation_probabilities.npy",probabilities)
            write_json(output/"best_validation_predictions.json",{"status":"complete","checkpoint":str(output/"best.pt"),
                "epoch":epoch+1,"probabilities":str(output/"best_validation_probabilities.npy"),
                "shape":list(probabilities.shape),"rows":validation_rows,"cache":str(cache_path),
                "input_contract":manifest["input_contract"],"2d_threshold_not_applied":True,
                "semantics":"raw foreground probability per pixel, every source view, including normal/zero-score views"})
        if checkpoint_every and (epoch+1)%checkpoint_every==0:
            save_checkpoint(output/f"epoch_{epoch+1:03d}.pt",payload)
        elapsed=elapsed_before+time.perf_counter()-began
        latest={**payload,"optimizer_state":optimizer.state_dict(),"scaler_state":scaler.state_dict(),
                "history":history,"elapsed_seconds":elapsed,"rng_cpu":torch.get_rng_state(),
                "rng_cuda":torch.cuda.get_rng_state_all() if device.type=="cuda" else [],
                "best_checkpoint":torch.load(output/"best.pt",map_location="cpu",weights_only=True)}
        save_checkpoint(output/"latest.pt",latest)
        write_json(output/"history.json",{"status":"training","epochs":history,"best_validation_dice":best,"elapsed_seconds":elapsed})
        print(f"SEG epoch {epoch+1}/{epochs} VALIDATION foregroundDice={score:.5f} threshold={calibration['threshold']:.5f}",flush=True)
    write_json(output/"history.json",{"status":"complete","epochs":history,"best_validation_dice":best,
                                    "elapsed_seconds":elapsed_before+time.perf_counter()-began})
    dataset.close();images._mmap.close();masks._mmap.close()
    return output/"best.pt"


def predict_checkpoint(cache_path,checkpoint_path,output_directory,device="cuda"):
    device=torch.device(device);manifest=read_json(cache_path)
    saved=torch.load(checkpoint_path,map_location="cpu",weights_only=True)
    if saved.get("schema")!=SCHEMA or saved["contract"]["cache_key"]!=manifest["cache_key"]:
        raise ValueError("Inference cache differs from model input contract")
    model=ResidualUNet(**saved["contract"]["model_config"]).to(device);model.load_state_dict(saved["state_dict"])
    images=np.load(manifest["images"],mmap_mode="r")
    rows=[r for r in manifest["rows"] if r["split"]=="validation"]
    probabilities=validation_prediction(model,images,[r["index"] for r in rows],device)
    output=Path(output_directory).resolve();output.mkdir(parents=True,exist_ok=True)
    np.save(output/"validation_probabilities.npy",probabilities)
    images._mmap.close()
    write_json(output/"validation_predictions.json",{"status":"complete","checkpoint":str(Path(checkpoint_path).resolve()),
        "checkpoint_sha256":hashlib.sha256(Path(checkpoint_path).read_bytes()).hexdigest(),"epoch":saved["epoch"],
        "probabilities":str(output/"validation_probabilities.npy"),"shape":list(probabilities.shape),"rows":rows,
        "input_contract":manifest["input_contract"],"2d_threshold_not_applied":True})
    return output/"validation_predictions.json"
