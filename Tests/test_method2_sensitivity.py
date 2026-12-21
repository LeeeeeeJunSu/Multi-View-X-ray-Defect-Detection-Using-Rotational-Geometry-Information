"""Optional operating point preserves the primary and the target-free core."""
import copy
import importlib.util
from pathlib import Path
import unittest
import numpy as np
import test_method2_frozen_localization as fixtures

ROOT=Path(__file__).resolve().parents[1]
SPEC=importlib.util.spec_from_file_location("m2_optional_sensitivity",ROOT/"Tools/apply-method2-sensitivity.py")
APP=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(APP)


class Method2SensitivityTests(unittest.TestCase):
    def setUp(self):
        fixture=fixtures.FrozenMethod2Tests();fixture.setUp();self.addCleanup(fixture.doCleanups)
        self.root=fixture.root;self.primary=APP.BASE.freeze(fixture.review,self.root/"primary","cpu")
        primary=APP.BASE.read_json(self.primary);profile=primary["profile"]
        source=dict(seed_grid_size=profile["grid_size_xyz"],seed_threshold=.2,
                    presence_threshold=profile["presence_threshold"],raw_profile=profile["raw_profile"])
        self.audit=self.root/"sensitivity_audit.json"
        APP.BASE.write_json(self.audit,dict(test_opened=False,model_inference_performed=False,
            profiles=dict(optional_sensitivity_candidate=dict(candidate=dict(source_raw_profile=source),
                center_metrics=dict(precision=.75),by_diameter_mm={"2.0":dict(recall=.8)},
                volume_presence=dict(balanced_accuracy=1.)))))

    def freeze(self):
        return APP.freeze(self.primary,self.audit,self.root/"sensitivity",APP.BASE.sha256(self.primary),APP.BASE.sha256(self.audit))

    def test_only_seed_diff_and_gt_deleted_apply_keep_primary_bytes(self):
        before=self.primary.read_bytes();selection=self.freeze();s=APP.BASE.read_json(selection);p=APP.BASE.read_json(self.primary)
        self.assertEqual(s["parameter_difference_from_primary"],[dict(parameter="seed_threshold",primary=.5,sensitivity=.2)])
        self.assertEqual(APP.validate_only_seed_diff(p["profile"],s["profile"]),s["parameter_difference_from_primary"])
        a=APP.BASE.read_json(APP.FrozenSensitivity(selection).export(self.root/"before"))
        self.assertEqual(a["method"],"method2_sensitivity");self.assertFalse(a["recommended"])
        for path in (self.root/"capture").rglob("defects*.json"):path.unlink()
        b=APP.BASE.read_json(APP.FrozenSensitivity(selection).export(self.root/"after"))
        for left,right in zip(a["groups"],b["groups"]):
            np.testing.assert_array_equal(np.fromfile(left["fused_mask"],dtype="<f4"),np.fromfile(right["fused_mask"],dtype="<f4"))
        self.assertEqual(self.primary.read_bytes(),before)

    def test_other_parameter_or_audit_tampering_cannot_freeze(self):
        audit=APP.BASE.read_json(self.audit);audit["profiles"]["optional_sensitivity_candidate"]["candidate"]["source_raw_profile"]["raw_profile"]["raw_peak_fraction"]=.67
        APP.BASE.write_json(self.audit,audit)
        with self.assertRaisesRegex(ValueError,"only seed_threshold"):self.freeze()
        with self.assertRaisesRegex(ValueError,"hash changed"):
            APP.freeze(self.primary,self.audit,self.root/"rejected",APP.BASE.sha256(self.primary),"wrong")

    def test_optional_once_report_and_registration_never_replace_primary(self):
        selection=self.freeze();report=APP.BASE.read_json(APP.evaluate_frozen(selection,self.root/"test_export"))
        self.assertEqual(report["method"],"method2_sensitivity");self.assertFalse(report["recommended"])
        normal_fp=sum(v["additional_original_ellipsoid_center_matching"]["fp"] for v in report["volumes"] if not v["has_defect"])
        self.assertEqual(report["metrics"]["normal_volume_3d_false_positive_objects"],normal_fp)
        self.assertGreaterEqual(report["metrics"]["all_3d_center_false_positive_objects"],normal_fp)
        with self.assertRaisesRegex(ValueError,"already started/completed"):APP.evaluate_frozen(selection,self.root/"again")
        manifest=self.root/"improved_methods.json";old=dict(selection="primary-preserved")
        APP.BASE.write_json(manifest,dict(schema="improved_frozen_methods_v1",methods=dict(method2_v3=old,method1_v2=old),recommended={"2":"method2_v3"}))
        APP.register(selection,manifest);updated=APP.BASE.read_json(manifest)
        self.assertEqual(updated["methods"]["method2_v3"],old);self.assertEqual(updated["methods"]["method1_v2"],old)
        self.assertEqual(updated["recommended"],{"2":"method2_v3"});self.assertFalse(updated["methods"]["method2_sensitivity"]["recommended"])


if __name__=="__main__":unittest.main()
