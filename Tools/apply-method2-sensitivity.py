"""Optional M2 small-defect operating point; primary runtime stays unchanged.

The underlying frozen M2v3 algorithm is reused. Its only parameter change is
SEG proposal seed .5 -> .2, approved using original-ellipsoid VAL center
matching. TEST is measured once after freeze, never used for tuning.
"""
import argparse
import copy
import datetime
import importlib.util
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
SPEC=importlib.util.spec_from_file_location("unchanged_frozen_method2",ROOT/"Tools/apply-method2-localization.py")
BASE=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(BASE)
PRIMARY_SHA="61c0f30d34d17caa19a0a6bf33b47eaa3037aa719d35e5215ef5ada6ed2abb98"
AUDIT_SHA="b9f2b3159b872feb5b4c238a50de9849d5c37a73f6e4183f74852c6b3251cccd"
MODE="optional_small_defect_sensitivity"


def validate_only_seed_diff(primary,profile):
    expected=copy.deepcopy(primary)
    if expected["seed_threshold"]!=.5:raise ValueError("Recommended primary must retain seed .5")
    expected["seed_threshold"]=.2
    if profile!=expected:raise ValueError("Sensitivity may change only seed_threshold .5 -> .2")
    return [dict(parameter="seed_threshold",primary=.5,sensitivity=.2)]


def freeze(primary_path,audit_path,output_directory,primary_sha256=PRIMARY_SHA,audit_sha256=AUDIT_SHA):
    primary_path=Path(primary_path).resolve();audit_path=Path(audit_path).resolve()
    if BASE.sha256(primary_path)!=primary_sha256 or BASE.sha256(audit_path)!=audit_sha256:
        raise ValueError("Approved primary selection/audit hash changed")
    primary=BASE.read_json(primary_path);audit=BASE.read_json(audit_path)
    if (primary.get("schema")!=BASE.SCHEMA or primary.get("status")!="frozen_before_test"
            or BASE.profile_sha(primary["profile"])!=primary["profile_sha256"]):
        raise ValueError("An unchanged accepted primary M2v3 selection is required")
    if BASE.read_json(primary_path.parent/"freeze_receipt.json")["selection_sha256"]!=primary_sha256:
        raise ValueError("Primary freeze receipt differs")
    for item in primary["assets"]:BASE.M1.verify(item)
    candidate=audit["profiles"]["optional_sensitivity_candidate"]
    if (audit.get("test_opened") is not False or audit.get("model_inference_performed") is not False
            or candidate["center_metrics"]["precision"]<.7 or candidate["by_diameter_mm"]["2.0"]["recall"]<.6
            or candidate["volume_presence"]["balanced_accuracy"]<.8):
        raise ValueError("The approved validation-only center sensitivity gate is required")
    proposed=copy.deepcopy(primary["profile"]);source=candidate["candidate"]["source_raw_profile"]
    proposed.update(seed_threshold=source["seed_threshold"],presence_threshold=source["presence_threshold"],raw_profile=source["raw_profile"],grid_size_xyz=source["seed_grid_size"])
    difference=validate_only_seed_diff(primary["profile"],proposed)
    selection=copy.deepcopy(primary)
    selection.update(operating_mode=MODE,method_entry="method2_sensitivity",recommended=False,
        frozen_at=datetime.datetime.now(datetime.timezone.utc).isoformat(),profile=proposed,profile_sha256=BASE.profile_sha(proposed),
        recommended_primary_selection=BASE.M1.file_record(primary_path),sensitivity_validation_audit=BASE.M1.file_record(audit_path),
        parameter_difference_from_primary=difference,
        selection_goal="VAL original-ellipsoid one-to-one center precision >=.7; 2mm center recall >=.6; volume BA>=.8; original semantic strict IoU.7 remains reported",
        validation=candidate,primary_validation=primary["validation"],review=BASE.M1.file_record(audit_path),
        test_had_prior_primary_v3_exposure=True,unseen_test_claim=False,test_used_for_current_sensitivity_selection=False)
    assets=selection["assets"]+[BASE.M1.file_record(primary_path),BASE.M1.file_record(primary_path.parent/"freeze_receipt.json"),
                               BASE.M1.file_record(audit_path),BASE.M1.file_record(__file__)]
    selection["assets"]=list({str(Path(item["path"]).resolve()):item for item in assets}.values())
    output=BASE.M1.fresh(output_directory);path=output/"frozen_selection.json";BASE.write_json(path,selection)
    BASE.write_json(output/"freeze_receipt.json",dict(selection=str(path),selection_sha256=BASE.sha256(path),profile_sha256=selection["profile_sha256"],
        operating_mode=MODE,primary_selection_sha256=primary_sha256,validation_audit_sha256=audit_sha256,parameter_difference_from_primary=difference))
    return path


