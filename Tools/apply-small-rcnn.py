"""Freeze/apply/evaluate a learned small-object M3/4 extension without TEST tuning."""
from __future__ import annotations
import argparse
import datetime
import hashlib
import importlib.util
from pathlib import Path
import sys
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.dataset import read_json,write_json
from multiview_rcnn_small.geometry import feature_grid,ellipsoid
from multiview_rcnn_small.small_head import SmallRawROIHead
from multiview_rcnn_small.reference import NormalReference
from segmentation.evaluation import load_inference_groups

SCHEMA='small_raw_extension_frozen_v1'


def module(name,filename):
    spec=importlib.util.spec_from_file_location(name,ROOT/'Tools'/filename);value=importlib.util.module_from_spec(spec);spec.loader.exec_module(value);return value


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def asset(path):return {'path':str(Path(path).resolve()),'sha256':sha(path)}
def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()


def freeze(report_path,base_profile,raw_manifest,output):
    report=read_json(report_path)
    if (report.get('status')!='complete' or report.get('scope')!='validation_only'
            or report.get('test_opened',False) or report.get('test_used_for_selection') is not False):
        raise ValueError('A completed validation-only report is required')
    candidate=report.get('selected')
    if candidate is None:raise ValueError('No validation candidate passed the declared gates')
    center=candidate['center_metrics']
    if candidate['recall_2mm']<.7 or center['precision']<.8 or candidate['volumeBA']<.8:
        raise ValueError('Small-object validation gates were not met')
    if candidate['native_metrics'].get('base_prefix_preserved_exactly') is not True:
        raise ValueError('The accepted base predictions must remain exact prefixes')
    base=module('accepted_base_profile','apply-rcnn-profile.py');base_selection,settings,protocol,_=base.verified_profile(base_profile)
    method=base_selection['method']
    if method!=report['method'] or report['protocol_sha256']!=base_selection['protocol_sha256']:
        raise ValueError('Method/protocol differ from accepted base')
    if (report.get('frozen_base_profile_sha256')!=sha(base_profile)
            or Path(report.get('frozen_base_profile','')).resolve()!=Path(base_profile).resolve()):
        raise ValueError('Validation used a different frozen base profile')
    if (set(report.get('validation_volume_ids',[]))!=set(protocol['validation_volume_ids'])
            or set(report.get('validation_volume_ids',[]))&set(protocol['test_volume_ids'])):
        raise ValueError('Exact common validation volumes are required')
    mask_threshold=settings.get('mask_threshold',.5)
    if (report.get('mask_threshold_base')!=mask_threshold or report.get('mask_threshold_small')!=mask_threshold
            or report.get('probability_rescaling_performed') is not False):
        raise ValueError('Global base/small mask thresholds or probability contract differ')
    checkpoint=Path(candidate['checkpoint']);checkpoint_bytes=checkpoint.read_bytes()
    if hashlib.sha256(checkpoint_bytes).hexdigest()!=candidate['checkpoint_sha256']:raise ValueError('Selected head checkpoint changed')
    saved=torch.load(checkpoint,map_location='cpu',weights_only=True)
    if saved['method']!=method or saved['epoch']!=candidate['epoch']:raise ValueError('Selected head epoch/method changed')
    cache_path=Path(saved['contract']['cache'])
    if (sha(cache_path)!=saved['contract']['cache_sha256'] or sha(cache_path)!=report['patch_cache_sha256']
            or cache_path.resolve()!=Path(report['patch_cache']).resolve()):raise ValueError('Training/validation patch cache differs')
    patch_cache=read_json(cache_path)
    for group in patch_cache['groups']:
        expected='train' if group['volume_id'] in protocol['train_volume_ids'] else 'validation' if group['volume_id'] in protocol['validation_volume_ids'] else None
        if expected is None or group['split']!=expected:raise ValueError('Patch-cache TRAIN/VAL split changed')
    raw=read_json(raw_manifest)
    if raw['contract']['protocol_sha256']!=base_selection['protocol_sha256']:raise ValueError('Raw cache protocol differs')
    refinement=raw['contract'].get('candidate_refinement',{})
    if refinement.get('prediction_only') is not True:raise ValueError('Raw proposal refinement must be GT-free')
    if (Path(patch_cache['raw_manifest']).resolve()!=Path(raw_manifest).resolve()
            or patch_cache['raw_manifest_sha256']!=sha(raw_manifest)):raise ValueError('Raw manifest differs from trained patch inputs')
    if raw['contract'].get('grid_size_xyz')!=[160]*3:raise ValueError('Expected calibrated160cubed raw grid')
    for name in ('detector.py','raw_runtime.py','small_head.py','composed.py','raw_candidates.py'):
        if not (ROOT/'Implement/multiview_rcnn_small'/name).is_file():raise ValueError('Required inference runtime is missing: '+name)
    output=Path(output).resolve()
    if output.exists() and any(output.iterdir()):raise ValueError('Freeze output must be fresh')
    output.mkdir(parents=True,exist_ok=True);head=output/'head.pt';head.write_bytes(checkpoint_bytes)
    paths=list((ROOT/'Implement/multiview_rcnn_small').glob('*.py'))+[Path(__file__),ROOT/'Tools/apply-rcnn-profile.py',ROOT/'Tools/freeze-rcnn-profile.py',ROOT/'Tools/compare-improved-methods.py']
    selection={'status':'frozen_before_test','schema':SCHEMA,'method':method,'frozen_at':now(),
        'base_profile':asset(base_profile),'head_checkpoint':asset(head),'selected_epoch':saved['epoch'],
        'validation_report':asset(report_path),'validation_selection':candidate,'raw_manifest':asset(raw_manifest),
        'protocol':base_selection['protocol'],'protocol_sha256':base_selection['protocol_sha256'],
        'small_threshold':float(candidate['small_threshold']),'refine_boxes':bool(candidate['refine_boxes']),
        'mask_threshold':settings.get('mask_threshold',.5),'raw_proposal_contract':raw['contract'],
        'raw_refinement':refinement,
        'head_config':saved['model_config'],'implementation':[asset(p) for p in paths],
        'test_used_for_selection':False,'test_had_prior_exposure':True,'unseen_test_claim':False,
        'selection_goal':'2mm original-ellipsoid center recall>=.7, overall center precision>=.8, volume BA>=.8; original IoUs retained',
        'base_path_retrained_or_recalibrated':False,'head_inference_precision':'float32','raw_statistics_storage':'float16 mean/variance/max on160cubed'}
    path=output/'frozen_selection.json';write_json(path,selection);write_json(output/'freeze_receipt.json',{'selection':str(path),'selection_sha256':sha(path)})
    return path


