"""Actual small-head training resumes model/optimizer/RNG without TEST data."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np
import torch

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'Implement'))
from multiview_rcnn_small.dataset import write_json,read_json
from multiview_rcnn_small.training_small import train_head


class SmallTrainingTests(unittest.TestCase):
    def fixture(self,root):
        rng=np.random.default_rng(8);n=20
        context=rng.normal(0,.05,(n,3,5,5,5)).astype(np.float16)
        context[:4,:,1:4,1:4,1:4]+=1
        context[16,:,1:4,1:4,1:4]+=1
        labels=np.zeros(n,np.float32);labels[:4]=1
        centers=np.tile([10.,10.,10.],(n,1)).astype(np.float32);centers[:4]=0;centers[16]=0
        boxes=np.concatenate((centers-1,centers+1),axis=1)
        data={'context':context,'labels':labels,'proposals':boxes,'truth_boxes':boxes.copy(),
              'object_ids':np.r_[np.zeros(4,np.int64),np.full(16,-1,np.int64)],'sizes':np.r_[np.full(4,2.),np.zeros(16)].astype(np.float32),
              'volume_indices':np.r_[np.zeros(8),np.ones(8),np.full(2,2),np.full(2,3)].astype(np.int16),
              'mask_patches':np.ones((n,3,8,8,8),np.float16),'mask_targets':np.zeros((n,1,8,8,8),np.uint8)}
        paths={}
        for key,value in data.items():
            p=root/(key+'.npy');np.save(p,value);paths[key]=str(p)
        pp=root/'protocol.json';write_json(pp,{'train_volume_ids':['train1','train0'],'validation_volume_ids':['val1','val0'],'test_volume_ids':['missing_test']})
        groups=[{'volume_id':name,'split':split,'patch_start':start,'candidate_count':count}
                for name,split,start,count in [('train1','train',0,8),('train0','train',8,8),('val1','validation',16,2),('val0','validation',18,2)]]
        cache=root/'cache.json';write_json(cache,{'status':'complete','protocol':str(pp),'arrays':paths,'groups':groups})
        records=[]
        for name,positive in [('val1',True),('val0',False)]:
            records.append({'volume_id':name,'partition':'validation','truth_centers_mm':[[0,0,0]] if positive else [],
                            'truth_inverses_mm':[np.eye(3).tolist()] if positive else [],'truth_boxes_mm':[[-1,-1,-1,1,1,1]] if positive else [],
                            'truth_sizes_mm':[2.] if positive else [],'base_boxes_mm':[],'small_boxes_mm':[],'small_scores':[]})
        base=root/'base.json';write_json(base,{'records':records})
        return cache,base

    def test_optimizer_and_rng_resume_match_continuous_training_exactly(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);cache,base=self.fixture(root)
            train_head(cache,base,root/'continuous',3,epochs=2,device='cpu',batch_size=4)
            train_head(cache,base,root/'first',3,epochs=1,device='cpu',batch_size=4)
            train_head(cache,base,root/'resumed',3,epochs=2,device='cpu',batch_size=4,resume=root/'first/resume.pt')
            a=torch.load(root/'continuous/resume.pt',weights_only=True);b=torch.load(root/'resumed/resume.pt',weights_only=True)
            self.assertEqual(a['epoch'],b['epoch']);self.assertEqual(len(b['history']),2)
            for key in a['state_dict']:torch.testing.assert_close(a['state_dict'][key],b['state_dict'][key],rtol=0,atol=0)
            self.assertEqual(a['history'],b['history'])
            self.assertFalse((root/'missing_test').exists())
            changed=read_json(base);changed['records'][0]['partition']='test';write_json(base,changed)
            with self.assertRaisesRegex(ValueError,'contract'):
                train_head(cache,base,root/'rejected',3,epochs=2,device='cpu',batch_size=4,resume=root/'first/resume.pt')


if __name__=='__main__':unittest.main()
