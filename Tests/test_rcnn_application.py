"""Frozen RCNN applications predict identically after every GT file is deleted."""
import copy
import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import load_groups,group_tensors,read_json,write_json
from multiview_rcnn.reference import fit_normal_reference,NormalReference
from multiview_rcnn.model import MultiViewRCNN
from multiview_rcnn.pipeline import SCHEMA,_input_contract
from test_multiview_dataset import create_fixture


def tool(name,filename):
    spec=importlib.util.spec_from_file_location(name,ROOT/'Tools'/filename)
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module);return module


application=tool('rcnn_application_test','apply-rcnn-profile.py')
freeze=tool('rcnn_freeze_application_test','freeze-rcnn-profile.py')


class RCNNApplicationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def setUp(self):
        self.temporary=tempfile.TemporaryDirectory();self.addCleanup(self.temporary.cleanup)
        self.root=Path(self.temporary.name);settings_path=create_fixture(self.root)
        self.settings,self.groups=load_groups(settings_path)
        self.protocol={'schema_version':1,'status':'frozen_development_protocol','split_unit':'whole_volume',
            'source_data_generation_directory':str(self.root/'capture'),
            'source_preprocessing_directory':str(self.root/'preprocessing'),
            'source_dataset_sha256':application.sha256(self.root/'capture/dataset.json'),
            'source_preprocessing_dataset_sha256':application.sha256(self.root/'preprocessing/dataset.json'),
            'train_volume_ids':['volume_0000','volume_0001','volume_0003'],
            'validation_volume_ids':['volume_0002','volume_0004'],'test_volume_ids':['volume_0005']}
        self.protocol_path=self.root/'protocol.json';write_json(self.protocol_path,self.protocol)
        self.reference=fit_normal_reference(self.groups,self.protocol['train_volume_ids'],self.root/'reference')
        self.settings['normal_reference_path']=str(self.reference)

    def profile(self,method):
        torch.manual_seed(33)
        model=MultiViewRCNN(method=method,backbone='tiny',pretrained=False,feature_channels=4,
            proposals=2,score_threshold=0.,anchor_sizes=(2,),box_roi_align=True,
            raw_signal_features=True,instance_balanced_rpn=True,mask_roi_align=method==4)
        with torch.no_grad():
            model.roi_classifier.weight.zero_();model.roi_classifier.bias.copy_(torch.tensor([0.,2.]))
            model.roi_regressor.weight.zero_();model.roi_regressor.bias.zero_()
        checkpoint=self.root/f'source{method}.pt'
        settings=copy.deepcopy(self.settings);settings['model']={key:value for key,value in model.get_config().items() if key!='method'}
        configuration=self.root/f'configuration{method}.json';write_json(configuration,settings)
        torch.save({'schema':SCHEMA,'method':method,'best_epoch':1,'validation_loss':1.,
            'model_config':model.get_config(),'state_dict':model.state_dict(),'input_contract':_input_contract(settings),
            'splits':{key:self.protocol[key+'_volume_ids'] for key in ('train','validation','test')},
            'source_data_generation_directory':self.protocol['source_data_generation_directory']},checkpoint)
        selected={'checkpoint':str(checkpoint),'checkpoint_name':'model.pt','epoch':1,
            'score_threshold':.2,'mask_threshold':.7,'metrics':{'f1':.8,'bbox_f1':.8,'presence_balanced_accuracy':1.}}
        report=self.root/f'validation{method}.json'
        write_json(report,{'status':'complete','scope':'common validation only; synthetic fixture',
            'protocol':str(self.protocol_path),'protocol_sha256':application.sha256(self.protocol_path),
            'methods':{str(method):{'selected':selected,'calibration_volume_ids':self.protocol['validation_volume_ids'],
                'test_overlap_in_historical_model_training':[],
                'candidates':[{'checkpoint':str(checkpoint),'checkpoint_sha256':application.sha256(checkpoint)}]}}})
        selection=freeze.freeze_profile(report,method,configuration,self.root/f'profile{method}')
        write_json(selection.parent/'test_evaluation.json',{'status':'complete','frozen_selection_sha256':application.sha256(selection)})
        return selection

    def test_real_forward_and_artifacts_are_identical_with_all_annotations_deleted(self):
        selections={method:self.profile(method) for method in (3,4)}
        first={method:application.apply(path,self.root/f'before{method}',device='cpu') for method,path in selections.items()}
        for path in (self.root/'capture').rglob('defects*.json'):path.unlink()
        with (mock.patch('multiview_rcnn.dataset.targets_on_grid',side_effect=AssertionError('GT read')),
              mock.patch('multiview_rcnn.pipeline.infer_group',side_effect=AssertionError('Metric inference path'))):
            second={method:application.apply(path,self.root/f'after{method}',device='cpu') for method,path in selections.items()}
        for method in (3,4):
            a=read_json(first[method]);b=read_json(second[method]);left=a['groups'][0];right=b['groups'][0]
            self.assertEqual(a['volume_ids'],['volume_0005']);self.assertFalse(a['inference_gt_annotations_opened'])
            self.assertFalse(a['evaluation_metrics_computed']);self.assertGreater(left['instance_count'],0)
            for key in ('fused_score','fused_mask','feature_coverage'):
                np.testing.assert_array_equal(np.fromfile(left[key],dtype='<f4'),np.fromfile(right[key],dtype='<f4'))
            with np.load(left['raw_predictions']) as x,np.load(right['raw_predictions']) as y:
                for key in ('boxes','scores','roi_masks'):np.testing.assert_array_equal(x[key],y[key])
            for x,y in zip(left['views'],right['views']):
                from PIL import Image
                np.testing.assert_array_equal(np.asarray(Image.open(x['detection_mask'])),np.asarray(Image.open(y['detection_mask'])))

    def test_target_free_input_transform_matches_existing_training_transform(self):
        group=self.groups[-1]
        expected=group_tensors(group,self.settings,torch.device('cpu'))[:3]
        inputs=application.load_inference_groups(self.protocol_path,[group['volume_id']])[0]
        self.assertNotIn('defects',inputs)
        actual=application.prediction_tensors(inputs,self.settings,torch.device('cpu'),NormalReference(self.reference))
        for first,second in zip(expected,actual):torch.testing.assert_close(first,second,rtol=0,atol=0)

    def test_mutated_selection_model_and_reference_are_rejected_before_output(self):
        path=self.profile(3);original=path.read_bytes();output=self.root/'rejected'
        changed=read_json(path);changed['inference_score_threshold']=.9;write_json(path,changed)
        with self.assertRaisesRegex(ValueError,'selection hash changed'):application.apply(path,output,device='cpu')
        self.assertFalse(output.exists());path.write_bytes(original)
        checkpoint=Path(read_json(path)['checkpoint']);saved=checkpoint.read_bytes();checkpoint.write_bytes(saved+b'mutation')
        with self.assertRaisesRegex(ValueError,'checkpoint hash changed'):application.apply(path,output,device='cpu')
        self.assertFalse(output.exists());checkpoint.write_bytes(saved)
        condition=next(iter(read_json(self.reference)['conditions'].values()))
        (self.reference.parent/condition['path']).write_bytes(b'mutation')
        with self.assertRaisesRegex(ValueError,'normal reference array hash changed'):application.apply(path,output,device='cpu')
        self.assertFalse(output.exists())


if __name__=='__main__':unittest.main()
