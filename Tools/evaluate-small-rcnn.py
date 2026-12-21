"""Calibrate only experimental small-path scores on the complete frozen VAL split."""
import argparse
import hashlib
from pathlib import Path
import sys
import numpy as np
ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.dataset import read_json,write_json
from multiview_rcnn_small.evaluation_small import calibrate_small_path


def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--predictions',type=Path,required=True);parser.add_argument('--protocol',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True);parser.add_argument('--thresholds',nargs='+',type=float)
    args=parser.parse_args();manifest=read_json(args.predictions);protocol=read_json(args.protocol)
    if manifest.get('partition')!='validation' or manifest.get('protocol_sha256')!=digest(args.protocol):
        raise ValueError('Predictions must declare the frozen validation protocol SHA')
    records=[];assets=[]
    for entry in manifest['records']:
        record=dict(entry)
        if 'npz' in record:
            path=Path(record.pop('npz'));path=path if path.is_absolute() else args.predictions.parent/path
            with np.load(path,allow_pickle=False) as stored:
                record.update({key:stored[key].item() if stored[key].ndim==0 else stored[key] for key in stored.files})
            assets.append({'path':str(path.resolve()),'sha256':digest(path)})
        records.append(record)
    report=calibrate_small_path(records,protocol['validation_volume_ids'],
        protocol['train_volume_ids']+protocol['test_volume_ids'],args.thresholds or manifest.get('threshold_grid'))
    report.update(prediction_manifest=str(args.predictions.resolve()),prediction_manifest_sha256=digest(args.predictions),
                  protocol=str(args.protocol.resolve()),protocol_sha256=digest(args.protocol),cached_assets=assets,
                  checkpoint_sha256=manifest.get('checkpoint_sha256'),inference_performed=False)
    write_json(args.output,report);print(args.output)


if __name__=='__main__':main()
