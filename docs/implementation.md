# 생성 단계와 메소드 1·2 구현 및 실행

## 구성과 입력

`volume_generation`이 재질 RAW·볼륨 정보·3D 결함 목록을 만들고 `data_generation`이 RigelSim GGEMS GPU Monte Carlo 촬영을 수행한다. `preprocessing`은 완료된 촬영에 Rigel AIE를 적용한다. 메소드 1·2는 완료된 전처리 결과로 학습 데이터를 준비하고 Neuro-T REST 엔진에서 학습한 모델을 NeuroR로 추론한다. Rigel은 영상 입출력·전처리·기하·3D 통합·재투영을 담당한다. 상세 생성 계약은 [볼륨 생성](volume_generation.md)과 [데이터 생성](data_generation.md)을 참고한다.

Windows x64, MSVC, C++17, CMake와 Ninja를 사용한다. [SDK 경로와 버전](third_party.md)을 확인한 뒤 학습 엔진을 별도로 실행한다. Neuro-T Engine 5.0.3으로 만든 모델을 읽을 때는 호환되는 NeuroR 설치본을 `NEUROR_ROOT`로 지정한다. 이 문서에서 설명하는 각도별 SEG와 [최종 비교에 사용한 공유 U-Net](../Implement/segmentation/README.md)은 서로 다른 구현이다.

| 구현 위치 | 역할 |
| --- | --- |
| [Implement/method_1/Main.cpp](../Implement/method_1/Main.cpp), [Implement/method_2/Main.cpp](../Implement/method_2/Main.cpp) | 메소드별 진입점 |
| [Implement/preprocessing](../Implement/preprocessing/) | 촬영 결과의 Rigel AIE 전처리·완료 결과 목록 |
| [Implement/common](../Implement/common/) | 촬영 입력 검증, 학습 데이터 생성, Neuro-T 연동, NeuroR 추론, 통합·재투영 |
| [Implement/analysis_visualization](../Implement/analysis_visualization/) | 완료 결과의 GT 비교·지표·대시보드 |

메소드 Config는 `Data/input/method_1/config.json`과 `Data/input/method_2/config.json`이다. 상대 경로는 Config 폴더 기준이며, TIFF·RAW·GT를 입력 폴더로 복사하지 않는다. `preprocessing_directory`에는 특정 완료 전처리 실행 폴더 또는 `latest.json`이 있는 출력 루트를 지정한다. `projection_image`는 `preprocessed_image_path`를 선택한다. 진행 중·실패·준비만 수행한 결과는 거부하며, 촬영 기하와 GT는 전처리 결과가 기록한 원본 촬영 출처를 따라 읽는다. AIE 파라미터와 출력 계약은 [전처리 가이드](preprocessing.md)에 있다.

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `train_infer`(기본값), `train_prepare`, `infer`, `validate` |
| `preprocessing_directory` | 완료된 AIE 전처리 실행 또는 출력 루트 |
| `projection_image` | 기본값 `preprocessed_image_path`; AIE 전처리 영상 |
| `output_directory` | 실행 결과 루트 |
| `model_path` | `infer`에서 사용할 기존 `.net` 또는 `.nrpd`; 학습 모드에서는 불필요 |
| `model_grouping` | `all_views`(기본값)는 단일 모델, `gantry_angle`은 메소드 1·2의 촬영 각도별 모델 |
| `angle_models` | 각도별 `infer`에 사용할 `{ "gantry_angle_deg": 0, "model_path": ".../model.nrpd" }` 항목 배열 |
| `neuro_device`, `rigel_device`, `rigel_gpu` | 추론 장치와 통합·재투영의 CPU/GPU 선택 |
| `input_channels` | 1 또는 3; 3이면 같은 회색값을 채널마다 반복 |
| `input_min`, `input_max` | 생략 시 완료된 전처리 실행의 `output_range`를 공유; 함께 지정하면 수동 고정 구간으로 덮어씀 |
| `reconstruction_grid` | `source_grid`(기본값)는 생성 원본 격자, `detector_fov`는 촬영 FOV와 중심면 검출기 pitch로 별도 재구성 격자 산출 |
| `reconstruction_output` | `detection`(기본값)은 Mask·재투영까지 수행, `normalized_volume`은 coverage 보정 직후 연속값 RAW 저장 |
| `volume_threshold` | 정규화된 3D 점수의 Mask 임계값 |
| `defect_class_ids` | 메소드 2의 결함 클래스; 학습 모드는 `[1]` |

