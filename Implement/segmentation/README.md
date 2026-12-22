# Method 2 shared PyTorch segmentation backend

This backend uses one residual U-Net for all views. It produces detector-pixel
probabilities and fuses them in 3D using calibrated projection geometry.
The angle-specific Neuro-T SEG implementation uses separate models. The
PyTorch backend can run on prepared data without NeuroR.

## Inputs and training

Run the examples from the repository root. Install the dependencies listed
in [requirements.txt](requirements.txt). Supply the local development
protocol, normal reference and prepared source files before running the
training tools. The repository does not contain these run outputs.

The frozen whole-volume protocol is
`Data/output/development_20261112/protocol.json`: 60 TRAIN, 20 VALIDATION, 20 TEST.
The development cache only requires TRAIN and VALIDATION images and labels.
TEST images and annotations are not needed for development preparation.

Each native 256 x 256 input has four channels: clipped normal-TRAIN z-score,
fixed-window gray intensity, sine angle and cosine angle. The reference is fit
from the 30 normal TRAIN volumes only. Labels are the union of analytic
detector-center-ray intersections with the nominal world-coordinate 3D defects.
No synthetic or shifted boxes are used.

The residual U-Net uses GroupNorm, base width 16 and three downsampling levels.
Training mixes foreground-centered 128 x 128 patches with certified normal
patches. The loss is foreground-weighted BCE (positive weight 64) plus soft
Dice on positive samples. Empty normals receive BCE supervision. Full native
images are used for validation. `best.pt` is selected by foreground validation
pixel Dice; `latest.pt` includes optimizer, scaler, RNG and history for resume.

Example commands, run from the repository root:

```powershell
python Tools/develop-method2.py prepare
python Tools/develop-method2.py train --output Data/output/development_20261112/method2/new_trial --epochs 20
python Tools/develop-method2.py validate-3d --predictions Data/output/development_20261112/method2/new_trial/best_validation_predictions.json --output Data/output/development_20261112/method2/new_trial/validation_3d
```

Raw float32 detector probabilities are fused across every acquired view, without
a 2D threshold. Valid camera observations normalize each voxel. Validation
compares camera-only support fractions 0.5, 0.75 and 1.0; unsupported predictions
are zero, while all GT remains in the metric domain. Separate presence and
localization thresholds are selected on VALIDATION and combined by a volume
presence gate. The default freeze gates are presence balanced accuracy >= 0.8
and foreground voxel Dice >= 0.427. `freeze` writes model/reference/protocol
hashes before `evaluate-frozen` can open TEST. A completed TEST evaluation cannot
be rerun through that selection.

Report the grid resolution alongside voxel Dice. Presence is a volume-level
metric. A correct presence classification does not establish that every
individual defect was detected. Compare physical centers separately.

Targeted tests:

```powershell
python -m unittest discover -s Tests -p 'test_segmentation*.py' -v
```

The tests cover real-gradient foreground/normal overfit, empty-normal loss,
image/mask mapping, missing-TEST development preparation, optimizer resume,
full-resolution raw prediction, geometry, coverage normalization, strict
thresholds and independent validation profiles.

## Small-object sampling experiment

The optional `--positive-sampling component --patch-size 64` profile selects a
TRAIN foreground component uniformly before choosing a patch center. The
default pixel sampler remains unchanged. Uniform pixels favor a 6mm object
over a 2mm object by roughly its projected area ratio; the component sampler
removes that selection bias. Connected overlapping annotations remain a single
component. The sampler never opens validation or test annotations, and its
policy is recorded in the optimizer-resume contract. Install the optional
training/report dependencies with `pip install -r Implement/segmentation/requirements.txt`.

## Applying frozen models

`Tools/apply-improved-method.py` predicts on completed source groups using the
accepted frozen selection, without training, calibration, GT reads or metric
recomputation. Method 1 consumes the saved continuous ANC CAM volumes; Method 2
loads the detector images and forwards only image tensors through its U-Net.

```powershell
python Tools/apply-improved-method.py --method1 --selection Data/output/development_20261112/method1/frozen_selection.json --partition test --output Data/output/development_20261112/applied_method1_test
python Tools/apply-improved-method.py --method2 --selection Data/output/development_20261112/method2/frozen_selection.json --partition test --output Data/output/development_20261112/applied_method2_test --device cuda
```

The default partition is `test`. `--partition train`, `validation`
or `all` and optional `--volume-ids` filter the registered
completed source volumes; IDs outside the requested partition are rejected.
The output directory must be new or empty. CPU inference is available with
`--device cpu`; the accepted original Method 2 evaluation used CUDA AMP.

Each new application exports soft scores, binary masks, world-mm metadata,
camera coverage, presence decisions and file SHA provenance. The standalone
`Data/output/development_20261112/improved_methods.json` manifest links the
accepted selections/evaluations and their new application outputs. The tool
checks the selection SHA against its completed frozen evaluation report;
`--selection-sha256` can supply the expected hash for a selection distributed
without that report. It rejects changes to referenced model/reference/protocol
files. Both accepted selections and their original results remain unchanged.

The application tests check that inference is independent of test annotations.

```powershell
python -m unittest discover -s Tests -p test_improved_application.py -v
```
