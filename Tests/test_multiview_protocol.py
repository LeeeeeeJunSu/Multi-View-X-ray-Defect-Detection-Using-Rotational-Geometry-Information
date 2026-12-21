"""Frozen split contracts reject source mismatch and cross-split leakage."""
import copy
import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.protocol import load_protocol, validate_protocol


class FrozenProtocolTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix="frozen protocol ")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.source = self.root / "capture"
        self.source.mkdir()
        manifest = self.source / "dataset.json"
        manifest.write_text('{"status":"complete"}', encoding="utf-8")
        self.groups = [{"volume_id":f"v{index}","defects":[] if index%2==0 else [{"id":"sphere"}],
                        "metadata_path":str(self.source / f"v{index}" / "volume.json"),"photons":100}
                       for index in range(6)]
        self.document = {"schema_version":1,"status":"frozen_development_protocol","split_unit":"whole_volume",
            "source_data_generation_directory":str(self.source),"source_dataset":str(manifest),
            "source_dataset_sha256":hashlib.sha256(manifest.read_bytes()).hexdigest(),
            "train_volume_ids":["v1","v0"],"validation_volume_ids":["v2","v3"],"test_volume_ids":["v4","v5"],
            "class_counts":{key:{"normal":1,"defective":1,"total":2} for key in ("train","validation","test")}}

    def test_frozen_ids_canonicalize_without_resampling_photon_variants(self):
        variants = self.groups + [{**group,"photons":200} for group in self.groups]
        result = validate_protocol(self.document, variants)
        self.assertEqual(result, {"train":["v0","v1"],"validation":["v2","v3"],"test":["v4","v5"]})

    def test_load_relative_provenance_paths(self):
        document = copy.deepcopy(self.document)
        document["source_data_generation_directory"] = "capture"
        document["source_dataset"] = "capture/dataset.json"
        path = self.root / "protocol.json"
        path.write_text(json.dumps(document),encoding="utf-8")
        self.assertEqual(load_protocol(path,self.groups)["test"],["v4","v5"])

    def test_overlap_and_duplicate_ids_are_rejected(self):
        for values in (["v0","v0"],["v0","v4"]):
            document = copy.deepcopy(self.document)
            document["train_volume_ids"] = values
            with self.subTest(values=values),self.assertRaises(ValueError):
                validate_protocol(document,self.groups)

    def test_incomplete_and_unknown_volume_coverage_are_rejected(self):
        for groups in (self.groups[:-1],self.groups+[{**self.groups[0],"volume_id":"unexpected"}]):
            with self.subTest(count=len(groups)),self.assertRaisesRegex(ValueError,"exactly"):
                validate_protocol(self.document,groups)

    def test_class_counts_cannot_be_silently_changed(self):
        groups=copy.deepcopy(self.groups);groups[0]["defects"]=[{"id":"unexpected defect"}]
        with self.assertRaisesRegex(ValueError,"class counts"):
            validate_protocol(self.document,groups)

    def test_inconsistent_labels_across_photon_variants_rejected(self):
        variants=self.groups+[{**self.groups[0],"defects":[{"id":"different"}],"photons":200}]
        with self.assertRaisesRegex(ValueError,"Photon variants"):
            validate_protocol(self.document,variants)

    def test_different_acquisition_and_mutated_manifest_are_rejected(self):
        groups=copy.deepcopy(self.groups);groups[0]["metadata_path"]=str(self.root/'different/v0/volume.json')
        with self.assertRaisesRegex(ValueError,"acquisition"):
            validate_protocol(self.document,groups)
        (self.source/'dataset.json').write_text('{"status":"different"}',encoding='utf-8')
        with self.assertRaisesRegex(ValueError,"SHA256"):
            validate_protocol(self.document,self.groups)

    def test_unfrozen_or_wrong_split_unit_are_rejected(self):
        for key,value in (("status","draft"),("split_unit","view"),("schema_version",2),("schema_version",True)):
            document={**self.document,key:value}
            with self.subTest(field=key),self.assertRaises(ValueError):
                validate_protocol(document,self.groups)

    def test_missing_annotation_availability_is_not_normal(self):
        groups=copy.deepcopy(self.groups);groups[0].pop("defects")
        with self.assertRaisesRegex(ValueError,"certified"):
            validate_protocol(self.document,groups)


if __name__ == "__main__":
    unittest.main()
