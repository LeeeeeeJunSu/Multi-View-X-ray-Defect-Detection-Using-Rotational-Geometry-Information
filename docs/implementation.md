# 생성 단계와 메소드 1·2 구현 및 실행

## 볼륨 생성과 촬영

`volume_generation`은 원통 피사체·재질, 결함 수·최대 주축 직경 범위(mm), 구/타원체 형상·최소 축비·XYZ 회전 범위, 전체 FOV·복셀 수 및 시드로 RAW 볼륨 목록을 생성한다. 필수 `object`와 `defect_shape`로 피사체·결함 형상을 지정한다. 제공 Config의 `object`는 원점 중심·Z축·길이 64 mm·직경 40 mm의 세운 원통이고, `physical_size_mm`의 64³ mm는 피사체 치수와 별개인 볼륨 외곽이다. 원통 길이가 Z축 FOV와 같아 상하 끝면까지 채운다. 원통은 `host_material_index`, 외부는 `background_material_index`, 내부 결함은 `defect_material_index` 재질이다. `object.shape: "box"`는 전체 FOV를 host 재질로 채운다.

각 볼륨의 `volume.json`에는 크기·복셀 간격·FOV·origin·피사체·배경 재질을, `defects.json`에는 결함의 중심·회전 전 주축 길이·XYZ 회전·치환 복셀 수를 기록한다. 회전 convention은 `extrinsic_xyz_RzRyRx`이며 고정 X → Y → Z 순서다. 회전한 결함 전체가 원통의 끝면과 옆면 안에 있는 배치만 사용하며, 외부를 잘라 저장하거나 실패 시 요청 개수를 줄이지 않는다. 전체 생성이 성공하면 `Data/output/volume_generation/latest.json`에 볼륨 목록을 발행한다.

