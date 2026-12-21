"""Apply a frozen Method3/4 profile from images/cameras only; no GT or metrics."""
from __future__ import annotations
import argparse
import datetime
import importlib.util
from pathlib import Path
import sys
import time
import numpy as np
from PIL import Image
import torch
from torch.nn import functional as F

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import read_json,write_json,cached_sampling_grids
from multiview_rcnn.geometry import (feature_grid,source_grid,box_world,project_instances,rasterize_instances)
from multiview_rcnn.continuous_masks import REPRESENTATION,project_roi_instances,roi_mask_grid
from multiview_rcnn.pipeline import load_model,_input_contract
from multiview_rcnn.reference import NormalReference
from segmentation.evaluation import sha256,load_inference_groups


def _tool(name,filename):
    spec=importlib.util.spec_from_file_location(name,ROOT/'Tools'/filename)
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    return module


def file_record(path):
    path=Path(path).resolve();return {'path':str(path),'sha256':sha256(path)}


def verified_profile(selection_path,expected_sha256=None):
    freeze=_tool('frozen_rcnn_application_contract','freeze-rcnn-profile.py')
    selection_path=Path(selection_path).resolve();identity=file_record(selection_path)
    report_path=selection_path.parent/'test_evaluation.json'
    accepted=read_json(report_path) if report_path.exists() else None
    accepted_sha=accepted.get('frozen_selection_sha256') if accepted and accepted.get('status')=='complete' else None
    if expected_sha256 is None and accepted_sha is None:
        raise ValueError('Supply --selection-sha256 for a profile without a completed accepted evaluation')
    if any(value is not None and value.lower()!=identity['sha256'] for value in (expected_sha256,accepted_sha)):
        raise ValueError('Frozen selection hash changed')
    selection,settings=freeze.verify_selection(selection_path)
    if selection.get('test_used_for_selection') is not False or selection.get('method') not in (3,4):
        raise ValueError('Only frozen validation-selected Method3/4 profiles may be applied')
    if settings.get('projection_image')!='preprocessed_image_path' or not settings.get('preprocessing_directory'):
        raise ValueError('This GT-free loader requires the frozen preprocessed-image source contract')
    protocol=read_json(selection['protocol'])
    configured_preprocessing=Path(settings.get('source_preprocessing_directory',settings['preprocessing_directory']))
    if not configured_preprocessing.is_absolute():
        configured_preprocessing=Path(selection['configuration']).parent/configured_preprocessing
    if configured_preprocessing.resolve()!=Path(protocol['source_preprocessing_directory']).resolve():
        raise ValueError('Frozen preprocessing source differs from protocol')
    if _input_contract(settings)!=selection['input_contract']:
        raise ValueError('Frozen image/reference input contract changed')
    references=[]
    if settings.get('normal_reference_path'):
        reference=Path(settings['normal_reference_path']);references.append(file_record(reference))
        metadata=read_json(reference)
        for condition in metadata['conditions'].values():
            path=reference.parent/condition['path'];record=file_record(path)
            if record['sha256']!=condition['sha256']:raise ValueError('Frozen normal reference array hash changed')
            references.append(record)
    return selection,settings,protocol,{'selection':identity,'checkpoint':file_record(selection['checkpoint']),
        'protocol':file_record(selection['protocol']),'configuration':file_record(selection['configuration']),
        'normal_references':references,'accepted_evaluation':file_record(report_path) if accepted_sha else None,
        'application_implementation':file_record(__file__),'inference_implementation_sha256':selection['implementation_sha256']}


def prediction_tensors(group,settings,device,reference=None):
    """The training image transform and geometry, with no annotation branch."""
    images=[]
    for view in group['views']:
        with Image.open(view['image']) as image:pixels=np.array(image,dtype=np.float32)
        if pixels.shape!=tuple(group['camera']['size'][::-1]) or not np.isfinite(pixels).all():
            raise ValueError('Input must be a finite calibrated scalar detector image')
        if reference is not None:pixels=reference.input_image(pixels,group,view)
        else:pixels=np.clip((pixels-settings['input_min'])/(settings['input_max']-settings['input_min']),0,1)
        images.append(np.rint(pixels*255).astype(np.float32)/255)
    images=torch.from_numpy(np.asarray(images)).unsqueeze(1).to(device)
    images=F.interpolate(images,size=tuple(settings.get('input_size',[256,256])[::-1]),
                         mode='bilinear',align_corners=True).repeat(1,3,1,1)
    group['feature_grid']=feature_grid(group,settings.get('feature_grid_size',[80]*3),settings.get('feature_grid','detector_fov'))
    samples,valid=cached_sampling_grids(group)
    return images,torch.from_numpy(samples).to(device,copy=True),torch.from_numpy(valid).to(device,copy=True)


