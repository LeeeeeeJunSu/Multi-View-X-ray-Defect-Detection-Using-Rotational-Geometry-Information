"""Method2 shared PyTorch SEG development; frozen TRAIN/VAL only until selection."""
import argparse
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    sub=parser.add_subparsers(dest="command",required=True)
    prepare=sub.add_parser("prepare")
    prepare.add_argument("--protocol",default=str(ROOT/"Data/output/development_20261112/protocol.json"))
    prepare.add_argument("--reference",default=str(ROOT/"Data/output/development_20261112/normal_reference/reference.json"))
    prepare.add_argument("--output",default=str(ROOT/"Data/output/development_20261112/method2/cache"))
    prepare.add_argument("--clip-z",type=float,default=6.)
    training=sub.add_parser("train")
    training.add_argument("--cache",default=str(ROOT/"Data/output/development_20261112/method2/cache/cache.json"))
    training.add_argument("--output",required=True)
    training.add_argument("--epochs",type=int,default=20)
    training.add_argument("--device",default="cuda",choices=("cuda","cpu"))
    training.add_argument("--batch-size",type=int,default=16)
    training.add_argument("--patch-size",type=int,default=128)
    training.add_argument("--positive-sampling",choices=("pixel","component"),default="pixel")
    training.add_argument("--learning-rate",type=float,default=.001)
    training.add_argument("--pos-weight",type=float,default=64.)
    training.add_argument("--base-channels",type=int,default=16)
    training.add_argument("--levels",type=int,default=3)
    training.add_argument("--seed",type=int,default=1729)
    training.add_argument("--resume")
    prediction=sub.add_parser("predict-validation")
    prediction.add_argument("--cache",default=str(ROOT/"Data/output/development_20261112/method2/cache/cache.json"))
    prediction.add_argument("--checkpoint",required=True)
    prediction.add_argument("--output",required=True)
    prediction.add_argument("--device",default="cuda",choices=("cuda","cpu"))
    volume=sub.add_parser("validate-3d")
    volume.add_argument("--predictions",required=True)
    volume.add_argument("--output",required=True)
    volume.add_argument("--grid-size",type=int,default=80)
    frozen=sub.add_parser("freeze")
    frozen.add_argument("--calibration",required=True)
    frozen.add_argument("--selection",required=True)
    test=sub.add_parser("evaluate-frozen")
    test.add_argument("--selection",required=True)
    test.add_argument("--export",required=True)
    test.add_argument("--device",default="cuda",choices=("cuda","cpu"))
    args=parser.parse_args()
    if args.command=="prepare":
        from segmentation.data import prepare_cache
        print(prepare_cache(args.protocol,args.reference,args.output,clip_z=args.clip_z))
    elif args.command=="train":
        from segmentation.training import train
        print(train(args.cache,args.output,epochs=args.epochs,device=args.device,batch_size=args.batch_size,
                    patch_size=args.patch_size,learning_rate=args.learning_rate,pos_weight=args.pos_weight,
                    base_channels=args.base_channels,levels=args.levels,seed=args.seed,resume=args.resume,
                    positive_sampling=args.positive_sampling))
    elif args.command=="predict-validation":
        from segmentation.training import predict_checkpoint
        print(predict_checkpoint(args.cache,args.checkpoint,args.output,args.device))
    elif args.command=="validate-3d":
        from segmentation.evaluation import validate_3d
        print(validate_3d(args.predictions,args.output,grid_size=(args.grid_size,)*3))
    elif args.command=="freeze":
        from segmentation.evaluation import freeze
        print(freeze(args.calibration,args.selection))
    elif args.command=="evaluate-frozen":
        from segmentation.evaluation import evaluate_frozen
        print(evaluate_frozen(args.selection,args.export,args.device))


if __name__=="__main__":main()