`data_generation`은 `volumes_manifest` 또는 `volumes` 배열에서 RAW·볼륨 정보·3D 결함 위치를 읽는다. 볼륨 한 개도 목록 항목으로 입력한다. `geometry.sdo_mm`·`sdd_mm`, 볼륨당 시점 수와 상세 광원·검출기 조건을 받아 공개 RigelSim facade의 GGEMS GPU Monte Carlo 엔진으로 촬영한다. `projections.json`에 볼륨·시점·각도·광자 수·영상 경로 및 투영된 결함 중심·범위를 기록한다. bbox는 회전한 형상의 정확한 접선 범위이며 표시 중심은 3D 중심의 투영이다. 이 위치 정보에서 픽셀별 segmentation mask를 임의로 만들지는 않는다. 생성 Config를 바꿨다면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행한다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-release.ps1 -App DataGeneration
```

Config 기본값은 `Data/input/volume_generation/config.json`과 `Data/input/data_generation/config.json`이다. 각 입력 폴더에는 `config.json`만 두며 RAW·GT는 생성 결과나 별도 데이터 저장 위치의 경로를 지정한다. 볼륨 생성에서 만든 manifest 경로는 manifest 기준으로 해석하고, Config의 상대 입력·출력 경로는 Config 폴더 기준으로 해석한다. 상세 설정과 출력 계약은 [볼륨 생성 가이드](volume_generation.md)와 [데이터 생성 가이드](data_generation.md)를 참고한다.

## 구성

- Windows x64, MSVC, C++17, CMake 3.24 이상 및 Ninja를 사용한다. 개발 도구 탐색과 VS Code 설정은 [개발 환경 및 워크플로우](development.md)를 참고한다.
- `Third_Party/Rigel`에 Rigel 5.0 SDK, `Third_Party/NeuroR`에 뉴로클 NeuroR 추론 SDK를 보관한다.
- 저장소 루트의 [CMakeLists.txt](../CMakeLists.txt)는 `Implement`의 프로그램·공통 라이브러리를 구성하고, [Sdk.cmake](../Sdk.cmake)는 SDK 연결과 런타임 배치를 함께 관리한다. Rigel은 `*_500[d]_v142.lib`, RigelSim은 `RigelSim[d].lib`, NeuroR은 `nrt[_d].lib`를 연결한다.
- NeuroR 패키지의 헤더 폴더명 `lnclude`는 벤더 원본 그대로 유지한다.
- Rigel은 이미지 입출력·변환·리사이즈·Contour 기하 연산·3D 기하·역투영·재투영을 담당한다. NeuroR은 사용자가 준비한 Predictor의 로딩과 딥러닝 추론을 담당한다.
- 학습, 학습 데이터 관리, `.net`에서 `.nrpd`로의 변환은 실행 프로그램의 범위에 포함하지 않는다.

| 구현 위치 | 역할 |
| --- | --- |
| [Implement/volume_generation](../Implement/volume_generation/) | 피사체·결함 생성 및 볼륨 manifest 저장 |
| [Implement/data_generation](../Implement/data_generation/) | RAW 입력, GGEMS 촬영, 2D 결함 위치 저장 |
| [Implement/method_1/Main.cpp](../Implement/method_1/Main.cpp), [Implement/method_2/Main.cpp](../Implement/method_2/Main.cpp) | 메소드별 실행 진입점 |
| [Implement/common](../Implement/common/) | 촬영 결과 로딩, NeuroR 추론, Rigel 통합·재투영 및 결과 저장 |
| [Implement/analysis_visualization](../Implement/analysis_visualization/) | GT 비교, 지표·대시보드 생성 |

## 모델 준비

1. Neuro-T/뉴로클 5.0에서 모델을 학습하고 대상 GPU용 `.nrpd` Predictor를 준비한다.
2. 모델은 입력 폴더 밖에 보관하고 각 Config의 `model_path`로 지정한다. 기본 경로 `../../../models/anomaly.nrpd`와 `../../../models/segmentation.nrpd`는 저장소의 `models/`를 가리킨다. 다른 위치의 모델은 Config 기준 상대 경로나 절대 경로로 지정할 수 있으며 모델 파일은 제공하지 않는다.
3. 두 모델 모두 batch size 1로 저장한다. `.nrpd`는 GPU용 최적화 Predictor이므로 저장 시 사용한 장치와 호환되는 GPU 및 실행 환경을 사용한다.
4. 메소드 1은 **Anomaly Classification** 모델이며 CAM과 anomaly score 출력이 포함되어야 한다. Predictor 생성·내보내기 시 `MODELIO_IN_IMAGE | MODELIO_OUT_CAM | MODELIO_OUT_ANOMALY_SCORE` 출력을 선택한다.
5. 메소드 2는 **Segmentation** 모델이며, `defect_class_ids`에 검출할 결함 클래스 번호를 명시한다. 예제의 `[1]`은 예시이며 사용자의 클래스 구성에 맞게 변경한다.

## 촬영 결과를 읽는 입력 설정

메소드 1·2는 각각 `Data/input/method_1/config.json`, `Data/input/method_2/config.json`을 읽는다. 영상과 GT를 입력 폴더로 복사하지 않고 데이터 생성의 manifest와 보관 파일을 사용한다. 기본 `validate`는 학습 모델 없이 촬영 목록·영상·기하를 검증한다. 모델과 추론 설정을 준비한 뒤 같은 `config.json`의 `execution_mode`를 `infer`로 변경한다.

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `validate`는 입력 검증, `infer`는 학습 모델의 실제 추론 |
| `data_generation_directory` | 데이터 생성의 특정 실행 폴더 또는 `latest.json`이 있는 출력 루트 |
| `projection_image` | `normalized_image_path` 또는 `image_path` |
| `model_path`, `output_directory` | 모델과 결과 경로; 상대 경로는 Config 폴더 기준 |
| `neuro_device`, `rigel_device`, `rigel_gpu` | SDK 장치와 Rigel 통합·재투영의 CPU/GPU 선택; 데이터 생성의 GGEMS GPU 촬영과 별개 |
| `input_channels` | 1 또는 3; 3이면 회색값을 RGB에 반복 |
| `input_min`, `input_max` | 원본 값을 0~255로 고정 선형 변환하는 구간; 학습 전처리와 일치해야 함 |
| `volume_threshold` | 정규화된 통합 3D 점수의 Mask 임계값; `score > threshold`인 복셀 선택 |
| `anomaly_score_max`, `weight_cam_by_score` | 메소드 1의 anomaly score 정규화와 CAM 가중 설정 |
| `defect_class_ids` | 메소드 2의 결함 클래스 번호 목록 |

`data_generation_directory`가 출력 루트면 `latest.json`의 `dataset_path`로 마지막 완료 촬영을 선택한다. 특정 실험을 고정하려면 `Data/output/data_generation/run_...`를 지정한다. 진행 중·실패·prepare 결과는 추론 입력으로 사용할 수 없다. `projection_image: "normalized_image_path"`는 광자 수로 나눈 에너지 영상을, `"image_path"`는 누적 에너지 영상을 선택한다. 제공 전처리 0~0.02는 예시이며 두 영상의 값 범위와 학습 조건에 맞춰 지정한다.

볼륨 크기·간격·origin·direction, 검출기 크기·pitch·두께, SDO·SDD, 촬영 각도·시점 목록은 데이터 생성 결과에서 가져온다. Config에서 별도의 `views`, `volume`, `detector`, `geometry`를 입력하지 않는다. 각 `(volume_id, photons)` 조합을 하나의 독립 촬영 그룹으로 처리하고 서로 다른 광자 수의 시점을 섞지 않는다.

## 처리 과정

1. 데이터 생성의 완료 촬영 목록을 볼륨·광자 수별로 묶고 영상·시점·좌표를 검증한다.
2. 영상에 고정 학습 전처리를 적용한 뒤 NeuroR `PredictorV2`로 시점별 추론을 실행한다.
3. 메소드 1은 BGR CAM을 Hue 기반 스칼라 점수로 변환하고 선택적으로 `anomaly_score / anomaly_score_max`를 곱한다. 메소드 2는 선택 클래스의 Contour 내부를 채우고 Hole을 제외한 Mask를 합집합으로 만든다.
4. 원본 데이터 생성의 촬영 기하로 시점별 점수를 3D 격자에 통합한다. 시점별 coverage로 정규화하며 관측되지 않은 복셀은 0으로 처리한다.
5. `volume_threshold`로 3D Mask를 만들고 동일 촬영 기하로 각 시점의 2D 검출 Mask를 생성한다.

world-Y 광선, 보관된 `acquisition.rotation_axis: "z"`, TIFF column +gantry-local X·row +gantry-local Z 및 검출기 입사면 `SDD - thickness / 2`를 함께 사용한다. 제공 Config는 Z축으로 세운 원통의 길이축 회전이다. SDK는 고정 소스·디텍터에서 팬텀을 `Rz(-angle)`로 회전하며, 역투영은 동등한 gantry `Rz(+angle)` 기하를 사용한다. 공개 `ConebeamGeometryISO::addProjection(SDUV)`에 해당 기하의 광원·검출기 중심과 U·V 방향을 직접 지정한다. 수동 Gantry 각도나 다른 기하 convention을 입력 Config에서 다시 지정하지 않는다.

메소드 1의 색상 CAM은 보정된 픽셀 결함 확률이 아니다. 모델의 CAM palette·이상 점수 범위와 전처리 조건을 맞춰야 한다. 모델을 준비하지 않은 검증 실행에서 검출 결과나 정확도를 생성하지 않는다.

## 실행과 모델 조건

기본 흐름은 `VolumeGeneration → DataGeneration → Method1 / Method2 → AnalysisVisualization`이다. 메소드 1·2의 기본 Config는 `validate`이므로 촬영 입력 확인까지만 수행한다. 사용자 학습 `.nrpd`를 준비하고 `execution_mode: "infer"`로 바꿔 실제 추론을 완료한 뒤 `AnalysisVisualization`을 실행한다. 전처리·클래스·CAM 조건은 학습 모델과 일치해야 한다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-release.ps1 -App DataGeneration
.\Tools\run-release.ps1 -App Method1
.\Tools\run-release.ps1 -App Method2
# Method1/2의 infer가 완료된 뒤
.\Tools\run-release.ps1 -App AnalysisVisualization
```