def write_volume(path,values,grid,semantics):
    path=Path(path);np.asarray(values,dtype='<f4').tofile(path)
    write_json(path.with_suffix('.json'),{**grid.metadata(),'semantics':semantics,'inference_gt_annotations_opened':False})
    return str(path)


def predict_group(model,group,settings,directory,device,reference=None):
    """Pure model forward/export; never construct targets or evaluate matches."""
    images,samples,valid=prediction_tensors(group,settings,device,reference)
    if device.type=='cuda':torch.cuda.synchronize(device)
    began=time.perf_counter()
    with torch.no_grad():prediction=model(images,samples,valid)
    if device.type=='cuda':torch.cuda.synchronize(device)
    elapsed=(time.perf_counter()-began)*1000
    boxes=prediction['boxes'].cpu().numpy();scores=prediction['scores'].cpu().numpy()
    masks=prediction['masks'].cpu().numpy() if model.method==4 else None
    roi_masks=prediction['roi_masks'].cpu().numpy() if 'roi_masks' in prediction else None
    grid=group['feature_grid'];native=source_grid(group['metadata']);directory=Path(directory)
    directory.mkdir(parents=True,exist_ok=False);instances=[]
    for index,(box,score) in enumerate(zip(boxes,scores)):
        low,high=box_world(box,grid)
        entry={'id':index,'score':float(score),'box_feature_voxel_edges':box.tolist(),
               'box_world_mm':[*low.tolist(),*high.tolist()]}
        if masks is not None:
            entry['coarse_mask_probability']=write_volume(directory/f'instance_{index:04d}_coarse_mask.raw',
                masks[index],grid,'coarse feature-grid compatibility mask; distinct from local ROI projection')
        if roi_masks is not None:
            local=roi_mask_grid(box,grid,roi_masks[index].shape)
            entry.update(roi_mask_probability=write_volume(directory/f'instance_{index:04d}_roi_mask.raw',
                roi_masks[index],local,REPRESENTATION),roi_mask_grid=local.metadata(),mask_representation=REPRESENTATION)
        instances.append(entry)
    write_json(directory/'instances.json',{'method':model.method,'instances':instances,'feature_grid':grid.metadata(),
        'inference_gt_annotations_opened':False,'mask_threshold':settings.get('mask_threshold',.5)})
    np.savez_compressed(directory/'prediction.npz',boxes=boxes,scores=scores,
                        roi_masks=roi_masks if roi_masks is not None else np.empty(0,np.float32))
    score_volume,mask_volume=rasterize_instances(boxes,masks,scores,grid,native,settings.get('mask_threshold',.5))
    fused_score=write_volume(directory/'fused_score.raw',score_volume,native,'class-weighted coarse compatibility support')
    fused_mask=write_volume(directory/'fused_mask.raw',mask_volume,native,
        'coarse compatibility visualization; native local-ROI projection is separate' if roi_masks is not None else 'detected instance union')
    coverage=write_volume(directory/'feature_coverage.raw',prediction['coverage'].cpu().numpy(),grid,'calibrated valid detector view coverage')
    views=[]
    for view in group['views']:
        projected=(project_roi_instances(boxes,roi_masks,grid,group['camera'],view,settings.get('mask_threshold',.5))
                   if roi_masks is not None else project_instances(boxes,masks,grid,group['camera'],view,settings.get('mask_threshold',.5)))
        union=np.zeros(group['camera']['size'][::-1],np.uint8);confidence=np.zeros(union.shape,np.float32)
        for instance,score in zip(projected,scores):
            union[instance]=255;confidence[instance]=np.maximum(confidence[instance],score)
        folder=directory/f'view_{view["view_index"]:04d}';folder.mkdir()
        Image.fromarray(union).save(folder/'detection.png');Image.fromarray(confidence).save(folder/'score.tiff')
        views.append({'view_index':view['view_index'],'gantry_angle_deg':view['gantry_angle_deg'],
            'scan_z_mm':view['scan_z_mm'],'image':view['image'],'detection_mask':str(folder/'detection.png'),
            'score_image':str(folder/'score.tiff'),'instance_count':sum(bool(mask.any()) for mask in projected)})
    result={'status':'complete','volume_id':group['volume_id'],'photons':group['photons'],
        'instance_count':len(boxes),'predicted_defect':bool(len(boxes)),'instances':str(directory/'instances.json'),
        'raw_predictions':str(directory/'prediction.npz'),'views':views,'joint_network_ms':elapsed,
        'score_threshold':float(model.score_threshold),'mask_threshold':settings.get('mask_threshold',.5),
        'projection_policy':REPRESENTATION if roi_masks is not None else 'legacy calibrated box/coarse-mask projection',
        'fused_score':fused_score,'fused_mask':fused_mask,'feature_coverage':coverage,
        'fused_volume_metadata':str(directory/'fused_mask.json'),
        'inference_gt_annotations_opened':False,'evaluation_metrics_computed':False,
        'source_inputs':{'metadata':file_record(group['metadata_path']),'camera':file_record(group['configuration_path']),
            'images':[{'view_index':view['view_index'],**file_record(view['image'])} for view in group['views']]}}
    write_json(directory/'run.json',result)
    return result


