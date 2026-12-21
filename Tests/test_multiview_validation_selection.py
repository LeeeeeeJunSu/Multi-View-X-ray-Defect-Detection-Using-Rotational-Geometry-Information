"""Cached validation selection retains true metric and frozen score events."""
import importlib.util
from pathlib import Path
import unittest
import tempfile
import numpy as np

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('develop_validation',ROOT/'Tools/develop-rcnn-validation.py')
validation=importlib.util.module_from_spec(spec)
spec.loader.exec_module(validation)


class ValidationSelectionTests(unittest.TestCase):
    def test_score_filter_changes_predictions_without_changing_truth_or_iou(self):
        truth=np.zeros((12,12),bool);truth[2:8,2:8]=True
        false=np.zeros_like(truth);false[9:11,9:11]=True
        record=validation.iou_record([truth],[truth,false],[.9,.4])
        original=record['iou'].copy()
        clean=validation.evaluate_iou_records([record],.5)
        broad=validation.evaluate_iou_records([record],.1)
        self.assertEqual((clean['tp'],clean['fp'],clean['fn']),(1,0,0))
        self.assertEqual((broad['tp'],broad['fp'],broad['fn']),(1,1,0))
        np.testing.assert_array_equal(record['iou'],original)

    def test_duplicate_predictions_match_truth_only_once(self):
        mask=np.ones((4,4),bool)
        record=validation.iou_record([mask],[mask,mask],[.8,.9])
        result=validation.evaluate_iou_records([record],.5)
        self.assertEqual((result['tp'],result['fp'],result['fn']),(1,1,0))

    def test_invisible_prediction_keeps_its_score_index_but_does_not_count(self):
        mask=np.ones((4,4),bool);empty=np.zeros_like(mask)
        record=validation.iou_record([mask],[empty,mask],[1.,.6])
        self.assertEqual(validation.evaluate_iou_records([record],.5)['tp'],1)
        high=validation.evaluate_iou_records([record],.8)
        self.assertEqual((high['predicted_instances'],high['fn']),(0,1))

    def test_bbox_diagnostic_does_not_replace_strict_contour_metric(self):
        yy,xx=np.mgrid[:11,:11]
        circle=(xx-5)**2+(yy-5)**2<=9
        rectangle=np.zeros_like(circle);rectangle[2:9,2:9]=True
        record=validation.iou_record([circle],[rectangle],[.9])
        strict=validation.evaluate_iou_records([record],.5)
        bbox=validation.evaluate_iou_records([record],.5,'bbox_matches_at_0_5')
        self.assertEqual(strict['tp'],0)
        self.assertEqual(bbox['tp'],1)

    def test_empty_normal_is_presence_true_negative(self):
        result=validation.evaluate_iou_records([validation.iou_record([],[],[])],.5)
        self.assertEqual(result['presence_tn'],1)
        self.assertIsNone(result['precision'])

    def test_nd_box_iou_handles_edge_coordinates_and_empty_axes(self):
        truth=np.array([[0,0,0,2,2,2]],float)
        predicted=np.array([[0,0,0,2,2,2],[2,2,2,4,4,4]],float)
        np.testing.assert_allclose(validation.box_iou_nd(truth,predicted),[[1,0]])
        self.assertEqual(validation.box_iou_nd(np.empty((0,6)),predicted).shape,(0,2))

    def test_roi_projection_is_pixel_identical_to_full_detector_ray_cast(self):
        from multiview_rcnn.geometry import Grid,project_instances,detector_rays
        rng=np.random.default_rng(101)
        grid=Grid((17,19,15),np.array([.4,.35,.5]),np.array([-3.2,-3.15,-3.5]))
        low=rng.uniform(0,9,(12,3));high=np.minimum(low+rng.uniform(.6,7,(12,3)),grid.size)
        boxes=np.concatenate((low,high),axis=1)
        masks=rng.random((len(boxes),*grid.size[::-1]),dtype=np.float32)
        for axis in ('x','z'):
            camera={'axis':axis,'size':(76,61),'pitch':[.3,.35],'sod':30.,'entrance_sdd':70.}
            for angle in (0.,20.,89.,173.,280.):
                view={'gantry_angle_deg':angle,'scan_z_mm':1.3 if axis=='z' else 0.}
                for cutoff in (.3,.5,.7):
                    expected=project_instances(boxes,masks,grid,camera,view,cutoff)
                    actual=validation.project_instances_roi(boxes,masks,grid,camera,view,cutoff)
                    binary=masks>=cutoff
                    cached=validation.project_instances_roi(boxes,binary,grid,camera,view,cutoff,
                        rays_pair=detector_rays(camera,view),mask_active=binary.reshape(len(boxes),-1).any(-1))
                    np.testing.assert_array_equal(actual,expected)
                    np.testing.assert_array_equal(cached,expected)
                np.testing.assert_array_equal(validation.project_instances_roi(boxes,None,grid,camera,view),
                                              project_instances(boxes,None,grid,camera,view))

    def test_roi_projection_fallback_at_source_and_partial_field_of_view(self):
        from multiview_rcnn.geometry import Grid,project_instances
        grid=Grid((12,12,12),np.ones(3),np.array([-5.5,-12.,-5.5]))
        boxes=np.array([[0,0,0,12,12,12],[9,8,2,12,12,9]],np.float32)
        masks=np.ones((2,12,12,12),np.float32)
        camera={'axis':'z','size':(29,23),'pitch':[.25,.25],'sod':10.,'entrance_sdd':25.}
        for angle in (0.,30.,90.):
            view={'gantry_angle_deg':angle,'scan_z_mm':0.}
            for probabilities in (None,masks):
                np.testing.assert_array_equal(validation.project_instances_roi(boxes,probabilities,grid,camera,view),
                                              project_instances(boxes,probabilities,grid,camera,view))

    def test_cropped_intersection_matches_full_array_iou(self):
        rng=np.random.default_rng(20)
        truth=rng.random((5,31,39))>.8;predictions=rng.random((9,31,39))>.7
        truth[1]=False;predictions[3]=False
        expected=np.array([[np.count_nonzero(left&right)/np.count_nonzero(left|right)
                            if np.any(left|right) else 0. for right in predictions]
                           for left in truth if left.any()])
        record=validation.iou_record(truth,predictions,np.arange(9)/9)
        np.testing.assert_array_equal(record['iou'],expected)

    def test_mask_crop_cache_roundtrip_and_identity_guard(self):
        from multiview_rcnn.model import MultiViewRCNN
        boxes=np.array([[1.2,2.3,1.1,5.2,7.4,4.9],[3,1,2,8,6,7]],np.float32)
        masks=np.zeros((2,9,10,11),np.float32)
        for index,box in enumerate(boxes):
            x0,y0,z0,x1,y1,z1=MultiViewRCNN._bounds(__import__('torch').as_tensor(box),tuple(masks.shape[-3:]))
            masks[index,z0:z1,y0:y1,x0:x1]=.1234567+index*.1
        scores=np.array([.8,.9],np.float32)
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'predictions.npz'
            validation.save_prediction_cache(path,boxes,scores,masks,MultiViewRCNN,'checkpoint','input')
            actual=validation.load_prediction_cache(path,'checkpoint','input')
            for first,second in zip(actual,(boxes,scores,masks)):np.testing.assert_array_equal(first,second)
            with self.assertRaisesRegex(ValueError,'differs'):
                validation.load_prediction_cache(path,'different','input')

    def test_size_buckets_preserve_original_greedy_match_and_score_filter(self):
        first=np.zeros((15,15),bool);first[1:5,1:5]=True
        second=np.zeros_like(first);second[8:14,8:14]=True
        record=validation.iou_record([first,second],[first,second],[.9,.4])
        record.update(volume_id='validation',photons=100,view_index=0)
        group={'volume_id':'validation','photons':100,'defects':[
            {'shape':'sphere','diameter_mm':2},{'shape':'sphere','diameter_mm':6}]}
        result=validation.size_bucket_diagnostics([record],[group],.5)['buckets']
        for metric in result.values():
            self.assertEqual((metric['2']['tp'],metric['2']['fn']),(1,0))
            self.assertEqual((metric['6']['tp'],metric['6']['fn']),(0,1))

    def test_continuous_roi_cache_preserves_probability_bins_and_world_boxes(self):
        from multiview_rcnn.model import MultiViewRCNN
        boxes=np.array([[1,2,3,4,6,7]],np.float32);scores=np.array([.8],np.float32)
        dense=np.zeros((1,8,8,8),np.float32);local=np.full((1,8,8,8),.1234567,np.float32)
        world=np.array([[-1.,2.,3.,4.,5.,6.]])
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'local.npz'
            validation.save_prediction_cache(path,boxes,scores,dense,MultiViewRCNN,'cp','input',roi_masks=local,world_boxes=world)
            actual=validation.load_prediction_cache(path,'cp','input',include_roi=True)
            np.testing.assert_array_equal(actual[3],local)
            with np.load(path,allow_pickle=False) as saved:
                np.testing.assert_array_equal(saved['roi_world_boxes'],world)

    def test_physical_center_uses_original_rotated_ellipsoid_not_maximum_radius(self):
        from multiview_rcnn.geometry import Grid
        group={'volume_id':'val','photons':100,'feature_grid':Grid((12,12,12),np.ones(3),np.full(3,.5)),
               'defects':[{'shape':'ellipsoid','center_mm':[5,5,5],
                           'axis_diameters_mm':[6,2,2],'rotation_deg':[0,0,90]}]}
        centers=np.array([[7.,5.,5.],[5.,7.,5.]])
        boxes=np.concatenate((centers-.25,centers+.25),axis=1)
        record=validation.physical_center_record(group,boxes,[.9,.8])
        self.assertGreater(record['normalized_ellipsoid_radius'][0,0],1.)
        self.assertLess(record['normalized_ellipsoid_radius'][0,1],1.)
        result=validation.physical_center_diagnostics([record],.5)['metrics']
        self.assertEqual((result['tp'],result['fp'],result['fn']),(1,1,0))

    def test_physical_center_precision_counts_duplicates_and_normal_false_positives(self):
        from multiview_rcnn.geometry import Grid
        grid=Grid((12,12,12),np.ones(3),np.full(3,.5))
        group={'volume_id':'val','photons':100,'feature_grid':grid,'defects':[
            {'shape':'sphere','center_mm':[3,3,3],'diameter_mm':2},
            {'shape':'sphere','center_mm':[8,8,8],'diameter_mm':4}]}
        boxes=np.array([[2.5,2.5,2.5,3.5,3.5,3.5]]*2)
        normal={**group,'volume_id':'normal','defects':[]}
        records=[validation.physical_center_record(group,boxes,[.9,.9]),
                 validation.physical_center_record(normal,boxes[:1],[.9])]
        result=validation.physical_center_diagnostics(records,.5)
        self.assertEqual((result['metrics']['tp'],result['metrics']['fp'],result['metrics']['fn']),(1,2,1))
        self.assertAlmostEqual(result['metrics']['f1'],.4)
        self.assertEqual(result['size_buckets']['2']['recall'],1.)
        self.assertEqual(result['size_buckets']['4']['recall'],0.)


if __name__=='__main__':unittest.main()
