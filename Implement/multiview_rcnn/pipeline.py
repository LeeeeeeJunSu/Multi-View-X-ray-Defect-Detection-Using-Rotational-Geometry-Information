"""Training, checkpoint inference and held-out object evaluation for methods 3/4."""
import datetime
import hashlib
import io
from pathlib import Path
import random
import time
import numpy as np
from PIL import Image
from .dataset import group_tensors, load_groups, replace_file_with_retry, split_volumes, write_json
from .evaluation import aggregate_evaluations, evaluate_instances
from .protocol import load_protocol
from .validation import detection_selection_key, evaluate_validation_detection
from .continuous_masks import REPRESENTATION,project_roi_instances,roi_mask_grid
from .geometry import (box_world, projected_truth, project_instances, rasterize_instances,
                       source_grid, targets_on_grid)


SCHEMA = "multiview_rcnn_3d_v1"
RESUME_SCHEMA = "multiview_rcnn_epoch_resume_v1"


def _synchronize(device):
    import torch
    if device.type == "cuda":
        torch.cuda.synchronize(device)


def _input_contract(settings):
    contract = {key: settings.get(key, default) for key, default in (
        ("input_size",[256,256]), ("input_min",0), ("input_max",65535),
        ("feature_grid_size",[80,80,80]), ("feature_grid","detector_fov"))}
    if settings.get("normal_reference_path"):
        contract["normal_reference_sha256"] = hashlib.sha256(Path(settings["normal_reference_path"]).read_bytes()).hexdigest()
    return contract


def prepare_manifest(groups, splits):
    rows = []
    for group in groups:
        boxes, masks, excluded = targets_on_grid(group["defects"], group["feature_grid"])
        rows.append({"volume_id": group["volume_id"], "photons": group["photons"],
            "split": next(k for k,v in splits.items() if group["volume_id"] in v),
            "source_metadata": group["metadata_path"], "source_defects": group["defects_path"],
            "views": group["views"], "feature_grid": group["feature_grid"].metadata(),
            "boxes": boxes.tolist(), "excluded_outside_grid": excluded,
            "unresolved_mask_instances": int((masks.reshape(len(masks),-1).sum(1)==0).sum()) if len(masks) else 0})
    return {"status":"prepared", "split_unit":"whole_volume", "independent_volume_holdout":True,
            "splits": splits, "groups":rows,
            "unresolved_mask_policy":"analytic boxes retained; empty sampled GT instances excluded from mask loss"}


def _save_checkpoint(path, payload):
    import torch
    temporary = path.with_suffix(".pt.tmp")
    torch.save(payload, temporary)
    replace_file_with_retry(temporary, path)


def _optimizer_contract(settings):
    training = settings.get("training", {})
    return {"learning_rate": training.get("learning_rate", 1e-4),
            "weight_decay": training.get("weight_decay", 1e-4),
            "seed": training.get("seed", 1729)}


def _selection_contract(settings):
    training = settings.get("training", {})
    name = training.get("selection", "validation_loss")
    if name == "validation_loss":
        return {"name": name}
    if name != "validation_detection":
        raise ValueError("training.selection must be validation_loss or validation_detection")
    interval = training.get("validation_detection_interval", 2)
    if isinstance(interval, bool) or not isinstance(interval, int) or interval < 1:
        raise ValueError("training.validation_detection_interval must be a positive integer")
    return {"name": name, "interval": interval, "metric": "validation_3d_bbox_iou_0.5"}


def _capture_rng(device):
    import torch
    numpy_state = np.random.get_state()
    return {"python": random.getstate(), "torch_cpu": torch.get_rng_state(),
            "torch_cuda": torch.cuda.get_rng_state_all() if device.type == "cuda" else [],
            "numpy": {"bit_generator": numpy_state[0], "keys": numpy_state[1].tolist(),
                      "position": int(numpy_state[2]), "has_gauss": int(numpy_state[3]),
                      "cached_gaussian": float(numpy_state[4])}}


