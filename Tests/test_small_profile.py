"""Validation scope, selected-head identity, frozen hashes and apply contract."""
import copy
import importlib.util
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
import torch

ROOT=Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/"Implement"))
SPEC=importlib.util.spec_from_file_location("small_profile_tool",ROOT/"Tools/apply-small-rcnn.py")
APP=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(APP)
from multiview_rcnn_small.small_head import SmallRawROIHead


class SmallProfileTests(unittest.TestCase):
    def setUp(self):
        self.temporary=tempfile.TemporaryDirectory();self.addCleanup(self.temporary.cleanup);self.root=Path(self.temporary.name)
        package=self.root/"Implement/multiview_rcnn_small";package.mkdir(parents=True)
        for name in ("detector.py","raw_runtime.py","small_head.py","composed.py","raw_candidates.py","patches.py"):
            (package/name).write_text("# immutable fixture runtime\n",encoding="utf-8")
        (self.root/"Tools").mkdir()
        for name in ("apply-rcnn-profile.py","freeze-rcnn-profile.py","compare-improved-methods.py"):
            (self.root/"Tools"/name).write_text("# fixture dependency\n",encoding="utf-8")
        self.protocol_path=self.root/"protocol.json"
        self.protocol=dict(train_volume_ids=["train0"],validation_volume_ids=["val0"],test_volume_ids=["test0"],source_data_generation_directory=str(self.root))
        APP.write_json(self.protocol_path,self.protocol);self.protocol_sha=APP.sha(self.protocol_path)
        self.base_path=self.root/"base.json";APP.write_json(self.base_path,dict(method=4))
        self.base=dict(method=4,protocol=str(self.protocol_path),protocol_sha256=self.protocol_sha,checkpoint=str(self.root/"base.pt"))
        self.settings=dict(mask_threshold=.7,normal_reference_path=str(self.root/"reference.json"),feature_grid_size=[8]*3,feature_grid="detector_fov")
        self.raw_path=self.root/"raw.json"
        self.raw=dict(status="complete",contract=dict(protocol_sha256=self.protocol_sha,grid_size_xyz=[160]*3,
                     candidate_refinement=dict(name="local_native_mean_z_centroid",prediction_only=True,noise_floor=.630760837346316,radius_mm=2.,maximum_shift_mm=1.)),
                     groups=[dict(volume_id="train0",split="train"),dict(volume_id="val0",split="validation")])
        self.cache_path=self.root/"cache.json"
        self.cache=dict(status="complete",groups=copy.deepcopy(self.raw["groups"]),raw_manifest=str(self.raw_path))
        head=SmallRawROIHead(method=4,width=4,dropout=0.)
        state=head.state_dict();state["encoder.0.weight"].fill_(.25)
        best=copy.deepcopy(state);best["encoder.0.weight"].fill_(.75)
        self.checkpoint=self.root/"latest.pt"
        self.saved=dict(method=4,epoch=12,model_config=head.get_config(),state_dict=state,
                        best_checkpoint=dict(epoch=3,state_dict=best),contract=dict(cache=str(self.cache_path)))
        self.report_path=self.root/"validation.json"
        self.report=dict(status="complete",scope="validation_only",test_opened=False,test_used_for_selection=False,method=4,protocol_sha256=self.protocol_sha,
                         validation_volume_ids=["val0"],patch_cache=str(self.cache_path),
                         mask_threshold_base=.7,mask_threshold_small=.7,probability_rescaling_performed=False,
                         selected=dict(checkpoint=str(self.checkpoint),epoch=12,small_threshold=.98,refine_boxes=True,
                                       recall_2mm=.85,center_metrics=dict(precision=.9),volumeBA=1.,native_metrics=dict(base_prefix_preserved_exactly=True)))
        self.refresh()
        base_model=torch.nn.Identity();base_model.method=4;base_model.score_threshold=.91
        self.mask_calls=[]
        def exporter(adapter,group,settings,directory,device,reference):
            directory=Path(directory);directory.mkdir(parents=True);instances=directory/"instances.json"
            APP.write_json(instances,dict(instances=[]));self.mask_calls.append(settings["mask_threshold"])
            return dict(status="complete",instances=str(instances))
        self.base_tool=SimpleNamespace(verified_profile=lambda *args:(self.base,self.settings,self.protocol,{}),
                                      load_model=lambda *args:(base_model,None),predict_group=exporter)
        def fresh(output):
            output=Path(output);output.mkdir(parents=True);return output
        self.scope=SimpleNamespace(selected_ids=lambda *args:["val0"],fresh_output=fresh)
        def tool(name,filename):
            return self.scope if filename=="apply-improved-method.py" else self.base_tool
        for context in (patch.object(APP,"ROOT",self.root),patch.object(APP,"module",side_effect=tool)):
            context.start();self.addCleanup(context.stop)

    def refresh(self):
        APP.write_json(self.raw_path,self.raw)
        self.cache["raw_manifest_sha256"]=APP.sha(self.raw_path);APP.write_json(self.cache_path,self.cache)
        self.saved["contract"]["cache_sha256"]=APP.sha(self.cache_path);torch.save(self.saved,self.checkpoint)
        self.report["patch_cache_sha256"]=APP.sha(self.cache_path);self.report["selected"]["checkpoint_sha256"]=APP.sha(self.checkpoint)
        self.report['frozen_base_profile']=str(self.base_path);self.report['frozen_base_profile_sha256']=APP.sha(self.base_path)
        APP.write_json(self.report_path,self.report)

    def freeze(self,name="frozen"):
        return APP.freeze(self.report_path,self.base_path,self.raw_path,self.root/name)

    def test_freeze_uses_selected_current_state_not_embedded_best_and_pins_mask_contract(self):
        path=self.freeze();selection=APP.read_json(path)
        copied=torch.load(selection["head_checkpoint"]["path"],map_location="cpu",weights_only=True)
        self.assertEqual(copied["epoch"],12);self.assertTrue(torch.all(copied["state_dict"]["encoder.0.weight"]==.25))
        self.assertEqual(selection["mask_threshold"],.7)
        self.assertEqual(selection["raw_refinement"],self.raw["contract"]["candidate_refinement"])
        self.assertEqual(selection["head_checkpoint"]["sha256"],APP.sha(self.checkpoint))

    def test_nonvalidation_or_wrong_method_protocol_ids_or_gates_are_rejected(self):
        changes=[("scope","test"),("status","training"),("test_opened",True),("method",3),
                 ("protocol_sha256","wrong"),("validation_volume_ids",["test0"]),("frozen_base_profile_sha256","wrong")]
        original=copy.deepcopy(self.report)
        for key,value in changes:
            with self.subTest(key=key):
                changed=copy.deepcopy(original);changed[key]=value;APP.write_json(self.report_path,changed)
                with self.assertRaises(ValueError):self.freeze("reject_"+key)
        changed=copy.deepcopy(original);changed["selected"]["recall_2mm"]=.6;APP.write_json(self.report_path,changed)
        with self.assertRaisesRegex(ValueError,"gates"):self.freeze("reject_gate")

    def test_stale_mask_threshold_or_rescaling_cannot_freeze(self):
        for key,value in (("mask_threshold_base",.5),("mask_threshold_small",.5),("probability_rescaling_performed",True)):
            with self.subTest(key=key):
                changed=copy.deepcopy(self.report);changed[key]=value;APP.write_json(self.report_path,changed)
                with self.assertRaisesRegex(ValueError,"mask thresholds|probability contract"):self.freeze("reject_"+key)

    def test_head_checkpoint_hash_or_epoch_mismatch_rejected(self):
        original=copy.deepcopy(self.report)
        changed=copy.deepcopy(original);changed["selected"]["checkpoint_sha256"]="wrong";APP.write_json(self.report_path,changed)
        with self.assertRaisesRegex(ValueError,"checkpoint changed"):self.freeze("reject_hash")
        changed=copy.deepcopy(original);changed["selected"]["epoch"]=3;APP.write_json(self.report_path,changed)
        with self.assertRaisesRegex(ValueError,"epoch/method"):self.freeze("reject_epoch")

    def test_training_cache_raw_binding_split_and_prediction_only_guards(self):
        original_report=copy.deepcopy(self.report)
        changed=copy.deepcopy(self.report);changed["patch_cache_sha256"]="wrong";APP.write_json(self.report_path,changed)
        with self.assertRaisesRegex(ValueError,"patch cache"):self.freeze("reject_cache")
        self.report=original_report;self.cache["groups"][0]=dict(volume_id="test0",split="train");self.refresh()
        with self.assertRaisesRegex(ValueError,"TRAIN/VAL"):self.freeze("reject_split")
        self.cache["groups"]=copy.deepcopy(self.raw["groups"]);self.raw["contract"]["candidate_refinement"]["prediction_only"]=False;self.refresh()
        with self.assertRaisesRegex(ValueError,"GT-free"):self.freeze("reject_gt_refinement")

    def test_selection_or_asset_mutation_fails_before_once_marker(self):
        path=self.freeze();original=path.read_bytes();changed=APP.read_json(path);changed["small_threshold"]=.2;APP.write_json(path,changed)
        with self.assertRaisesRegex(ValueError,"selection changed"):APP.FrozenSmall(path,"cpu")
        path.write_bytes(original);head=Path(APP.read_json(path)["head_checkpoint"]["path"]);head.write_bytes(b"tampered")
        with self.assertRaisesRegex(ValueError,"asset changed"):APP.evaluate(path,self.root/"not_created")
        self.assertFalse((path.parent/"test_started.lock").exists())

    def test_missing_required_adapter_blocks_freeze(self):
        (self.root/"Implement/multiview_rcnn_small/detector.py").unlink()
        with self.assertRaisesRegex(ValueError,"runtime is missing"):self.freeze()

    def test_apply_passes_frozen_raw_contract_and_global_mask_cut(self):
        path=self.freeze();group=dict(volume_id="val0",photons=100,metadata=dict(size=[8]*3,spacing_mm=[1]*3),
                                     camera=dict(size=[16,16],pitch=[1.,1.],sod=100.,entrance_sdd=120.,axis="z"),
                                     views=[dict(view_index=0,gantry_angle_deg=0.,scan_z_mm=0.)])
        class Adapter(torch.nn.Module):
            def __init__(self,*args):super().__init__();self.last_sources=[]
        with patch.object(APP,"NormalReference",return_value=object()),patch.object(APP,"load_inference_groups",return_value=[group]),\
             patch("multiview_rcnn_small.detector.SmallPathAdapter",Adapter),patch("multiview_rcnn_small.raw_runtime.propose_group",return_value={}) as raw:
            predictor=APP.FrozenSmall(path,"cpu");manifest=APP.read_json(predictor.apply(self.root/"applied","validation"))
        self.assertEqual(raw.call_args.kwargs["config"],self.raw["contract"]);self.assertEqual(raw.call_args.kwargs["grid_size"],160)
        self.assertEqual(self.mask_calls,[.7]);self.assertFalse(manifest["inference_gt_annotations_opened"])


if __name__=="__main__":unittest.main()