def apply(selection_path,output_directory,partition='test',volume_ids=None,device='cuda',expected_sha256=None,deployment_manifest=None):
    selection,settings,protocol,provenance=verified_profile(selection_path,expected_sha256)
    common=_tool('shared_application_scope','apply-improved-method.py')
    identifiers=common.selected_ids(protocol,partition,volume_ids)
    groups=load_inference_groups(selection['protocol'],identifiers)
    output=common.fresh_output(output_directory);torch.set_num_threads(4);device=torch.device(device)
    model,_=load_model(selection['checkpoint'],selection['method'],settings,device)
    reference=NormalReference(settings['normal_reference_path']) if settings.get('normal_reference_path') else None
    rows=[]
    for group in groups:
        row=predict_group(model,group,settings,output/group['volume_id']/f'photons_{group["photons"]}',device,reference)
        row['partition']=common.partition_for(protocol,group['volume_id']);rows.append(row)
        print(f'Apply frozen METHOD{selection["method"]}: {group["volume_id"]}',flush=True)
    # Detect mutations during a long application without overwriting a profile.
    verified_profile(selection_path,provenance['selection']['sha256'])
    manifest={'status':'complete','method':f'method{selection["method"]}','execution_mode':'frozen_prediction_only',
        'partition':partition,'volume_ids':identifiers,'training_or_calibration_performed':False,
        'inference_gt_annotations_opened':False,'evaluation_metrics_computed':False,
        'source_data_generation_directory':protocol['source_data_generation_directory'],
        'source_preprocessing_directory':protocol['source_preprocessing_directory'],'provenance':provenance,
        'device':str(device),'groups_expected':len(groups),'groups_completed':len(rows),'groups':rows}
    path=output/'dataset.json';write_json(path,manifest)
    if deployment_manifest is not None:
        target=Path(deployment_manifest);deployment=read_json(target) if target.exists() else {'schema':'improved_frozen_methods_v1','methods':{}}
        if deployment.get('schema')!='improved_frozen_methods_v1':raise ValueError('Unexpected deployment registry schema')
        key=f'method{selection["method"]}';previous=deployment['methods'].get(key,{})
        applications=previous.get('applications',[])+[{'manifest':file_record(path),'partition':partition,'volume_ids':identifiers}]
        deployment['methods'][key]={**provenance,'backend':'PyTorch geometry-fused 3D RCNN',
            'application_command':f'python Tools/apply-rcnn-profile.py --selection "{provenance["selection"]["path"]}" --output <NEW_OUTPUT_DIRECTORY>',
            'applications':applications,'inference_gt_annotations_opened':False}
        deployment.update(status='accepted_frozen_methods',updated_at=datetime.datetime.now(datetime.timezone.utc).isoformat())
        write_json(target,deployment)
    return path


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--selection',type=Path,required=True);parser.add_argument('--selection-sha256')
    parser.add_argument('--output',type=Path,required=True);parser.add_argument('--device',choices=('cuda','cpu'),default='cuda')
    parser.add_argument('--partition',choices=('test','train','validation','all'),default='test');parser.add_argument('--volume-ids',nargs='+')
    parser.add_argument('--deployment-manifest',type=Path)
    args=parser.parse_args()
    print(apply(args.selection,args.output,args.partition,args.volume_ids,args.device,args.selection_sha256,args.deployment_manifest))


if __name__=='__main__':main()
