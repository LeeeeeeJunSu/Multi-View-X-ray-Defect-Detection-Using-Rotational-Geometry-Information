"""Common report denominators and final checkpoint markers remain truthful."""
import copy
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location("improved_report",ROOT/"Tools/report-improved-methods.py")
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)


class ImprovedReportTests(unittest.TestCase):
    def setUp(self):
        self.temporary=tempfile.TemporaryDirectory();self.addCleanup(self.temporary.cleanup)
        self.root=Path(self.temporary.name)
        module.write(self.root/"method1_localization_v2_posthoc/review_summary.json",{"comparison":{
            key:{"metrics":{"strict_contour_iou07":{"f1":value}}} for key,value in zip(
                ["accepted_v1_validation","best_CAM_only_validation","selected_ancillary_validation"],[.009787,.180805,.475561])}})
        module.write(self.root/"method2/component64_trial/history.json",{"epochs":[{"epoch":i,"training":{"loss":1/i},
            "validation":{"foreground_pixel_metrics":{"dice":.7}}} for i in range(1,61)]})
        module.write(self.root/"method2/component64_trial/best_validation_predictions.json",{"epoch":40})
        self.status={"methods":{}};self.summary={"status":"complete","protocol_sha256":"same_protocol","methods":{}}
        for method in range(1,5):
            frozen=self.root/f"method{method}_final/frozen_selection.json"
            module.write(frozen,{"source_selected_epoch":17 if method==3 else 18,"checkpoint":"source_selected_by_native2d.pt"})
            strict={"tp":100,"fp":100,"fn":100,"truth_instances":200,"precision":.5,"recall":.5,"f1":.5}
            self.summary["methods"][f"method{method}"]={"status":"complete","volume_count":20,"view_count":360,
                "protocol_sha256":"same_protocol","strict_contour_iou07":strict,"additional_bbox_iou05":{"f1":.6},
                "native_union_pixels":{"dice":.7},"volume_presence":{"balanced_accuracy":.95},
                "frozen_selection":str(frozen),"frozen_selection_sha256":module.digest(frozen)}
            if method in (3,4):
                run=self.root/f"v3_method{method}";job=self.root/f"job{method}"
                module.write(job/"status.json",{"status":"trained","run_directory":str(run)})
                module.write(run/"training/history.json",{"epochs":[{"epoch":i,"train_loss":1/i,"validation_loss":1+i/20} for i in range(1,21)],
                    "best_validation_detection":{"epoch":1},"best_validation_loss":1})
                self.status["methods"][str(method)]={"job":str(job),"run_directory":str(self.root/"stale_old40epoch_run"),
                    "selected_epoch":1,"selected_frozen_selection":str(frozen)}
        self.summary_path=self.root/"common/summary.json";module.write(self.summary_path,self.summary)
        module.write(self.root/"status.json",self.status)

    def test_frozen_epoch_wins_over_loss_proxy_and_stale_status(self):
        traces=module.training_sources(self.root,self.status)
        self.assertEqual(traces["3"]["selected"]["epoch"],17)
        self.assertEqual(traces["4"]["selected"]["epoch"],18)
        self.assertEqual(traces["3"]["epochs"],list(range(1,21)))
        self.assertTrue(traces["3"]["source"]["path"].endswith("v3_method3\\training\\history.json") or
                        traces["3"]["source"]["path"].endswith("v3_method3/training/history.json"))
        self.assertEqual(traces["2"]["selected"]["epoch"],40)
        self.assertFalse(traces["1"]["additional_gradient_training"])
        self.assertEqual(traces["1"]["kind"],"validation_calibration_not_loss")

    def test_missing_methods_are_preview_only_and_never_zero_filled(self):
        subset=copy.deepcopy(self.summary);del subset["methods"]["method3"];del subset["methods"]["method4"]
        module.write(self.summary_path,subset)
        with self.assertRaises(ValueError):module.build_report(self.summary_path,self.root,require_final=True)
        report=module.read(module.build_report(self.summary_path,self.root,preview=True))
        self.assertEqual(report["status"],"preview_not_final")
        self.assertEqual(report["missing_methods"],[3,4]);self.assertEqual([row["method"] for row in report["methods"]],[1,2])
        self.assertFalse((self.root/"reports/final_metrics.png").exists())

    def test_complete_fixture_renders_final_and_refuses_mismatched_comparisons(self):
        path=module.build_report(self.summary_path,self.root,require_final=True)
        report=module.read(path);self.assertEqual(report["status"],"final_complete");self.assertEqual(len(report["methods"]),4)
        for name in ("final_metrics.png","final_metrics.svg","final_training_curves.png","final_training_curves.svg","final_report.md"):
            self.assertGreater((self.root/"reports"/name).stat().st_size,100)
        self.assertTrue(report["posthoc_not_new_blind_cohort"])
        broken=copy.deepcopy(self.summary);broken["methods"]["method4"]["view_count"]=359
        with self.assertRaises(ValueError):module.comparison_rows(broken)
        before=module.digest(path);broken=copy.deepcopy(self.summary);broken["methods"]["method3"]["frozen_selection_sha256"]="wrong_checkpoint"
        module.write(self.summary_path,broken)
        with self.assertRaisesRegex(ValueError,"different models"):module.build_report(self.summary_path,self.root,require_final=True)
        self.assertEqual(module.digest(path),before)

    def test_m2_center_diagnostic_schema_is_separate_from_physical_hits(self):
        item=self.summary["methods"]["method2"];frozen=Path(item["frozen_selection"])
        center={"tp":37,"fp":0,"fn":15,"precision":1.,"recall":37/52,"f1":74/89}
        module.write(frozen.parent/"frozen_test_evaluation.json",{"selection_sha256":item["frozen_selection_sha256"],
            "metrics":{"physical_defect_hits":37,"nominal_defects":52,
                "strict_recall_by_nominal_diameter_mm":{"2.0":{"visible_truth_instances":324,"matched_instances":11,"strict_recall":11/324}},
                "additional_original_ellipsoid_center_matching":center}})
        result=module.aligned_diagnostics(item,{},self.root)
        self.assertEqual(result["additional_center_matching"],center)
        self.assertEqual(result["physical_hits"],37)
        self.assertEqual(result["two_mm_strict"]["visible_truth_instances"],324)


if __name__=="__main__":unittest.main()
