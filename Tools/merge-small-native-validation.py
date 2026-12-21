"""Merge compatible immutable VAL-only candidate reports without recalibration."""
import argparse
import copy
import hashlib
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.dataset import read_json,write_json


def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def rank(candidate):
    metric=candidate['center_metrics']
    return (candidate['accepted'],metric['f1'],candidate['recall_2mm'] or 0.,metric['precision'],
            candidate['volumeBA'] or 0.,-metric['fp'])


def merge(paths,output):
    reports=[read_json(path) for path in paths]
    keys=('scope','protocol_sha256','method','base_records_sha256','patch_cache_sha256',
          'frozen_base_profile_sha256','mask_threshold_base','mask_threshold_small','implementation_sha256')
    for report in reports:
        if report.get('status')!='complete' or report.get('scope')!='validation_only' or report.get('test_used_for_selection') is not False:
            raise ValueError('Only completed VAL-only reports can be merged')
        if any(report.get(key)!=reports[0].get(key) for key in keys):raise ValueError('Candidate inference/base/protocol contracts differ')
    result=copy.deepcopy(reports[0]);result['candidates']=[]
    for path,report in zip(paths,reports):
        for original in report['candidates']:
            candidate=copy.deepcopy(original);candidate['source_native_report']=str(Path(path).resolve())
            candidate['source_native_report_sha256']=digest(path);result['candidates'].append(candidate)
    accepted=[candidate for candidate in result['candidates'] if candidate['accepted']]
    result.update(accepted=bool(accepted),selected=max(accepted,key=rank) if accepted else None,
        diagnostic_best=max(result['candidates'],key=rank),
        source_native_reports=[{'path':str(Path(path).resolve()),'sha256':digest(path)} for path in paths],
        merging_performed_without_new_inference_or_threshold_selection=True)
    output=Path(output)
    if output.exists():raise ValueError('Merged report must be a new file')
    write_json(output,result);return output


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--reports',nargs='+',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True);args=parser.parse_args();print(merge(args.reports,args.output))


if __name__=='__main__':main()