class FrozenSmall:
    def __init__(self,selection_path,device='cuda'):
        self.path=Path(selection_path).resolve();self.selection=read_json(self.path)
        if self.selection.get('status')!='frozen_before_test' or self.selection.get('schema')!=SCHEMA:raise ValueError('Expected frozen learned small-object profile')
        self.sha=sha(self.path)
        if read_json(self.path.parent/'freeze_receipt.json')['selection_sha256']!=self.sha:raise ValueError('Frozen selection changed')
        self.verify_integrity()
        self.base_tool=module('small_base_application','apply-rcnn-profile.py')
        base,settings,protocol,_=self.base_tool.verified_profile(self.selection['base_profile']['path'])
        self.base_selection=base;self.settings=settings;self.protocol=protocol;self.device=torch.device(device)
        if base['method']!=self.selection['method'] or base['protocol_sha256']!=self.selection['protocol_sha256']:raise ValueError('Frozen base contract differs')
        self.base_model,_=self.base_tool.load_model(base['checkpoint'],base['method'],settings,self.device)
        saved=torch.load(self.selection['head_checkpoint']['path'],map_location='cpu',weights_only=True)
        self.head=SmallRawROIHead(**saved['model_config']).to(self.device);self.head.load_state_dict(saved['state_dict'],strict=True);self.head.eval()
        self.reference=NormalReference(settings['normal_reference_path'])

    def verify_integrity(self):
        if sha(self.path)!=self.sha:raise ValueError('Frozen selection changed during execution')
        for record in self.selection['implementation']+[self.selection[k] for k in ('base_profile','head_checkpoint','validation_report','raw_manifest')]:
            if sha(record['path'])!=record['sha256']:raise ValueError('Frozen asset changed: '+record['path'])

    def apply(self,output,partition='test',volume_ids=None):
        from multiview_rcnn_small.detector import SmallPathAdapter
        from multiview_rcnn_small.raw_runtime import propose_group
        scope=module('small_application_scope','apply-improved-method.py')
        identifiers=scope.selected_ids(self.protocol,partition,volume_ids)
        groups=load_inference_groups(self.selection['protocol'],identifiers)
        output=scope.fresh_output(output);rows=[];torch.set_num_threads(4)
        manifest={'status':'running','method':f'method{self.selection["method"]}_learned_small_raw_roi','partition':partition,
            'source_data_generation_directory':self.protocol['source_data_generation_directory'],
            'frozen_selection':str(self.path),'frozen_selection_sha256':self.sha,'protocol_sha256':self.selection['protocol_sha256'],
            'inference_gt_annotations_opened':False,'training_or_calibration_performed':False,'groups_expected':len(groups),'groups_completed':0,'groups':rows}
        write_json(output/'dataset.json',manifest)
        for group in groups:
            raw=propose_group(group,self.reference,self.device,grid_size=160,config=self.selection['raw_proposal_contract'])
            grid=feature_grid(group,self.settings.get('feature_grid_size',[80]*3),self.settings.get('feature_grid','detector_fov'))
            adapter=SmallPathAdapter(self.base_model,self.head,raw,grid,self.selection['small_threshold'],self.selection['refine_boxes']).to(self.device).eval()
            row=self.base_tool.predict_group(adapter,group,self.settings,output/group['volume_id']/f'photons_{group["photons"]}',self.device,self.reference)
            row.update(small_score_threshold=self.selection['small_threshold'],base_score_threshold=float(self.base_model.score_threshold),
                       prediction_sources=adapter.last_sources,base_path_preserved=True)
            instances=read_json(row['instances'])
            for item,source in zip(instances['instances'],adapter.last_sources):item['prediction_branch']=source
            write_json(row['instances'],instances);rows.append(row);manifest['groups_completed']=len(rows)
            write_json(output/'dataset.json',manifest);print(f'Frozen small M{self.selection["method"]} {len(rows)}/{len(groups)} {group["volume_id"]}',flush=True)
        self.verify_integrity();manifest['status']='complete';write_json(output/'dataset.json',manifest);return output/'dataset.json'


