"""Warm starts preserve protocol boundaries while resetting optimizer/history."""
import copy
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn import pipeline
from multiview_rcnn.dataset import load_groups,read_json,split_volumes
from multiview_rcnn.model import MultiViewRCNN
from test_multiview_dataset import create_fixture


class InitialCheckpointTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def setUp(self):
        self.temp=tempfile.TemporaryDirectory(prefix='initial checkpoint ')
        self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        config=create_fixture(self.root/'fixture')
        self.settings,self.groups=load_groups(config)
        self.splits=split_volumes(self.groups,self.settings['training'])
        source=copy.deepcopy(self.settings);source['training']['epochs']=2
        self.source=self.root/'source';self.source.mkdir()
        self.path,_=pipeline.train(self.groups,source,3,self.source,self.splits,torch.device('cpu'))
        self.saved=torch.load(self.path,weights_only=True)

    def test_warm_start_accepts_nonparameter_roi_change_and_resets_optimizer_history(self):
        settings=copy.deepcopy(self.settings)
        settings['training']['initial_checkpoint']=str(self.path)
        settings['model'].update(box_roi_align=True,score_threshold=.6,nms_threshold=.2,proposals=3)
        target=self.root/'warm';target.mkdir()
        path,_=pipeline.train(self.groups,settings,3,target,self.splits,torch.device('cpu'))
        best=torch.load(path,weights_only=True)
        resumed=torch.load(target/'training/resume.pt',weights_only=True)
        self.assertEqual(resumed['completed_epoch'],1)
        self.assertEqual(len(resumed['history']),1)
        steps={int(row['step']) for row in resumed['optimizer_state']['state'].values()}
        self.assertLessEqual(steps,{1,2})
        self.assertEqual(max(steps),2)  # source optimizer had already taken 4 steps
        metadata=best['initialization']
        self.assertEqual(metadata['checkpoint_sha256'],hashlib.sha256(self.path.read_bytes()).hexdigest())
        self.assertEqual(metadata['source_epoch'],self.saved['best_epoch'])
        self.assertTrue(metadata['allowed_model_changes']['box_roi_align']['to'])
        self.assertEqual(resumed['initialization'],metadata)
        self.assertEqual(settings['training_initialization'],metadata)
        # Subsequent exact optimizer recovery drops the one-time initial path.
        again=copy.deepcopy(settings);again['training'].pop('initial_checkpoint')
        again['training']['resume_checkpoint']=str(target/'training/resume.pt')
        restored=self.root/'restored';restored.mkdir()
        pipeline.train(self.groups,again,3,restored,self.splits,torch.device('cpu'))
        self.assertEqual(torch.load(restored/'training/model.pt',weights_only=True)['initialization'],metadata)

    def test_initial_and_resume_are_mutually_exclusive_before_loading(self):
        settings=copy.deepcopy(self.settings)
        settings['training'].update(initial_checkpoint='missing-initial.pt',resume_checkpoint='missing-resume.pt')
        with self.assertRaisesRegex(ValueError,'mutually exclusive'):
            pipeline.train(self.groups,settings,3,self.root/'invalid',self.splits,torch.device('cpu'))

    def test_wrong_protocol_input_method_source_and_structural_config_are_rejected(self):
        configuration=MultiViewRCNN(**self.settings['model']).get_config()
        settings=copy.deepcopy(self.settings)
        for key in ('method','splits','input_contract','source_data_generation_directory','model_config','schema'):
            with self.subTest(field=key):
                corrupt=copy.deepcopy(self.saved)
                corrupt[key]={'feature_channels':999} if key=='model_config' else 'different'
                path=self.root/f'wrong_{key}.pt';torch.save(corrupt,path)
                settings['training']['initial_checkpoint']=str(path)
                with self.assertRaises(ValueError):
                    pipeline._load_initial_checkpoint(settings,3,self.splits,configuration)
        settings['training']['initial_checkpoint']=str(self.path)
        settings['training']['initial_checkpoint_sha256']='0'*64
        with self.assertRaisesRegex(ValueError,'SHA256'):
            pipeline._load_initial_checkpoint(settings,3,self.splits,configuration)

    def test_initial_weights_avoid_another_pretrained_download_and_keep_requested_config(self):
        # Tiny ignores pretrained weights but exposes the constructor flag,
        # allowing a network-free check of the same warm-start loading path.
        source=copy.deepcopy(self.saved);source['model_config']['pretrained']=True
        path=self.root/'pretrained_source.pt';torch.save(source,path)
        settings=copy.deepcopy(self.settings);settings['model']['pretrained']=True
        settings['training']['initial_checkpoint']=str(path)
        constructed=[]
        def factory(**kwargs):
            constructed.append(kwargs['pretrained'])
            return MultiViewRCNN(**kwargs)
        destination=self.root/'skip_download';destination.mkdir()
        with mock.patch('multiview_rcnn.model.MultiViewRCNN',side_effect=factory):
            result,_=pipeline.train(self.groups,settings,3,destination,self.splits,torch.device('cpu'))
        self.assertEqual(constructed,[False])
        self.assertTrue(torch.load(result,weights_only=True)['model_config']['pretrained'])


if __name__=='__main__':unittest.main()