촬영 목록·각도·scan Z·회전축·검출기 크기·pitch·두께·SDO·SDD와 볼륨 격자는 데이터 생성 결과에서 읽는다. 별도 기하를 Config에 재입력하지 않는다. 추론·통합은 `(volume_id, photons)`별로 수행한다.

현재 저장소의 메소드 1·2 Config는 `model_grouping: "gantry_angle"`·`reconstruction_grid: "detector_fov"`·`reconstruction_output: "normalized_volume"`을 명시해 각각 `Data/output/method_1_by_angle_fov_normalized`·`Data/output/method_2_by_angle_fov_normalized`에 저장한다. 표의 `all_views`·`source_grid`·`detection` 기본값은 설정을 생략했을 때 적용된다. 메소드 2의 현재 `volume_threshold: 0.6`은 모든 각도별 컨투어가 0인 실행에서 추천 최적값을 식별하지 못해 유지한 값이며 정규화 RAW 저장에는 적용하지 않는다.

## 실행 모드

| 모드 | 수행 내용 | 결과 상태 |
| --- | --- | --- |
| `train_infer` | 학습 자료 준비 → Neuro-T 학습 → 모델·Predictor 저장 → 전체 촬영 추론·선택한 재구성 출력 단계 | 성공 시 `complete` |
| `train_prepare` | 엔진 연결 없이 학습 자료·라벨·분할 출처 저장 | `prepared` |
| `infer` | 기존 `.net` 또는 `.nrpd`를 읽어 추론·선택한 재구성 출력 단계 | 성공 시 `complete` |
| `validate` | 촬영 목록·영상·기하 입력 검증 | `validated` |

