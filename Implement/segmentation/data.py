"""Frozen-volume cache and TRAIN-only positive patch sampling."""
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image
import torch
from torch.utils.data import Dataset
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.geometry import projected_truth
from multiview_rcnn.reference import NormalReference


def resolve(parent,path):
    value=Path(path)
    return value.resolve() if value.is_absolute() else (Path(parent)/value).resolve()


def load_development_groups(protocol_path,include_test=False):
    """Read group provenance and only requested split annotations/images.

    Unlike the generic full-run loader, this does not open test images or test
    defect files when preparing the development cache.
    """
    protocol_path=Path(protocol_path).resolve()
    protocol=read_json(protocol_path)
    if protocol.get("status")!="frozen_development_protocol" or protocol.get("split_unit")!="whole_volume":
        raise ValueError("A frozen whole-volume protocol is required")
    splits={name:set(protocol[name+"_volume_ids"]) for name in ("train","validation","test")}
    if any(splits[a]&splits[b] for a,b in (("train","validation"),("train","test"),("validation","test"))):
        raise ValueError("Development/test volume splits overlap")
    source=resolve(protocol_path.parent,protocol["source_data_generation_directory"])
    source_path=source/"dataset.json"
    if protocol.get("source_dataset_sha256") and hashlib.sha256(source_path.read_bytes()).hexdigest()!=protocol["source_dataset_sha256"]:
        raise ValueError("Frozen source dataset SHA changed")
    source_dataset=read_json(source_path)
    preprocessing=resolve(protocol_path.parent,protocol["source_preprocessing_directory"])
    prepared=read_json(preprocessing/"dataset.json")
    if source_dataset.get("status")!="complete" or prepared.get("status")!="complete" or prepared.get("geometry_preserved") is not True:
        raise ValueError("Source/preprocessing must be complete and preserve geometry")
    if resolve(preprocessing,prepared["source_data_generation_directory"])!=source:
        raise ValueError("Preprocessing refers to another acquisition")
    projections_path=resolve(preprocessing,prepared["projections_manifest"])
    projections=read_json(projections_path)
    if projections.get("status")!="complete":
        raise ValueError("Preprocessing projections are incomplete")
    selected=splits["train"]|splits["validation"]|(splits["test"] if include_test else set())
    volume_entries={v["id"]:v for v in source_dataset["volumes"]}
    groups={}
    for view in projections["projections"]:
        identifier=view["volume_id"]
        if identifier not in selected:
            continue
        key=(identifier,int(view["photons"]))
        if key not in groups:
            volume=volume_entries[identifier]
            configuration=read_json(resolve(source,volume["configuration"]))
            detector,geometry=configuration["detector"],configuration["geometry"]
            defects=read_json(resolve(source,volume["defects_path"]))
            if defects.get("coordinate_system")!="volume_centered_mm" or not isinstance(defects.get("defects"),list):
                raise ValueError("Explicit world-coordinate source defects are required")
            split=next(name for name,ids in splits.items() if identifier in ids)
            groups[key]={"volume_id":identifier,"photons":key[1],"split":split,"defects":defects["defects"],
                "metadata_path":str(resolve(source,volume["metadata_path"])),"defects_path":str(resolve(source,volume["defects_path"])),
                "metadata":read_json(resolve(source,volume["metadata_path"])),
                "camera":{"size":[int(v) for v in detector["size"]],"pitch":detector["pixel_pitch_mm"],
                    "sod":float(geometry["sdo_mm"]),"entrance_sdd":float(geometry["sdd_mm"])-float(detector.get("thickness_mm",1))/2,
                    "axis":configuration["acquisition"].get("rotation_axis","z")},"views":[]}
        group=groups[key]
        if view.get("status")!="complete" or view.get("rotation_axis",group["camera"]["axis"])!=group["camera"]["axis"]:
            raise ValueError("A selected projection is incomplete or has mismatched rotation")
        group["views"].append({"view_index":int(view["view_index"]),"gantry_angle_deg":float(view["gantry_angle_deg"]),
            "scan_z_mm":float(view["scan_z_mm"]),"image":str(resolve(projections_path.parent,view["preprocessed_image_path"]))})
    if {key[0] for key in groups}!=selected:
        raise ValueError("The requested source volumes are incomplete")
    result=sorted(groups.values(),key=lambda g:(g["volume_id"],g["photons"]))
    for group in result:
        group["views"].sort(key=lambda v:v["view_index"])
        if len({v["view_index"] for v in group["views"]})!=len(group["views"]):
            raise ValueError("Duplicate projection index")
    return protocol,result,prepared["output_range"]