def evaluate(selection_path,output):
    selection_path=Path(selection_path).resolve();selection=read_json(selection_path);folder=selection_path.parent
    predictor=FrozenSmall(selection_path)
    # Verify integrity before claiming the atomic once-only evaluation marker.
    with (folder/'test_started.lock').open('x',encoding='utf-8') as stream:stream.write(sha(selection_path))
    export=predictor.apply(output,'test');del predictor
    comparison=module('fixed_small_native_metrics','compare-improved-methods.py')
    _,source,truth_groups=comparison.load_test_groups(selection['protocol'])
    native=comparison.evaluate_method(selection['method'],export,selection['protocol'],source,truth_groups,folder/'native2d')
    center_tool=module('original_ellipsoid_center_metric','apply-method2-localization.py')
    manifest=read_json(export);counts=np.zeros(3,np.int64);sizes={};normal_fp=0;volumes=[]
    entries={(g['volume_id'],g['photons']):g for g in manifest['groups']}
    for key,group in truth_groups.items():
        instances=read_json(entries[key]['instances'])['instances']
        objects=[{'center_mm':((np.array(i['box_world_mm'][:3])+np.array(i['box_world_mm'][3:]))/2).tolist()} for i in instances]
        matched=center_tool.center_matches(group['defects'],objects);counts+=np.array([matched[k] for k in ('tp','fp','fn')])
        hits={m['truth_index'] for m in matched['matches']}
        for index,defect in enumerate(group['defects']):
            bucket=sizes.setdefault(str(float(defect['diameter_mm'])),{'truth':0,'matched':0});bucket['truth']+=1;bucket['matched']+=int(index in hits)
        if not group['defects']:normal_fp+=matched['fp']
        volumes.append({'volume_id':key[0],'center':matched})
    tp,fp,fn=map(int,counts);center={'tp':tp,'fp':fp,'fn':fn,'precision':tp/(tp+fp) if tp+fp else 0.,'recall':tp/(tp+fn) if tp+fn else 0.,'f1':2*tp/(2*tp+fp+fn) if 2*tp+fp+fn else 0.,'by_diameter_mm':sizes,'normal_volume_fp':int(normal_fp)}
    report={'status':'complete','schema':SCHEMA,'frozen_selection':str(selection_path),'frozen_selection_sha256':sha(selection_path),
            'protocol_sha256':selection['protocol_sha256'],'export_manifest':str(export),'native2d':native,'physical_center':center,'volumes':volumes,
            'test_used_for_selection':False,'test_had_prior_exposure':True,'unseen_test_claim':False,'completed_at':now()}
    write_json(folder/'test_evaluation.json',report);return folder/'test_evaluation.json'


def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest='command',required=True)
    f=sub.add_parser('freeze');f.add_argument('--validation-report',required=True);f.add_argument('--base-profile',required=True);f.add_argument('--raw-manifest',required=True);f.add_argument('--output',required=True)
    a=sub.add_parser('apply');a.add_argument('--selection',required=True);a.add_argument('--output',required=True);a.add_argument('--partition',choices=('train','validation','test','all'),default='test');a.add_argument('--volume-ids',nargs='+');a.add_argument('--device',default='cuda',choices=('cpu','cuda'))
    e=sub.add_parser('evaluate-frozen');e.add_argument('--selection',required=True);e.add_argument('--output',required=True)
    args=parser.parse_args()
    if args.command=='freeze':print(freeze(args.validation_report,args.base_profile,args.raw_manifest,args.output))
    elif args.command=='apply':print(FrozenSmall(args.selection,args.device).apply(args.output,args.partition,args.volume_ids))
    else:print(evaluate(args.selection,args.output))


if __name__=='__main__':main()
