"""Measure fixed accepted RCNN TEST exports; never infer or calibrate models."""
from __future__ import annotations
import argparse
import hashlib
import importlib.util
from pathlib import Path
import sys
import numpy as np

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import read_json,write_json
from multiview_rcnn.geometry import ellipsoid,source_grid

spec=importlib.util.spec_from_file_location('rcnn_fixed_diagnostic_helpers',ROOT/'Tools/develop-rcnn-validation.py')
helpers=importlib.util.module_from_spec(spec);spec.loader.exec_module(helpers)


def asset(path):
    path=Path(path).resolve()
    return {'path':str(path),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()}


def matched_indices(record,key):
    truth,predicted=set(),set();pairs=[]
    for quality,left,right in record[key]:
        if left in truth or right in predicted:continue
        truth.add(left);predicted.add(right);pairs.append((quality,left,right))
    return truth,predicted,pairs


def predicted_size_bucket(world_box):
    # Midpoints of the three acquisition diameters, fixed before measurement.
    diameter=float(np.max(np.asarray(world_box)[3:]-np.asarray(world_box)[:3]))
    return '2' if diameter<3 else '4' if diameter<5 else '6'


def summarize_3d(records,details,key):
    metric=helpers.evaluate_iou_records(records,0.,match_key=key)
    buckets={str(size):{'gt_diameter_mm':size,'truth_instances':0,'tp':0,'fn':0,
                        'fp_predicted_max_extent_bin':0} for size in (2,4,6)}
    normal_fp=0;volumes=[]
    for record,detail in zip(records,details):
        used_truth,used_predictions,pairs=matched_indices(record,key)
        for index,size in enumerate(detail['sizes']):
            bucket=buckets[f'{size:g}'];bucket['truth_instances']+=1
            bucket['tp']+=int(index in used_truth);bucket['fn']+=int(index not in used_truth)
        unmatched=[index for index in range(len(detail['predicted_world_boxes'])) if index not in used_predictions]
        for index in unmatched:
            buckets[predicted_size_bucket(detail['predicted_world_boxes'][index])]['fp_predicted_max_extent_bin']+=1
        if not detail['sizes']:normal_fp+=len(unmatched)
        volumes.append({'volume_id':record['volume_id'],'tp':len(used_truth),
                        'fp':len(unmatched),'fn':record['truth_count']-len(used_truth),
                        'matches':[{'truth_index':left,'predicted_index':right,'quality':quality} for quality,left,right in pairs],
                        'unmatched_predicted_indices':unmatched})
    for bucket in buckets.values():
        bucket['recall']=bucket['tp']/bucket['truth_instances'] if bucket['truth_instances'] else None
    assert sum(bucket['tp'] for bucket in buckets.values())==metric['tp']
    assert sum(bucket['fn'] for bucket in buckets.values())==metric['fn']
    assert sum(bucket['fp_predicted_max_extent_bin'] for bucket in buckets.values())==metric['fp']
    return {'metrics':metric,'size_buckets':buckets,'false_positives_on_normal_volumes':normal_fp,
        'bucket_semantics':'TP/FN use original GT diameter. Unmatched predictions have no GT size; FP bins use predicted maximum world-box extent: <3mm, 3<=d<5mm, d>=5mm. Per-size precision is not defined across these two size conventions.',
        'volumes':volumes}


def summarize_2d(common,annotations):
    output={}
    for label,key in (('strict_contour_iou_0_7','strict_contour_iou07'),('bbox_iou_0_5','additional_bbox_iou05')):
        buckets={str(size):{'gt_diameter_mm':size,'truth_instances':0,'tp':0,'fn':0} for size in (2,4,6)}
        normal_fp=0
        for row in common['views']:
            defects=annotations[row['volume_id']];metric=row[key]
            # Every TEST defect is visible in all eighteen source views here.
            # The guard prevents silently assigning invisible GT to FN buckets.
            if metric['truth_instances']!=len(defects):
                raise ValueError('GT visibility differs; this fixed-source size summary needs explicit visible GT IDs')
            used={match['truth_index'] for match in metric['matches']}
            if len(used)!=metric['tp']:raise ValueError('Non one-to-one stored TEST matches')
            for index,defect in enumerate(defects):
                size=float(defect['diameter_mm']) if defect['shape']=='sphere' else float(max(defect['axis_diameters_mm']))
                bucket=buckets[f'{size:g}'];bucket['truth_instances']+=1
                bucket['tp']+=int(index in used);bucket['fn']+=int(index not in used)
            if not defects:normal_fp+=metric['fp']
        for bucket in buckets.values():bucket['recall']=bucket['tp']/bucket['truth_instances'] if bucket['truth_instances'] else None
        aggregate=common[key]
        assert sum(bucket['tp'] for bucket in buckets.values())==aggregate['tp']
        assert sum(bucket['fn'] for bucket in buckets.values())==aggregate['fn']
        output[label]={'metrics':aggregate,'size_buckets':buckets,'false_positives_on_normal_views':normal_fp,
                       'fp_size_policy':'All FP included in aggregate; no unknown GT diameter is invented for unmatched 2D predictions.'}
    return output