def _restore_rng(saved, device):
    import torch
    numpy_state = saved["numpy"]
    random.setstate(saved["python"])
    np.random.set_state((numpy_state["bit_generator"], np.asarray(numpy_state["keys"], dtype=np.uint32),
                         numpy_state["position"], numpy_state["has_gauss"], numpy_state["cached_gaussian"]))
    torch.set_rng_state(saved["torch_cpu"].cpu())
    if device.type == "cuda":
        if len(saved["torch_cuda"]) != torch.cuda.device_count():
            raise ValueError("Resume CUDA device count differs from the saved RNG state")
        torch.cuda.set_rng_state_all([state.cpu() for state in saved["torch_cuda"]])


def _load_initial_checkpoint(settings, method, splits, model_config):
    """Warm-start a new optimizer only from a method/protocol-matched model."""
    import torch
    path = Path(settings["training"]["initial_checkpoint"]).resolve()
    payload = path.read_bytes()
    digest = hashlib.sha256(payload).hexdigest()
    expected_digest = settings["training"].get("initial_checkpoint_sha256")
    if expected_digest is not None and expected_digest != digest:
        raise ValueError("training.initial_checkpoint SHA256 differs from the pinned source")
    saved = torch.load(io.BytesIO(payload), map_location="cpu", weights_only=True)
    if saved.get("schema") != SCHEMA:
        raise ValueError("training.initial_checkpoint requires an inference model.pt; use resume_checkpoint for optimizer recovery")
    expected = {"method": method, "input_contract": _input_contract(settings), "splits": splits,
                "source_data_generation_directory": settings["source_data_generation_directory"]}
    for key, value in expected.items():
        if saved.get(key) != value:
            raise ValueError(f"Initial checkpoint {key} differs from the requested training contract")
    allowed = {"box_roi_align", "mask_roi_align", "raw_signal_features", "instance_balanced_rpn", "score_threshold", "nms_threshold", "proposals"}
    source_config = saved.get("model_config", {})
    if ({key: value for key, value in source_config.items() if key not in allowed}
            != {key: value for key, value in model_config.items() if key not in allowed}):
        raise ValueError("Initial checkpoint model_config differs beyond permitted nonparameter changes")
    changes = {}
    for key in allowed:
        old, new = source_config.get(key, False if key in ("box_roi_align","mask_roi_align","raw_signal_features","instance_balanced_rpn") else None), model_config.get(key, False if key in ("box_roi_align","mask_roi_align","raw_signal_features","instance_balanced_rpn") else None)
        if old != new:
            changes[key] = {"from": old, "to": new}
    metadata = {"type": "warm_start_new_optimizer", "checkpoint_path": str(path), "checkpoint_sha256": digest,
                "source_epoch": saved.get("best_epoch"), "source_validation_loss": saved.get("validation_loss"),
                "allowed_model_changes": changes}
    return saved, metadata


def _load_initial_weights(model,saved,metadata):
    """Only a newly enabled zero raw-signal projection may add parameters."""
    source=saved['state_dict'];destination=model.state_dict()
    added=set(destination)-set(source);extra=set(source)-set(destination)
    permitted=({'raw_signal_projection.weight','raw_signal_projection.bias'}
               if model.raw_signal_features and not saved['model_config'].get('raw_signal_features',False) else set())
    if added!=permitted or extra:
        raise ValueError(f'Initial checkpoint state keys differ: missing={sorted(added)}, unexpected={sorted(extra)}')
    merged=dict(source)
    if permitted:
        import torch
        if any(torch.count_nonzero(destination[key]) for key in permitted):
            raise ValueError('New raw-signal warm-start projection must be initialized to zeros')
        metadata['allowed_added_parameters']=[{'name':key,'shape':list(destination[key].shape),'initialization':'zeros'}
                                              for key in sorted(permitted)]
        merged.update({key:destination[key] for key in permitted})
    model.load_state_dict(merged,strict=True)


