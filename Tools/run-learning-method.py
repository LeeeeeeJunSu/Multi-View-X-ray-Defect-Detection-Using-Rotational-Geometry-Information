"""Fixed-config command line shared by the Method3/4 C++ launchers."""
import argparse
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT / "Implement"))


def main():
    parser = argparse.ArgumentParser(description="Multi-view 3D R-CNN (3) / Mask R-CNN (4).")
    parser.add_argument("--method",required=True,type=int,choices=(3,4))
    parser.add_argument("config",nargs="?",type=Path,help="Default: Data/input/method_<method>/config.json")
    parser.add_argument("--validate",action="store_true",help="Validate source images and geometry without model training")
    args = parser.parse_args()
    try:
        from multiview_rcnn.pipeline import run
        run(args.config or ROOT / "Data" / "input" / f"method_{args.method}" / "config.json",args.method,args.validate)
    except (Exception,KeyboardInterrupt) as error:
        print(f"Error: {error}",file=sys.stderr,flush=True)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
