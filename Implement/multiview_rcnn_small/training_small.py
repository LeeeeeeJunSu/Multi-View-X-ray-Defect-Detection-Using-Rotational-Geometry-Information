"""TRAIN-only cached raw-ROI learning with validation-first checkpointing."""
from __future__ import annotations
import copy
import hashlib
import time
from pathlib import Path
import numpy as np
import torch
from torch.nn import functional as F
from .dataset import read_json,write_json,replace_file_with_retry
from .geometry import source_grid,ellipsoid
from .continuous_masks import analytic_roi_targets
from .patches import (sample_world_rois,context_boxes,original_quadric_targets,
                      truth_boxes_mm,jittered_positive_centers,augment_patch_batch)
from .small_head import SmallRawROIHead,encode_box_deltas
from .evaluation_small import calibrate_small_path
from .composed import suppress_small

SCHEMA='small_raw_roi_rcnn_v1'


def _portable(value):
    if isinstance(value,np.generic):return value.item()
    if isinstance(value,np.ndarray):return value.tolist()
    if isinstance(value,dict):return {_portable(k):_portable(v) for k,v in value.items()}
    if isinstance(value,(list,tuple)):return [_portable(v) for v in value]
    return value


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def _save(path,payload):
    path=Path(path);temp=path.with_suffix('.tmp');torch.save(payload,temp);replace_file_with_retry(temp,path)