def _validate_resume(saved, settings, method, splits, device, model_config):
    if saved.get("schema") != RESUME_SCHEMA:
        raise ValueError("training.resume_checkpoint requires a complete epoch resume.pt; a best-only model.pt cannot resume training")
    expected = {"method": method, "input_contract": _input_contract(settings),
                "model_config": model_config, "splits": splits,
                "optimizer_contract": _optimizer_contract(settings), "device_type": device.type,
                "source_data_generation_directory": settings["source_data_generation_directory"]}
    for key, value in expected.items():
        if saved.get(key) != value:
            raise ValueError(f"Resume {key} differs from the requested training contract")
    selection_contract = _selection_contract(settings)
    if saved.get("selection_contract", {"name": "validation_loss"}) != selection_contract:
        raise ValueError("Resume checkpoint-selection contract differs from requested training")
    epoch, history = saved.get("completed_epoch"), saved.get("history")
    if (isinstance(epoch, bool) or not isinstance(epoch, int) or epoch < 1
            or not isinstance(history, list) or len(history) != epoch
            or [row.get("epoch") for row in history] != list(range(1, epoch + 1))):
        raise ValueError("Resume history does not match its completed epoch")
    if epoch > settings.get("training", {}).get("epochs", 100):
        raise ValueError("Requested epochs precede the saved completed epoch")
    values = [row.get(key, float("nan")) for row in history for key in ("train_loss", "validation_loss")]
    if not np.isfinite(values).all() or not np.isfinite(saved.get("training_ms", float("nan"))) or saved["training_ms"] < 0:
        raise ValueError("Resume loss history and elapsed time must be finite")
    best = min(history, key=lambda row: row["validation_loss"])
    inference = saved.get("best_checkpoint", {})
    selected = best
    if selection_contract["name"] == "validation_detection":
        evaluated = [row for row in history if "validation_detection" in row]
        if not evaluated:
            raise ValueError("Resume detection selection has no actual validation inference records")
        selected = max(evaluated, key=lambda row: detection_selection_key(row["validation_detection"]))
        if (inference.get("validation_selection") != selected["validation_detection"]
                or saved.get("best_detection") != selected["validation_detection"]):
            raise ValueError("Resume detection checkpoint disagrees with validation inference history")
    if (saved.get("best_validation_loss") != best["validation_loss"]
            or inference.get("schema") != SCHEMA or inference.get("best_epoch") != selected["epoch"]
            or inference.get("validation_loss") != selected["validation_loss"]):
        raise ValueError("Resume best inference checkpoint disagrees with validation history")
    for key in ("method", "input_contract", "model_config", "splits", "source_data_generation_directory"):
        if inference.get(key) != expected[key]:
            raise ValueError(f"Resume best inference checkpoint {key} differs from its training contract")
    if not all(key in saved for key in ("state_dict", "optimizer_state", "rng_state")):
        raise ValueError("Resume checkpoint is missing model, optimizer or RNG state")
    if inference.get("initialization") != saved.get("initialization"):
        raise ValueError("Resume initialization provenance differs from its best inference checkpoint")


