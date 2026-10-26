"""Import a completed portable capture without modifying the supplied source folder."""
import argparse
import hashlib
import json
import ntpath
import os
from pathlib import Path
import shutil
import sys
from datetime import datetime, timezone

def read_json(path):
    with Path(path).open("r", encoding="utf-8-sig") as stream:
        value = json.load(stream)
    if not isinstance(value, dict):
        raise ValueError(f"Expected a JSON object: {path}")
    return value

def write_json(path, value):
    path = Path(path)
    temporary = path.with_name(path.name + ".import.tmp")
    with temporary.open("w", encoding="utf-8", newline="\n") as stream:
        json.dump(value, stream, ensure_ascii=False, indent=2, allow_nan=False)
        stream.write("\n")
        stream.flush()
        os.fsync(stream.fileno())
    os.replace(temporary, path)

def digest(path):
    result = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(block)
    return result.hexdigest()

def windows_path(path):
    text = str(path).replace("/", "\\")
    if text.startswith("\\\\?\\UNC\\"):
        text = "\\\\" + text[8:]
    elif text.startswith("\\\\?\\"):
        text = text[4:]
    return ntpath.normpath(text)

def windows_key(path):
    return ntpath.normcase(windows_path(path))

def contained_file(path, directory):
    path = Path(path).resolve(strict=True)
    if not path.is_file() or not path.is_relative_to(directory):
        raise ValueError(f"Capture dependency escapes its run folder: {path}")
    return path

