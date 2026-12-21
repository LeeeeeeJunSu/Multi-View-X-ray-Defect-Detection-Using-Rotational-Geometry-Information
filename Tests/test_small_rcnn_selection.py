"""Additive small-head validation preserves original GT, base boxes and all FP."""
from pathlib import Path
import sys
import unittest
import numpy as np

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'Implement'))
from multiview_rcnn_small.evaluation_small import (prepare_validation_records,evaluate_thresholds,calibrate_small_path)


def box(center,diameter=2.):
    center=np.asarray(center,dtype=float);return np.concatenate((center-diameter/2,center+diameter/2))


def record(identifier,truth=(),base=(),small=(),scores=(),scales=None):
    centers=np.asarray([value[0] for value in truth],dtype=float).reshape(-1,3)
    sizes=np.asarray([value[1] for value in truth],dtype=float)
    result={'volume_id':identifier,'partition':'validation','truth_centers_mm':centers,
        'truth_inverses_mm':np.asarray([np.eye(3)*4/size**2 for size in sizes]).reshape(-1,3,3),
        'truth_boxes_mm':np.asarray([box(center,size) for center,size in truth]).reshape(-1,6),
        'truth_sizes_mm':sizes,'base_boxes_mm':np.asarray(base).reshape(-1,6),
        'small_boxes_mm':np.asarray(small).reshape(-1,6),'small_scores':np.asarray(scores)}
    if scales is not None:result['small_scales']=scales
    return result


class SmallSelectionTests(unittest.TestCase):
    def test_calibration_requires_small_recall_precision_and_normal_volume_ba(self):
        rows=[record('defect',[([5,5,5],2)],small=[box([5,5,5])],scores=[.9]),
              record('normal',small=[box([9,9,9])],scores=[.7])]
        report=calibrate_small_path(rows,['defect','normal'],threshold_grid=[.1,.8,.99])
        self.assertTrue(report['accepted']);self.assertEqual(report['selected']['thresholds'],{'2mm':.8})
        metric=report['selected']['metrics'];self.assertEqual(metric['physical_center']['fp'],0)
        self.assertEqual((metric['recall_2mm'],metric['physical_center']['precision'],metric['volume_balanced_accuracy']),(1.,1.,1.))
        broad=next(row for row in report['candidates'] if row['thresholds']['2mm']==.1)['metrics']
        self.assertEqual(broad['false_positive_instances_on_normal_volumes'],1)
        self.assertEqual(broad['physical_center']['precision'],.5)
        # Exported base records initially have empty small arrays; callers can
        # append one-scale boxes/scores without supplying redundant scale tags.
        rows[0]['small_scales']=[];rows[1]['small_scales']=[]
        again=calibrate_small_path(rows,['defect','normal'],threshold_grid=[.8])
        self.assertTrue(again['accepted'])

    def test_base_path_is_never_recalibrated_and_containment_rejects_duplicates(self):
        rows=[record('defect',[([3,3,3],6),([10,10,10],2)],base=[box([3,3,3],6)],
                     small=[box([3.1,3,3]),box([10,10,10])],scores=[.99,.9]),record('normal')]
        prepared=prepare_validation_records(rows,['defect','normal'])
        selected=evaluate_thresholds(prepared,{'2mm':.8});disabled=evaluate_thresholds(prepared,{'2mm':1.})
        self.assertEqual(selected['small_candidates_rejected_inside_base_boxes'],1)
        self.assertEqual((selected['physical_center']['tp'],selected['physical_center']['fp']),(2,0))
        self.assertEqual(disabled['physical_center']['tp'],1)
        self.assertEqual(disabled['size_buckets']['6']['recall'],1.)

    def test_one_to_one_matching_penalizes_duplicate_small_predictions(self):
        rows=[record('defect',[([5,5,5],2)],small=[box([5,5,5]),box([5.1,5,5])],scores=[.9,.9]),record('normal')]
        prepared=prepare_validation_records(rows,['defect','normal'])
        metric=evaluate_thresholds(prepared,{'2mm':.8})['physical_center']
        self.assertEqual((metric['tp'],metric['fp'],metric['fn']),(1,1,0))

    def test_original_anisotropic_quadric_rejects_maximum_radius_shortcut(self):
        defect=record('defect',[([5,5,5],6)],small=[box([7,5,5]),box([5,7,5])],scores=[.9,.9])
        defect['truth_inverses_mm']=np.array([np.diag([1.,1/9,1.])])
        defect['truth_boxes_mm']=np.array([[4,2,4,6,8,6]],dtype=float)
        metric=evaluate_thresholds(prepare_validation_records([defect],['defect']),{'2mm':.5})
        self.assertEqual((metric['physical_center']['tp'],metric['physical_center']['fp']),(1,1))

    def test_per_scale_grid_can_reject_noisy_scale_without_discarding_true_scale(self):
        rows=[record('defect',[([5,5,5],2)],small=[box([5,5,5])],scores=[.6],scales=['fine']),
              record('normal',small=[box([8,8,8])],scores=[.9],scales=['coarse'])]
        report=calibrate_small_path(rows,['defect','normal'],threshold_grid={'fine':[.5,.7],'coarse':[.5,1.]})
        self.assertTrue(report['accepted'])
        self.assertEqual(report['selected']['thresholds'],{'coarse':1.,'fine':.5})

    def test_no_feasible_candidate_is_explicitly_rejected_not_frozen(self):
        rows=[record('defect',[([5,5,5],2)]),record('normal')]
        report=calibrate_small_path(rows,['defect','normal'],threshold_grid=[.5])
        self.assertFalse(report['accepted']);self.assertIsNone(report['selected'])
        self.assertEqual(report['diagnostic_best']['metrics']['recall_2mm'],0.)

    def test_scope_guards_reject_test_train_partial_and_duplicate_records(self):
        first=record('defect',[([5,5,5],2)])
        with self.assertRaisesRegex(ValueError,'exact full'):prepare_validation_records([first],['defect','normal'])
        with self.assertRaisesRegex(ValueError,'forbidden'):prepare_validation_records([first],['defect'],['defect'])
        for partition in ('train','test'):
            with self.assertRaisesRegex(ValueError,'validation records only'):
                prepare_validation_records([{**first,'partition':partition}],['defect'])
        with self.assertRaisesRegex(ValueError,'Duplicate'):prepare_validation_records([first,first],['defect'])

    def test_cached_native_metrics_keep_original_thresholds_and_prediction_indices(self):
        defect=record('defect',[([5,5,5],2)],small=[box([9,9,9]),box([5,5,5])],scores=[.95,.9])
        defect['views']=[{'prediction_visible':[False,True],'truth_sizes_mm':[2],
                          'contour_iou':np.array([[0.,.69]]),'bbox_iou':np.array([[0.,.8]])}]
        original=defect['views'][0]['contour_iou'].copy();truth=defect['truth_centers_mm'].copy()
        prepared=prepare_validation_records([defect],['defect']);metrics=evaluate_thresholds(prepared,{'2mm':.8})
        self.assertEqual((metrics['native_contour_iou07']['tp'],metrics['native_contour_iou07']['fp']),(0,1))
        self.assertEqual((metrics['native_bbox_iou05']['tp'],metrics['native_bbox_iou05']['fp']),(1,0))
        self.assertEqual(metrics['physical_center']['fp'],1)
        np.testing.assert_array_equal(defect['views'][0]['contour_iou'],original)
        np.testing.assert_array_equal(defect['truth_centers_mm'],truth)


if __name__=='__main__':unittest.main()
