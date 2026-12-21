"""Read-only TRAIN/VALIDATION audit of frozen RCNN weak-small-object failures.

No TEST forward, parameter updates, checkpoint writes or threshold selection.
Batch-BN oracle is a diagnostic only; running buffers are restored immediately.
"""
from pathlib import Path
import argparse
import hashlib
import json
import sys
import numpy as np
import torch
from torch.nn import functional as F

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import load_groups,group_tensors,read_json,write_json
from multiview_rcnn.model import MultiViewRCNN,box_iou_3d


def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def rms(value):return value.square().mean().sqrt()


def partition_summary(rows):
    result={}
    for split in ('train','validation'):
        result[split]={}
        for size in (2.,4.,6.):
            subset=[row for row in rows if row['partition']==split and row['diameter_mm']==size]
            if not subset:continue
            keys=[key for key,value in subset[0].items() if isinstance(value,(float,int)) and not isinstance(value,bool)]
            summary={'object_count':len(subset),'volume_count':len({row['volume_id'] for row in subset})}
            summary.update({key+'_median':float(np.median([row[key] for row in subset])) for key in keys if key!='diameter_mm'})
            summary['rpn_recall_iou_0_5']=float(np.mean([row['rpn_best_iou']>=.5 for row in subset]))
            summary['oracle_gt_eval_recall_score_0_5']=float(np.mean([row['oracle_gt_eval_score']>=.5 for row in subset]))
            summary['oracle_gt_batch_bn_recall_score_0_5']=float(np.mean([row['oracle_gt_batch_bn_score']>=.5 for row in subset]))
            result[split][f'{size:g}']=summary
    return result