def input_channels(pixels,reference,group,view,intensity_window,clip_z=6.0):
    pixels=np.asarray(pixels,dtype=np.float32)
    if pixels.ndim!=2 or not np.isfinite(pixels).all() or not np.isfinite(clip_z) or clip_z<=0:
        raise ValueError("Finite scalar detector pixels and positive clip_z required")
    z=np.clip(reference.standardize(pixels,group,view),-clip_z,clip_z)/clip_z
    low,high=intensity_window
    if not np.isfinite([low,high]).all() or high<=low:
        raise ValueError("Invalid fixed intensity window")
    gray=np.clip((pixels-low)/(high-low),0,1)*2-1
    angle=np.deg2rad(view["gantry_angle_deg"])
    return np.stack((z,gray,np.full_like(z,np.sin(angle)),np.full_like(z,np.cos(angle))),axis=0).astype(np.float32)


def resize_image_and_mask(image,mask,size):
    """Explicit resizing keeps the image/label coordinate transformation paired."""
    import torch.nn.functional as F
    image=torch.as_tensor(image,dtype=torch.float32)
    mask=torch.as_tensor(mask,dtype=torch.float32)
    if image.ndim!=3 or mask.ndim!=2 or image.shape[-2:]!=mask.shape:
        raise ValueError("Image/mask dimensions differ")
    image=F.interpolate(image[None],size=size,mode="bilinear",align_corners=True)[0]
    mask=F.interpolate(mask[None,None],size=size,mode="nearest")[0,0]
    return image.numpy(),mask.numpy().astype(np.uint8)


def prepare_cache(protocol_path,reference_path,output_directory,clip_z=6.0,input_size=None):
    output=Path(output_directory).resolve();output.mkdir(parents=True,exist_ok=True)
    protocol_path=Path(protocol_path).resolve();reference_path=Path(reference_path).resolve()
    protocol,groups,window=load_development_groups(protocol_path)
    reference=NormalReference(reference_path)
    if not set(reference.metadata["normal_training_volume_ids"]).issubset(protocol["train_volume_ids"]):
        raise ValueError("Normal reference contains a non-training volume")
    contract={"backend":"pytorch_residual_unet_v1","protocol":str(protocol_path),
        "protocol_sha256":hashlib.sha256(protocol_path.read_bytes()).hexdigest(),"reference":str(reference_path),
        "reference_sha256":hashlib.sha256(reference_path.read_bytes()).hexdigest(),"clip_z":float(clip_z),
        "intensity_window":window,"input_size":input_size,"channels":["native_normal_z_clipped","fixed_window_gray","sin_angle","cos_angle"]}
    key=hashlib.sha256(json.dumps(contract,sort_keys=True).encode()).hexdigest()
    manifest_path=output/"cache.json"
    if manifest_path.exists() and read_json(manifest_path).get("cache_key")==key:
        return manifest_path
    views=[(group,view) for group in groups for view in group["views"]]
    first_group,first_view=views[0]
    with Image.open(first_view["image"]) as image:
        native=np.array(image,dtype=np.float32)
    height,width=(int(v) for v in input_size) if input_size else native.shape
    images=np.lib.format.open_memmap(output/"inputs.npy",mode="w+",dtype=np.float16,shape=(len(views),4,height,width))
    masks=np.lib.format.open_memmap(output/"masks.npy",mode="w+",dtype=np.uint8,shape=(len(views),1,height,width))
    rows=[]
    for index,(group,view) in enumerate(views):
        with Image.open(view["image"]) as image:
            pixels=np.array(image,dtype=np.float32)
        features=input_channels(pixels,reference,group,view,window,clip_z)
        instances=projected_truth(group["defects"],group["camera"],view)
        truth=np.logical_or.reduce(instances) if instances else np.zeros(pixels.shape,dtype=bool)
        if features.shape[-2:]!=(height,width):
            features,truth=resize_image_and_mask(features,truth,(height,width))
        images[index]=features;masks[index,0]=truth
        rows.append({"index":index,"volume_id":group["volume_id"],"photons":group["photons"],"view_index":view["view_index"],
            "gantry_angle_deg":view["gantry_angle_deg"],"split":group["split"],"source_image":view["image"],
            "source_defects":group["defects_path"],"foreground_pixels":int(truth.sum()),"normal_volume":not group["defects"]})
        if (index+1)%90==0 or index+1==len(views):
            print(f"Prepare SEG TRAIN/VAL {index+1}/{len(views)}",flush=True)
    images.flush();masks.flush();del images,masks
    if any(row["volume_id"] in protocol["test_volume_ids"] for row in rows):
        raise ValueError("A test volume leaked into the development cache")
    manifest={"status":"complete","cache_key":key,"input_contract":contract,"shape_nchw":[len(views),4,height,width],
        "images":str(output/"inputs.npy"),"masks":str(output/"masks.npy"),"rows":rows,
        "truth":"union of analytic pixel-center rays intersecting nominal3D defect solids",
        "test_images_or_annotations_opened":False}
    write_json(manifest_path,manifest)
    return manifest_path


