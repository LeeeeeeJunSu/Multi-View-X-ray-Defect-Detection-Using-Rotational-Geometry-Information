"""Apply a registered improved method with its frozen prediction settings."""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

ROOT=Path(__file__).resolve().parents[1]
DEFAULT_PROFILES={1:"method1_v2",2:"method2_v3",3:"method3_final",4:"method4_final"}


def build_command(manifest_path,method,output,partition="test",volume_ids=None,device=None,sensitivity=False):
    manifest_path=Path(manifest_path).resolve()
    manifest=json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    if sensitivity and method!=2:raise ValueError("Sensitivity mode is available only for method2")
    key="method2_sensitivity" if sensitivity else manifest.get("recommended",{}).get(str(method),DEFAULT_PROFILES[method])
    if key not in manifest["methods"]:
        raise ValueError(f"Method {method} has no registered final frozen profile: {key}")
    entry=manifest["methods"][key];selection=entry["selection"]
    path=Path(selection["path"])
    if not path.is_absolute():path=manifest_path.parent/path
    path=path.resolve()
    if hashlib.sha256(path.read_bytes()).hexdigest()!=selection["sha256"]:
        raise ValueError("Registered frozen selection hash changed")
    if method in (1,2):
        if device is not None:raise ValueError("M1 uses CPU geometry; M2 preserves the network precision/device recorded in its frozen selection")
        script="apply-method2-sensitivity.py" if sensitivity else f"apply-method{method}-localization.py"
        command=[sys.executable,str(ROOT/"Tools"/script),"apply"]
    else:
        frozen=json.loads(path.read_text(encoding="utf-8-sig"))
        if frozen.get("schema")=="small_raw_extension_frozen_v1":
            if frozen.get("method")!=method:raise ValueError("Small-object profile method differs from requested method")
            command=[sys.executable,str(ROOT/"Tools/apply-small-rcnn.py"),"apply"]
        else:command=[sys.executable,str(ROOT/"Tools/apply-rcnn-profile.py")]
        if device is not None:command.extend(("--device",device))
    command.extend(("--selection",str(path),"--partition",partition,"--output",str(Path(output).resolve())))
    if volume_ids:command.extend(("--volume-ids",*volume_ids))
    return command


def main(argv=None):
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--method",type=int,choices=(1,2,3,4),required=True)
    parser.add_argument("--manifest",type=Path,default=ROOT/"Data/output/development_20261112/improved_methods.json")
    parser.add_argument("--output",type=Path,required=True)
    parser.add_argument("--partition",choices=("test","train","validation","all"),default="test")
    parser.add_argument("--volume-ids",nargs="+")
    parser.add_argument("--device",choices=("cpu","cuda"),help="Override execution device for methods3/4")
    parser.add_argument("--sensitivity",action="store_true",help="Method2 small-defect profile with increased false-positive tradeoff")
    parser.add_argument("--print-command",action="store_true",help="Show exact argument list without running inference")
    args=parser.parse_args(argv)
    command=build_command(args.manifest,args.method,args.output,args.partition,args.volume_ids,args.device,args.sensitivity)
    if args.print_command:print(json.dumps(command,ensure_ascii=False))
    else:subprocess.run(command,cwd=ROOT,check=True)


if __name__=="__main__":main()
