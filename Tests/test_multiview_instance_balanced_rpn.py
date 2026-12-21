"""Per-GT RPN weighting prevents large objects from dominating small ones."""
from pathlib import Path
import sys
import unittest
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.model import MultiViewRCNN


class InstanceBalancedRPNTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def model(self,enabled=True,balanced=True):
        return MultiViewRCNN(backbone='tiny',pretrained=False,feature_channels=4,
            balanced_detection_losses=balanced,instance_balanced_rpn=enabled)

    def fixture(self):
        truth=torch.tensor([[0.,0.,0.,2.,2.,2.],[10.,10.,10.,16.,16.,16.]])
        anchors=torch.cat((truth[:1],truth[1:].repeat(1000,1),torch.tensor([[30.,30.,30.,34.,34.,34.]]).repeat(200,1)))
        return truth,anchors,torch.ones(len(anchors),dtype=torch.bool)

    def test_small_instance_is_retained_and_positive_gradient_mass_is_equal(self):
        truth,anchors,observed=self.fixture();model=self.model()
        for seed in (1,2,3,4):
            torch.manual_seed(seed)
            logits=torch.zeros(len(anchors),requires_grad=True)
            deltas=torch.full((len(anchors),6),.2,requires_grad=True)
            losses=model._rpn_losses(logits,deltas,anchors,truth,observed)
            (losses['loss_rpn_objectness']+losses['loss_rpn_box']).backward()
            self.assertGreater(float(logits.grad[0].abs()),0.)
            torch.testing.assert_close(logits.grad[0].abs(),logits.grad[1:1001].abs().sum())
            torch.testing.assert_close(deltas.grad[0].abs().sum(),deltas.grad[1:1001].abs().sum())
            self.assertEqual(int(torch.count_nonzero(logits.grad[:1001])),128)

    def test_shared_best_anchor_does_not_erase_one_ground_truth(self):
        truth=torch.tensor([[0.,0.,0.,2.,2.,2.]]).repeat(2,1)
        anchors=truth[:1].repeat(1000,1);observed=torch.ones(1000,dtype=torch.bool)
        for seed in (4,10,20):
            torch.manual_seed(seed);logits=torch.zeros(1000,requires_grad=True)
            losses=self.model()._rpn_losses(logits,torch.zeros(1000,6),anchors,truth,observed)
            losses['loss_rpn_objectness'].backward()
            self.assertGreater(float(logits.grad[0].abs()),0.)
            self.assertGreater(float(logits.grad[1].abs()),0.)
            # The second reserved anchor represents the second GT by itself.
            torch.testing.assert_close(logits.grad[1].abs(),logits.grad.abs().sum()/2)

    def test_normal_only_supervision_and_hard_negative_selection_are_unchanged(self):
        truth,anchors,observed=self.fixture()
        for balanced in (False,True):
            outcomes=[]
            for enabled in (False,True):
                logits=torch.linspace(-3,3,len(anchors)).requires_grad_();deltas=torch.zeros(len(anchors),6)
                torch.manual_seed(19)
                losses=self.model(enabled,balanced)._rpn_losses(logits,deltas,anchors,torch.empty(0,6),observed)
                losses['loss_rpn_objectness'].backward();outcomes.append((losses,logits.grad))
            torch.testing.assert_close(outcomes[0][0]['loss_rpn_objectness'],outcomes[1][0]['loss_rpn_objectness'],rtol=0,atol=0)
            torch.testing.assert_close(outcomes[0][1],outcomes[1][1],rtol=0,atol=0)

    def test_flag_adds_no_parameters_and_legacy_config_has_no_new_key(self):
        legacy=self.model(False);upgraded=self.model(True)
        self.assertNotIn('instance_balanced_rpn',legacy.get_config())
        upgraded.load_state_dict(legacy.state_dict(),strict=True)
        self.assertEqual(set(legacy.state_dict()),set(upgraded.state_dict()))
        self.assertTrue(MultiViewRCNN(**upgraded.get_config()).instance_balanced_rpn)


if __name__=='__main__':unittest.main()
