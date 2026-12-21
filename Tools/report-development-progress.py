"""Refresh the current development report from completed epoch records only."""
from __future__ import annotations

import argparse
import datetime
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "Implement"))
from multiview_rcnn.dataset import read_json, write_json
from multiview_rcnn.validation import detection_selection_key


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--directory", type=Path, default=ROOT / "Data/output/development_20261112")
    args = parser.parse_args()
    directory = args.directory.resolve()
    status_path = directory / "status.json"
    status = read_json(status_path)
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    fig, axes = plt.subplots(2, 2, figsize=(12, 7), constrained_layout=True)
    for row, method in enumerate((3, 4)):
        info = status["methods"][str(method)]
        job = read_json(Path(info["job"]) / "status.json")
        run = Path(job["run_directory"])
        history_path = run / "training/history.json"
        info.update(status="trained_validation_review" if job["status"] == "trained" else job["status"],
                    run_directory=str(run), progress=job.get("progress"), test_predictions_deferred=True)
        if method==4:
            info["matched_mask_dice_representation"]="coarse80 feature-grid compatibility masks; not continuous ROI Dice"
        if not history_path.exists():
            info.update(completed_epochs=0,selected_epoch=None,best_validation_detection=None)
            for ax in axes[row]:
                ax.text(.5,.5,"Awaiting the first completed epoch",ha="center",transform=ax.transAxes)
                ax.set_title(f"Method {method}: {run.parent.name}")
            continue
        history = read_json(history_path)
        records = history["epochs"]
        selected = history["best_validation_detection"]
        best = max((r for r in records if "validation_detection" in r),
                   key=lambda r: detection_selection_key(r["validation_detection"]))
        info.update(status="trained_validation_review" if job["status"] == "trained" else job["status"],
                    run_directory=str(run), progress=job.get("progress"),
                    completed_epochs=len(records), selected_epoch=best["epoch"],
                    best_validation_detection=selected, test_predictions_deferred=True)
        epoch = [r["epoch"] for r in records]
        ax = axes[row, 0]
        ax.plot(epoch, [r["train_loss"] for r in records], label="Train loss", color="#2974ba")
        ax.plot(epoch, [r["validation_loss"] for r in records], label="Validation loss", color="#db7c24")
        ax.axvline(best["epoch"], color="#40524c", linestyle=":", label=f"Selected epoch {best['epoch']}")
        ax.set(title=f"Method {method}: loss ({run.parent.name})", xlabel="Completed epoch", ylabel="Mean loss")
        ax.legend(fontsize=8)
        quality = [r for r in records if "validation_detection" in r]
        ax = axes[row, 1]
        ax.plot([r["epoch"] for r in quality],
                [r["validation_detection"]["metrics"]["f1"] for r in quality],
                label="3D box F1 (IoU >= 0.5)", color="#147d64")
        ax.plot([r["epoch"] for r in quality],
                [r["validation_detection"]["metrics"]["presence_balanced_accuracy"] for r in quality],
                label="Volume presence balanced accuracy", color="#9361b0", alpha=.7)
        ax.scatter([best["epoch"]], [selected["metrics"]["f1"]], color="#147d64", zorder=3)
        ax.set(title=f"Method {method}: actual validation inference", xlabel="Completed epoch",
               ylabel="Score", ylim=(0, 1.05))
        ax.legend(fontsize=8, loc="lower right")
        for ax in axes[row]:
            ax.grid(alpha=.2)
            ax.spines[["top", "right"]].set_visible(False)

    now = datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).isoformat()
    fig.suptitle("Common protocol: 60 train / 20 validation / 20 test volumes\n"
                 "Validation checkpoints selected by actual 3D box detection; test inference deferred", fontsize=12)
    report_dir = directory / "reports"
    report_dir.mkdir(exist_ok=True)
    for suffix in ("png", "svg"):
        fig.savefig(report_dir / f"method3_4_validation_progress.{suffix}", dpi=170)
    plt.close(fig)
    common_path = directory / "common_2d_evaluation/summary.json"
    if common_path.exists():
        status["frozen_v1_common_2d_audit"] = read_json(common_path)
    status.update(updated_at=now, automation_status="PAUSED", continuation="current active task")
    status["handoff_notes"] = [
        "Frozen M1/M2 v1 test and selections are immutable. Good volume scores do not imply individual defect localization.",
        "Separate posthoc localization v2 experiments use TRAIN/VALIDATION only; prior test has already been seen.",
        "M3/M4 common-protocol trials use immutable source snapshots and defer all test predictions.",
        "M3 uses box representation; retain strict contour IoU .7 and report additional box IoU .5 metrics explicitly.",
        "Both v2 models completed40 epochs; active v3 has raw-signal features, instance-balanced RPN, and continuous box ROIs; M4 also has continuous mask ROIs.",
        "V3 resumed after1/2 completed epochs with bounded8-ROI sampling; same model/optimizer/RNG contracts and initialization metadata retained.",
        "M4 matched-mask Dice describes coarse80 compatibility masks, while native2D masks project fine local ROI cells.",
        "New initial_checkpoint warm starts reset optimizer/history; remove initial_checkpoint when resuming via resume_checkpoint.",
        "Current task is monitored directly. Heartbeat automation 1-4 is paused.",
    ]
    write_json(status_path, status)
    write_json(report_dir / "progress_snapshot.json", {
        "updated_at": now,
        "common_protocol": status["protocol"],
        "methods": {key: {name: value for name, value in info.items()
                           if name in {"status", "run_directory", "completed_epochs", "selected_epoch",
                                       "best_validation_detection", "test_metrics"}}
                    for key, info in status["methods"].items()},
        "test_reuse_disclosure": "The test set contains previously reported acquisitions; it is not a new blinded external test.",
        "plot": str(report_dir / "method3_4_validation_progress.png"),
    })
    print(str(report_dir / "method3_4_validation_progress.png"))
    for method in (3, 4):
        info = status["methods"][str(method)]
        quality=info.get('best_validation_detection')
        print(f"Method {method}: {info['completed_epochs']} completed, selected {info['selected_epoch']}, "
              f"validation 3D box F1 {quality['metrics']['f1'] if quality else None}")


if __name__ == "__main__":
    main()
