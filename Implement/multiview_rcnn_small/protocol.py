"""Explicit whole-volume development splits shared by all four methods.

No random partition is generated here. This loader enforces the frozen protocol
and keeps every photon variant of the same source volume in the same split.
"""
import hashlib
import json
from pathlib import Path


def _read(path):
    with Path(path).open(encoding="utf-8-sig") as stream:
        return json.load(stream)


def _resolve(parent, value):
    if not isinstance(value, str) or not value:
        raise ValueError("Protocol source paths must be nonempty strings")
    value = Path(value)
    return (value if value.is_absolute() else parent / value).resolve()


def validate_protocol(document, groups, parent=None):
    """Return train/validation/test IDs after validating provenance and coverage.

    ``groups`` are the dictionaries returned by dataset.load_groups. Repeated
    volume IDs are permitted for photon variants, but their labels must agree.
    A protocol source_dataset_sha256, when supplied, is verified before use.
    """
    parent = Path(parent or ".").resolve()
    if (not isinstance(document, dict) or type(document.get("schema_version")) is not int
            or document["schema_version"] != 1):
        raise ValueError("Expected frozen protocol schema_version 1")
    if document.get("split_unit") != "whole_volume":
        raise ValueError("Protocol split_unit must be whole_volume")
    if document.get("status") != "frozen_development_protocol":
        raise ValueError("Protocol must be explicitly frozen before development")
    splits = {}
    for split in ("train", "validation", "test"):
        values = document.get(split + "_volume_ids")
        if (not isinstance(values, list) or not values
                or any(not isinstance(value, str) or not value for value in values)
                or len(set(values)) != len(values)):
            raise ValueError(f"Protocol {split}_volume_ids must be nonempty, unique source IDs")
        splits[split] = sorted(values)
    names = tuple(splits)
    for index, first in enumerate(names):
        for second in names[index+1:]:
            if set(splits[first]) & set(splits[second]):
                raise ValueError("Protocol train, validation and test volumes overlap")
    source = _resolve(parent, document.get("source_data_generation_directory"))
    truth = {}
    for group in groups:
        identifier = group.get("volume_id")
        if not isinstance(identifier, str) or not identifier:
            raise ValueError("Source groups require explicit volume IDs")
        if not isinstance(group.get("defects"), list):
            raise ValueError("Protocol requires certified defect annotations, including [] for normal")
        metadata = _resolve(parent, group.get("metadata_path"))
        if not metadata.is_relative_to(source):
            raise ValueError("Source group does not belong to the frozen protocol acquisition")
        defective = bool(group["defects"])
        if identifier in truth and truth[identifier] != defective:
            raise ValueError("Photon variants disagree about volume defect availability")
        truth[identifier] = defective
    selected = set().union(*(set(values) for values in splits.values()))
    if selected != set(truth):
        raise ValueError("Frozen protocol must cover exactly the selected source volumes")
    declared = document.get("class_counts")
    if declared is not None:
        if not isinstance(declared, dict):
            raise ValueError("Protocol class_counts must be an object")
        for split, ids in splits.items():
            actual = {"normal": sum(not truth[value] for value in ids),
                      "defective": sum(truth[value] for value in ids), "total": len(ids)}
            expected = declared.get(split)
            if (not isinstance(expected, dict) or any(isinstance(expected.get(key), bool)
                    or not isinstance(expected.get(key), int) or expected[key] != value
                    for key, value in actual.items())):
                raise ValueError(f"Protocol {split} class counts differ from source annotations")
    if document.get("source_dataset_sha256"):
        source_dataset = _resolve(parent, document.get("source_dataset"))
        if source_dataset != source / "dataset.json":
            raise ValueError("Protocol source_dataset is not its declared acquisition manifest")
        digest = hashlib.sha256(source_dataset.read_bytes()).hexdigest()
        if digest != document["source_dataset_sha256"]:
            raise ValueError("Frozen source dataset SHA256 has changed")
    return splits


def load_protocol(path, groups):
    """Load one explicit frozen JSON and return canonical sorted split IDs."""
    path = Path(path).resolve()
    return validate_protocol(_read(path), groups, path.parent)