`infer`는 모델 파일과 Predictor 형식·모델 종류를 검사한다. `.nrpd` 추론에는 학습·내보내기 때 사용한 GPU와 호환되는 GPU·드라이버·SDK 실행 환경이 필요하다. SDK DLL은 빌드 시 실행 파일 옆에 배치하며 설치된 MSVC 2015–2022 x64 runtime을 사용한다.

CMake가 저장소 경로를 기록하므로 작업 디렉터리와 무관하게 고정 Config를 읽는다. 저장소를 이동하면 다시 빌드한다. 일반 실행에는 Args가 필요 없으며 진단용 Config 경로·`--validate`도 지원한다.

## 메소드 결과

각 실행은 `Data/output/method_1/run_...` 또는 `Data/output/method_2/run_...`에 저장한다. 루트 `dataset.json`의 `groups` 배열은 `(volume_id, photons)`별 결과와 `run_report`를 연결한다. `source_data_generation_directory`는 원본 데이터 생성 실행을 기록한다.

```text
run_.../
  dataset.json
  configuration.json
  volume_####/photons_<count>/
    run.json
    fused_score.raw
    fused_score.json
    fused_mask.raw
    fused_mask.json
    view_####/
      score.tiff
      detection.png
```

`score.tiff`는 시점별 점수 또는 Segmentation Mask, `detection.png`는 통합 결과를 투영한 0/255 Mask다. 통합 RAW는 float32 점수와 0/1 Mask이며 JSON에 크기·dtype·byte order·간격·origin·direction을 기록한다. `run.json`은 추론·통합·투영 시간과 결과 경로를 제공한다.

