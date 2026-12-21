"""Posthoc localization uses the original strict semantic-object definition."""
import importlib.util
from pathlib import Path
import sys
import unittest
import numpy as np
from scipy import ndimage

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.evaluation import evaluate_instances,evaluate_bounding_boxes
from multiview_rcnn.geometry import Grid,projected_truth

spec=importlib.util.spec_from_file_location("method1_localization",ROOT/"Tools/develop-method1-localization.py")
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)


class Method1LocalizationTests(unittest.TestCase):
    def compare(self,truth,prediction):
        labels,count=ndimage.label(prediction,structure=np.ones((3,3),np.uint8))
        instances=[labels==index for index in range(1,count+1)]
        expected=evaluate_instances(truth,instances,.7)
        actual=module.semantic_metrics(truth,prediction)
        for key,value in actual["strict_contour_iou07"].items():
            self.assertEqual(value,expected[key],key)
        bbox=evaluate_bounding_boxes(truth,instances,.5)
        for key in ("tp","fp","fn","truth_instances","predicted_instances"):
            self.assertEqual(actual["additional_bbox_iou05"][key],bbox[key])

    def test_sparse_bincount_matching_equals_original_matcher_with_empty_truths(self):
        random=np.random.default_rng(11)
        for iteration in range(20):
            truth=[];prediction=random.random((24,28))>.97
            for index in range(4):
                mask=np.zeros((24,28),bool)
                y,x=random.integers(0,20),random.integers(0,24)
                if index:mask[y:y+4,x:x+4]=True
                truth.append(mask)
                if index%2:prediction|=mask
            self.compare(truth,prediction)
        self.compare([],np.zeros((24,28),bool))

    def test_tied_truth_objects_preserve_original_indices(self):
        prediction=np.zeros((16,16),bool);prediction[4:9,4:9]=True
        empty=np.zeros_like(prediction)
        truth=[empty,prediction.copy(),prediction.copy()]
        self.compare(truth,prediction)
        result=module.semantic_metrics(truth,prediction)
        self.assertEqual(result["strict_contour_iou07"]["matches"],[{"truth_index":1,"predicted_index":0,"iou":1.}])

    def test_physical_pruning_and_sphere_fit_use_calibrated_coordinates(self):
        for spacing in (.25,.5):
            grid=Grid((33,33,33),np.full(3,spacing),np.full(3,-16*spacing))
            points=grid.points();center=np.array([.5,0.,-.5])
            score=np.where(np.sum((points-center)**2,axis=-1)<=2**2,.95,0).astype(np.float32)
            score[0,0,0]=.99
            original=score.copy();support=np.ones_like(score,dtype=bool)
            profile={"shape":"spheres","threshold":.8,"minimum_volume_mm3":2.,"center":"excess","diameter_scale":1.}
            prediction,objects=module.candidate_mask(score,grid,support,profile,[2.,4.,6.])
            self.assertEqual(len(objects),1)
            np.testing.assert_allclose(objects[0]["center_mm"],center,atol=.03)
            self.assertEqual(objects[0]["diameter_mm"],4.)
            self.assertFalse(prediction[0,0,0])
            np.testing.assert_array_equal(score,original)
            expected=np.sum((points-center)**2,axis=-1)<=2**2
            np.testing.assert_array_equal(prediction,expected)

    def test_raw_ancillary_refinement_stays_cam_local_and_target_independent(self):
        grid=Grid((33,)*3,np.full(3,.25),np.full(3,-4.))
        camera={"size":[33,33],"pitch":[.5,.5],"sod":100.,"entrance_sdd":120.,"axis":"z"}
        views=[{"view_index":i,"gantry_angle_deg":i*20.,"scan_z_mm":0.} for i in range(18)]
        group={"camera":camera,"views":views}
        sphere={"id":"synthetic","shape":"sphere","center_mm":[0.,0.,0.],"diameter_mm":4.}
        images=np.array([projected_truth([sphere],camera,view)[0].astype(np.float32)*4 for view in views])[:,None]
        proposal=[{"center_mm":[.75,0.,0.],"diameter_mm":4.,"source_component_voxels":1000}]
        profile={"local_radius_mm":5.,"maximum_center_shift_mm":2.,"raw_sigma_mm":.335,
                 "minimum_peak_mean_z":1.1,"normal_mean_z_q999":.6,"raw_peak_fraction":.67,"raw_center":"centroid"}
        support=np.ones(grid.size[::-1],bool)
        mask,objects=module.refine_with_raw_local(images,group,proposal,grid,support,profile,[2.,4.,6.])
        self.assertEqual(len(objects),1)
        self.assertLess(np.linalg.norm(objects[0]["center_mm"]),.5)
        self.assertLessEqual(np.linalg.norm(np.asarray(objects[0]["center_mm"])-np.asarray(proposal[0]["center_mm"])),2.)
        group["defects"]=[{**sphere,"center_mm":[99.,99.,99.]}]
        repeated,_=module.refine_with_raw_local(images,group,proposal,grid,support,profile,[2.,4.,6.])
        np.testing.assert_array_equal(mask,repeated)
        empty,objects=module.refine_with_raw_local(np.zeros_like(images),group,proposal,grid,support,profile,[2.,4.,6.])
        self.assertFalse(empty.any());self.assertEqual(objects,[])


if __name__=="__main__":unittest.main()
