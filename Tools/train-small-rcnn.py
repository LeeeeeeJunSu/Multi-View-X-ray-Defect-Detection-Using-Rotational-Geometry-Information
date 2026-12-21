"""Prepare raw ROI caches or train isolated small-object heads; no TEST."""
import argparse
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn_small.training_small import prepare_patch_cache,train_head

parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest='command',required=True)
p=sub.add_parser('prepare');p.add_argument('--raw-manifest',required=True);p.add_argument('--output',required=True);p.add_argument('--device',default='cuda');p.add_argument('--allow-partial',action='store_true')
t=sub.add_parser('train');t.add_argument('--cache',required=True);t.add_argument('--base-records',required=True);t.add_argument('--output',required=True);t.add_argument('--method',type=int,choices=(3,4),required=True);t.add_argument('--epochs',type=int,default=50);t.add_argument('--device',default='cuda');t.add_argument('--batch-size',type=int,default=64)
t.add_argument('--resume')
args=parser.parse_args()
if args.command=='prepare':print(prepare_patch_cache(args.raw_manifest,args.output,args.device,allow_partial=args.allow_partial))
else:print(train_head(args.cache,args.base_records,args.output,args.method,args.epochs,args.device,args.batch_size,resume=args.resume))
