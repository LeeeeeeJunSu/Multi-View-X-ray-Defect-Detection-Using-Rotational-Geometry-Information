"""Unified application routing keeps frozen settings and paths intact."""
import importlib.util
import hashlib
import json
from pathlib import Path
import tempfile
import unittest

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location("improved_launcher",ROOT/"Tools/run-improved-method.py")
tool=importlib.util.module_from_spec(spec);spec.loader.exec_module(tool)


class ImprovedLauncherTests(unittest.TestCase):
    def fixture(self,root):
        selection=root/"selected profile.json";selection.write_text("{}",encoding="utf-8")
        entries={key:{"selection":{"path":selection.name,"sha256":hashlib.sha256(selection.read_bytes()).hexdigest()}}
                 for key in tool.DEFAULT_PROFILES.values()}
        manifest=root/"deployment.json";manifest.write_text(json.dumps({"methods":entries}),encoding="utf-8")
        return manifest,selection

    def test_all_four_profiles_route_to_their_frozen_apply_tools(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);manifest,selection=self.fixture(root)
            for method in (1,2,3,4):
                command=tool.build_command(manifest,method,root/"output with spaces",volume_ids=["volume_0002","volume_0052"])
                expected=f"apply-method{method}-localization.py" if method in (1,2) else "apply-rcnn-profile.py"
                self.assertEqual(Path(command[1]).name,expected)
                self.assertEqual(command[command.index("--selection")+1],str(selection))
                self.assertEqual(command[command.index("--partition")+1],"test")
                self.assertEqual(command[-3:],["--volume-ids","volume_0002","volume_0052"])

    def test_selection_tamper_and_unregistered_profile_are_rejected(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);manifest,selection=self.fixture(root)
            selection.write_text("changed",encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"hash changed"):tool.build_command(manifest,3,root/"out")
            data=json.loads(manifest.read_text(encoding="utf-8"));data["methods"].pop("method4_final")
            manifest.write_text(json.dumps(data),encoding="utf-8")
            with self.assertRaisesRegex(ValueError,"no registered"):tool.build_command(manifest,4,root/"out")

    def test_device_override_cannot_change_frozen_seg_precision(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);manifest,_=self.fixture(root)
            with self.assertRaisesRegex(ValueError,"precision"):tool.build_command(manifest,2,root/"out",device="cpu")
            command=tool.build_command(manifest,4,root/"out",device="cpu")
            self.assertEqual(command[command.index("--device")+1],"cpu")

    def test_optional_small_defect_profile_is_explicit_and_method2_only(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);manifest,selection=self.fixture(root)
            with self.assertRaisesRegex(ValueError,"no registered"):
                tool.build_command(manifest,2,root/"out",sensitivity=True)
            data=json.loads(manifest.read_text(encoding="utf-8"));data["methods"]["method2_sensitivity"]=data["methods"]["method2_v3"]
            manifest.write_text(json.dumps(data),encoding="utf-8")
            command=tool.build_command(manifest,2,root/"out",sensitivity=True)
            self.assertEqual(Path(command[1]).name,"apply-method2-sensitivity.py")
            with self.assertRaisesRegex(ValueError,"only for method2"):
                tool.build_command(manifest,3,root/"out",sensitivity=True)

    def test_registered_small_object_m3_routes_to_its_own_verified_runtime(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);manifest,selection=self.fixture(root)
            selection.write_text(json.dumps({'schema':'small_raw_extension_frozen_v1','method':3}),encoding='utf-8')
            data=json.loads(manifest.read_text(encoding='utf-8'));data['methods']['method3_small']={'selection':{'path':selection.name,'sha256':hashlib.sha256(selection.read_bytes()).hexdigest()}};data['recommended']={'3':'method3_small'}
            manifest.write_text(json.dumps(data),encoding='utf-8')
            command=tool.build_command(manifest,3,root/'out',device='cuda')
            self.assertEqual(Path(command[1]).name,'apply-small-rcnn.py');self.assertEqual(command[2],'apply')


if __name__=="__main__":unittest.main()