def prepare_patch_cache(raw_manifest,output,device='cuda',positive_per_object=16,patch_size=17,allow_partial=False):
    source=read_json(raw_manifest)
    protocol_path=Path(source.get('protocol') or Path(__file__).resolve().parents[2]/'Data/output/development_20261112/protocol.json')
    protocol=read_json(protocol_path)
    if source.get('contract',{}).get('protocol_sha256')!=sha(protocol_path):raise ValueError('Raw cache protocol SHA differs')
    records=source['groups'];ids={g['volume_id'] for g in records}
    expected=set(protocol['train_volume_ids'])|set(protocol['validation_volume_ids'])
    if not ids.issubset(expected) or ids&set(protocol['test_volume_ids']):raise ValueError('Only TRAIN/VAL raw caches are allowed')
    if not allow_partial and ids!=expected:raise ValueError('Wait for the complete TRAIN60/VAL20 raw cache')
    output=Path(output).resolve()
    if output.exists() and any(output.iterdir()):raise ValueError('Patch-cache output must be fresh')
    output.mkdir(parents=True,exist_ok=True);device=torch.device(device)
    collections={key:[] for key in ('context','labels','proposals','truth_boxes','mask_patches','mask_targets','object_ids','sizes','volume_indices')}
    groups=[];offset=0;object_offset=0
    for group_index,record in enumerate(records):
        if record.get('status','complete')!='complete':raise ValueError('Incomplete raw group')
        grid=source_grid(record['grid']);stats=np.load(record['stats_npy'],mmap_mode='r')
        values=torch.as_tensor(np.array(stats,dtype=np.float32),device=device)
        candidates=np.load(record['candidates_npz']);centers=np.asarray(candidates['centers_world_mm'],np.float32)
        defects=read_json(record['defects_path'])['defects']
        labels,assignments=original_quadric_targets(centers,defects,1.)
        if record['split']=='train':
            keep=labels>=0;centers=centers[keep];labels=labels[keep];assignments=assignments[keep]
            extra,extra_matches=jittered_positive_centers(defects,positive_per_object,seed=1729+group_index)
            centers=np.concatenate((centers,extra));labels=np.r_[labels,np.ones(len(extra),np.int8)];assignments=np.r_[assignments,extra_matches]
        else:
            # Validation always keeps ALL prediction-only candidates, even
            # where no negative training label would have been assigned.
            labels=np.maximum(labels,0)
        proposals=context_boxes(centers,2.);contexts=sample_world_rois(values,grid,context_boxes(centers,8.),patch_size)
        n=len(centers);truth=np.array(proposals,copy=True);mask_boxes=np.array(proposals,copy=True)
        masks=np.zeros((n,1,8,8,8),np.uint8);mask_patches=np.zeros((n,3,8,8,8),np.float16)
        sizes=np.zeros(n,np.float32);objects=np.full(n,-1,np.int64)
        positive=np.flatnonzero(labels==1)
        if len(positive):
            actual=truth_boxes_mm(defects);truth[positive]=actual[assignments[positive]]
            sizes[positive]=np.array([defects[i]['diameter_mm'] for i in assignments[positive]],np.float32)
            objects[positive]=assignments[positive]+object_offset
            # Teacher mask ROIs have the true scale and proposal-centered
            # phase jitter. Targets remain the ORIGINAL analytic ellipsoid.
            extent=truth[positive,3:]-truth[positive,:3]
            mask_boxes[positive,:3]=centers[positive]-extent/2;mask_boxes[positive,3:]=centers[positive]+extent/2
            patch=sample_world_rois(values,grid,mask_boxes[positive],8)
            centers_gt=[];inverses=[]
            for index in assignments[positive]:
                center,inverse,_=ellipsoid(defects[index]);centers_gt.append(center);inverses.append(inverse)
            target=analytic_roi_targets(torch.tensor(mask_boxes[positive],device=device),
                torch.tensor(np.array(centers_gt),dtype=torch.float32,device=device),
                torch.tensor(np.array(inverses),dtype=torch.float32,device=device),8)
            mask_patches[positive]=patch.cpu().numpy().astype(np.float16);masks[positive,0]=target.cpu().numpy().astype(np.uint8)
        collections['context'].append(contexts.cpu().numpy().astype(np.float16));collections['labels'].append(labels.astype(np.float32))
        collections['proposals'].append(proposals);collections['truth_boxes'].append(truth)
        collections['mask_patches'].append(mask_patches);collections['mask_targets'].append(masks)
        collections['object_ids'].append(objects);collections['sizes'].append(sizes);collections['volume_indices'].append(np.full(n,group_index,np.int16))
        groups.append({**record,'patch_start':offset,'patch_count':n,'candidate_count':len(candidates['centers_world_mm']),
                       'defects':defects,'truth_boxes_mm':truth_boxes_mm(defects).tolist()})
        object_offset+=len(defects);offset+=n;del values,contexts
        print(f'Prepare raw patches {len(groups)}/{len(records)} {record["volume_id"]}: {n}',flush=True)
    paths={}
    for name,parts in collections.items():
        path=output/(name+'.npy');np.save(path,np.concatenate(parts));paths[name]=str(path)
    manifest={'status':'complete' if not allow_partial else 'partial_smoke_only','schema':'raw_roi_patch_cache_v1',
              'protocol':str(protocol_path),'protocol_sha256':sha(protocol_path),
              'raw_manifest':str(Path(raw_manifest).resolve()),'raw_manifest_sha256':sha(raw_manifest),
              'context_size_mm':8.,'patch_size':patch_size,'proposal_size_mm':2.,'positive_per_object':positive_per_object,
              'training_negative_ignore_shell_mm':1.,'groups':groups,'arrays':paths,
              'test_images_or_annotations_opened':False}
    write_json(output/'cache.json',manifest);return output/'cache.json'


def _records(model,data,manifest,base_records,device,batch_size=64,refine=True):
    output=[];base={r['volume_id']:r for r in base_records}
    for group in manifest['groups']:
        if group['split']!='validation':continue
        count=group['candidate_count'];start=group['patch_start'];scores=[];boxes=[]
        for a in range(start,start+count,batch_size):
            b=min(a+batch_size,start+count)
            context=torch.from_numpy(np.array(data['context'][a:b],dtype=np.float32)).to(device)
            proposal=torch.from_numpy(np.array(data['proposals'][a:b],dtype=np.float32)).to(device)
            with torch.no_grad():prediction=model.classify(context,proposal)
            scores.extend(prediction['logits'].sigmoid().cpu().tolist())
            boxes.extend((prediction['boxes'] if refine else proposal).cpu().tolist())
        boxes=np.asarray(boxes,np.float32).reshape(-1,6);scores=np.asarray(scores,np.float32)
        kept=suppress_small(boxes,scores)
        output.append({**base[group['volume_id']],'small_boxes_mm':boxes[kept].tolist(),'small_scores':scores[kept].tolist()})
    return output


