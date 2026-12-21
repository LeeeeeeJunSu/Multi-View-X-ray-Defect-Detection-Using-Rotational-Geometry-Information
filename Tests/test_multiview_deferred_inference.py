"""A failed development gate must never trigger test predictions automatically."""
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn import pipeline
from multiview_rcnn.dataset import read_json,write_json
from test_multiview_dataset import create_fixture


class DeferredInferenceTests(unittest.TestCase):
    def test_development_training_saves_model_without_test_inference(self):
        torch.set_num_threads(2)
        with tempfile.TemporaryDirectory() as temp:
            path=create_fixture(Path(temp))
            settings=read_json(path);settings['training']['defer_inference']=True;write_json(path,settings)
            consumed=[];original=pipeline.group_tensors
            def tracked(group,*args,**kwargs):
                consumed.append(group['volume_id'])
                return original(group,*args,**kwargs)
            with patch.object(pipeline,'group_tensors',side_effect=tracked),patch.object(
                    pipeline,'infer_group',side_effect=AssertionError('Test inference was not authorized by gate')):
                output=pipeline.run(path,3)
            report=read_json(output/'dataset.json')
            self.assertEqual(report['status'],'trained')
            self.assertTrue(Path(report['model_path']).is_file())
            self.assertFalse((output/'evaluation.json').exists())
            self.assertFalse((output.parent/'latest.json').exists())
            self.assertFalse(set(consumed)&set(report['splits']['test']))


if __name__=='__main__':unittest.main()