`--validate` 또는 스크립트의 `-ValidateOnly`는 Config 실행 모드와 관계없이 입력 검증을 선택한다. 학습 엔진이나 모델은 필요하지 않다. `train_prepare`는 Config에서 선택하며 데이터 생성 전용 스크립트 옵션 `-PrepareOnly`와 구분한다. 준비·검증·실패 결과는 분석 입력으로 사용할 수 없다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-release.ps1 -App DataGeneration
.\Tools\run-release.ps1 -App Preprocessing
# 학습 엔진을 실행하고 정상·결함 학습 데이터를 준비한 뒤
.\Tools\run-release.ps1 -App Method1
.\Tools\run-release.ps1 -App Method2
# 학습·추론·통합이 complete로 끝난 뒤
.\Tools\run-release.ps1 -App AnalysisVisualization
# 학습 없이 전처리 입력과 촬영 기하만 검증
.\Tools\run-release.ps1 -App Method1 -ValidateOnly
```

## 학습 설정과 데이터 계약

Neuro-T 엔진 기본 주소는 REST `127.0.0.1:8002`다. 학습에는 `ANC`·`SEG`와 `network_type: "normal"`을 지원하는 엔진이 필요하다. `training` 객체에서 아래 값을 지정한다. 배치 크기와 학습률은 엔진 자동 설정을 사용한다.

엔진이 학습 자료와 출력 절대 경로를 직접 읽고 쓰므로 같은 PC에서 실행하거나 동일 경로를 공유하는 환경이어야 한다.

| `training` 필드 | 기본값 | 의미 |
| --- | --- | --- |
| `engine_host`, `engine_port` | `127.0.0.1`, `8002` | 실행 중인 Neuro-T REST 엔진 |
| `epochs` | `100` | 학습 epoch 수 |
| `network_type` | `normal` | 엔진 네트워크 설정 |
| `input_size` | `[512, 512]` | 학습 입력 크기 |
| `validation_fraction` | `0.2` | 검증·시험 각각의 분할 비율; `0 < 값 < 0.5`, 나머지는 학습 |
| `seed` | `1729` | 재현 가능한 데이터 분할 시드 |
| `timeout_seconds`, `poll_interval_ms` | `21600`, `2000` | 학습 제한 시간과 상태 확인 간격 |
| `no_augmentation` | `false` | 기본값은 엔진 증강 사용 |

학습 이미지 저장과 추론은 전처리 실행의 전체 영상에서 측정한 `output_range`로 0~255 선형 변환과 uint8 변환을 수행한다. `input_min`·`input_max`를 함께 지정하면 해당 고정 구간을 사용한다. AIE 영상은 원본의 256×256 크기를 유지하며 학습 입력 크기 512×512는 엔진·NeuroR 전처리에서 처리한다.

메소드 1은 Anomaly Classification이다. 정상 영상만 학습·검증에 사용하며 최소 정상 학습 10장·검증 3장·시험 3장과 이상 시험 영상 1장이 필요하다. 이상 영상은 전부 시험에 둔다. 정상은 명시적인 빈 결함 목록을 가진 정상 볼륨으로 확인하며, 결함 볼륨에서 결함이 시야에 안 보이는 영상은 정상으로 취급하지 않고 제외한다. 결함 주석이 없으면 학습을 거부한다.

메소드 2는 배경 0·결함 1의 이진 Segmentation이다. 픽셀 중심 광선과 3D 구·회전 타원체·환형 부채꼴의 정확한 교차로 결함 실루엣을 만들고 겹친 결함은 합집합으로 채운다. 중심점이나 bbox를 채워 라벨을 만들지 않는다. 배경·결함 각 클래스가 포함된 학습 영상 10장·검증 영상 3장 이상과 시험 영상 3장 이상이 필요하다. 학습 모드의 `defect_class_ids`는 `[1]`이며 기존 모델을 사용하는 `infer`에서는 해당 모델의 클래스 구성을 따른다.

분할 기본 정책은 검증 20%·시험 20%·나머지 학습이며 단위 수에 따라 반올림한다. 메소드 1은 정상 자료에 이 비율을 적용하고 이상은 모두 시험에 둔다. 클래스별 볼륨 수가 충분하면 볼륨 단위로 분리하고, 부족하면 시점 단위 분할로 전환해 독립적이지 않음을 기록한다. 같은 볼륨·시점의 서로 다른 광자 수 영상은 같은 분할에 둔다. 단일 볼륨을 여러 각도로 나눈 결과는 독립 시험 데이터가 아니다. 라벨과 `dataset.json`에는 영상 원본·볼륨·시점·광자 수·분할의 출처를 기록한다.

현재 볼륨 생성 기본값 `volume_count: 100`, `normal_sample_ratio: 0.5`는 정상 50개·결함 50개다. 중앙 Z=0 한 위치·18각도·광자 수 한 종류의 촬영 1,800장에 대한 단일 모델(`all_views`)의 기본 볼륨 단위 분할은 다음과 같다. 실제 분할은 `training/dataset.json`에서 확인한다.

| 메소드 | 학습 | 검증 | 시험 |
| --- | --- | --- | --- |
| 1 · ANC | 정상 30볼륨·540장 | 정상 10볼륨·180장 | 정상 10볼륨·180장 + 결함 실루엣이 있는 이상 영상 |
| 2 · SEG | 정상·결함 각 30볼륨·총 1,080장 | 정상·결함 각 10볼륨·총 360장 | 정상·결함 각 10볼륨·총 360장 |

현재 정상 RAW는 같은 고정 형상을 사용하고 촬영 시드만 달라지므로, 볼륨 단위로 분리해도 새로운 정상 형상에 대한 일반화 검증은 제한된다.

## 각도별 모델

`model_grouping: "gantry_angle"`은 두 메소드 모두 지원한다. 메소드 1은 같은 촬영 각도의 정상 영상으로 ANC 모델을, 메소드 2는 같은 각도의 정상·결함 영상으로 SEG 모델을 학습한다. 현재 기본 출력은 각각 `Data/output/method_1_by_angle_fov_normalized`와 `Data/output/method_2_by_angle_fov_normalized`이다. 기존 단일 모델 결과와 원본 격자의 각도별 ANC 결과는 보존한다. 단일 모델로 실행하려면 `model_grouping: "all_views"`와 원하는 출력 루트를 지정한다.

현재 촬영 조건에서는 메소드마다 0°~340°의 20° 간격으로 18개 모델을 만든다. ANC는 각도마다 정상 학습 30장·검증 10장과 시험 60장(정상 10장·결함 50장)을 준비한다. SEG는 각도마다 학습 60장(정상 30·결함 30)·검증 20장(각 10)·시험 20장(각 10)을 준비하며 기존 단일 SEG와 같은 볼륨 소속을 유지한다. 같은 볼륨의 학습·검증·시험 소속은 모든 각도에서 같아야 한다. 각도별 모드는 볼륨 단위 분할을 강제하고 시점 단위 분할로 대체하지 않는다. `normal` 네트워크·512×512 입력·100 epochs 설정·증강과 공유 입력 변환은 단일 모델 설정과 같다.

각도별 자료와 모델은 `training/angle_0000/`, `training/angle_0001/`, …에 저장한다. 각 폴더에는 `dataset.json`, `task/`, `engine/result/model.net`, `model.nrpd`와 학습 요청·상태 보고서가 들어간다. `training/angle_models.json`의 `method`는 `method1_anomaly` 또는 `method2_segmentation`이고, `models` 배열은 각 모델의 `gantry_angle_deg`, `model_path`, `training_directory`, `training_dataset`, `training_report`, `status`를 연결한다. `models_expected`·`models_prepared`·`models_completed`로 진행 수를 기록한다. `train_prepare`는 각도별 자료만 준비한다.

기존 모델을 쓰는 `infer`에서는 `model_grouping: "gantry_angle"`과 모든 촬영 각도의 `angle_models` 항목을 지정한다. 촬영 각도에 맞는 모델만 선택하며 누락되거나 중복된 각도는 거부한다. GPU에는 모델을 하나씩 올려 해당 각도의 영상을 추론하고 점수를 호스트 메모리에 저장한 뒤, 모든 각도의 점수를 3D 통합하고 `reconstruction_output`이 선택한 단계까지 처리한다. 각도별 학습도 최종 추론 범위는 학습 영상을 포함한 전체 촬영이며, 단일 모델 비교에는 같은 시험 볼륨을 사용한다.

다음은 메소드 2의 각도별 자료를 엔진 연결 없이 준비하는 예다. 설정 사본을 같은 입력 폴더에 두어 상대 경로 기준을 유지한다. 기본 Config는 변경하지 않는다.

```powershell
$taskPreparePath = '.\Data\input\method_2\config.prepare.json'
$taskPrepare = Get-Content .\Data\input\method_2\config.json -Raw | ConvertFrom-Json
$taskPrepare.execution_mode = 'train_prepare'
$taskPrepare | ConvertTo-Json -Depth 32 | Set-Content -Encoding UTF8 $taskPreparePath
.\Tools\run-release.ps1 -App Method2 -ConfigPath $taskPreparePath
```

학습은 기본 Config로 `.\Tools\run-release.ps1 -App Method2`를 실행한다. 이미 완료된 각도별 모델을 다시 사용할 때는 해당 실행의 `configuration.json`에 보관된 18개 `angle_models` 경로를 사용하고 실행 모드만 `infer`로 바꾼다. 저장한 설정의 입력과 모델 경로가 현재 환경의 파일을 가리키는지 먼저 확인한다.

```powershell
$taskAngleRun = Read-Host '완료된 각도별 모델 실행 폴더 경로'
$taskInfer = Get-Content (Join-Path $taskAngleRun 'configuration.json') -Raw | ConvertFrom-Json
$taskInfer.execution_mode = 'infer'
$taskInfer | ConvertTo-Json -Depth 32 | Set-Content -Encoding UTF8 .\Build\method2_angle_infer.json
.\Tools\run-release.ps1 -App Method2 -ConfigPath .\Build\method2_angle_infer.json
```

각도별 SEG가 모든 시점에서 빈 컨투어를 반환하면 마스크와 연속 볼륨이 모두 0이 될 수 있다. 이 경우 임계값을 변경해도 후보가 생기지 않는다. 엔진의 분할 출력과 클래스 매핑을 확인하고, 단일 모델에서 선택한 임계값을 새 모델의 보정값으로 사용하지 않는다.

## 학습 모델과 결과 처리

학습 엔진의 `.net`을 NeuroR로 읽어 batch size 1 Predictor를 만들고 `model.nrpd`로 저장한다. Neuro-T 5의 모델·평가·예측 결과는 `training/engine/result/`에, 레시피는 `training/engine/recipe.json`에 저장된다. 클라이언트는 해당 작업 ID의 `COMPLETED` 상태를 확인한 뒤 `result/`의 모델·지표 쌍을 우선 사용하며, 이 쌍이 없으면 기존 엔진의 출력 루트도 확인한다. 실제 선택한 모델·지표·예측 경로는 `training.json`의 `artifacts`에 기록한다. 메소드 1은 `MODELIO_OUT_CAM`과 `MODELIO_OUT_ANOMALY_SCORE`, 메소드 2는 Segmentation 출력을 사용한다. 기존 `.net`과 `.nrpd`도 모델 종류·출력을 검사한다. `.nrpd`는 생성 장치와 호환되는 GPU·드라이버·SDK 환경이 필요하다.

1. 완료된 AIE 전처리 목록·영상과 원본 촬영 기하를 검증하고 학습 모드에서는 학습·검증·시험 자료와 라벨을 저장한다.
2. Neuro-T에서 모델을 학습하고 `.net`·엔진 지표·요청·상태를 보관한 뒤 Predictor를 저장한다.
3. 원본 촬영 목록과 대응하는 AIE 전처리 영상 전체를 추론한다. 메소드 1은 BGR CAM을 Hue 기반 0~1 스칼라 점수로 변환해 그대로 역투영 입력으로 사용한다. 영상 단위 `anomaly_score`는 보고서에 기록만 하며 CAM에 곱하지 않는다. 메소드 2는 기존 NeuroR blob 출력의 결함 클래스 Contour 내부에서 Hole을 뺀 영역들을 합집합으로 채워 0/1 Mask로 만든다. SDK Contour 추출은 그대로 사용하며 앱에서 영상 점수로 뷰를 제거하거나 추가 2D 임계값을 적용하지 않는다.
4. 원본 촬영 기하로 모든 시점의 CAM 또는 Contour Mask를 3D 격자에 역투영한다. 정상 영상·빈 Contour의 0 Mask도 제외하지 않는다. 현재 1,800개 추론 결과는 각각 신호 BP 1회와 같은 기하의 ones coverage BP 1회를 수행한다. `ΣBP(score) / ΣBP(ones)`로 정규화하며, SEG의 score는 0/1 Mask다. coverage가 0인 복셀은 0이다.
5. `reconstruction_output: "detection"`이면 점수를 0~1로 clamp한 뒤 `volume_threshold`로 3D Mask를 만들고 각 시점의 2D 검출 Mask를 재투영한다. `normalized_volume`이면 나눗셈 직후 연속값을 저장하고 clamp·임계값·Mask 생성·재투영을 수행하지 않는다.

학습 실행의 추론·3D 통합은 학습에 사용한 영상을 포함해 **원본 촬영 전체**에서 수행한다. 실행 `dataset.json`의 `evaluation_scope`에 이 범위를 기록한다. 최종 분석 지표를 독립 시험의 일반화 성능으로 해석할 수 없다. 엔진 시험 지표도 볼륨 분리 여부와 분할 출처를 함께 확인해야 한다.

`dataset.json`의 `source_views_expected`, `inferred_views`, `backprojected_views`로 전체 추론·역투영 횟수를 확인한다. 각도별 `inferred_views`는 실제 Predictor 호출 완료 횟수이며, 모든 캐시가 존재하는지 검사한 후 반환한다. 그룹별 `signal_backprojection_calls`·`coverage_backprojection_calls`와 `zero_score_views_backprojected`는 신호·정규화 분모·전체 0인 추론 맵의 포함 횟수다. 각 뷰의 `backprojection_included: true`와 `additional_2d_threshold_applied: false`도 기록한다. 후자는 SDK Contour 내부 처리를 제거했다는 뜻이 아니라 앱이 별도 2D 임계값을 추가하지 않았다는 뜻이다. 최종 검출용 이진화는 coverage 보정 후 3D에서 수행한다.

메소드 1의 색상 CAM은 보정된 픽셀 결함 확률이 아니다. 기하학적 라벨도 Monte Carlo noise·scatter·초점·blur를 포함한 실제 신호 영역과 다르다.

과거 Config의 `weight_cam_by_score: true`는 가중 설정이 조용히 무시되지 않도록 실행을 거부한다. `false`는 호환용으로 허용하지만 CAM 가중 기능은 제공하지 않는다.

## FOV 재구성과 임계값 전 볼륨

`reconstruction_grid: "detector_fov"`는 재질을 생성한 원본 격자와 재구성 격자를 분리한다. 실제 시점별 SDUV와 검출기 정보를 Rigel 공개 `getReconstructionFov(..., displacedDetector=false, includeConeRegion=true)`에 전달한다. 등방 간격은 `min(detector_pitch_x, detector_pitch_y) × SOD / (SDD − detector_thickness/2)`이며, 축별 복셀 수는 `floor(FOV_extent / spacing + 1e-5) + 1`로 산출해 복셀 중심들이 FOV 경계 안에 놓이도록 가운데 정렬한다. 현재 이 모드는 Z축 회전·단일 scan-Z 촬영을 지원한다. 생성 원본의 RAW·격자·GT는 변경하지 않는다.

FOV의 직육면체 경계 안에서도 관측 시점 수는 위치에 따라 다를 수 있다. 분모는 같은 역투영 연산의 coverage이며 모든 복셀에 고정된 시점 수를 일괄 적용하지 않는다. 메소드 1은 CAM의 연속값 통합 결과이고, 메소드 2는 Contour Mask의 coverage 보정된 뷰 지지율 `ΣBP(Mask) / ΣBP(ones)`이다. 어느 쪽도 신경망 결함 확률의 보정을 뜻하지 않는다.

다음 설정은 기존 모델 추론에서 coverage 보정 후, 검출 임계값 적용 직전의 볼륨을 저장한다.

```json
{
  "execution_mode": "infer",
  "reconstruction_grid": "detector_fov",
  "reconstruction_output": "normalized_volume"
}
```

이 모드의 그룹별 산출물은 `normalized_volume.raw`·`normalized_volume.json`과 분모인 `normalization_coverage.raw`·`normalization_coverage.json`이다. 둘 다 헤더 없는 little-endian float32, X-fastest → Y → Z 순서이며 JSON에 실제 `size`, `spacing_mm`, `origin_mm`, `direction_vectors`와 출력 단계·정규화 정보를 기록한다. `normalized_volume.raw`에는 clamp나 임계값이 적용되지 않으며 `fused_mask.raw`·`detection.png`는 생성하지 않는다. Mask를 사용하는 현재 `analysis_visualization`의 평가 입력으로 사용할 수 없으며, 새 격자에서 3D 평가하려면 결함의 world 좌표 형상을 해당 복셀 중심에 다시 샘플링해야 한다.

## 최종 임계값 탐색

`Tools/sweep-volume-thresholds.py --run <완료된 normalized 실행> --protocol <분할 JSON> --output-dir <결과 폴더>`는 저장된 연속값 RAW에서 임계값을 선정한다. 분할 JSON에는 서로 겹치지 않는 `calibration_volume_ids`와 `test_volume_ids`를 지정한다. 이번 비교는 기존 SEG validation 20개(정상 10·결함 10)로 두 메소드의 임계값을 선정하고, 기존 SEG test 20개로 고정값을 평가했다. ANC의 원래 test에 속했던 calibration 결함 10개는 최종 시험에서 제외한다. 전체 100개 통계에는 학습 자료가 포함되므로 기술통계로 구분한다.

실제 격자의 복셀 중심에서 world 좌표 sphere GT의 합집합을 다시 계산하고, Rigel과 같은 `score > float32(threshold)`를 적용한다. 공통 18뷰 진단 마스크는 평가 영역을 임의로 줄이는 데 사용하지 않는다. 0~1 구간의 0.001 간격 곡선과 함께 GT 양성 점수의 float32 직전값 후보를 평가해 3D micro Dice의 정확 최적값을 찾는다. 볼륨 최댓값을 이용한 존재검사 임계값은 calibration balanced accuracy로 별도 선정한다. 시험 자료로 재선정하지 않는다.

`selection.json`의 `profiles.presence`는 한 복셀이라도 임계값을 넘으면 불량으로 판정하는 용도다. `profiles.localization`은 3D Dice 최대화 용도로 별도 저장한다. 서로 다른 목적의 최적값을 혼용하지 않는다. 각 프로필은 calibration·test·전체 기술통계, 볼륨별 혼동행렬과 결함 hit를 포함한다. `baseline_0_6`은 같은 새 격자에서 기존 임계값 0.6을 고정 평가한 비교값이다. 완료된 ANC의 존재검사 임계값은 메소드 1 기본 설정에 반영했다. Calibration 점수가 모두 0이면 `selection_status: "degenerate_all_calibration_scores_zero"`와 `recommendation_threshold: null`을 기록한다. 숫자 최적화의 동률 대표값을 추천값으로 사용하지 않는다.

`Tools/apply-volume-threshold-profile.py --run <실행> --selection <selection.json> --output-dir <Mask 폴더>`는 두 고정 프로필의 100개 이진 Mask를 내보낸다. 원본 float32 볼륨은 보존하며 출력은 헤더 없는 **uint8, 값 0/1, X-fastest** RAW이다. 실제 격자 JSON과 선정 보고서 SHA256을 함께 기록하고, 양성 복셀 수가 선정 보고서 평가와 일치하는지 검사한다. 이전 단일 SEG의 선정·Mask 출력은 해당 모델의 과거 결과로 유지한다. 새 각도별 SEG에는 새 추론 볼륨에서 선정한 프로필만 적용한다.

## 산출물과 상태

```text
Data/output/<설정한 출력 폴더>/run_.../
  configuration.json
  dataset.json
  training/                    # 학습 모드
    training.json              # 준비·학습 상태와 오류
    dataset.json               # 원본·분할 출처
    task/
      images/
      label_train.json
      label_valid.json
      label_test.json
    engine/
      recipe.json
      result/
        model.net
        metrics.json
        predict_result.json
    model.nrpd
    openapi.json               # 엔진 schema
    train_request.json
    train_submit.json
    train_status.json
  volume_####/photons_<count>/  # 추론 모드
    run.json
    fused_score.raw
    fused_score.json
    fused_mask.raw
    fused_mask.json
    view_####/
      score.tiff
      detection.png
