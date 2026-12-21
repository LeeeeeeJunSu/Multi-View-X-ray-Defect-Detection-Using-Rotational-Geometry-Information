"""Native validation projects physical ROI cells at the controlled frozen cut."""
from pathlib import Path
import importlib.util
import unittest
import numpy as np

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('small_native_validation_test',ROOT/'Tools/evaluate-small-native-validation.py')
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)


class SmallNativeValidationTests(unittest.TestCase):
    def setUp(self):
        self.camera={'axis':'z','size':(41,35),'pitch':[.3,.3],'sod':20.,'entrance_sdd':50.}
        self.view={'gantry_angle_deg':20.,'scan_z_mm':.2}
        self.boxes=np.array([[-3,-1,-1,-1,1,1],[1,-1,-1,3,1,1]],float)

    def test_global_point_seven_mask_cut_is_not_silently_rescaled(self):
        probabilities=np.full((2,8,8,8),.6,np.float32)
        inherited=module.project_world_instances(4,self.boxes,probabilities,self.camera,self.view,.7)
        lower=module.project_world_instances(4,self.boxes,probabilities,self.camera,self.view,.5)
        self.assertFalse(any(mask.any() for mask in inherited))
        self.assertTrue(all(mask.any() for mask in lower))

    def test_solid_world_roi_bins_equal_exact_physical_box_silhouettes(self):
        probabilities=np.full((2,8,8,8),.9,np.float32)
        mask_projection=module.project_world_instances(4,self.boxes,probabilities,self.camera,self.view,.7)
        box_projection=module.project_world_instances(3,self.boxes,None,self.camera,self.view)
        np.testing.assert_array_equal(mask_projection,box_projection)
        self.assertEqual(module.project_world_instances(4,[],None,self.camera,self.view),[])


if __name__=='__main__':unittest.main()
