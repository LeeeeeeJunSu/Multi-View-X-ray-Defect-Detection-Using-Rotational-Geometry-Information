"""Normal-only reference transforms retain local anomalies and calibrate honestly."""
import importlib.util
from pathlib import Path
import unittest
import numpy as np

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location("method1_development",ROOT/"Tools/develop-method1.py")
module=importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class Method1DevelopmentTests(unittest.TestCase):
    def test_centering_removes_global_shift_but_keeps_local_anomaly(self):
        mean=np.full((8,8,8),.4,dtype=np.float32)
        deviation=np.full(mean.shape,.01,dtype=np.float32)
        support=np.ones(mean.shape,dtype=bool)
        normal=mean+.1
        score=module.transform(normal,mean,deviation,mean,support,"centered_z")
        np.testing.assert_array_equal(score,0)
        normal[4,4,4]+=.1
        score=module.transform(normal,mean,deviation,mean,support,"centered_z")
        self.assertGreater(score[4,4,4],.8)
        self.assertEqual(np.count_nonzero(score),1)

    def test_uncovered_geometry_is_suppressed_without_ground_truth(self):
        raw=np.ones((3,3,3),np.float32)
        support=np.zeros(raw.shape,bool);support[1,1,1]=True
        zero=np.zeros_like(raw)
        score=module.transform(raw,zero,np.ones_like(raw),zero,support,"positive_z")
        self.assertEqual(np.count_nonzero(score),1)
        self.assertEqual(score[1,1,1],.5)

    def test_presence_fit_and_quantized_topk(self):
        result=module.presence_fit([.1,.2,.8,.9],[False,False,True,True])
        self.assertEqual(result["balanced_accuracy"],1)
        self.assertEqual((result["tp"],result["fp"],result["fn"],result["tn"]),(2,0,0,2))
        self.assertAlmostEqual(module.top_mean(np.array([10,0,1,1]),2),5/6)


if __name__=="__main__":unittest.main()