추론이 모두 완료됐을 때만 출력 루트의 `latest.json`을 `{ "status": "complete", "dataset_path": "run_.../dataset.json" }`로 갱신한다. 검증 실행은 완료된 추론 결과를 대체하지 않는다. 새로운 실행 폴더를 사용하며 입력과 기존 결과를 덮어쓰지 않는다.

## 분석 및 시각화

`Data/input/analysis_visualization/config.json`의 `data_generation_directory`와 `method_results: [{name,directory}]`로 촬영·메소드 결과를 선택한다. `analyze`는 지표·미리보기·대시보드를 만들고 `validate`는 입력만 검사한다. GT를 이 입력 폴더로 복사하지 않는다.

모든 메소드 결과가 `complete`여야 하며 원본 데이터 생성 실행과 볼륨·광자 수·시점 연결이 일치해야 한다. `validated`, 실패 또는 부분 결과는 거부한다. 명시적 빈 결함 목록만 clean GT이며 GT가 알려지지 않은 입력은 평가할 수 없다.

2D GT는 결함 구·회전 타원체와 픽셀 중심 광선의 교차로, 3D GT는 원본 복셀 중심의 형상 포함 여부로 계산한다. 중심점이나 bbox를 GT Mask로 사용하지 않는다. 2D 크기와 3D 크기·간격·origin·direction을 검증한다. 최종 `detection.png`와 `fused_mask.raw`로 픽셀·복셀 TP/FP/FN/TN 및 Precision·Recall·F1·Dice·IoU를 계산한다. `score_threshold`는 보조 `score_metrics`에만 사용하며 정의할 수 없는 지표는 `null`이다.

결함별 recall은 GT와 예측이 한 픽셀/복셀 이상 겹치면 hit이다. 2D는 visible·unclipped이며 샘플링된 픽셀이 있는 결함, 3D는 샘플링된 복셀이 있는 결함을 평가한다. 이 지표는 IoU 임계값의 객체 일대일 Precision과 구분한다.

분석 실행 폴더에는 `metrics.json`, `metrics.csv`, `dashboard.html`, `previews/*.png`를 기록한다. 지표의 기하 GT는 Monte Carlo noise·scatter·유한 초점·blur를 포함한 실제 신호 영역과 다르다. 설정과 상세 조건은 [분석 가이드](analysis_visualization.md)를 참고한다. 사용자 모델의 정확도 측정에는 실제 학습 모델과 그 모델에 맞는 실험 데이터가 필요하다.
