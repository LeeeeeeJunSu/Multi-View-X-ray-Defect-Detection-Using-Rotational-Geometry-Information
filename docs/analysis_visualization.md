# GT 기반 결과 분석과 시각화

`analysis_visualization.exe`는 데이터 생성의 완료된 촬영 목록과 메소드 1·2의 완료된 추론 결과를 비교한다. 볼륨·광자 수별 2D/3D 지표와 미리보기를 저장하며 입력·GT·모델 결과를 다른 폴더로 복사하지 않는다. 인자 없이 `Data/input/analysis_visualization/config.json`을 읽으며 이 입력 폴더에는 `config.json`만 둔다.

## 입력 조건

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `analyze`는 지표·대시보드 생성, `validate`는 입력만 검증 |
| `data_generation_directory` | 데이터 생성의 특정 실행 폴더 또는 `latest.json`이 있는 출력 루트 |
| `method_results` | 분석할 `{ "name": "method1", "directory": "../../output/method_1" }` 항목 목록 |
| `output_directory` | 결과 루트; 기본 `../../output/analysis_visualization` |
| `score_threshold` | 보조 `score_metrics`의 점수 이진화 임계값; 기본 0.5 |

상대 경로는 Config 폴더 기준이다. 기본값은 데이터 생성과 메소드 1·2의 출력 루트를 읽는다. 한 메소드만 분석하려면 `method_results`에 해당 항목만 둔다.

`data_generation_directory`와 각 `method_results[].directory`에 특정 실행 폴더 또는 출력 루트를 지정한다. 출력 루트의 `latest.json`은 마지막 완료 실행의 `dataset_path`를 가리킨다. 메소드 결과의 `source_data_generation_directory`는 선택한 촬영 실행과 같아야 한다. 볼륨·광자 수·시점별 연결이 완전해야 하며 실패·진행 중·검증만 수행한 메소드 결과는 거부한다.

메소드 1·2의 기본 C++ 설정은 완료된 AIE 전처리 결과로 학습과 추론을 수행하는 `train_infer`다. 기본 `normalized_volume`에는 최종 마스크가 없으므로 마스크 분석에는 `reconstruction_output: "detection"`으로 완료한 결과를 사용한다. 기존 모델을 사용하는 `infer`도 분석할 수 있다. `preprocessed_image_path`를 사용한 메소드 결과는 완료된 Rigel AIE manifest의 원본 촬영·볼륨·광자 수·시점·기하·GT 출처와 이미지 경로를 검증한다. GT는 원본 촬영 기하에서 계산하고 미리보기에는 실제 AIE 입력을 사용한다. `execution_mode: "validate"`는 분석 입력만 검사하며 결과를 만들지 않고, `analyze`는 지표와 대시보드를 생성한다. 모델 준비와 메소드 결과 계약은 [메소드 1·2 구현 가이드](implementation.md)를 참고한다.

## GT와 좌표

2D GT는 기록된 구·회전 타원체와 이상적 점 광원의 광선 교차를 각 검출기 픽셀 중심에서 계산한다. 데이터 생성에 보관된 회전축(`x` 또는 `z`), 검출기 입사면 `SDD - thickness / 2`, column +gantry-local X, row +gantry-local Z convention을 사용한다. 3D GT는 보관된 볼륨 격자의 복셀 중심이 결함 형상 안에 있는지 계산한다. 3D 결과의 크기·간격·origin·direction과 2D 크기가 원본 데이터 생성 격자와 일치해야 한다.

`defects: []`가 명시된 입력만 결함 없는 GT로 인정한다. 결함 정보가 알려지지 않은 입력은 정확도 평가에 사용할 수 없다. 중심점·bbox는 실루엣 Mask가 아니므로 평가 GT로 사용하지 않는다. 이 GT는 형상 기하 기준이며 Monte Carlo noise·scatter·유한 초점·detector blur의 실제 신호 영역을 의미하지 않는다.

## 지표와 결과

새 실행 폴더에 `metrics.json`, `metrics.csv`, `dashboard.html`과 `previews/*.png`를 저장한다. 최종 `detection.png`와 `fused_mask.raw`의 양수 영역을 예측으로 사용한다. 2D 픽셀 및 3D 복셀의 TP·FP·FN·TN에서 Precision, Recall, F1, Dice, IoU를 계산하며 정의할 수 없는 값은 JSON `null`로 기록한다.

결함별 recall은 GT와 예측이 픽셀 또는 복셀 하나 이상 겹치면 hit으로 계산하는 별도 지표다. 3D는 샘플링된 복셀이 있는 모든 명시적 결함을 평가한다. 2D는 `visible && !clipped`이면서 샘플링된 픽셀이 있는 결함만 평가하고 제외 수를 기록한다. 픽셀·복셀 지표는 전체 결함 GT의 합집합과 비교한다. 이 overlap recall은 IoU 기준의 객체 일대일 검출 Precision과 다른 지표다.

`score_threshold`는 `score.tiff`와 `fused_score.raw`의 보조 `score_metrics`에만 사용한다. 최종 Mask 지표와 미리보기는 메소드가 저장한 Mask를 사용하며 `volume_threshold` 등 실제 추론 설정의 결과를 평가한다.

```powershell
.\Tools\run-release.ps1 -App AnalysisVisualization
.\Tools\run-debug.ps1 -App AnalysisVisualization -ValidateOnly
```

사용자 학습 모델의 실제 성능은 준비한 모델과 실험 데이터로 검증해야 한다. 설정·manifest·좌표·기하 Mask 검증과 실제 모델 정확도 측정은 서로 다른 검증 항목이다.