def train(groups, settings, method, directory, splits, device):
    import torch
    from .model import MultiViewRCNN
    seed = settings.get("training",{}).get("seed",1729)
    random.seed(seed); np.random.seed(seed); torch.manual_seed(seed)
    if device.type == "cuda":
        torch.cuda.manual_seed_all(seed)
    training = settings.get("training",{})
    selection_contract = _selection_contract(settings)
    detection_selection = selection_contract["name"] == "validation_detection"
    if training.get("resume_checkpoint") and training.get("initial_checkpoint"):
        raise ValueError("training.initial_checkpoint and resume_checkpoint are mutually exclusive")
    resume = None
    if training.get("resume_checkpoint"):
        resume = torch.load(training["resume_checkpoint"], map_location="cpu", weights_only=True)
        if resume.get("schema") != RESUME_SCHEMA:
            raise ValueError("training.resume_checkpoint requires a complete epoch resume.pt; a best-only model.pt cannot resume training")
    model_options = dict(settings.get("model", {}))
    requested_pretrained = model_options.get("pretrained", True)
    if resume is not None or training.get("initial_checkpoint"):
        model_options["pretrained"] = False
    model = MultiViewRCNN(method=method, **model_options).to(device)
    # A resume already contains all image-backbone weights; avoid a redundant
    # download while retaining the original constructor contract in artifacts.
    model.config["pretrained"] = requested_pretrained
    initialization = None
    if training.get("initial_checkpoint"):
        initial, initialization = _load_initial_checkpoint(settings, method, splits, model.get_config())
        _load_initial_weights(model,initial,initialization)
        del initial
    if resume is not None:
        initialization = resume.get("initialization")
    if initialization is not None:
        settings["training_initialization"] = initialization
    else:
        settings.pop("training_initialization", None)
    optimizer = torch.optim.AdamW((p for p in model.parameters() if p.requires_grad),
        lr=training.get("learning_rate",1e-4), weight_decay=training.get("weight_decay",1e-4))
    checkpoint = directory / "training" / "model.pt"
    checkpoint.parent.mkdir(parents=True, exist_ok=True)
    resume_path = checkpoint.parent / "resume.pt"
    training_groups = [g for g in groups if g["volume_id"] in splits["train"]]
    validation_groups = [g for g in groups if g["volume_id"] in splits["validation"]]
    history, best, start_epoch, elapsed_before, best_detection = [], float("inf"), 0, 0.0, None
    if resume is not None:
        _validate_resume(resume, settings, method, splits, device, model.get_config())
        model.load_state_dict(resume["state_dict"], strict=True)
        optimizer.load_state_dict(resume["optimizer_state"])
        history = list(resume["history"])
        best, start_epoch = resume["best_validation_loss"], resume["completed_epoch"]
        best_detection = resume.get("best_detection")
        elapsed_before = resume["training_ms"]
        # Embed the best weights in resume.pt so an interruption between the
        # best-model and resume writes never couples two inconsistent files.
        _save_checkpoint(checkpoint, resume["best_checkpoint"])
        _restore_rng(resume["rng_state"], device)
        resume["best_checkpoint_path"] = str(checkpoint.resolve())
        _save_checkpoint(resume_path, resume)
        print(f"Resuming after completed epoch {start_epoch}/{training.get('epochs', 100)}", flush=True)
    began = time.perf_counter()
    for epoch in range(start_epoch, training.get("epochs",100)):
        totals = {}
        shuffled = training_groups.copy(); random.shuffle(shuffled)
        for phase, phase_groups in (("train",shuffled),("validation",validation_groups)):
            # Losses require training forward; freeze BN statistics for validation
            # so held-out images never update the model's running state.
            model.train()
            if phase == "validation":
                for module in model.modules():
                    if isinstance(module, torch.nn.modules.batchnorm._BatchNorm):
                        module.eval()
            total = 0.0
            for index, group in enumerate(phase_groups):
                images, samples, valid, targets, _ = group_tensors(group,settings,device)
                optimizer.zero_grad(set_to_none=True)
                with torch.set_grad_enabled(phase == "train"):
                    output = model(images,samples,valid,targets)
                    loss = sum(output["losses"].values())
                    if not torch.isfinite(loss):
                        raise ValueError("Nonfinite detector loss; training stopped")
                    if phase == "train":
                        loss.backward()
                        torch.nn.utils.clip_grad_norm_(model.parameters(),10.0)
                        optimizer.step()
                total += float(loss.detach())
                print(f"Epoch {epoch+1}/{training.get('epochs',100)} {phase} {index+1}/{len(phase_groups)} loss={float(loss.detach()):.5f}",flush=True)
            totals[phase+"_loss"] = total / len(phase_groups)
        epoch_row = {"epoch":epoch+1,**totals}
        improved_loss = totals["validation_loss"] < best
        best = min(best, totals["validation_loss"])
        selected_now = None
        if detection_selection and (epoch == 0 or (epoch+1) % selection_contract["interval"] == 0
                                    or epoch+1 == training.get("epochs",100)):
            selected_now = evaluate_validation_detection(model, validation_groups, settings, device)
            epoch_row["validation_detection"] = selected_now
            print(f"Validation detection epoch {epoch+1}: F1={selected_now['metrics']['f1']:.5f}, "
                  f"presence BA={selected_now['metrics']['presence_balanced_accuracy']}, "
                  f"score threshold={selected_now['score_threshold']:.6f}", flush=True)
        improved_detection = (selected_now is not None and
                              (best_detection is None or detection_selection_key(selected_now) > detection_selection_key(best_detection)))
        history.append(epoch_row)
        if improved_detection or (not detection_selection and improved_loss):
            payload = {"schema":SCHEMA,"method":method,"model_config":model.get_config(),
                "state_dict":model.state_dict(),"input_contract":_input_contract(settings),"splits":splits,
                "source_data_generation_directory":settings["source_data_generation_directory"],
                "best_epoch":epoch+1,"validation_loss":totals["validation_loss"]}
            if improved_detection:
                best_detection = selected_now
                payload["validation_selection"] = selected_now
            if initialization is not None:
                payload["initialization"] = initialization
            _save_checkpoint(checkpoint, payload)
        elapsed = elapsed_before + (time.perf_counter()-began)*1000
        # The resume checkpoint is the authoritative completed-epoch boundary.
        # It is written even when validation did not improve, before history is
        # published. NumPy state uses primitives to permit weights_only loading.
        _save_checkpoint(resume_path, {"schema": RESUME_SCHEMA, "method": method,
            "model_config": model.get_config(), "input_contract": _input_contract(settings),
            "splits": splits, "source_data_generation_directory": settings["source_data_generation_directory"],
            "optimizer_contract": _optimizer_contract(settings), "device_type": device.type,
            "state_dict": model.state_dict(), "optimizer_state": optimizer.state_dict(),
            "rng_state": _capture_rng(device), "completed_epoch": epoch+1,
            "history": history, "best_validation_loss": best, "training_ms": elapsed,
            "selection_contract": selection_contract, "best_detection": best_detection,
            "initialization": initialization,
            "best_checkpoint_path": str(checkpoint.resolve()),
            "best_checkpoint": torch.load(checkpoint, map_location="cpu", weights_only=True)})
        write_json(directory / "training" / "history.json", {"epochs":history,"best_validation_loss":best,
            "selection_contract":selection_contract,"best_validation_detection":best_detection,
            "training_ms":elapsed,
            "reproducibility":"seeded CPU/CUDA; CUDA grid_sample backward may be nondeterministic"})
    if start_epoch == training.get("epochs", 100):
        write_json(directory / "training" / "history.json", {"epochs":history,"best_validation_loss":best,
            "selection_contract":selection_contract,"best_validation_detection":best_detection,
            "training_ms":elapsed_before,
            "reproducibility":"seeded CPU/CUDA; CUDA grid_sample backward may be nondeterministic"})
    return checkpoint, elapsed_before + (time.perf_counter()-began)*1000


