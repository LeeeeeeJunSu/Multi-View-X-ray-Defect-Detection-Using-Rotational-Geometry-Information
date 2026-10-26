# 생성 단계와 메소드 1·2 구현 및 실행

## 구성과 입력

`volume_generation`이 재질 RAW·볼륨 정보·3D 결함 목록을 만들고 `data_generation`이 RigelSim GGEMS GPU Monte Carlo 촬영을 수행한다. `preprocessing`은 완료된 촬영에 Rigel AIE를 적용한다. 메소드 1·2는 완료된 전처리 결과로 학습 데이터를 준비하고 Neuro-T REST 엔진에서 학습한 모델을 NeuroR로 추론한다. Rigel은 영상 입출력·전처리·기하·3D 통합·재투영을 담당한다. 상세 생성 계약은 [볼륨 생성](volume_generation.md)과 [데이터 생성](data_generation.md)을 참고한다.

Windows x64·MSVC·C++17·CMake·Ninja를 사용한다. `Third_Party/Rigel`과 `Third_Party/NeuroR`의 벤더 폴더 구조를 유지하며 NeuroR 헤더 폴더는 원본 명칭 `lnclude`다. 학습 엔진은 SDK DLL과 별도로 실행해야 한다.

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
| `neuro_device`, `rigel_device`, `rigel_gpu` | 추론 장치와 통합·재투영의 CPU/GPU 선택 |
| `input_channels` | 1 또는 3; 3이면 같은 회색값을 채널마다 반복 |
| `input_min`, `input_max` | 생략 시 완료된 전처리 실행의 `output_range`를 공유; 함께 지정하면 수동 고정 구간으로 덮어씀 |
| `volume_threshold` | 정규화된 3D 점수의 Mask 임계값 |
| `anomaly_score_max`, `weight_cam_by_score` | 메소드 1의 CAM 점수 가중 설정 |
| `defect_class_ids` | 메소드 2의 결함 클래스; 학습 모드는 `[1]` |

촬영 목록·각도·scan Z·회전축·검출기 크기·pitch·두께·SDO·SDD와 볼륨 격자는 데이터 생성 결과에서 읽는다. 별도 기하를 Config에 재입력하지 않는다. 추론·통합은 `(volume_id, photons)`별로 수행한다.

## 실행 모드

| 모드 | 수행 내용 | 결과 상태 |
| --- | --- | --- |
| `train_infer` | 학습 자료 준비 → Neuro-T 학습 → 모델·Predictor 저장 → 전체 촬영 추론·통합·재투영 | 성공 시 `complete` |
| `train_prepare` | 엔진 연결 없이 학습 자료·라벨·분할 출처 저장 | `prepared` |
| `infer` | 기존 `.net` 또는 `.nrpd`를 읽어 추론·통합·재투영 | 성공 시 `complete` |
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

현재 볼륨 생성 기본값 `volume_count: 100`, `normal_sample_ratio: 0.5`는 정상 50개·결함 50개다. 중앙 Z=0 한 위치·18각도·광자 수 한 종류의 촬영 1,800장에 대한 기본 볼륨 단위 분할은 다음과 같다. 실제 분할은 `training/dataset.json`에서 확인한다.

| 메소드 | 학습 | 검증 | 시험 |
| --- | --- | --- | --- |
| 1 · ANC | 정상 30볼륨·540장 | 정상 10볼륨·180장 | 정상 10볼륨·180장 + 결함 실루엣이 있는 이상 영상 |
| 2 · SEG | 정상·결함 각 30볼륨·총 1,080장 | 정상·결함 각 10볼륨·총 360장 | 정상·결함 각 10볼륨·총 360장 |

현재 정상 RAW는 같은 고정 형상을 사용하고 촬영 시드만 달라지므로, 볼륨 단위로 분리해도 새로운 정상 형상에 대한 일반화 검증은 제한된다.

## 학습 모델과 결과 처리

학습 엔진의 `.net`을 NeuroR로 읽어 batch size 1 Predictor를 만들고 `model.nrpd`로 저장한다. 메소드 1은 `MODELIO_OUT_CAM`과 `MODELIO_OUT_ANOMALY_SCORE`, 메소드 2는 Segmentation 출력을 사용한다. 기존 `.net`과 `.nrpd`도 모델 종류·출력을 검사한다. `.nrpd`는 생성 장치와 호환되는 GPU·드라이버·SDK 환경이 필요하다.

1. 완료된 AIE 전처리 목록·영상과 원본 촬영 기하를 검증하고 학습 모드에서는 학습·검증·시험 자료와 라벨을 저장한다.
2. Neuro-T에서 모델을 학습하고 `.net`·엔진 지표·요청·상태를 보관한 뒤 Predictor를 저장한다.
3. 원본 촬영 목록과 대응하는 AIE 전처리 영상 전체를 추론한다. 메소드 1은 BGR CAM을 Hue 기반 스칼라 점수로 바꾸고 선택적으로 `anomaly_score / anomaly_score_max`를 곱한다. 메소드 2는 Contour 내부에서 Hole을 뺀 Mask들을 합집합으로 만든다.
4. 원본 촬영 기하로 시점별 점수를 3D 격자에 역투영하고 coverage로 정규화한다. 관측되지 않은 복셀은 0이다.
5. `volume_threshold`로 3D Mask를 만들고 같은 촬영 기하로 각 시점의 2D 검출 Mask를 재투영한다.

학습 실행의 추론·3D 통합은 학습에 사용한 영상을 포함해 **원본 촬영 전체**에서 수행한다. 실행 `dataset.json`의 `evaluation_scope`에 이 범위를 기록한다. 최종 분석 지표를 독립 시험의 일반화 성능으로 해석할 수 없다. 엔진 시험 지표도 볼륨 분리 여부와 분할 출처를 함께 확인해야 한다.

메소드 1의 색상 CAM은 보정된 픽셀 결함 확률이 아니다. 기하학적 라벨도 Monte Carlo noise·scatter·초점·blur를 포함한 실제 신호 영역과 다르다.

## 산출물과 상태

```text
Data/output/method_1 또는 method_2/run_.../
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
      model.net
      metrics.json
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

엔진 모델·지표·Predictor는 `train_infer` 성공 과정에서 생성하며 `train_prepare`에는 포함되지 않는다. `score.tiff`는 시점별 점수 또는 Segmentation Mask, `detection.png`는 최종 0/255 Mask다. 통합 RAW는 float32 점수와 0/1 Mask이며 JSON에 격자 정보를 기록한다. `run.json`은 모델·추론·통합·투영 시간과 경로를 제공하고 루트 `dataset.json`의 `groups`가 각 결과를 연결한다.

모든 촬영의 추론·통합·재투영이 완료됐을 때만 출력 루트 `latest.json`을 갱신한다. `train_prepare`는 `prepared`, `validate`는 `validated`이며 마지막 완료 추론을 대체하지 않는다. 실패 상태와 오류는 실행 보고서에 기록한다.

`analysis_visualization`은 완료된 메소드 결과가 원본 촬영의 볼륨·광자 수·시점과 일치하는지 확인하고 최종 Mask를 GT와 비교한다. 지표·한계·대시보드 계약은 [분석 가이드](analysis_visualization.md)를 참고한다.
