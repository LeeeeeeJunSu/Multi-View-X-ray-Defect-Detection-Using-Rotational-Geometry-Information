"""Prediction-only geometric refinement on synthetic detector probabilities."""
import importlib.util
import copy
from pathlib import Path
import unittest

import numpy as np
from scipy import ndimage

ROOT=Path(__file__).resolve().parents[1]
SPEC=importlib.util.spec_from_file_location("method2_localization",ROOT/"Tools/develop-method2-localization.py")
STUDY=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(STUDY)
from multiview_rcnn.geometry import Grid,projected_truth


class SphereRefinementTests(unittest.TestCase):
    def record(self,center,diameter):
        camera=dict(axis="z",size=[256,256],pitch=[.4,.4],sod=1000.,entrance_sdd=1194.625)
        views=[dict(gantry_angle_deg=angle,scan_z_mm=0.,view_index=index) for index,angle in enumerate(range(0,360,20))]
        sphere=dict(shape="sphere",center_mm=center,diameter_mm=diameter)
        masks=np.asarray([projected_truth([sphere],camera,view)[0] for view in views],dtype=np.float32)
        probabilities=np.asarray([ndimage.gaussian_filter(mask,.45) for mask in masks])
        # No defects/GT field is present: the fitter cannot inspect a target.
        return dict(group=dict(camera=camera,views=views),probabilities=probabilities)

    def test_native_soft_maps_recover_fractional_center_and_train_prior_diameter(self):
        center=np.asarray([.28,-.36,.15])
        record=self.record(center.tolist(),4.)
        seed=dict(center_mm=(center+[.5,.25,-.5]).tolist())
        fitted=STUDY.fit_sphere(record,seed,[2.,4.,6.],True)
        self.assertEqual(fitted["diameter_mm"],4.)
        self.assertLess(np.linalg.norm(np.asarray(fitted["center_mm"])-center),.16)
        self.assertGreater(fitted["fit_soft_dice"],.9)

    def test_discrete_small_sphere_prior_is_preserved(self):
        record=self.record([1.1,2.2,-.4],2.)
        fitted=STUDY.fit_sphere(record,dict(center_mm=[1.1,2.2,-.4]),[2.,4.,6.],False)
        self.assertEqual(fitted["diameter_mm"],2.)
        self.assertGreater(fitted["fit_soft_dice"],.8)

    def test_seed_extraction_preserves_world_origin_pitch_and_coverage(self):
        grid=Grid((5,5,5),(.5,.75,1.),(-2.,3.,7.))
        score=np.zeros((5,5,5),np.float32);coverage=np.full_like(score,18)
        score[1,2,3]=1.;score[4,4,4]=1.;coverage[4,4,4]=17
        seeds=STUDY.sphere_seeds(score,coverage,grid,.7,18)
        self.assertEqual(len(seeds),1)
        np.testing.assert_allclose(seeds[0]["center_mm"],[-.5,4.5,8.])

    def test_distance_peak_split_separates_touching_spheres_without_gt(self):
        grid=Grid((25,17,17),(.25,.25,.25),(-3.,-2.,-2.))
        points=grid.points()
        mask=(np.linalg.norm(points-[-1.,0,0],axis=-1)<=1.1)|(np.linalg.norm(points-[1.,0,0],axis=-1)<=1.1)
        score=mask.astype(np.float32);coverage=np.full_like(score,18)
        unsplit=STUDY.sphere_seeds(score,coverage,grid,.7,18,False)
        split=STUDY.sphere_seeds(score,coverage,grid,.7,18,True)
        self.assertEqual(len(unsplit),1)
        self.assertEqual(len(split),2)
        self.assertGreater(np.linalg.norm(np.asarray(split[0]["center_mm"])-split[1]["center_mm"]),1.5)

    def test_prediction_only_compaction_preserves_every_cell_projection(self):
        grid=Grid((20,15,17),(.37,.51,.61),(-3.1,1.2,-4.7))
        mask=np.zeros(grid.size[::-1],bool)
        mask[4:7,5:8,8:11]=True;mask[8,8,12]=True
        local,local_grid=STUDY.compact_prediction(mask,grid)
        camera=dict(axis="z",size=[31,29],pitch=[.5,.5],sod=60.,entrance_sdd=90.)
        for angle in (0,19,90,147):
            view=dict(gantry_angle_deg=angle,scan_z_mm=2.)
            np.testing.assert_array_equal(STUDY.project_sparse_mask(mask,grid,camera,view),
                                          STUDY.project_sparse_mask(local,local_grid,camera,view))

    def test_raw_ancillary_cannot_detect_without_seg_proposals_and_keeps_all_gt_denominator(self):
        record=self.record([0.,0.,0.],2.)
        group=record["group"]
        group.update(volume_id="synthetic_validation",photons=100,
                     defects=[dict(id="inside",shape="sphere",center_mm=[0.,0.,0.],diameter_mm=2.),
                              dict(id="outside",shape="sphere",center_mm=[1000.,0.,0.],diameter_mm=2.)])
        record["truth_views"]=[projected_truth(group["defects"],group["camera"],view) for view in group["views"]]
        # Strong raw signal alone must not create a proposal.
        record["_raw_native_z"]=np.full((18,1,256,256),5.,np.float32)
        grid=Grid((9,9,9),(1.,1.,1.),(-4.,-4.,-4.))
        score=np.zeros((9,9,9),np.float32);coverage=np.full_like(score,18)
        result=STUDY.raw_ancillary_candidate([record],{"synthetic_validation":(score,coverage,grid)},
            [2.,4.,6.],.2,{"raw_peak_fraction":.5},None,.785,False)
        self.assertEqual(result["strict_contour_iou07"]["predicted_instances"],0)
        self.assertEqual(result["physical_defects"],2)
        self.assertEqual(result["physical_defect_hits"],0)
        self.assertEqual(result["physical_hits_by_nominal_diameter_mm"]["2.0"]["truth"],2)

    def test_train_nonoverlap_nms_removes_large_object_edge_duplicates(self):
        objects=[dict(center_mm=[0,0,0],diameter_mm=6.,raw_peak_mean_z=3.),
                 dict(center_mm=[2.5,0,0],diameter_mm=2.,raw_peak_mean_z=1.3),
                 dict(center_mm=[4.5,0,0],diameter_mm=2.,raw_peak_mean_z=1.2),
                 dict(center_mm=[0,6.,0],diameter_mm=6.,raw_peak_mean_z=2.8)]
        retained=STUDY.nonoverlap_spheres(objects)
        self.assertEqual(len(retained),3)
        self.assertNotIn(objects[1],retained)
        self.assertIn(objects[2],retained)
        self.assertIn(objects[3],retained) # Tangent spheres remain distinct.

    def test_nonempty_raw_refinement_is_reproducible_and_invariant_to_gt_mutation(self):
        record=self.record([0.,0.,0.],4.)
        record["_raw_native_z"]=5*record["probabilities"][:,None]
        group=record["group"]
        group.update(volume_id="synthetic_validation",photons=100,
                     defects=[dict(id="original",shape="sphere",center_mm=[0.,0.,0.],diameter_mm=4.)])
        record["truth_views"]=[projected_truth(group["defects"],group["camera"],view) for view in group["views"]]
        grid=Grid((17,17,17),(.5,.5,.5),(-4.,-4.,-4.))
        score=np.zeros((17,17,17),np.float32);score[8,8,8]=1.
        coverage=np.full_like(score,18)
        profile=dict(local_radius_mm=5.,maximum_center_shift_mm=2.,raw_sigma_mm=.335,
                     minimum_peak_mean_z=1.08,normal_mean_z_q999=.63,raw_peak_fraction=.5,raw_center="centroid")
        first=STUDY.raw_ancillary_candidate([record],{"synthetic_validation":(score,coverage,grid)},
                                           [2.,4.,6.],.5,profile,None,.785,False)
        changed=copy.deepcopy(record)
        changed["group"]["defects"]=[dict(id="mutated",shape="sphere",center_mm=[20.,20.,20.],diameter_mm=2.)]
        changed["truth_views"]=[projected_truth(changed["group"]["defects"],group["camera"],view) for view in group["views"]]
        changed.pop("_assessment_nominal_grids",None);changed.pop("_assessment_nominal_instances",None)
        second=STUDY.raw_ancillary_candidate([changed],{"synthetic_validation":(score,coverage,grid)},
                                            [2.,4.,6.],.5,profile,None,.785,False)
        self.assertTrue(first["predicted_fitted_spheres"]["synthetic_validation"])
        self.assertEqual(first["predicted_fitted_spheres"],second["predicted_fitted_spheres"])

    def test_primary_selection_cannot_be_replaced_by_higher_analytic_metric(self):
        def result(policy,f1):
            return dict(candidate=dict(seed_grid_size=[160]*3,instance_policy=policy),
                        volume_presence=dict(balanced_accuracy=1.),strict_contour_iou07=dict(f1=f1),
                        native_union_pixels=dict(dice=.8))
        semantic=result("8-connected projected semantic union",.6)
        analytic=result("preserved analytic fitted spheres",.9)
        self.assertIs(STUDY.choose_primary([analytic,semantic]),semantic)


if __name__=="__main__":unittest.main()