def load_model(checkpoint, method, settings, device):
    import torch
    from .model import MultiViewRCNN
    saved = torch.load(checkpoint, map_location=device, weights_only=True)
    if saved.get("schema") != SCHEMA or saved.get("method") != method:
        raise ValueError("Checkpoint schema or method does not match this detector")
    if saved["input_contract"] != _input_contract(settings):
        raise ValueError("Input window, image size or feature-grid policy differs from training checkpoint")
    model_config = dict(saved["model_config"])
    model_config["pretrained"] = False  # all weights come from checkpoint; never redownload on inference
    # Inference thresholds may be adjusted explicitly without changing weights.
    calibrated = saved.get("validation_selection") if settings.get("use_calibrated_threshold", True) else None
    for key in ("score_threshold","nms_threshold","proposals"):
        if key == "score_threshold" and calibrated is not None:
            continue
        if key in settings.get("model",{}):
            model_config[key] = settings["model"][key]
    if calibrated is not None:
        model_config["score_threshold"] = calibrated["score_threshold"]
    if "inference_score_threshold" in settings:
        model_config["score_threshold"] = settings["inference_score_threshold"]
    model = MultiViewRCNN(**model_config).to(device)
    model.load_state_dict(saved["state_dict"],strict=True)
    model.eval()
    return model, saved


def _write_volume(path, values, grid, semantics):
    np.asarray(values,dtype="<f4").tofile(path)
    write_json(path.with_suffix(".json"),{**grid.metadata(),"semantics":semantics})