```

엔진 모델·지표·Predictor는 `train_infer` 성공 과정에서 생성하며 `train_prepare`에는 포함되지 않는다. `score.tiff`는 시점별 점수 또는 Segmentation Mask, `detection.png`는 최종 0/255 Mask다. `run.json`은 모델·추론·통합·투영 시간과 경로를 제공하고 루트 `dataset.json`의 `groups`가 각 결과를 연결한다.

`detection` 출력의 `fused_score.raw`와 `fused_mask.raw`는 모두 헤더 없는 little-endian **float32**이며 헤더 오프셋은 0 bytes다. 값은 각각 0~1 통합 점수와 0/1 Mask이고, 저장 순서는 **X-fastest → Y → Z**다. `reconstruction_grid: "source_grid"`에서는 원본 볼륨 격자와 간격·origin·direction을 유지한다. 현재 기본 촬영의 원본 XYZ 크기는 **138×138×59**, 복셀 간격은 약 **1.992753625×1.992753625×2 mm**, RAW 파일당 크기는 **4,494,384 bytes**다. `detector_fov`에서는 별도로 산출한 재구성 격자를 사용한다. 실제 RAW를 열 때는 같은 이름의 JSON에 기록된 `size`, `dtype`, `byte_order`, `axis_order`, `spacing_mm`, `origin_mm`, `direction_vectors`를 기준으로 한다.

모든 촬영에서 선택한 출력 단계까지 완료됐을 때만 출력 루트 `latest.json`을 갱신한다. `normalized_volume`의 완료는 coverage 보정과 RAW 저장까지이며 결과의 `result_stage`로 구분한다. `train_prepare`는 `prepared`, `validate`는 `validated`이며 마지막 완료 추론을 대체하지 않는다. 실패 상태와 오류는 실행 보고서에 기록한다.

`analysis_visualization`은 완료된 메소드 결과가 원본 촬영의 볼륨·광자 수·시점과 일치하는지 확인하고 최종 Mask를 GT와 비교한다. 지표·한계·대시보드 계약은 [분석 가이드](analysis_visualization.md)를 참고한다.