def _train_head(cache_path,base_records_path,output,method,epochs=50,device='cuda',batch_size=64,learning_rate=.001,seed=1729,resume=None,_data=None):
    torch.set_num_threads(4);torch.manual_seed(seed);np.random.seed(seed)
    if torch.cuda.is_available():torch.cuda.manual_seed_all(seed)
    manifest=read_json(cache_path)
    if manifest['status']!='complete':raise ValueError('Final training requires the complete TRAIN/VAL patch cache')
    protocol=read_json(manifest['protocol']);base_data=read_json(base_records_path)
    base_records=base_data['records'] if isinstance(base_data,dict) else base_data
    data=_data
    train_groups={i for i,g in enumerate(manifest['groups']) if g['split']=='train'}
    train_mask=np.isin(data['volume_indices'],list(train_groups));positive=np.flatnonzero(train_mask&(data['labels']==1));negative=np.flatnonzero(train_mask&(data['labels']==0))
    objects={int(k):positive[data['object_ids'][positive]==k] for k in np.unique(data['object_ids'][positive])}
    if not objects or not len(negative):raise ValueError('TRAIN foreground objects and hard negatives required')
    output=Path(output).resolve()
    if output.exists() and any(output.iterdir()):raise ValueError('Training output must be fresh')
    output.mkdir(parents=True,exist_ok=True);device=torch.device(device);model=SmallRawROIHead(method).to(device)
    optimizer=torch.optim.AdamW(model.parameters(),lr=learning_rate,weight_decay=.01)
    scaler=torch.amp.GradScaler(device.type,enabled=device.type=='cuda')
    contract={'cache':str(Path(cache_path).resolve()),'cache_sha256':sha(cache_path),'base_records':str(Path(base_records_path).resolve()),'base_records_sha256':sha(base_records_path),
              'method':method,'model_config':model.get_config(),'epochs':epochs,'learning_rate':learning_rate,'seed':seed,'batch_size':batch_size,'test_inference_deferred':True}
    write_json(output/'configuration.json',contract);history=[];best=None;start_epoch=0;elapsed_before=0.
    rng=np.random.default_rng(seed);keys=np.array(list(objects));steps=max(32,int(np.ceil((len(positive)+len(negative))/batch_size)))
    if resume:
        saved=torch.load(resume,map_location='cpu',weights_only=True)
        expected={k:v for k,v in contract.items() if k!='epochs'}
        if saved.get('schema')!=SCHEMA or {k:v for k,v in saved['contract'].items() if k!='epochs'}!=expected:
            raise ValueError('Small head resume training contract differs')
        model.load_state_dict(saved['state_dict'],strict=True);optimizer.load_state_dict(saved['optimizer_state']);scaler.load_state_dict(saved['scaler_state'])
        history=saved['history'];start_epoch=saved['epoch'];best=saved['best'];elapsed_before=saved['elapsed_seconds']
        if start_epoch>epochs or len(history)!=start_epoch:raise ValueError('Resume epoch/history mismatch')
        rng.bit_generator.state=saved['rng_state'];torch.set_rng_state(saved['torch_rng'].cpu())
        if device.type=='cuda':torch.cuda.set_rng_state_all([v.cpu() for v in saved['cuda_rng']])
        _save(output/'best.pt',saved['best_checkpoint'])
        print(f'Resuming small M{method} after epoch{start_epoch}',flush=True)
    began=time.perf_counter()
    for epoch in range(start_epoch,epochs):
        model.train();totals={'classification':0.,'regression':0.,'mask':0.}
        for step in range(steps):
            chosen_objects=rng.choice(keys,batch_size//2);p=np.array([rng.choice(objects[int(k)]) for k in chosen_objects]);n=rng.choice(negative,batch_size-len(p));indices=np.r_[p,n]
            context=torch.from_numpy(np.array(data['context'][indices],np.float32)).to(device)
            proposals=torch.from_numpy(np.array(data['proposals'][indices],np.float32)).to(device)
            truth=torch.from_numpy(np.array(data['truth_boxes'][indices],np.float32)).to(device)
            target=encode_box_deltas(truth,proposals);labels=torch.from_numpy(np.array(data['labels'][indices],np.float32)).to(device)
            mp=torch.from_numpy(np.array(data['mask_patches'][p],np.float32)).to(device) if method==4 else None
            mt=torch.from_numpy(np.array(data['mask_targets'][p],np.float32)).to(device) if method==4 else None
            # Every augmentation is paired with XYZ regression/mask targets.
            context,target,mp,mt=augment_patch_batch(context,target,mp,mt,rotation=int(rng.integers(4)),flips=tuple(bool(v) for v in rng.integers(2,size=3)))
            optimizer.zero_grad(set_to_none=True)
            with torch.amp.autocast(device.type,enabled=device.type=='cuda'):
                prediction=model.classify(context,proposals)
                classification=F.binary_cross_entropy_with_logits(prediction['logits'],labels)
                regression=F.smooth_l1_loss(prediction['deltas'][:len(p)],target[:len(p)],beta=.1)
                mask=F.binary_cross_entropy_with_logits(model.mask_logits(mp),mt) if method==4 else classification*0
                loss=classification+.5*regression+.5*mask
            if not torch.isfinite(loss):raise ValueError('Nonfinite small head loss')
            scaler.scale(loss).backward();scaler.unscale_(optimizer);torch.nn.utils.clip_grad_norm_(model.parameters(),5.);scaler.step(optimizer);scaler.update()
            for key,value in (('classification',classification),('regression',regression),('mask',mask)):totals[key]+=float(value.detach())/steps
        row={'epoch':epoch+1,'training':totals}
        if epoch==0 or (epoch+1)%2==0 or epoch+1==epochs:
            model.eval();choices=[]
            for refine in (False,True):
                records=_records(model,data,manifest,base_records,device,batch_size,refine)
                result=calibrate_small_path(records,protocol['validation_volume_ids'],forbidden_ids=protocol['test_volume_ids'],
                    threshold_grid=[.01,.02,.05,.1,.2,.3,.4,.5,.6,.7,.8,.85,.9,.93,.95,.97,.98,.99,.995,.999,1.])
                result=_portable(result)
                result['refine_boxes']=refine;choices.append(result)
            def rank(value):
                selected=value.get('selected') or value['diagnostic_best'];metrics=selected['metrics']
                center=metrics['physical_center']
                return (value['accepted'],center['f1'],metrics['recall_2mm'] or 0.,center['precision'],metrics['volume_balanced_accuracy'] or 0.)
            selected=max(choices,key=rank);row['validation']=selected
            key=rank(selected)
            if best is None or key>best[0]:
                best=(key,copy.deepcopy(selected));_save(output/'best.pt',{'schema':SCHEMA,'method':method,'model_config':model.get_config(),'state_dict':model.state_dict(),'epoch':epoch+1,'selection':selected,'contract':contract})
            print(f'Small M{method} epoch{epoch+1}/{epochs} loss={sum(totals.values()):.5f} accepted={selected["accepted"]} validation={selected.get("selected") or selected["diagnostic_best"]}',flush=True)
        history.append(row)
        elapsed=elapsed_before+time.perf_counter()-began
        _save(output/'resume.pt',{'schema':SCHEMA,'method':method,'model_config':model.get_config(),'state_dict':model.state_dict(),'epoch':epoch+1,'optimizer_state':optimizer.state_dict(),'scaler_state':scaler.state_dict(),'rng_state':rng.bit_generator.state,'torch_rng':torch.get_rng_state(),'cuda_rng':torch.cuda.get_rng_state_all() if device.type=='cuda' else [],'history':history,'best':best,'contract':contract,'elapsed_seconds':elapsed,'best_checkpoint':torch.load(output/'best.pt',map_location='cpu',weights_only=True)})
        write_json(output/'history.json',{'status':'complete' if epoch+1==epochs else 'training','epochs':history,'best':best[1],'elapsed_seconds':elapsed})
    return output/'best.pt'


def train_head(cache_path,*args,**kwargs):
    manifest=read_json(cache_path)
    data={k:np.load(v,mmap_mode='r') for k,v in manifest['arrays'].items()}
    try:return _train_head(cache_path,*args,_data=data,**kwargs)
    finally:
        for values in data.values():
            mapping=getattr(values,'_mmap',None)
            if mapping is not None:mapping.close()
