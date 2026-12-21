"""Box diagnostics do not silently replace strict contour-region evaluation."""
from pathlib import Path
import sys
import unittest
import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Implement"))
from multiview_rcnn.evaluation import (aggregate_evaluations, box_iou_2d, boxes_from_masks,
    evaluate_bounding_boxes, evaluate_boxes2d, evaluate_instances)
from multiview_rcnn.geometry import Grid, projected_truth, project_instances


class BoxEvaluationTests(unittest.TestCase):
    def test_edge_coordinate_iou_and_empty_arrays(self):
        np.testing.assert_allclose(box_iou_2d([[0,0,2,2]],[[1,0,3,2],[0,0,2,2]]),[[1/3,1]])
        self.assertEqual(box_iou_2d([],[[0,0,1,1]]).shape,(0,1))
        self.assertEqual(box_iou_2d([[0,0,0,1]],[[0,0,1,1]])[0,0],0)

    def test_threshold_boundary_is_inclusive(self):
        result=evaluate_boxes2d([[0,0,2,1]],[[0,0,1,1]],.5)
        self.assertEqual(result["tp"],1)
        self.assertEqual(result["matches"][0]["iou"],.5)
        self.assertEqual(evaluate_boxes2d([[0,0,2,1]],[[0,0,.999,1]],.5)["tp"],0)

    def test_matching_is_global_and_one_to_one(self):
        result=evaluate_boxes2d([[0,0,2,2],[1,0,3,2]],[[1,0,3,2],[0,0,1.5,2]],.3)
        self.assertEqual(result["tp"],2)
        self.assertEqual(result["matches"][0]["truth_index"],1)
        self.assertEqual(result["matches"][0]["predicted_index"],0)
        duplicate=evaluate_boxes2d([[0,0,2,2]],[[0,0,2,2],[0,0,2,2]])
        self.assertEqual((duplicate["tp"],duplicate["fp"]),(1,1))

    def test_invisible_projections_preserve_original_indices(self):
        empty=np.zeros((6,6),dtype=bool);mask=empty.copy();mask[1:4,2:5]=True
        np.testing.assert_equal(boxes_from_masks([empty,mask]),[[2,1,5,4]])
        result=evaluate_bounding_boxes([empty,mask],[mask,empty])
        self.assertEqual((result["tp"],result["fp"],result["fn"]),(1,0,0))
        self.assertEqual(result["matches"][0]["truth_index"],1)
        self.assertEqual(result["matches"][0]["predicted_index"],0)

    def test_normal_and_zero_area_results_aggregate(self):
        normal=evaluate_boxes2d([],[[0,0,0,1]])
        missed=evaluate_boxes2d([[0,0,1,1]],[])
        combined=aggregate_evaluations([normal,missed])
        self.assertEqual((combined["presence_tn"],combined["presence_fn"]),(1,1))
        self.assertEqual(combined["presence_accuracy"],.5)

    def test_invalid_boxes_masks_and_thresholds_rejected(self):
        for boxes in ([[0,0,-1,2]],[[0,0,float('nan'),2]],[[0,1,2]],np.empty((0,6))):
            with self.subTest(boxes=str(boxes)),self.assertRaises(ValueError):
                evaluate_boxes2d(boxes,[])
        for threshold in (float('nan'),-.1,1.1):
            with self.assertRaises(ValueError):evaluate_boxes2d([],[],threshold)
        with self.assertRaises(ValueError):evaluate_bounding_boxes([np.ones((2,2),bool)],[np.ones((3,3),bool)])

    def test_perfect_sphere_bbox_has_contour_ceiling_but_usable_box_diagnostic(self):
        camera={"size":[256,256],"pitch":[.4,.4],"sod":1000.,"entrance_sdd":1194.625,"axis":"z"}
        grid=Grid((16,16,16),np.ones(3),np.full(3,-7.5))
        defect={"shape":"sphere","diameter_mm":4.,"center_mm":[0.,0.,0.]}
        exact_box=np.array([[6,6,6,10,10,10]],dtype=np.float32)
        view={"scan_z_mm":0.,"gantry_angle_deg":20.}
        truth=projected_truth([defect],camera,view)
        prediction=project_instances(exact_box,None,grid,camera,view)
        contour=evaluate_instances(truth,prediction,.7)
        boxes=evaluate_bounding_boxes(truth,prediction,.5)
        self.assertEqual(contour["tp"],0,"A sphere mask and filled 3D box must remain distinct")
        self.assertEqual(boxes["tp"],1)
        self.assertGreaterEqual(boxes["matches"][0]["iou"],.5)
        self.assertLess(boxes["matches"][0]["iou"],1)
        self.assertEqual(boxes["localization_representation"],"2d_bounding_rectangles")


if __name__ == "__main__":unittest.main()
