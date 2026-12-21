"""Native-resolution SEG supervision, foreground learning and split isolation."""
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest
import numpy as np
import torch

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from segmentation.data import load_development_groups,prepare_cache,PatchDataset,resize_image_and_mask
from segmentation.model import ResidualUNet,segmentation_loss
from segmentation.training import calibrate_pixels,train,predict_checkpoint
from segmentation.evaluation import supported_score,evaluate_policy,validate_3d,freeze
from multiview_rcnn.dataset import write_json,read_json
from multiview_rcnn.reference import fit_normal_reference
from test_multiview_dataset import create_fixture


class SegmentationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):torch.set_num_threads(2)

    def test_unet_preserves_odd_full_resolution_and_gradients(self):
        model=ResidualUNet(base_channels=8,levels=3)
        image=torch.randn(2,4,37,45)
        logits=model(image)
        self.assertEqual(logits.shape,(2,1,37,45))
        truth=torch.zeros_like(logits);truth[0,0,15:22,18:24]=1
        losses=segmentation_loss(logits,truth)
        self.assertTrue(all(torch.isfinite(v) for v in losses.values()))
        losses["loss"].backward()
        self.assertTrue(all(p.grad is None or torch.isfinite(p.grad).all() for p in model.parameters()))

    def test_empty_normal_loss_is_finite_and_dice_not_fake_positive(self):
        logits=torch.zeros(2,1,16,16,requires_grad=True)
        losses=segmentation_loss(logits,torch.zeros_like(logits))
        self.assertEqual(float(losses["loss_dice"]),0)
        losses["loss"].backward()
        self.assertTrue((logits.grad>0).all())

    def test_real_gradient_overfits_tiny_foreground_and_empty_normal(self):
        torch.manual_seed(4)
        model=ResidualUNet(base_channels=4,levels=2)
        y,x=torch.meshgrid(torch.arange(32),torch.arange(40),indexing="ij")
        target=torch.zeros(2,1,32,40)
        target[0,0]=((x-19)**2+(y-15)**2<=4**2).float()
        features=torch.randn(2,4,32,40)*.02
        features[:,0]=target[:,0]*2+features[:,0]
        features[:,1]=target[:,0]*.5
        optimizer=torch.optim.Adam(model.parameters(),lr=.01)
        initial=None
        for step in range(70):
            optimizer.zero_grad();loss=segmentation_loss(model(features),target,pos_weight=16)["loss"]
            if initial is None:initial=float(loss.detach())
            loss.backward();optimizer.step()
        with torch.no_grad():
            probability=model(features).sigmoid();predicted=probability>.5
        intersection=(predicted&target.bool()).sum().item()
        dice=2*intersection/(predicted.sum().item()+target.sum().item())
        self.assertGreater(dice,.9)
        self.assertLess(float(loss.detach()),initial*.35)
        self.assertLess(int(predicted[1].sum()),3)

    def test_calibration_counts_foreground_including_normal_false_positives(self):
        probability=np.array([[[[.9,.1],[.1,.1]]],[[[.2,.1],[.1,.1]]]],np.float32)
        truth=np.zeros_like(probability,dtype=bool);truth[0,0,0,0]=True
        result=calibrate_pixels(probability,truth)
        self.assertEqual(result["foreground_pixel_metrics"]["dice"],1)
        self.assertEqual(result["foreground_pixel_metrics"]["fp"],0)
        # Exact threshold ties must have the same strict > semantics in the
        # histogram search and in the exported confusion counts.
        edge=np.float32(1/3)
        probability=np.array([edge,1.],np.float32)
        result=calibrate_pixels(probability,np.array([False,True]),bins=4)
        self.assertEqual(result["foreground_pixel_metrics"]["dice"],1)
        self.assertGreaterEqual(result["threshold"],float(edge))
        with self.assertRaises(ValueError):calibrate_pixels(probability[:1],truth)

    def test_joint_resize_preserves_binary_mask_and_corner_alignment(self):
        truth=np.zeros((8,10),np.uint8);truth[:2,:3]=1
        image=np.repeat(truth[None].astype(np.float32),4,axis=0)
        resized,mask=resize_image_and_mask(image,truth,(16,20))
        self.assertEqual(resized.shape,(4,16,20));self.assertEqual(mask.shape,(16,20))
        self.assertEqual(set(np.unique(mask)),{0,1})
        self.assertEqual(mask[0,0],1);self.assertEqual(mask[-1,-1],0)
        self.assertEqual(resized[0,0,0],1);self.assertEqual(resized[0,-1,-1],0)

    def test_camera_support_zeroes_only_predictions_and_retains_all_gt(self):
        score=np.zeros((2,2,2),np.float32);score[0,0,0]=.9
        coverage=np.full_like(score,18);coverage[0,0,0]=9
        truth=np.zeros_like(score,dtype=bool);truth[0,0,0]=True
        records=[{"volume_id":"positive","score":score,"coverage":coverage,"view_count":18,
                  "truth":truth,"has_defect":True},
                 {"volume_id":"normal","score":score,"coverage":coverage,"view_count":18,
                  "truth":np.zeros_like(truth),"has_defect":False}]
        result=evaluate_policy(records,.5,.5,1.)
        self.assertEqual(result["voxel_metrics"]["fn"],1)
        self.assertEqual(result["voxel_metrics"]["tn"],15)
        self.assertEqual(result["normal_mean_false_positive_voxels"],0)
        self.assertEqual(result["presence_metrics"]["fn"],1)
        self.assertEqual(truth.sum(),1)
        self.assertEqual(supported_score(score,coverage,18,.5)[0,0,0],score[0,0,0])
        self.assertEqual(supported_score(score,coverage,18,1.)[0,0,0],0)

    def test_cache_and_patch_sampling_never_open_test_files(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);create_fixture(root,views=3)
            source=root/"capture";prep=root/"preprocessing"
            protocol={"schema_version":1,"status":"frozen_development_protocol","split_unit":"whole_volume",
                "source_data_generation_directory":str(source),"source_preprocessing_directory":str(prep),
                "source_dataset_sha256":hashlib.sha256((source/"dataset.json").read_bytes()).hexdigest(),
                "train_volume_ids":["volume_0000","volume_0001","volume_0003"],
                "validation_volume_ids":["volume_0002","volume_0004"],"test_volume_ids":["volume_0005"]}
            path=root/"protocol.json";write_json(path,protocol)
            # Held-out test data may be unavailable; preparing development
            # inputs must still succeed and must not read these annotations.
            (source/"volume_0005/defects.json").unlink()
            for image in (prep/"volume_0005").rglob("*.tiff"):image.unlink()
            _,groups,_=load_development_groups(path)
            self.assertNotIn("volume_0005",{g["volume_id"] for g in groups})
            reference=fit_normal_reference(groups,protocol["train_volume_ids"],root/"reference")
            cache=prepare_cache(path,reference,root/"cache")
            manifest=read_json(cache)
            self.assertEqual(len(manifest["rows"]),15)
            self.assertFalse(any(r["split"]=="test" for r in manifest["rows"]))
            dataset=PatchDataset(cache,patch_size=8)
            for index in range(8):
                features,truth=dataset[index]
                self.assertEqual(features.shape,(4,8,8));self.assertEqual(truth.shape,(1,8,8))
                self.assertTrue(torch.isfinite(features).all())
                if index%2==0:self.assertGreater(float(truth.sum()),0)
                else:self.assertEqual(float(truth.sum()),0)
            dataset.set_epoch(2);a=dataset[0];b=dataset[0]
            self.assertTrue(torch.equal(a[0],b[0]));self.assertTrue(torch.equal(a[1],b[1]))
            dataset.close()
            # Exercise the actual driver/checkpoint route, including optimizer
            # resume and raw full-image prediction, while TEST files are absent.
            output=root/"training"
            best=train(cache,output,epochs=1,device="cpu",batch_size=3,patch_size=8,
                       base_channels=4,levels=2,checkpoint_every=1)
            self.assertTrue(best.exists())
            train(cache,output,epochs=2,device="cpu",batch_size=3,patch_size=8,
                  base_channels=4,levels=2,resume=output/"latest.pt",checkpoint_every=1)
            self.assertEqual(len(read_json(output/"history.json")["epochs"]),2)
            prediction=predict_checkpoint(cache,best,root/"prediction",device="cpu")
            report=read_json(prediction)
            self.assertEqual({r["split"] for r in report["rows"]},{"validation"})
            self.assertEqual(report["shape"],[6,1,16,16])
            values=np.load(report["probabilities"])
            self.assertTrue(np.isfinite(values).all())
            self.assertTrue(((values>=0)&(values<=1)).all())
            calibration=validate_3d(prediction,root/"validation_3d",grid_size=(8,8,8))
            result=read_json(calibration)
            self.assertFalse(result["test_images_or_annotations_opened"])
            self.assertEqual(set(result["validation_volume_ids"]),set(protocol["validation_volume_ids"]))
            with self.assertRaises(ValueError):freeze(calibration,root/"rejected.json",min_voxel_dice=1.1)
            self.assertFalse((root/"rejected.json").exists())
            frozen=freeze(calibration,root/"selection.json",min_presence_ba=0,min_voxel_dice=0)
            self.assertEqual(read_json(frozen)["status"],"frozen_before_test")
            with self.assertRaises(ValueError):freeze(calibration,frozen,min_presence_ba=0,min_voxel_dice=0)


if __name__=="__main__":unittest.main()
