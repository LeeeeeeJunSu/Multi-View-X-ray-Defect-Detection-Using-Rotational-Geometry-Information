"""Continuous masks retain analytic GT and physical fractional ROI geometry."""
from pathlib import Path
import copy
import sys
import tempfile
import unittest
from unittest import mock
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.continuous_masks import (analytic_ellipsoids_on_grid,analytic_roi_targets,
    roi_mask_grid,roi_world_boxes,project_roi_instances,REPRESENTATION)
from multiview_rcnn.geometry import Grid,targets_on_grid,ellipsoid,detector_rays,ray_box
from multiview_rcnn.model import MultiViewRCNN
from multiview_rcnn.dataset import load_groups,group_tensors,read_json
from multiview_rcnn import pipeline
from test_multiview_dataset import create_fixture


class ContinuousMaskTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def model(self,enabled=True):
        return MultiViewRCNN(method=4,backbone='tiny',pretrained=False,feature_channels=4,
            proposals=2,score_threshold=0.,anchor_sizes=(2,),mask_roi_align=enabled,
            box_roi_align=enabled)

    def test_fractional_unresolved_sphere_has_unaliased_analytic_roi_target(self):
        grid=Grid((8,8,8),np.ones(3),np.full(3,.5))
        defect={'shape':'sphere','center_mm':[2.9,2.9,2.9],'diameter_mm':.6}
        boxes,dense,_=targets_on_grid([defect],grid)
        self.assertEqual(int(dense.sum()),0)
        centers,inverses=analytic_ellipsoids_on_grid([defect],grid)
        target=analytic_roi_targets(torch.from_numpy(boxes),torch.from_numpy(centers),torch.from_numpy(inverses),8)
        self.assertGreater(int(target.sum()),0)
        shifted=copy.deepcopy(defect);shifted['center_mm']=[3.1,3.1,3.1]
        moved=targets_on_grid([shifted],grid)[0]
        c2,q2=analytic_ellipsoids_on_grid([shifted],grid)
        translated=analytic_roi_targets(torch.from_numpy(moved),torch.from_numpy(c2),torch.from_numpy(q2),8)
        torch.testing.assert_close(target,translated,rtol=0,atol=0)

    def test_rotated_ellipsoid_target_is_original_world_quadric_at_roi_centers(self):
        grid=Grid((15,12,13),np.array([.4,.6,.8]),np.array([-2.3,-3.1,-4.5]))
        defect={'shape':'ellipsoid','center_mm':[.23,-.4,.8],
                'axis_diameters_mm':[1.2,2.5,3.8],'rotation_deg':[12,23,40]}
        boxes=targets_on_grid([defect],grid)[0]
        centers,inverses=analytic_ellipsoids_on_grid([defect],grid)
        actual=analytic_roi_targets(torch.tensor(boxes,dtype=torch.float64),
            torch.tensor(centers,dtype=torch.float64),torch.tensor(inverses,dtype=torch.float64),8).numpy()
        local=roi_mask_grid(boxes[0],grid,(8,8,8));points=local.points()
        center,inverse,_=ellipsoid(defect);delta=points-center
        expected=np.einsum('...i,ij,...j->...',delta,inverse,delta)<=1
        np.testing.assert_array_equal(actual[0],expected)

    def test_training_supervises_analytic_object_with_empty_coarse_mask(self):
        model=self.model().train();grid=Grid((8,8,8),np.ones(3),np.full(3,.5))
        defect={'shape':'sphere','center_mm':[2.9]*3,'diameter_mm':.6}
        boxes,dense,_=targets_on_grid([defect],grid);centers,inverses=analytic_ellipsoids_on_grid([defect],grid)
        features=torch.randn(1,4,8,8,8,requires_grad=True)
        targets={'boxes':torch.from_numpy(boxes),'masks':torch.from_numpy(dense),
            'mask_ellipsoid_centers':torch.from_numpy(centers),'mask_ellipsoid_inverses':torch.from_numpy(inverses)}
        losses=model._roi_losses(features,torch.empty(0,6),targets)
        self.assertGreater(float(losses['loss_mask'].detach()),0.)
        losses['loss_mask'].backward()
        self.assertTrue(any(parameter.grad is not None and parameter.grad.abs().sum()>0 for parameter in model.mask_head.parameters()))

    def test_mask_feature_sampling_changes_with_subvoxel_box_shift(self):
        model=self.model();features=torch.arange(8**3,dtype=torch.float32).reshape(1,1,8,8,8).repeat(1,4,1,1,1)
        boxes=torch.tensor([[1.1,1.2,1.3,3.1,3.2,3.3],[1.19,1.29,1.39,3.19,3.29,3.39]])
        integer=model._roi_pool(features,boxes,8)
        aligned=model._roi_align(features,boxes,8)
        torch.testing.assert_close(integer[0],integer[1],rtol=0,atol=0)
        self.assertGreater(float((aligned[0]-aligned[1]).abs().max()),1.)
        with mock.patch.object(model,'_roi_align',wraps=model._roi_align) as sampler:
            model._mask_logits(features,boxes)
        sampler.assert_called_once()

    def test_local_grid_cells_exactly_span_fractional_world_box(self):
        grid=Grid((10,12,14),np.array([.3,.5,.7]),np.array([-1.,2.,4.]))
        box=np.array([1.13,2.28,3.41,5.92,7.31,9.84])
        local=roi_mask_grid(box,grid,(6,7,8));world=roi_world_boxes([box],grid)[0]
        np.testing.assert_allclose(local.origin-local.spacing/2,world[:3],rtol=0,atol=1e-14)
        np.testing.assert_allclose(local.origin-local.spacing/2+np.array(local.size)*local.spacing,world[3:],rtol=0,atol=1e-14)
        np.testing.assert_allclose(local.points()[0,0,0],world[:3]+local.spacing/2)
        self.assertEqual(local.size,(8,7,6))

    def test_sparse_local_projection_equals_full_ray_union_of_occupied_cells(self):
        grid=Grid((12,12,12),np.array([.4,.5,.6]),np.array([-2.2,-2.75,-3.3]))
        boxes=np.array([[2.13,3.21,4.12,7.92,8.31,9.41]])
        probabilities=np.zeros((1,4,5,6),np.float32);probabilities[0,1:3,1:4,1:5]=.9
        local=roi_mask_grid(boxes[0],grid,probabilities[0].shape)
        camera={'axis':'z','size':(55,47),'pitch':[.25,.25],'sod':30.,'entrance_sdd':70.}
        for angle in (0.,20.,89.,175.):
            view={'gantry_angle_deg':angle,'scan_z_mm':.3}
            source,rays=detector_rays(camera,view);expected=np.zeros((47,55),bool)
            for z,y,x in np.argwhere(probabilities[0]>=.5):
                low=local.origin-local.spacing/2+np.array([x,y,z])*local.spacing
                expected|=ray_box(source,rays,low,low+local.spacing)[2]
            actual=project_roi_instances(boxes,probabilities,grid,camera,view,.5)[0]
            np.testing.assert_array_equal(actual,expected)
            cached=project_roi_instances(boxes,probabilities,grid,camera,view,.5,rays_pair=(source,rays))[0]
            np.testing.assert_array_equal(cached,expected)

    def test_inference_requires_no_gt_and_returns_local_and_dense_masks(self):
        model=self.model().eval();images=torch.rand(2,3,16,16)
        samples=torch.zeros(2,8,8,8,2);valid=torch.ones(2,8,8,8)
        with mock.patch('multiview_rcnn.continuous_masks.analytic_roi_targets',side_effect=AssertionError('GT at inference')):
            with torch.no_grad():output=model(images,samples,valid)
        self.assertEqual(output['roi_masks'].shape,(len(output['boxes']),8,8,8))
        self.assertEqual(output['masks'].shape,(len(output['boxes']),8,8,8))
        torch.testing.assert_close(output['roi_boxes'],output['boxes'])

    def test_legacy_config_state_and_prediction_contract_remain_unchanged(self):
        legacy=self.model(False);self.assertNotIn('mask_roi_align',legacy.get_config())
        upgraded=self.model(True)
        upgraded.load_state_dict(legacy.state_dict(),strict=True)
        restored=MultiViewRCNN(**upgraded.get_config());restored.load_state_dict(upgraded.state_dict(),strict=True)
        self.assertTrue(restored.mask_roi_align)
        self.assertEqual(set(legacy.state_dict()),set(upgraded.state_dict()))
        with self.assertRaises(ValueError):MultiViewRCNN(method=3,mask_roi_align=True)

    def test_dataset_targets_pipeline_artifact_and_warm_start_metadata(self):
        with tempfile.TemporaryDirectory() as directory:
            config=create_fixture(Path(directory)/'fixture')
            settings,groups=load_groups(config);settings['model'].update(mask_roi_align=True,box_roi_align=True)
            group=next(group for group in groups if group['defects'])
            _,_,_,targets,_=group_tensors(group,settings,torch.device('cpu'))
            self.assertEqual(targets['mask_ellipsoid_centers'].shape,(len(targets['boxes']),3))
            destination=Path(directory)/'inference'
            result,_=pipeline.infer_group(self.model().eval(),group,settings,destination,torch.device('cpu'))
            self.assertEqual(result['projection_policy'],REPRESENTATION)
            instances=read_json(destination/'instances.json')
            for instance in instances['instances']:
                self.assertTrue(Path(instance['roi_mask_probability']).exists())
                self.assertEqual(instance['roi_mask_grid']['size'],[8,8,8])
                self.assertEqual(instance['mask_representation'],REPRESENTATION)

    def test_continuous_profile_warm_start_and_exact_resume_contract(self):
        with tempfile.TemporaryDirectory() as directory:
            config=create_fixture(Path(directory)/'fixture')
            settings,groups=load_groups(config)
            splits=pipeline.split_volumes(groups,settings['training'])
            source=self.model(False)
            source_path=Path(directory)/'source.pt'
            # Same source/protocol contract, structurally identical old mask head.
            torch.save({'schema':pipeline.SCHEMA,'method':4,'model_config':source.get_config(),
                'state_dict':source.state_dict(),'input_contract':pipeline._input_contract(settings),
                'source_data_generation_directory':settings['source_data_generation_directory'],
                'splits':splits,'best_epoch':3,'validation_loss':1.},source_path)
            settings['model']=source.get_config();settings['model'].pop('method')
            settings['model'].update(mask_roi_align=True,box_roi_align=True,
                                     raw_signal_features=True,instance_balanced_rpn=True)
            settings['training'].update(initial_checkpoint=str(source_path),epochs=1)
            destination=Path(directory)/'warm';destination.mkdir()
            path,_=pipeline.train(groups,settings,4,destination,splits,torch.device('cpu'))
            saved=torch.load(path,weights_only=True)
            self.assertTrue(saved['initialization']['allowed_model_changes']['mask_roi_align']['to'])
            self.assertEqual(len(saved['initialization']['allowed_added_parameters']),2)
            self.assertTrue(saved['model_config']['mask_roi_align'])
            recovered=copy.deepcopy(settings);recovered['training'].pop('initial_checkpoint')
            recovered['training'].update(resume_checkpoint=str(destination/'training/resume.pt'),epochs=2)
            target=Path(directory)/'resume';target.mkdir()
            pipeline.train(groups,recovered,4,target,splits,torch.device('cpu'))
            resumed=torch.load(target/'training/resume.pt',weights_only=True)
            self.assertEqual(resumed['completed_epoch'],2)
            self.assertTrue(resumed['best_checkpoint']['model_config']['mask_roi_align'])


if __name__=='__main__':unittest.main()