def infer_group(model, group, settings, directory, device):
    import torch
    images, samples, valid, _, _ = group_tensors(group,settings,device)
    _synchronize(device); began = time.perf_counter()
    with torch.no_grad():
        output = model(images,samples,valid)
    _synchronize(device); inference_ms = (time.perf_counter()-began)*1000
    boxes = output["boxes"].cpu().numpy(); scores = output["scores"].cpu().numpy()
    masks = output["masks"].cpu().numpy() if model.method == 4 else None
    roi_masks=output["roi_masks"].cpu().numpy() if "roi_masks" in output else None
    grid = group["feature_grid"]
    camera = group["camera"]
    source = source_grid(group["metadata"])
    directory.mkdir(parents=True,exist_ok=True)
    instances = []
    for index,(box,score) in enumerate(zip(boxes,scores)):
        low, high = box_world(box,grid)
        entry = {"id":index,"box_feature_voxel_edges":box.tolist(),"box_world_mm":[*low.tolist(),*high.tolist()],"score":float(score)}
        if masks is not None:
            path = directory / f"instance_{index:04d}_mask.raw"
            _write_volume(path,masks[index],grid,"learned per-ROI foreground probability on feature grid")
            entry["mask_probability"] = str(path)
        if roi_masks is not None:
            path=directory/f"instance_{index:04d}_roi_mask.raw"
            local_grid=roi_mask_grid(box,grid,roi_masks[index].shape)
            _write_volume(path,roi_masks[index],local_grid,REPRESENTATION)
            entry.update(roi_mask_probability=str(path),roi_mask_grid=local_grid.metadata(),
                         mask_representation=REPRESENTATION)
        instances.append(entry)
    write_json(directory / "instances.json", {"method":model.method,"instances":instances,
        "feature_grid":grid.metadata(),"mask_threshold":settings.get("mask_threshold",.5),
        "mask_representation":REPRESENTATION if roi_masks is not None else "legacy feature-grid instance masks"})
    score_volume, mask_volume = rasterize_instances(boxes,masks,scores,grid,source,settings.get("mask_threshold",.5))
    _write_volume(directory / "fused_score.raw",score_volume,source,"max class-confidence weighted instance support")
    _write_volume(directory / "fused_mask.raw",mask_volume,source,
                  "union of detected bounding boxes" if model.method == 3 else "union of learned masks thresholded on feature grid")
    _write_volume(directory / "feature_coverage.raw",output["coverage"].cpu().numpy(),grid,"valid detector observations per feature voxel")
    views, metrics = [], []
    projection_total_ms = 0.0
    for view in group["views"]:
        started = time.perf_counter()
        projected=(project_roi_instances(boxes,roi_masks,grid,camera,view,settings.get("mask_threshold",.5))
                   if roi_masks is not None else project_instances(boxes,masks,grid,camera,view,settings.get("mask_threshold",.5)))
        projection_ms = (time.perf_counter()-started)*1000
        projection_total_ms += projection_ms
        truth = projected_truth(group["defects"],camera,view)
        metric = evaluate_instances(truth,projected)
        metric.update(volume_id=group["volume_id"],photons=group["photons"],view_index=view["view_index"])
        metrics.append(metric)
        mask = np.zeros(camera["size"][::-1],dtype=np.uint8)
        confidence = np.zeros(mask.shape,dtype=np.float32)
        for instance,score in zip(projected,scores):
            mask[instance] = 255
            confidence[instance] = np.maximum(confidence[instance],score)
        view_directory = directory / f"view_{view['view_index']:04d}"
        view_directory.mkdir()
        mask_path, score_path = view_directory / "detection.png", view_directory / "score.tiff"
        Image.fromarray(mask).save(mask_path); Image.fromarray(confidence).save(score_path)
        views.append({"view_index":view["view_index"],"image":view["image"],
            "gantry_angle_deg":view["gantry_angle_deg"],"scan_z_mm":view["scan_z_mm"],
            "has_defect_annotations":True,"defects_path":view["defects_path"],
            "detection_mask":str(mask_path),"score_image":str(score_path),
            "instance_count":sum(bool(v.any()) for v in projected),"forward_projection_ms":projection_ms})
    result = {"status":"complete","method":f"method{model.method}_multiview_"+("rcnn" if model.method == 3 else "mask_rcnn"),
        "volume_id":group["volume_id"],"photons":group["photons"],
        "source_data_generation_directory":settings["source_data_generation_directory"],
        "source_volume_metadata":group["metadata_path"],"source_defects":group["defects_path"],
        "views":views,"instances":str(directory / "instances.json"),
        "score_threshold":float(model.score_threshold),"mask_threshold":settings.get("mask_threshold",.5),
        "fused_score":str(directory / "fused_score.raw"),"fused_mask":str(directory / "fused_mask.raw"),
        "fused_volume_metadata":str(directory / "fused_mask.json"),
        "inferred_views":len(views),"feature_backprojected_views":len(views),
        "joint_network_ms":inference_ms,"network_ms_per_view_amortized":inference_ms/len(views),
        "forward_projection_total_ms":projection_total_ms,
        "projection_policy":(REPRESENTATION if roi_masks is not None else
                             "analytic ray-box" if model.method == 3 else "nearest-voxel ray sampling, step <= half minimum grid pitch"),
        "timing_note":"joint network includes 2D backbone, geometry feature pooling, 3D RPN and ROI heads"}
    write_json(directory / "run.json",result)
    result["run_report"] = str(directory / "run.json")
    return result,metrics


