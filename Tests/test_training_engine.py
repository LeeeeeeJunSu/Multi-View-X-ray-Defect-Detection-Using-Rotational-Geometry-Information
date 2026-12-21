"""Exercise the compiled Neuro-T client against a local deterministic HTTP server.

Usage: python Tests/test_training_engine.py Build/Debug/training_tests.exe
All artifacts stay below the executable's training_http_tests directory.
"""

import json
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import subprocess
import sys
import threading
import uuid


def run_case(executable, case):
    root = executable.parent / "training_http_tests" / f"{case}_{uuid.uuid4().hex}"
    task = root / "task_한글"
    task.mkdir(parents=True)
    state = {"posts": 0, "polls": 0, "canceled": False}
    properties = {
        "task_directory": {"type": "string"},
        "output_directory": {"type": "string"},
        "model_type": {"enum": ["ANC", "SEG"]},
        "network_type": {"enum": ["compact", "normal", "heavy"]},
        "input_size": {"type": "array"},
        "epochs": {"type": "integer"},
        "no_augmentation": {"type": "boolean"},
    }
    schema = {
        "paths": {"/task/train/quick": {"post": {"requestBody": {"content": {
            "application/json": {"schema": {"$ref": "#/components/schemas/Body"}}
        }}}}},
        "components": {"schemas": {
            "Body": {"properties": {"params": {"$ref": "#/components/schemas/Params"}}},
            "Params": {"properties": properties,
                       "required": ["task_directory", "output_directory", "model_type", "network_type"]},
        }},
    }

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def respond(self, value, status=200):
            payload = json.dumps(value).encode()
            self.send_response(status)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            self.wfile.write(payload)

        def do_GET(self):
            if self.path == "/openapi.json":
                self.respond(schema)
                return
            if self.path != "/task/all":
                self.respond({}, 404)
                return
            state["polls"] += 1
            if case == "missing_id":
                self.respond([{"task_id": "unrelated", "status": "COMPLETED"}])
                return
            status = ("CANCELED" if state["canceled"] else "FAILED" if case == "failed"
                      else "COMPLETED" if case != "timeout" and state["polls"] >= 3 else "RUNNING")
            self.respond([{"task_id": "test_task", "status": status,
                           "error_code": "TEST_FAILURE", "error_detail": "expected failure",
                           "progress": 0.5}])

        def do_POST(self):
            state["posts"] += 1
            params = json.loads(self.rfile.read(int(self.headers["Content-Length"])))['params']
            state["params"] = params
            if case == "rejected":
                self.respond({"detail": "rejected"}, 422)
                return
            output = Path(params["output_directory"])
            output.mkdir()
            result_directory = output / "result" if case in ("nested_result", "nested_preferred") else output
            result_directory.mkdir(exist_ok=True)
            # Artifacts intentionally appear before completion: the client must keep polling.
            (result_directory / "model.net").write_bytes(b"contract-test-model")
            (result_directory / "metrics.json").write_text('{"test":true}', encoding="utf-8")
            (result_directory / "predict_result.json").write_text('{"data":[]}', encoding="utf-8")
            (output / "recipe.json").write_text('{"model_type":"SEG"}', encoding="utf-8")
            if case == "nested_preferred":
                (output / "model.net").write_bytes(b"legacy-root-model")
                (output / "metrics.json").write_text('{"legacy":true}', encoding="utf-8")
            self.respond({"task_id": "test_task"})

        def do_PATCH(self):
            state["canceled"] = self.path == "/task/test_task/cancel"
            self.respond({"task_id": "test_task"})

    server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    worker = threading.Thread(target=server.serve_forever, daemon=True)
    worker.start()
    try:
        result = subprocess.run([str(executable), str(root), str(server.server_port), str(task)],
                                capture_output=True, timeout=40)
    finally:
        server.shutdown()
        server.server_close()
        worker.join()
    report_path = root / "training.json"
    assert report_path.is_file(), (
        case, "Client exited before writing its training report", result.returncode,
        result.stdout.decode(errors="replace"), result.stderr.decode(errors="replace"))
    report = json.loads(report_path.read_text(encoding="utf-8"))
    assert state["posts"] == 1, (case, "POST must never be retried")
    assert state["params"]["task_directory"] == str(task), "Unicode task path changed"
    assert state["params"]["epochs"] == 1
    assert state["params"]["network_type"] == "normal"
    assert "batch_size" not in state["params"] and "learning_rate" not in state["params"]
    if case in ("success", "nested_result", "nested_preferred"):
        assert result.returncode == 0 and state["polls"] >= 3, result.stderr.decode(errors="replace")
        assert report["status"] == "complete" and not report["task_may_be_running"]
        output = root / "engine"
        result_directory = output if case == "success" else output / "result"
        for key, filename in (("model", "model.net"), ("metrics", "metrics.json"),
                              ("predict_result", "predict_result.json")):
            assert Path(report["artifacts"][key]) == result_directory / filename, (case, key)
            assert Path(report["artifacts"][key]).is_file(), (case, key)
        assert Path(report["artifacts"]["recipe"]) == output / "recipe.json", case
    else:
        assert result.returncode != 0 and report["status"] == "failed", case
        if case in ("failed", "rejected", "timeout"):
            assert not report["task_may_be_running"], case
        if case == "missing_id":
            assert report["task_may_be_running"], "Unrelated completed task incorrectly satisfied completion"
        if case == "timeout":
            assert state["canceled"], "Timed out task was not canceled"
    print(f"PASS {case}")


if __name__ == "__main__":
    binary = Path(sys.argv[1]).resolve(strict=True)
    for scenario in ("success", "nested_result", "nested_preferred", "failed", "rejected", "missing_id", "timeout"):
        run_case(binary, scenario)