def report_profile(profile,method,common_path):
    profile=Path(profile).resolve();target=profile/'test_size_and_center_diagnostics.json'
    if target.exists():raise ValueError('Diagnostic output already exists; frozen exports are never overwritten')
    acceptance_path=profile/'test_evaluation.json';acceptance=read_json(acceptance_path)
    selection_path=profile/'frozen_selection.json';selection=read_json(selection_path)
    if acceptance.get('status')!='complete' or acceptance['frozen_selection_sha256']!=asset(selection_path)['sha256']:
        raise ValueError('Accepted TEST selection identity/completion changed')
    if selection['method']!=method or selection.get('test_used_for_selection') is not False:
        raise ValueError('Frozen validation-selected method differs')
    protocol=read_json(selection['protocol']);manifest_path=Path(acceptance['dataset']);manifest=read_json(manifest_path)
    if manifest['status']!='complete' or {row['volume_id'] for row in manifest['groups']}!=set(protocol['test_volume_ids']):
        raise ValueError('Accepted TEST exports must contain exactly the frozen TEST IDs')
    common_path=Path(common_path).resolve();common=read_json(common_path)
    if (common['status']!='complete' or common['method']!=method
            or common['source_manifest_sha256']!=asset(manifest_path)['sha256']
            or common['frozen_selection_sha256']!=asset(selection_path)['sha256']):
        raise ValueError('Stored common 2D TEST measurement differs from accepted prediction exports')
    assets=[asset(path) for path in (acceptance_path,selection_path,selection['checkpoint'],
        selection['configuration'],selection['protocol'],manifest_path,acceptance['pipeline_evaluation'],common_path,
        manifest['source_dataset'],manifest['source_projections'])]
    source_manifest=read_json(manifest['source_dataset']);source_root=Path(manifest['source_dataset']).parent
    volume_sources={volume['id']:volume for volume in source_manifest['volumes']}
    center_records=[];bbox_records=[];details=[];annotations={}
    for group in manifest['groups']:
        annotation_path=Path(group['source_defects']);defects=read_json(annotation_path)['defects']
        annotations[group['volume_id']]=defects;instances_path=Path(group['instances']);instances=read_json(instances_path)
        assets.extend([asset(annotation_path),asset(instances_path),asset(group['source_volume_metadata'])])
        configuration=Path(volume_sources[group['volume_id']]['configuration'])
        assets.append(asset(configuration if configuration.is_absolute() else source_root/configuration))
        entries=instances['instances'];world_boxes=np.asarray([entry['box_world_mm'] for entry in entries],dtype=float).reshape(-1,6)
        feature_boxes=np.asarray([entry['box_feature_voxel_edges'] for entry in entries],dtype=float).reshape(-1,6)
        scores=np.asarray([entry['score'] for entry in entries],dtype=float)
        if (scores<selection['inference_score_threshold']).any():raise ValueError('Exported prediction is below frozen score threshold')
        for entry in entries:
            path=entry.get('roi_mask_probability',entry.get('mask_probability'))
            if path:assets.append(asset(path))
        grid=source_grid(instances['feature_grid'])
        center=helpers.physical_center_record({'volume_id':group['volume_id'],'photons':group['photons'],
            'feature_grid':grid,'defects':defects},feature_boxes,scores)
        if center['truth_count']!=len(defects):raise ValueError('A nominal TEST defect was excluded from center measurement')
        center_records.append(center);truth_boxes=[];sizes=[]
        for defect in defects:
            position,_,extent=ellipsoid(defect);truth_boxes.append(np.concatenate((position-extent,position+extent)))
            sizes.append(float(defect['diameter_mm']) if defect['shape']=='sphere' else float(max(defect['axis_diameters_mm'])))
        overlap=helpers.box_iou_nd(np.asarray(truth_boxes,dtype=float).reshape(-1,6),world_boxes)
        bbox_records.append({'truth_count':len(defects),'scores':scores,'visible':np.ones(len(entries),bool),
            'bbox_matches':helpers.matches_for_matrix(overlap,.5),'volume_id':group['volume_id']})
        details.append({'sizes':sizes,'predicted_world_boxes':world_boxes})
    center=summarize_3d(center_records,details,'center_matches');bbox=summarize_3d(bbox_records,details,'bbox_matches')
    assert center['metrics']['truth_instances']==52 and {key:row['truth_instances'] for key,row in center['size_buckets'].items()}=={'2':18,'4':22,'6':12}
    report={'status':'complete','method':method,'scope':'Fixed frozen common TEST20 only; diagnostic measurement after selection; no inference or calibration',
        'frozen_selection_sha256':asset(selection_path)['sha256'],'frozen_inference_score_threshold':selection['inference_score_threshold'],
        'frozen_mask_threshold':selection['mask_threshold'],'test_volume_ids':protocol['test_volume_ids'],'volume_count':len(manifest['groups']),
        'physical_defects':52,'original_gt_size_counts':{'2':18,'4':22,'6':12},'predictions_or_thresholds_changed':False,
        'physical_center_inside_original_ellipsoid':{'criterion':'Predicted 3D center inside ORIGINAL analytic GT ellipsoid (quadric<=1); one-to-one ascending normalized radius',**center},
        'bbox_3d_iou_0_5':{'criterion':'Original analytic GT world AABB vs exported predicted world AABB; global descending IoU>=.5 one-to-one',**bbox},
        'native_2d':summarize_2d(common,annotations),'test_reuse_disclosure':selection['test_reuse_disclosure'],
        'source_assets':assets,'implementation':asset(__file__)}
    # Guard all source assets again; only this new diagnostic file is written.
    if any(asset(record['path'])['sha256']!=record['sha256'] for record in assets):raise ValueError('A fixed source asset changed during read-only measurement')
    write_json(target,report)
    return target,report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--development',type=Path,default=ROOT/'Data/output/development_20261112');args=parser.parse_args()
    for method in (3,4):
        target,report=report_profile(args.development/f'method{method}_final',method,args.development/f'common_2d_final/method{method}/evaluation.json')
        print({'method':method,'center':report['physical_center_inside_original_ellipsoid']['metrics'],
               'bbox3d':report['bbox_3d_iou_0_5']['metrics'],'path':str(target)},flush=True)


if __name__=='__main__':main()