def run(config_path, method, validate_only=False):
    settings,groups = load_groups(config_path)
    resume = settings.get("training", {}).get("resume_checkpoint")
    if resume:
        resume = Path(resume)
        if not resume.is_absolute():
            resume = Path(config_path).resolve().parent / resume
        settings["training"]["resume_checkpoint"] = str(resume.resolve())
    initial = settings.get("training", {}).get("initial_checkpoint")
    if initial:
        initial = Path(initial)
        if not initial.is_absolute():
            initial = Path(config_path).resolve().parent / initial
        settings["training"]["initial_checkpoint"] = str(initial.resolve())
    if validate_only:
        settings["execution_mode"] = "validate"
    mode = settings.get("execution_mode","train_infer")
    output = Path(settings["output_directory"])
    stamp = datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).strftime("%Y%m%d_%H%M%S_%f")
    directory = output / ("run_"+stamp)
    directory.mkdir(parents=True)
    name = f"method{method}_multiview_"+("rcnn" if method == 3 else "mask_rcnn")
    report = {"status":"running","method":name,"execution_mode":mode,"configuration":str(directory / "configuration.json"),
        "source_data_generation_directory":settings["source_data_generation_directory"],
        "source_dataset":settings["source_dataset"],"source_projections":settings["source_projections"],
        "groups_expected":len(groups),"groups_completed":0,"source_views_expected":sum(len(g["views"]) for g in groups),
        "groups":[],"feature_pooling":"bilinear voxel-center samples / valid-view coverage; beam-volume approximation",
        "result_stage":"detection","evaluation_scope":"independent whole-volume test only"}
    write_json(directory / "configuration.json",settings)
    write_json(directory / "dataset.json",report)
    try:
        print(f"Method {method}, mode {mode}: {len(groups)} groups / {report['source_views_expected']} views",flush=True)
        if mode == "validate":
            report["status"] = "validated"
            report["groups_completed"] = len(groups)
            report["groups"] = [{"volume_id":g["volume_id"],"photons":g["photons"],"status":"validated"} for g in groups]
        else:
            checkpoint = None; training_ms = 0
            if mode in ("train_infer","train_prepare"):
                if settings.get("training",{}).get("protocol_path"):
                    protocol_path = Path(settings["training"]["protocol_path"])
                    if not protocol_path.is_absolute():
                        protocol_path = Path(config_path).resolve().parent / protocol_path
                    settings["training"]["protocol_path"] = str(protocol_path.resolve())
                    splits = load_protocol(protocol_path,groups)
                    report["protocol_path"] = str(protocol_path.resolve())
                    report["protocol_sha256"] = hashlib.sha256(protocol_path.read_bytes()).hexdigest()
                    write_json(directory / "configuration.json",settings)
                else:
                    splits = split_volumes(groups,settings.get("training",{}))
                prepared = prepare_manifest(groups,splits)
                write_json(directory / "training" / "dataset.json",prepared)
                report["training_dataset"] = str(directory / "training" / "dataset.json")
                report["splits"] = splits
                report["unresolved_mask_instances"] = sum(g["unresolved_mask_instances"] for g in prepared["groups"])
                report["excluded_outside_grid_instances"] = sum(len(g["excluded_outside_grid"]) for g in prepared["groups"])
                print(f"Prepared splits: { {k:len(v) for k,v in splits.items()} }; unresolved sampled masks: {report['unresolved_mask_instances']}",flush=True)
            if mode == "train_prepare":
                report["status"] = "prepared"
            else:
                import torch
                device = torch.device(settings.get("device","cuda"))
                if device.type == "cuda" and not torch.cuda.is_available():
                    raise ValueError("CUDA is unavailable; choose device: cpu or install CUDA-enabled PyTorch")
                if mode == "train_infer":
                    checkpoint,training_ms = train(groups,settings,method,directory,splits,device)
                    if settings.get("training_initialization") is not None:
                        report["training_initialization"] = settings["training_initialization"]
                        write_json(directory / "configuration.json", settings)
                    if settings.get("training",{}).get("defer_inference",False):
                        # Development trials must pass their validation gate
                        # before any held-out test prediction is produced.
                        report.update(status="trained",model_path=str(checkpoint),training_ms=training_ms,
                                      evaluation_scope="training and validation only; test inference deferred")
                        write_json(directory / "dataset.json",report)
                        print(f"Saved trained model; held-out inference deferred: {directory}",flush=True)
                        return directory
                else:
                    if not settings.get("model_path"):
                        raise ValueError("infer requires model_path pointing to a trained .pt checkpoint")
                    checkpoint = Path(settings["model_path"])
                model,saved = load_model(checkpoint,method,settings,device)
                settings["effective_inference_score_threshold"] = float(model.score_threshold)
                settings["checkpoint_validation_selection"] = saved.get("validation_selection")
                write_json(directory / "configuration.json", settings)
                report["effective_inference_score_threshold"] = float(model.score_threshold)
                report["checkpoint_validation_selection"] = saved.get("validation_selection")
                same_source = saved["source_data_generation_directory"] == settings["source_data_generation_directory"]
                test_ids = set(saved["splits"]["test"]) if same_source else set()
                report["evaluation_scope"] = "independent whole-volume test only" if same_source else "external data; holdout relationship unspecified"
                rows = []
                for index,group in enumerate(groups):
                    result,metrics = infer_group(model,group,settings,directory / f"volume_{index:04d}" / f"photons_{group['photons']}",device)
                    result["configuration"] = report["configuration"]
                    report["groups"].append(result)
                    report["groups_completed"] = index+1
                    if group["volume_id"] in test_ids:
                        rows.extend(metrics)
                    write_json(directory / "dataset.json",report)
                    print(f"Inferred {index+1}/{len(groups)}: {group['volume_id']} ({len(group['views'])} views)",flush=True)
                write_json(directory / "evaluation.json",{"scope":report["evaluation_scope"],
                    "status":"evaluated" if rows else "no_known_heldout_test_images",
                    "test_volume_ids":sorted(test_ids),"object_iou_threshold":.7,
                    "matching":"global descending IoU, one-to-one, IoU >= threshold",
                    "metrics":aggregate_evaluations(rows),"images":rows,
                    "training_ms":training_ms,"checkpoint_best_epoch":saved["best_epoch"],
                    "effective_inference_score_threshold":float(model.score_threshold),
                    "checkpoint_validation_selection":saved.get("validation_selection")})
                report.update(status="complete",model_path=str(checkpoint),training_ms=training_ms,
                    inferred_views=report["source_views_expected"],feature_backprojected_views=report["source_views_expected"],
                    evaluation=str(directory / "evaluation.json"))
        write_json(directory / "dataset.json",report)
        if report["status"] == "complete":
            write_json(output / "latest.json",{"status":"complete","dataset_path":str((directory / "dataset.json").relative_to(output))})
        print(f"Saved {report['status']}: {directory}",flush=True)
        return directory
    except BaseException as error:
        report.update(status="failed",error=str(error))
        write_json(directory / "dataset.json",report)
        raise
