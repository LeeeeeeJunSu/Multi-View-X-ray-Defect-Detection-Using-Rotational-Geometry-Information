"""Common comparison uses frozen fine ROI artifacts rather than coarse masks."""
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.geometry import Grid
from multiview_rcnn.sparse_projection import project_sparse_mask
spec=importlib.util.spec_from_file_location("compare_roi_exports",ROOT/"Tools/compare-improved-methods.py")
cli=importlib.util.module_from_spec(spec);spec.loader.exec_module(cli)


class CommonRoiExportTests(unittest.TestCase):
    def fixture(self,root):
        coarse=Grid((3,3,3),(1,1,1),(-1,-1,-1))
        local=Grid((4,4,4),(.2,.3,.4),(-.15,-.25,-.35))
        values=np.zeros((4,4,4),dtype="<f4");values[1:3,1:3,1:3]=.8
        values.tofile(root/"local.raw")
        data={"feature_grid":coarse.metadata(),"mask_threshold":.7,
              "mask_representation":"continuous predicted-box ROI bins; exact occupied-cell detector projection",
              "instances":[{"mask_probability":"missing_coarse.raw","roi_mask_probability":"local.raw","roi_mask_grid":local.metadata()}]}
        (root/"instances.json").write_text(json.dumps(data),encoding="utf-8")
        return data,local,values

    def test_local_world_grid_and_frozen_threshold_are_used_without_coarse_artifact(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);data,local,values=self.fixture(root)
            project,provenance=cli.predictor(4,{"instances":"instances.json"},root)
            camera={"size":[19,17],"pitch":[.3,.35],"sod":20.,"entrance_sdd":31.,"axis":"z"}
            for angle in (0.,23.,81.):
                view={"gantry_angle_deg":angle,"scan_z_mm":0.}
                np.testing.assert_array_equal(project(camera,view)[0],project_sparse_mask(values>=.7,local,camera,view))
            self.assertEqual(provenance["mask_grids"][0]["representation"],"continuous ROI cells")
            self.assertEqual(provenance["mask_threshold"],.7)

    def test_missing_local_artifact_is_rejected_instead_of_falling_back(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);data,_,_=self.fixture(root)
            del data["instances"][0]["roi_mask_probability"]
            (root/"instances.json").write_text(json.dumps(data),encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"missing its local mask"):
                cli.predictor(4,{"instances":"instances.json"},root)


if __name__=="__main__":unittest.main()
