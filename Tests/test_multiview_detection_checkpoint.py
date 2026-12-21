"""Detection-quality checkpoints cannot be replaced by low oracle-ROI loss."""
import copy
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn import pipeline, validation
from multiview_rcnn.dataset import load_groups, split_volumes, read_json
from test_multiview_dataset import create_fixture


class FakeDetector(torch.nn.Module):
    def __init__(self, method=3):
        super().__init__()
        self.method=method
        self.score_threshold=.5
        self.config={'score_threshold':.5}
        self.call_count=0

    def forward(self, images, samples, valid):
        # Deliberately accepts no targets: oracle-GT training input would fail.
        self.call_count+=1
        if images[0,0,0,0]>0:
            boxes=torch.tensor([[0,0,0,2,2,2],[2,2,2,4,4,4]],dtype=torch.float32)
            scores=torch.tensor([.94,.3])
        else:
            boxes=torch.tensor([[2,2,2,4,4,4]],dtype=torch.float32)
            scores=torch.tensor([.3])
        masks=torch.zeros(len(boxes),4,4,4)
        masks[0,:2,:2,:2]=1
        return {'boxes':boxes,'scores':scores,'masks':masks}


def fake_group_tensors(group,settings,device):
    positive=group['volume_id']=='positive'
    image=torch.full((1,3,4,4),float(positive))
    boxes=torch.tensor([[0,0,0,2,2,2]],dtype=torch.float32) if positive else torch.empty(0,6)
    masks=torch.zeros(len(boxes),4,4,4)
    if positive:masks[0,:2,:2,:2]=1
    return image,torch.zeros(1,4,4,4,2),torch.ones(1,4,4,4),{'boxes':boxes,'masks':masks},[]


class DetectionValidationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def test_actual_inference_receives_no_targets_and_restores_threshold_contract(self):
        model=FakeDetector().train()
        groups=[{'volume_id':'positive'},{'volume_id':'normal'}]
        with mock.patch.object(validation,'group_tensors',side_effect=fake_group_tensors):
            selected=validation.evaluate_validation_detection(model,groups,{},torch.device('cpu'))
        self.assertEqual(model.call_count,2)
        self.assertTrue(model.training)
        self.assertEqual(model.score_threshold,.5)
        self.assertEqual(model.config['score_threshold'],.5)
        self.assertAlmostEqual(selected['score_threshold'],.94,places=6)
        self.assertEqual(selected['metrics']['f1'],1.)
        self.assertEqual(selected['metrics']['presence_balanced_accuracy'],1.)
        self.assertFalse(selected['ground_truth_in_inference'])

    def test_method4_mask_dice_is_secondary_and_based_on_real_prediction(self):
        model=FakeDetector(4)
        groups=[{'volume_id':'positive'},{'volume_id':'normal'}]
        with mock.patch.object(validation,'group_tensors',side_effect=fake_group_tensors):
            selected=validation.evaluate_validation_detection(model,groups,{},torch.device('cpu'))
        self.assertEqual(selected['metrics']['matched_mask_dice'],1.)

    def test_empty_predictions_have_false_negatives_and_cannot_claim_perfect_f1(self):
        record=validation.prediction_record(np.array([[0,0,0,1,1,1]]),np.empty((0,6)),np.empty(0))
        result=validation.calibrate_detection_records([record])
        self.assertEqual(result['metrics']['f1'],0.)
        self.assertEqual(result['metrics']['fn'],1)

    def test_quality_selection_differs_from_minimum_loss_and_resume_keeps_threshold(self):
        with tempfile.TemporaryDirectory(prefix='detection selection ') as temp:
            root=Path(temp)
            config=create_fixture(root/'fixture')
            settings,groups=load_groups(config)
            settings['training'].update(epochs=2,selection='validation_detection',validation_detection_interval=1)
            splits=split_volumes(groups,settings['training'])
            def selected(f1,threshold):
                return {'score_threshold':threshold,'mask_threshold':.5,'metric':'validation_3d_bbox_iou_0.5',
                    'ground_truth_in_inference':False,'validation_volume_ids':splits['validation'],
                    'metrics':{'f1':f1,'presence_balanced_accuracy':1.,'matched_mask_dice':0.,
                               'precision':f1,'recall':f1,'fp':0}}
            decisions=[selected(.8,.94),selected(.2,.97)]
            directory=root/'trained';directory.mkdir()
            with mock.patch.object(pipeline,'evaluate_validation_detection',side_effect=copy.deepcopy(decisions)):
                checkpoint,_=pipeline.train(groups,settings,3,directory,splits,torch.device('cpu'))
            saved=torch.load(checkpoint,weights_only=True)
            history=read_json(directory/'training/history.json')['epochs']
            self.assertLess(history[1]['validation_loss'],history[0]['validation_loss'])
            self.assertEqual(saved['best_epoch'],1)
            self.assertEqual(saved['model_config']['score_threshold'],.5)
            loaded,_=pipeline.load_model(checkpoint,3,settings,torch.device('cpu'))
            self.assertEqual(loaded.score_threshold,.94)
            override=copy.deepcopy(settings);override['use_calibrated_threshold']=False
            self.assertEqual(pipeline.load_model(checkpoint,3,override,torch.device('cpu'))[0].score_threshold,.5)
            override['inference_score_threshold']=.77
            self.assertEqual(pipeline.load_model(checkpoint,3,override,torch.device('cpu'))[0].score_threshold,.77)
            resumed=copy.deepcopy(settings);resumed['training']['resume_checkpoint']=str(directory/'training/resume.pt')
            restored=root/'restored';restored.mkdir()
            pipeline.train(groups,resumed,3,restored,splits,torch.device('cpu'))
            repeated=torch.load(restored/'training/model.pt',weights_only=True)
            self.assertEqual(repeated['best_epoch'],1)
            self.assertEqual(repeated['validation_selection'],decisions[0])
            corrupted=torch.load(directory/'training/resume.pt',weights_only=True)
            corrupted['best_checkpoint']['validation_selection']=decisions[1]
            bad=root/'corrupted.pt';torch.save(corrupted,bad)
            resumed['training']['resume_checkpoint']=str(bad)
            with self.assertRaisesRegex(ValueError,'detection checkpoint'):
                pipeline.train(groups,resumed,3,root/'invalid',splits,torch.device('cpu'))


if __name__=='__main__':unittest.main()