class PatchDataset(Dataset):
    def __init__(self,manifest_path,patch_size=128,seed=1729,positive_sampling="pixel"):
        if positive_sampling not in ("pixel","component"):
            raise ValueError("positive_sampling must be pixel or component")
        self.positive_sampling=positive_sampling
        self._components={}
        self.manifest=read_json(manifest_path)
        self.images=np.load(self.manifest["images"],mmap_mode="r")
        self.masks=np.load(self.manifest["masks"],mmap_mode="r")
        self.indices=[r["index"] for r in self.manifest["rows"] if r["split"]=="train"]
        self.positive=[r["index"] for r in self.manifest["rows"] if r["split"]=="train" and r["foreground_pixels"]>0]
        self.negative=[r["index"] for r in self.manifest["rows"] if r["split"]=="train" and r["normal_volume"]]
        if not self.positive or not self.negative:
            raise ValueError("Positive patches and certified normal TRAIN images are required")
        if patch_size<8 or patch_size>min(self.images.shape[-2:]):
            raise ValueError("Patch size must fit native detector images")
        self.patch_size=int(patch_size);self.seed=int(seed);self.epoch=0

    def set_epoch(self,epoch):
        self.epoch=int(epoch)

    def close(self):
        for array in (self.images,self.masks):
            mapping=getattr(array,"_mmap",None)
            if mapping is not None and not mapping.closed:
                mapping.close()

    def __len__(self):
        return len(self.indices)

    def _positive_point(self,selected,rng):
        mask=self.masks[selected,0]
        if self.positive_sampling=="pixel":
            points=np.argwhere(mask>0)
        else:
            # Uniform foreground pixels make a 6mm instance roughly nine
            # times more likely than a 2mm instance. Sample a connected TRAIN
            # component first to remove that area bias. Overlapping instances
            # remain one component; no instance identity is inferred from GT.
            if selected not in self._components:
                from scipy.ndimage import label,find_objects
                labels,count=label(mask>0,structure=np.ones((3,3),dtype=np.uint8))
                components=[]
                for identifier,bounds in enumerate(find_objects(labels,max_label=count),start=1):
                    if bounds is None:continue
                    coordinates=np.argwhere(labels[bounds]==identifier)
                    coordinates+=np.array([bounds[0].start,bounds[1].start])
                    components.append(coordinates)
                self._components[selected]=components
            components=self._components[selected]
            if not components:raise ValueError("Positive TRAIN image has no foreground component")
            points=components[int(rng.integers(len(components)))]
        return points[int(rng.integers(len(points)))]

    def __getitem__(self,index):
        rng=np.random.default_rng(self.seed+self.epoch*100003+int(index))
        positive=index%2==0
        selected=int(rng.choice(self.positive if positive else self.negative))
        mask=self.masks[selected,0]
        size=self.patch_size;h,w=mask.shape
        if positive:
            point=self._positive_point(selected,rng);jitter=rng.integers(-size//4,size//4+1,size=2)
            y,x=np.clip(point+jitter-size//2,[0,0],[h-size,w-size])
        else:
            y=int(rng.integers(h-size+1));x=int(rng.integers(w-size+1))
        image=np.array(self.images[selected,:,y:y+size,x:x+size],dtype=np.float32)
        target=np.array(mask[y:y+size,x:x+size],dtype=np.float32)[None]
        return torch.from_numpy(image),torch.from_numpy(target)
