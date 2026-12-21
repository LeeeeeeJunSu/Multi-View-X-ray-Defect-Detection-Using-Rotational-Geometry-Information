"""Normal-only, training-volume reference for weak X-ray defect signals.

Each camera/photon condition has an independent mean and noise estimate. No
validation/test images contribute to fitting, and geometry is never changed.
"""
import hashlib
import json
from pathlib import Path
import tempfile
import numpy as np
from PIL import Image
from .dataset import read_json, replace_file_with_retry, write_json


def reference_key(group, view):
    camera = group["camera"]
    values = {"photons":int(group["photons"]),"camera":camera,
              "angle":round(float(view["gantry_angle_deg"]) % 360,6),
              "scan_z_mm":round(float(view["scan_z_mm"]),6)}
    return hashlib.sha256(json.dumps(values,sort_keys=True).encode()).hexdigest()[:24]


def fit_normal_reference(groups, training_ids, output_directory, clip_z=6.0):
    identifiers = set(training_ids)
    known = {group["volume_id"] for group in groups}
    if not identifiers or not identifiers.issubset(known) or not np.isfinite(clip_z) or clip_z <= 0:
        raise ValueError("Reference requires known training IDs and positive finite clip_z")
    normal = [group for group in groups if group["volume_id"] in identifiers and not group["defects"]]
    if len({group["volume_id"] for group in normal}) < 2:
        raise ValueError("At least two certified normal training volumes are required")
    output = Path(output_directory).resolve()
    output.mkdir(parents=True,exist_ok=True)
    accumulators = {}
    for group in normal:
        for view in group["views"]:
            with Image.open(view["image"]) as image:
                pixels = np.array(image,dtype=np.float64)
            if pixels.ndim != 2 or not np.isfinite(pixels).all():
                raise ValueError("Reference images must be finite scalar detector images")
            key = reference_key(group,view)
            if key not in accumulators:
                accumulators[key] = [0,np.zeros_like(pixels),np.zeros_like(pixels),[]]
            entry = accumulators[key]
            if entry[1].shape != pixels.shape:
                raise ValueError("Reference camera has inconsistent image dimensions")
            entry[0] += 1
            # Welford's algorithm avoids cancellation at large native energies.
            delta = pixels-entry[1]
            entry[1] += delta/entry[0]
            entry[2] += delta*(pixels-entry[1])
            entry[3].append({"volume_id":group["volume_id"],"image":view["image"]})
    metadata = {"schema":"normal_xray_reference_v1","fit_partition":"train_normal_only",
                "training_volume_ids":sorted(identifiers),
                "normal_training_volume_ids":sorted({g["volume_id"] for g in normal}),
                "clip_z":float(clip_z),"conditions":{}}
    for key,(count,mean,m2,provenance) in accumulators.items():
        if count < 2:
            raise ValueError("Every reference acquisition condition requires two normal samples")
        deviation = np.sqrt(np.maximum(m2/(count-1),0))
        floor = max(float(np.median(deviation))*.25,1e-6)
        deviation = np.maximum(deviation,floor)
        target = output / (key+".npz")
        with tempfile.NamedTemporaryFile(dir=output,suffix=".npz.tmp",delete=False) as stream:
            temporary = Path(stream.name)
            np.savez_compressed(stream,mean=mean.astype(np.float32),std=deviation.astype(np.float32))
        try:
            replace_file_with_retry(temporary,target)
        finally:
            temporary.unlink(missing_ok=True)
        metadata["conditions"][key] = {"path":target.name,"count":count,"std_floor":floor,
            "sha256":hashlib.sha256(target.read_bytes()).hexdigest(),"images":provenance}
    path = output / "reference.json"
    write_json(path,metadata)
    return path


class NormalReference:
    def __init__(self,path):
        self.path = Path(path).resolve()
        self.metadata = read_json(self.path)
        if self.metadata.get("schema") != "normal_xray_reference_v1" or self.metadata.get("fit_partition") != "train_normal_only":
            raise ValueError("Invalid normal-only reference contract")
        self.arrays = {}

    def standardize(self,pixels,group,view):
        key = reference_key(group,view)
        if key not in self.arrays:
            condition = self.metadata["conditions"].get(key)
            if condition is None:
                raise ValueError("No normal reference for this camera/photon condition")
            path = self.path.parent / condition["path"]
            if hashlib.sha256(path.read_bytes()).hexdigest() != condition["sha256"]:
                raise ValueError("Normal reference array hash differs from its manifest")
            with np.load(path) as arrays:
                self.arrays[key] = (arrays["mean"].copy(),arrays["std"].copy())
        mean,std = self.arrays[key]
        pixels = np.asarray(pixels,dtype=np.float32)
        if pixels.shape != mean.shape or not np.isfinite(pixels).all():
            raise ValueError("Input image differs from its normal reference")
        return (pixels-mean)/std

    def input_image(self,pixels,group,view):
        clip = self.metadata["clip_z"]
        return np.clip(.5+self.standardize(pixels,group,view)/(2*clip),0,1).astype(np.float32)