def import_capture(source, destination):
    source = source.resolve(strict=True)
    if (source / "dataset.json").is_file():
        source_run = source
    else:
        pointer = read_json(source / "latest.json")
        if pointer.get("status") != "complete":
            raise ValueError("The source latest.json must name a completed capture.")
        source_run = (source / pointer["dataset_path"]).resolve(strict=True).parent
        if not source_run.is_relative_to(source):
            raise ValueError("Source latest.json escapes the supplied source folder.")
    dataset = read_json(source_run / "dataset.json")
    expected = dataset.get("acquisitions_expected")
    if dataset.get("status") != "complete" or dataset.get("engine") != "RigelSim.GGEMS":
        raise ValueError("Import requires a complete RigelSim.GGEMS capture.")
    if not isinstance(expected, int) or expected <= 0 or dataset.get("acquisitions_completed") != expected:
        raise ValueError("The completed capture count is invalid.")
    if len(dataset.get("acquisitions", [])) != expected:
        raise ValueError("The acquisition list does not match the capture count.")
    destination = destination.resolve()
    if destination == source_run or destination.is_relative_to(source_run) or source_run.is_relative_to(destination):
        raise ValueError("Import destination must not overlap the source run.")
    target = destination / source_run.name
    if target.exists():
        raise FileExistsError(f"An existing capture will not be overwritten: {target}")
    original_root = dataset.get("run_root", "")
    if not original_root:
        first = dataset["volumes"][0]["volume_path"]
        token = "\\" + source_run.name + "\\"
        normalized = first.replace("/", "\\")
        if token.lower() not in normalized.lower():
            raise ValueError("Cannot determine the original capture run root.")
        index = normalized.lower().index(token.lower())
        original_root = normalized[:index + len(token) - 1]
    old_key = windows_key(original_root)
    remapped_sources = {}
    provenance = []
    for volume in dataset["volumes"]:
        item = {"volume_id": volume["id"]}
        for original, archived in (("source_volume", "volume_path"),
                                   ("source_metadata", "metadata_path"),
                                   ("source_defects", "defects_path")):
            old = volume.get(original)
            local = volume.get(archived)
            if old and local:
                local_key = windows_key(local)
                if not local_key.startswith(old_key + "\\"):
                    raise ValueError(f"Archived volume dependency is outside the run: {local}")
                relative = local_key[len(old_key) + 1:]
                replacement = str(target.joinpath(*relative.split("\\")))
                remapped_sources[windows_key(old)] = replacement
                item[original] = old
                item["local_" + original] = replacement
        provenance.append(item)

    def relocate(value):
        if isinstance(value, dict):
            return {key: relocate(child) for key, child in value.items()}
        if isinstance(value, list):
            return [relocate(child) for child in value]
        if isinstance(value, str) and (ntpath.isabs(value) or value.startswith("\\\\?\\")):
            key = windows_key(value)
            if key in remapped_sources:
                return remapped_sources[key]
            if key == old_key:
                return str(target)
            if key.startswith(old_key + "\\"):
                # Preserve actual spelling, including case, after the normalized old prefix.
                text = windows_path(value)
                relative = text[len(windows_path(original_root)):].lstrip("\\")
                return str(target.joinpath(*relative.split("\\")))
        return value

    source_files = []
    for item in source_run.rglob("*"):
        if item.is_symlink() or (hasattr(item, "is_junction") and item.is_junction()):
            raise ValueError(f"Capture input must not contain a link/junction: {item}")
        if item.is_file():
            source_files.append(item)
    destination.mkdir(parents=True, exist_ok=True)
    print(f"Importing {len(source_files)} files; {expected} captures -> {target}", flush=True)
    shutil.copytree(source_run, target, copy_function=shutil.copy2)
    json_count = 0
    for item in source_files:
        if item.suffix.lower() == ".json":
            local = target / item.relative_to(source_run)
            write_json(local, relocate(read_json(item)))
            json_count += 1
    local_dataset = read_json(target / "dataset.json")
    projections_path = contained_file(local_dataset["projections_manifest"], target)
    projections = read_json(projections_path)
    if projections.get("status") != "complete" or len(projections.get("projections", [])) != expected:
        raise ValueError("The copied projection index is not complete.")
    verified_files = 0
    verified_bytes = 0
    for item in source_files:
        if item.suffix.lower() == ".json":
            continue
        local = target / item.relative_to(source_run)
        if item.stat().st_size != local.stat().st_size or digest(item) != digest(local):
            raise ValueError(f"Imported binary differs from the source: {local}")
        verified_files += 1
        verified_bytes += local.stat().st_size
        if verified_files % 2000 == 0:
            print(f"Verified copied binaries: {verified_files}", flush=True)
    checked_channels = 0
    for acquisition in local_dataset["acquisitions"]:
        if acquisition.get("status") != "complete":
            raise ValueError("An imported acquisition is incomplete.")
        result_path = contained_file(acquisition["result"], target)
        contained_file(acquisition["job"], target)
        result = read_json(result_path)
        if result.get("status") != "complete":
            raise ValueError(f"A capture result is not complete: {result_path}")
        hashes = result.get("output_sha256", {})
        if len(hashes) != 7:
            raise ValueError(f"Expected seven committed TIFF hashes: {result_path}")
        for name, expected_hash in hashes.items():
            if Path(name).name != name or not name.lower().endswith(".tiff"):
                raise ValueError("Invalid detector channel filename in the capture hash record.")
            channel = contained_file(result_path.parent / name, target)
            if digest(channel) != expected_hash:
                raise ValueError(f"Committed detector channel hash mismatch: {channel}")
            checked_channels += 1
    report = {
        "status": "complete",
        "imported_at": datetime.now(timezone.utc).isoformat(),
        "source_directory": str(source_run),
        "original_run_root": original_root,
        "local_run_root": str(target),
        "source_preserved": True,
        "volumes": len(local_dataset["volumes"]),
        "acquisitions": expected,
        "rebased_json_files": json_count,
        "verified_binary_files": verified_files,
        "verified_binary_bytes": verified_bytes,
        "verified_committed_tiff_channels": checked_channels,
        "original_volume_provenance": provenance,
    }
    write_json(target / "import_report.json", report)
    write_json(destination / "latest.json", {"status": "complete", "dataset_path": target.name + "/dataset.json"})
    print(json.dumps({key: report[key] for key in ("status", "local_run_root", "volumes", "acquisitions",
                                                  "verified_committed_tiff_channels")}, ensure_ascii=False), flush=True)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    try:
        import_capture(args.source, args.destination)
    except Exception as error:
        print(f"Import failed; existing data and source are preserved: {error}", file=sys.stderr)
        raise SystemExit(1)

