"""Normal reference fitting never includes held-out or defective images."""
import copy
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'Implement'))
from multiview_rcnn.dataset import cached_sampling_grids,group_tensors,load_groups,read_json,_sampling_cache
from multiview_rcnn.reference import NormalReference,fit_normal_reference
from test_multiview_dataset import create_fixture


class ReferenceTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        self.settings,self.groups=load_groups(create_fixture(self.root/'fixture'))

    def test_fitting_uses_only_requested_normal_training_volumes(self):
        path=fit_normal_reference(self.groups,['volume_0000','volume_0001','volume_0003'],self.root/'reference')
        metadata=read_json(path)
        self.assertEqual(metadata['normal_training_volume_ids'],['volume_0000','volume_0001'])
        self.assertEqual({entry['count'] for entry in metadata['conditions'].values()},{2})
        self.assertEqual({v['volume_id'] for c in metadata['conditions'].values() for v in c['images']},
                         {'volume_0000','volume_0001'})

    def test_reference_matches_direct_training_mean_and_sample_deviation(self):
        path=fit_normal_reference(self.groups,['volume_0000','volume_0001'],self.root/'reference')
        ref=NormalReference(path);group=self.groups[3];view=group['views'][0]
        normal=[]
        for other in self.groups[:2]:
            with Image.open(other['views'][0]['image']) as image:normal.append(np.array(image,dtype=np.float32))
        with Image.open(view['image']) as image:pixels=np.array(image,dtype=np.float32)
        expected=(pixels-np.mean(normal,axis=0))/np.std(normal,axis=0,ddof=1)
        np.testing.assert_allclose(ref.standardize(pixels,group,view),expected,rtol=3e-5,atol=3e-5)
        transformed=ref.input_image(pixels,group,view)
        self.assertTrue(np.isfinite(transformed).all())
        self.assertTrue(((transformed>=0)&(transformed<=1)).all())

    def test_condition_or_reference_corruption_is_rejected(self):
        path=fit_normal_reference(self.groups,['volume_0000','volume_0001'],self.root/'reference')
        ref=NormalReference(path);group=copy.deepcopy(self.groups[0]);view=group['views'][0]
        group['photons']=200
        with self.assertRaisesRegex(ValueError,'No normal reference'):
            ref.standardize(np.zeros((16,16)),group,view)
        metadata=read_json(path);array=path.parent/next(iter(metadata['conditions'].values()))['path']
        array.write_bytes(b'corrupted')
        with self.assertRaisesRegex(ValueError,'hash differs'):
            ref.standardize(np.zeros((16,16)),self.groups[0],view)

    def test_insufficient_or_unknown_training_ids_are_rejected(self):
        for ids in (['volume_0000'],['volume_0003','volume_0004'],['missing']):
            with self.subTest(ids=ids),self.assertRaises(ValueError):
                fit_normal_reference(self.groups,ids,self.root/'reference')

    def test_dataset_reference_transform_matches_shared_input_contract(self):
        path=fit_normal_reference(self.groups,['volume_0000','volume_0001'],self.root/'reference')
        settings={**self.settings,'normal_reference_path':str(path)}
        images,_,_,_,_=group_tensors(self.groups[3],settings,'cpu')
        view=self.groups[3]['views'][0]
        with Image.open(view['image']) as image:pixels=np.array(image,dtype=np.float32)
        expected=np.rint(NormalReference(path).input_image(pixels,self.groups[3],view)*255)/255
        np.testing.assert_array_equal(images[0,0].numpy(),expected)

    def test_camera_cache_reuses_geometry_without_image_or_label_leakage(self):
        _sampling_cache.clear()
        first=cached_sampling_grids(self.groups[0])
        second=cached_sampling_grids(self.groups[3])
        self.assertIs(first,second)
        changed=copy.deepcopy(self.groups[3]);changed['views'][0]['gantry_angle_deg']+=5
        other=cached_sampling_grids(changed)
        self.assertIsNot(first,other)
        self.assertFalse(np.array_equal(first[0],other[0]))

    def test_cpu_tensor_mutation_does_not_poison_shared_camera_cache(self):
        result=group_tensors(self.groups[0],self.settings,'cpu')
        original=result[1].clone();result[1].fill_(123)
        again=group_tensors(self.groups[0],self.settings,'cpu')
        self.assertTrue(bool((again[1]==original).all()))


if __name__=='__main__':unittest.main()