class FrozenSensitivity(BASE.FrozenLocalizer):
    def __init__(self,selection_path):
        super().__init__(selection_path)
        if self.selection.get("operating_mode")!=MODE or self.selection.get("recommended") is not False:
            raise ValueError("Explicit optional sensitivity selection required")
        primary=BASE.read_json(self.selection["recommended_primary_selection"]["path"])
        validate_only_seed_diff(primary["profile"],self.selection["profile"])
        for key in ("checkpoint","normal_reference","input_contract","network_device","network_autocast_float16","geometry_device","libraries"):
            if self.selection[key]!=primary[key]:raise ValueError("Sensitivity changed a pinned primary runtime/model parameter")

    def export(self,output_directory,partition="test",volume_ids=None):
        path=super().export(output_directory,partition,volume_ids)
        mark_export(path,self.selection)
        return path


def mark_export(path,selection):
    data=BASE.read_json(path)
    data.update(method="method2_sensitivity",operating_mode=MODE,recommended=False,
                recommended_primary_selection=selection["recommended_primary_selection"],
                parameter_difference_from_primary=selection["parameter_difference_from_primary"])
    BASE.write_json(path,data)


def evaluate_frozen(selection_path,export_directory):
    # Validate optional mode before the unchanged core atomically claims TEST.
    predictor=FrozenSensitivity(selection_path);selection=predictor.selection
    del predictor
    path=BASE.evaluate_frozen(selection_path,export_directory)
    report=BASE.read_json(path);mark_export(report["export_manifest"],selection)
    center=report["metrics"]["additional_original_ellipsoid_center_matching"]
    normal_fp=sum(volume["additional_original_ellipsoid_center_matching"]["fp"] for volume in report["volumes"] if not volume["has_defect"])
    report.update(method="method2_sensitivity",operating_mode=MODE,recommended=False,
        recommended_primary_selection=selection["recommended_primary_selection"],selection_goal=selection["selection_goal"],
        parameter_difference_from_primary=selection["parameter_difference_from_primary"],
        sensitivity_validation_audit=selection["sensitivity_validation_audit"],test_had_prior_primary_v3_exposure=True,
        test_used_for_current_sensitivity_selection=False,unseen_test_claim=False)
    report["metrics"]["all_3d_center_false_positive_objects"]=center["fp"]
    report["metrics"]["normal_volume_3d_false_positive_objects"]=normal_fp
    BASE.write_json(path,report);return path


def register(selection_path,manifest_path):
    predictor=FrozenSensitivity(selection_path);selection=predictor.selection
    report_path=predictor.path.parent/"frozen_test_evaluation.json";report=BASE.read_json(report_path)
    if report.get("status")!="complete" or report.get("operating_mode")!=MODE or report["selection_sha256"]!=predictor.sha:
        raise ValueError("Completed fixed sensitivity evaluation required")
    path=Path(manifest_path).resolve();manifest=BASE.read_json(path)
    if manifest.get("schema")!="improved_frozen_methods_v1":raise ValueError("Unknown accepted-method manifest")
    manifest["methods"]["method2_sensitivity"]=dict(selection=BASE.M1.file_record(predictor.path),accepted_evaluation=BASE.M1.file_record(report_path),
        backend="unchanged M2v3 SEG/raw-local algorithm; optional lower SEG proposal seed",operating_mode=MODE,recommended=False,
        recommended_primary="method2_v3",recommended_primary_selection=selection["recommended_primary_selection"],
        parameter_difference_from_primary=selection["parameter_difference_from_primary"],sensitivity_validation_audit=selection["sensitivity_validation_audit"],
        posthoc_prior_test_exposure=True,prediction_gt_annotations_opened=False,assets=selection["assets"],
        test_export=BASE.M1.file_record(report["export_manifest"]),
        application_command=f'python Tools/apply-method2-sensitivity.py apply --selection "{predictor.path}" --partition test --output <NEW_OUTPUT_DIRECTORY>')
    manifest["updated_at"]=datetime.datetime.now(datetime.timezone.utc).isoformat();BASE.write_json(path,manifest);return path


def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest="command",required=True)
    f=sub.add_parser("freeze");f.add_argument("--primary-selection",required=True);f.add_argument("--audit",required=True);f.add_argument("--output",required=True)
    f.add_argument("--primary-sha256",default=PRIMARY_SHA);f.add_argument("--audit-sha256",default=AUDIT_SHA)
    a=sub.add_parser("apply");a.add_argument("--selection",required=True);a.add_argument("--output",required=True)
    a.add_argument("--partition",choices=("test","train","validation","all"),default="test");a.add_argument("--volume-ids",nargs="+")
    e=sub.add_parser("evaluate-frozen");e.add_argument("--selection",required=True);e.add_argument("--export",required=True)
    r=sub.add_parser("register");r.add_argument("--selection",required=True);r.add_argument("--manifest",required=True)
    args=parser.parse_args()
    if args.command=="freeze":print(freeze(args.primary_selection,args.audit,args.output,args.primary_sha256,args.audit_sha256))
    elif args.command=="apply":print(FrozenSensitivity(args.selection).export(args.output,args.partition,args.volume_ids))
    elif args.command=="evaluate-frozen":print(evaluate_frozen(args.selection,args.export))
    else:print(register(args.selection,args.manifest))


if __name__=="__main__":main()
