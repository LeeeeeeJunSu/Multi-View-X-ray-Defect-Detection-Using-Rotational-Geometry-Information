"""Atomic progress JSON survives transient Windows sharing locks."""
import concurrent.futures
import errno
import json
from pathlib import Path
import sys
import tempfile
import threading
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn import dataset


class AtomicJsonTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory(prefix="atomic JSON ")
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.path = self.root / "status.json"
        self.path.write_text('{"old":true}', encoding="utf-8")

    def temporary_files(self):
        return list(self.root.glob("status.json.*.tmp"))

    def test_transient_permission_errors_retry_and_publish_complete_json(self):
        original = Path.replace
        sources = []

        def replace(source, destination):
            sources.append(source)
            self.assertEqual(json.loads(self.path.read_text()), {"old": True})
            if len(sources) < 3:
                raise PermissionError(errno.EACCES, "temporary reader lock")
            return original(source, destination)

        with mock.patch.object(Path, "replace", replace), mock.patch.object(dataset.time, "sleep") as sleep:
            dataset.write_json(self.path, {"epoch": 10, "message": "학습"})
        self.assertEqual(len(sources), 3)
        self.assertEqual(len(set(sources)), 1)
        self.assertEqual(sleep.call_count, 2)
        self.assertEqual(json.loads(self.path.read_text(encoding="utf-8")), {"epoch": 10, "message": "학습"})
        self.assertEqual(self.temporary_files(), [])

    def test_windows_sharing_error_is_retried_even_without_permission_subclass(self):
        original = Path.replace
        calls = []

        def replace(source, destination):
            calls.append(source)
            if len(calls) == 1:
                error = OSError("sharing violation")
                error.winerror = 32
                raise error
            return original(source, destination)

        with mock.patch.object(Path, "replace", replace), mock.patch.object(dataset.time, "sleep"):
            dataset.write_json(self.path, {"epoch": 11})
        self.assertEqual(len(calls), 2)
        self.assertEqual(json.loads(self.path.read_text()), {"epoch": 11})
        self.assertEqual(self.temporary_files(), [])

    def test_permanent_permission_error_preserves_target_and_cleans_own_temp(self):
        with mock.patch.object(Path, "replace", side_effect=PermissionError(errno.EACCES, "locked")) as replace:
            with mock.patch.object(dataset.time, "sleep") as sleep:
                with self.assertRaises(PermissionError):
                    dataset.write_json(self.path, {"new": True})
        self.assertEqual(replace.call_count, 8)
        self.assertEqual(sleep.call_count, 7)
        self.assertEqual(json.loads(self.path.read_text()), {"old": True})
        self.assertEqual(self.temporary_files(), [])

    def test_nonretryable_error_fails_immediately_and_preserves_target(self):
        with mock.patch.object(Path, "replace", side_effect=OSError(errno.ENOSPC, "disk full")) as replace:
            with mock.patch.object(dataset.time, "sleep") as sleep:
                with self.assertRaises(OSError) as failure:
                    dataset.write_json(self.path, {"new": True})
        self.assertEqual(failure.exception.errno, errno.ENOSPC)
        self.assertEqual(replace.call_count, 1)
        sleep.assert_not_called()
        self.assertEqual(json.loads(self.path.read_text()), {"old": True})
        self.assertEqual(self.temporary_files(), [])

    def test_simultaneous_writers_have_private_temps_and_publish_valid_json(self):
        original = Path.replace
        barrier = threading.Barrier(2)
        mutex = threading.Lock()
        sources = []

        def replace(source, destination):
            with mutex:
                first_attempt = source not in sources
                sources.append(source)
            # Both temporary files must exist at the same time. A shared temp
            # would lose one pending payload or fail the second replacement.
            if first_attempt:
                barrier.wait(timeout=10)
            return original(source, destination)

        values = [{"writer": index, "payload": [index] * 1000} for index in (1, 2)]
        with mock.patch.object(Path, "replace", replace):
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
                futures = [pool.submit(dataset.write_json, self.path, value) for value in values]
                for future in futures:
                    future.result(timeout=15)
        self.assertEqual(len(set(sources)), 2)
        self.assertIn(json.loads(self.path.read_text()), values)
        self.assertEqual(self.temporary_files(), [])

    def test_generic_replacement_retries_opaque_checkpoint_files(self):
        source = self.root / "checkpoint.pt.tmp"
        target = self.root / "checkpoint.pt"
        source.write_bytes(b"new model weights")
        target.write_bytes(b"old model weights")
        original = Path.replace
        attempts = []

        def replace(path, destination):
            attempts.append(path)
            if len(attempts) < 3:
                raise PermissionError(errno.EACCES, "reader holds checkpoint")
            return original(path, destination)

        with mock.patch.object(Path, "replace", replace), mock.patch.object(dataset.time, "sleep"):
            dataset.replace_file_with_retry(source, target)
        self.assertEqual(len(attempts), 3)
        self.assertEqual(target.read_bytes(), b"new model weights")
        self.assertFalse(source.exists())

    def test_unserializable_value_preserves_target_without_temporary_file(self):
        with self.assertRaises(ValueError):
            dataset.write_json(self.path, {"loss": float("nan")})
        self.assertEqual(json.loads(self.path.read_text()), {"old": True})
        self.assertEqual(self.temporary_files(), [])


if __name__ == "__main__":
    unittest.main()