def audit(method,development,output,protocol,device,train_limit):
    profile=development/f'method{method}_final';selection=read_json(profile/'frozen_selection.json')
    implementation=selection['implementation_sha256']
    assert all(digest(ROOT/key)==value for key,value in implementation.items()),'Frozen core hash changed'
    checkpoint=Path(selection['checkpoint']);assert digest(checkpoint)==selection['checkpoint_sha256']
    settings=read_json(selection['configuration'])
    settings['volume_ids']=sorted(protocol['train_volume_ids']+protocol['validation_volume_ids'])
    settings['output_directory']=str(output/'not_used_for_inference')
    config=output/f'audit_input_method{method}.json';write_json(config,settings)
    settings,all_groups=load_groups(config)
    train=[group for group in all_groups if group['volume_id'] in protocol['train_volume_ids'] and group['defects']]
    # Put 2mm-bearing groups first for a fast, informative sampled audit.
    train.sort(key=lambda group:(not any(defect.get('diameter_mm')==2 for defect in group['defects']),group['volume_id']))
    if train_limit:train=train[:train_limit]
    validation=[group for group in all_groups if group['volume_id'] in protocol['validation_volume_ids'] and group['defects']]
    assert not ({group['volume_id'] for group in train+validation}&set(protocol['test_volume_ids']))
    saved=torch.load(checkpoint,map_location='cpu',weights_only=True)
    config=dict(saved['model_config']);config.update(pretrained=False,score_threshold=0.)
    model=MultiViewRCNN(**config).to(device);model.load_state_dict(saved['state_dict'],strict=True);model.eval()
    capture={};propose_original=model._propose;lift_original=model.lift_features
    def propose(logits,deltas,anchors,observed,shape):
        proposals=propose_original(logits,deltas,anchors,observed,shape)
        capture.update(proposals=proposals,logits=logits,anchors=anchors,observed=observed)
        return proposals
    def lift(features,samples,valid):
        fused,coverage=lift_original(features,samples,valid);capture['cnn']=fused
        return fused,coverage
    model._propose=propose;model.lift_features=lift
    hooks=[model.raw_signal_projection.register_forward_pre_hook(lambda module,args:capture.update(statistics=args[0])),
           model.raw_signal_projection.register_forward_hook(lambda module,args,result:capture.update(raw=result)),
           model.rpn_shared.register_forward_pre_hook(lambda module,args:capture.update(combined=args[0]))]
    rows=[];volumes=[]
    for split,groups in (('train',train),('validation',validation)):
        for group in groups:
            images,samples,valid,targets,_=group_tensors(group,settings,device)
            with torch.no_grad():
                # Actual prediction never receives GT. Oracle ROIs below are
                # explicitly separate diagnostics of learned classification.
                prediction=model(images,samples,valid)
                cnn,raw,combined,statistics=(capture[key] for key in ('cnn','raw','combined','statistics'))
                truth=targets['boxes'];proposals=capture['proposals'];rois=torch.cat((proposals,truth))
                overlap,assigned=box_iou_3d(rois,truth).max(dim=1);labels=(overlap>=.5).long()
                pooled=model._box_pool(combined,rois,7)
                hidden=model.roi_body(pooled).mean(dim=(2,3,4));logits=model.roi_classifier(hidden)
                probability=logits.softmax(dim=1)[:,1];losses=F.cross_entropy(logits,labels,reduction='none')
                torch.manual_seed(109+int(group['volume_id'].rsplit('_',1)[1]))
                selected=model._hard_balanced_indices(labels,logits[:,1]-logits[:,0],64,.5)
                positives=selected[labels[selected]==1];negatives=selected[labels[selected]==0]
                cnn_gt=model._box_pool(cnn,truth,7);raw_gt=model._box_pool(raw,truth,7)
                stats_gt=model._box_pool(statistics,truth,7)
                no_raw=model.roi_classifier(model.roi_body(cnn_gt).mean(dim=(2,3,4))).softmax(dim=1)[:,1]
                anchor_iou=box_iou_3d(capture['anchors'],truth).masked_fill(~capture['observed'][:,None],-1)
                best_anchor=anchor_iou.argmax(dim=0)
                anchor_scores=capture['logits'][best_anchor].sigmoid()
                proposal_iou=box_iou_3d(truth,proposals)
                # Simulate the TRAIN backbone's batch statistics without
                # training the detector or leaving any running-buffer change.
                buffers={name:buffer.clone() for name,buffer in model.backbone.named_buffers()
                         if 'running_' in name or 'num_batches_tracked' in name}
                model.backbone.train(True)
                image_features=model.backbone(images)
                transformed=model.input_to_feature_grid(samples,tuple(images.shape[-2:]),tuple(image_features.shape[-2:]),model.backbone.output_stride)
                batch_cnn,_=lift_original(image_features,transformed,valid)
                batch_score=model.roi_classifier(model.roi_body(model._box_pool(batch_cnn+raw,truth,7)).mean(dim=(2,3,4))).softmax(dim=1)[:,1]
                for name,buffer in model.backbone.named_buffers():
                    if name in buffers:buffer.copy_(buffers[name])
                model.backbone.eval()
                for index,defect in enumerate(group['defects']):
                    available=torch.where((labels==1)&(assigned==index))[0]
                    retained=positives[assigned[positives]==index]
                    row={'partition':split,'volume_id':group['volume_id'],'defect_id':defect.get('id'),
                        'diameter_mm':float(defect.get('diameter_mm',max(defect.get('axis_diameters_mm',[0])))),
                        'oracle_gt_eval_score':float(probability[len(proposals)+index]),
                        'oracle_gt_batch_bn_score':float(batch_score[index]),'oracle_gt_without_raw_score':float(no_raw[index]),
                        'oracle_gt_positive_ce':float(losses[len(proposals)+index]),
                        'rpn_best_iou':float(proposal_iou[index].max()) if len(proposals) else 0.,
                        'rpn_best_gt_anchor_score':float(anchor_scores[index]),
                        'positive_roi_candidates_for_gt':len(available),'sampled_positive_rois_for_gt':len(retained),
                        'sampled_positive_rois_total':len(positives),'sampled_negative_rois_total':len(negatives),
                        'positive_ce_fraction_for_gt':float(losses[retained].sum()/losses[positives].sum().clamp(min=1e-12)) if len(retained) else 0.,
                        'positive_logit_gradient_mass_for_gt':float((1-probability[retained]).sum()/(2*max(1,len(positives)))),
                        'cnn_gt_roi_rms':float(rms(cnn_gt[index])),'raw_projection_gt_roi_rms':float(rms(raw_gt[index])),
                        'raw_to_cnn_roi_rms_ratio':float(rms(raw_gt[index])/rms(cnn_gt[index]).clamp(min=1e-12)),
                        'raw_mean_signal_in_roi':float(stats_gt[index,0].mean()),
                        'raw_max_mean_signal_in_roi':float(stats_gt[index,0].max()),
                        'raw_variance_signal_in_roi':float(stats_gt[index,1].mean())}
                    rows.append(row)
            volumes.append({'partition':split,'volume_id':group['volume_id'],'predictions_at_score0':len(prediction['boxes']),
                'cnn_full_grid_rms':float(rms(cnn)),'raw_projection_full_grid_rms':float(rms(raw)),
                'raw_projection_weight_l2':float(model.raw_signal_projection.weight.norm())})
            report={'status':'running','method':method,'checkpoint':str(checkpoint),'checkpoint_sha256':digest(checkpoint),
                'checkpoint_epoch':saved['best_epoch'],'no_test_inference_or_tuning':True,
                'training_sample_limit':train_limit,'rows':rows,'volumes':volumes,'summary':partition_summary(rows)}
            write_json(output/f'method{method}_audit.json',report)
            small=[row for row in rows if row['volume_id']==group['volume_id'] and row['diameter_mm']==2]
            print(json.dumps({'method':method,'partition':split,'volume':group['volume_id'],
                'small_eval':[round(row['oracle_gt_eval_score'],5) for row in small],
                'small_batch_bn':[round(row['oracle_gt_batch_bn_score'],5) for row in small]}),flush=True)
            capture.clear()
            del images,samples,valid,targets,prediction,cnn,raw,combined,statistics,pooled,hidden,logits,
    report['status']='complete';write_json(output/f'method{method}_audit.json',report)
    for hook in hooks:hook.remove()
    assert all(digest(ROOT/key)==value for key,value in implementation.items()),'Frozen core hash changed during audit'
    assert digest(checkpoint)==selection['checkpoint_sha256']
    print('SUMMARY',json.dumps({'method':method,'summary':report['summary']}),flush=True)
    del model,saved;torch.cuda.empty_cache()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--development',type=Path,default=ROOT/'Data/output/development_20261112')
    parser.add_argument('--output',type=Path,default=ROOT/'Data/output/small_defect_20261112')
    parser.add_argument('--methods',nargs='+',type=int,choices=(3,4),default=[4,3])
    parser.add_argument('--train-limit',type=int,default=12);parser.add_argument('--device',default='cuda',choices=('cuda','cpu'))
    args=parser.parse_args();args.output.mkdir(parents=True,exist_ok=True)
    protocol=read_json(args.development/'protocol.json');torch.set_num_threads(4)
    for method in args.methods:audit(method,args.development,args.output,protocol,torch.device(args.device),args.train_limit)


if __name__=='__main__':main()
