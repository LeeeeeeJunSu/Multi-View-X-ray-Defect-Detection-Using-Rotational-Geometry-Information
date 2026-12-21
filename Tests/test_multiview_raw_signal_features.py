"""Raw detector statistics bypass CNN stride without changing warm-start behavior."""
from pathlib import Path
import copy
import sys
import tempfile
import unittest
from unittest import mock
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.model import MultiViewRCNN
from multiview_rcnn import pipeline
from multiview_rcnn.dataset import load_groups
from test_multiview_dataset import create_fixture


class RawSignalFeatureTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def model(self,enabled):
        return MultiViewRCNN(method=3,backbone='tiny',pretrained=False,feature_channels=4,
            proposals=3,score_threshold=0.,anchor_sizes=(2,),raw_signal_features=enabled)

    def test_zero_branch_preserves_all_legacy_predictions_exactly(self):
        torch.manual_seed(31);legacy=self.model(False).eval()
        torch.manual_seed(31);upgraded=self.model(True).eval()
        for key,value in legacy.state_dict().items():torch.testing.assert_close(value,upgraded.state_dict()[key],rtol=0,atol=0)
        self.assertNotIn('raw_signal_features',legacy.get_config())
        self.assertTrue(upgraded.get_config()['raw_signal_features'])
        images=torch.rand(2,3,16,16);samples=torch.rand(2,8,8,8,2)*2-1;valid=torch.ones(2,8,8,8)
        with torch.no_grad():first=legacy(images,samples,valid);second=upgraded(images,samples,valid)
        for key in ('boxes','scores','masks','coverage'):torch.testing.assert_close(first[key],second[key],rtol=0,atol=0)

    def test_branch_uses_signed_unstrided_detector_coordinates_and_learns(self):
        from multiview_rcnn.signals import raw_view_statistics
        model=self.model(True).train();images=torch.rand(2,3,16,16)
        samples=torch.rand(2,8,8,8,2)*2-1;valid=torch.ones(2,8,8,8)
        targets={'boxes':torch.tensor([[1.,1.,1.,4.,4.,4.]]),'masks':torch.ones(1,8,8,8)}
        with mock.patch('multiview_rcnn.signals.raw_view_statistics',wraps=raw_view_statistics) as statistics:
            output=model(images,samples,valid,targets)
        actual_images,actual_grid,actual_valid=statistics.call_args.args
        torch.testing.assert_close(actual_images,12*(images[:,:1]-.5),rtol=0,atol=0)
        self.assertIs(actual_grid,samples);self.assertEqual(actual_valid.dtype,torch.bool)
        sum(output['losses'].values()).backward()
        self.assertGreater(float(model.raw_signal_projection.weight.grad.abs().sum()),0.)

    def test_warm_start_allows_only_new_projection_keys_and_records_zeros(self):
        legacy=self.model(False);upgraded=self.model(True)
        saved={'model_config':legacy.get_config(),'state_dict':legacy.state_dict()};metadata={}
        pipeline._load_initial_weights(upgraded,saved,metadata)
        self.assertEqual({row['name'] for row in metadata['allowed_added_parameters']},
                         {'raw_signal_projection.weight','raw_signal_projection.bias'})
        for key,value in legacy.state_dict().items():torch.testing.assert_close(value,upgraded.state_dict()[key],rtol=0,atol=0)
        for key in ('raw_signal_projection.weight','raw_signal_projection.bias'):
            self.assertEqual(int(torch.count_nonzero(upgraded.state_dict()[key])),0)
        corrupted=copy.deepcopy(saved);corrupted['state_dict'].pop('roi_classifier.weight')
        with self.assertRaisesRegex(ValueError,'state keys differ'):pipeline._load_initial_weights(self.model(True),corrupted,{})
        corrupted=copy.deepcopy(saved);corrupted['state_dict']['unexpected.weight']=torch.ones(1)
        with self.assertRaisesRegex(ValueError,'unexpected'):pipeline._load_initial_weights(self.model(True),corrupted,{})
        corrupted=copy.deepcopy(saved);corrupted['model_config']['raw_signal_features']=True
        with self.assertRaises(ValueError):pipeline._load_initial_weights(self.model(True),corrupted,{})

    def test_raw_profile_warm_start_and_exact_optimizer_resume(self):
        with tempfile.TemporaryDirectory() as directory:
            settings,groups=load_groups(create_fixture(Path(directory)/'fixture'))
            splits=pipeline.split_volumes(groups,settings['training']);source=self.model(False)
            source_path=Path(directory)/'source.pt'
            torch.save({'schema':pipeline.SCHEMA,'method':3,'model_config':source.get_config(),
                'state_dict':source.state_dict(),'input_contract':pipeline._input_contract(settings),
                'source_data_generation_directory':settings['source_data_generation_directory'],
                'splits':splits,'best_epoch':3,'validation_loss':1.},source_path)
            settings['model']=source.get_config();settings['model'].pop('method')
            settings['model'].update(raw_signal_features=True)
            settings['training'].update(initial_checkpoint=str(source_path),epochs=1)
            target=Path(directory)/'warm';target.mkdir()
            pipeline.train(groups,settings,3,target,splits,torch.device('cpu'))
            saved=torch.load(target/'training/resume.pt',weights_only=True)
            self.assertEqual(len(saved['initialization']['allowed_added_parameters']),2)
            recovered=copy.deepcopy(settings);recovered['training'].pop('initial_checkpoint')
            recovered['training'].update(resume_checkpoint=str(target/'training/resume.pt'),epochs=2)
            destination=Path(directory)/'recovered';destination.mkdir()
            pipeline.train(groups,recovered,3,destination,splits,torch.device('cpu'))
            resumed=torch.load(destination/'training/resume.pt',weights_only=True)
            self.assertEqual(resumed['completed_epoch'],2)
            self.assertTrue(resumed['model_config']['raw_signal_features'])
            self.assertEqual(resumed['initialization'],saved['initialization'])


if __name__=='__main__':unittest.main()
