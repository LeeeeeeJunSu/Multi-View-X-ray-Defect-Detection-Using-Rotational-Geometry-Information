# 메소드 1·2 구현 및 실행

## 구성

- Windows x64, MSVC, C++17, CMake 3.24 이상 및 Ninja를 사용한다. 개발 도구 탐색과 VS Code 설정은 [개발 환경 및 워크플로우](development.md)를 참고한다.
- `third_party/Rigel`에 Rigel 5.0 SDK, `third_party/NeuroR`에 뉴로클 NeuroR 추론 SDK를 보관한다.
- `cmake/ThirdPartyTargets.cmake`는 SEC-LinacX-Viewer와 같은 Debug/Release import library 매핑을 사용한다. Rigel은 `*_500[d]_v142.lib`, NeuroR은 `nrt[_d].lib`를 연결한다.
- NeuroR 패키지의 헤더 폴더명 `lnclude`는 벤더 원본 그대로 유지한다.
- Rigel은 이미지 입출력·변환·리사이즈·Contour 기하 연산·3D 기하·역투영·재투영을 담당한다. NeuroR은 사용자가 준비한 Predictor의 로딩과 딥러닝 추론을 담당한다.
- 학습, 학습 데이터 관리, `.net`에서 `.nrpd`로의 변환은 실행 프로그램의 범위에 포함하지 않는다.

## 모델 준비

1. Neuro-T/뉴로클 5.0에서 모델을 학습하고 대상 GPU용 `.nrpd` Predictor를 준비한다.
2. 메소드 1은 `input/02_method_1/anomaly.nrpd`, 메소드 2는 `input/03_method_2/segmentation.nrpd`에 배치한다. 각 프로젝트의 Config에서 `model_path`로 입력 폴더 안의 모델을 지정한다.
3. 두 모델 모두 batch size 1로 저장한다. `.nrpd`는 GPU용 최적화 Predictor이므로 저장 시 사용한 장치와 호환되는 GPU 및 실행 환경을 사용한다.
4. 메소드 1은 **Anomaly Classification** 모델이며 CAM과 anomaly score 출력이 포함되어야 한다. Predictor 생성·내보내기 시 `MODELIO_IN_IMAGE | MODELIO_OUT_CAM | MODELIO_OUT_ANOMALY_SCORE` 출력을 선택한다.
5. 메소드 2는 **Segmentation** 모델이며, `defect_class_ids`에 검출할 결함 클래스 번호를 명시한다. 예제의 `[1]`은 예시이며 사용자의 클래스 구성에 맞게 변경한다.

## 입력 설정

각 메소드는 인자 없이 고정 `input/02_method_1/config.json` 또는 `input/03_method_2/config.json`을 읽는다. 파일은 이미 제공하며 모델 경로, 영상 경로, 기하정보와 `execution_mode`를 이 Config에서 수정한다. 같은 입력 폴더의 `config.example.json`은 실제 추론 설정 템플릿이다. 결과와 로그는 각각 `output/02_method_1/`, `output/03_method_2/`에 저장한다. **예제의 크기·거리·각도·임계값은 실행 형식을 보여주는 예시 값이다.**

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `validate`: 영상·기하 검증(모델 불필요), `infer`: 모델 로딩 후 실제 검출. |
| `model_path`, `output_directory` | 모델과 결과 경로. 상대 경로는 설정 파일이 있는 폴더를 기준으로 해석한다. |
| `neuro_device`, `rigel_device` | 각 SDK의 GPU 번호. |
| `rigel_gpu` | Rigel 투영 계산의 GPU 사용 여부. `false`는 CPU 계산이며 `.nrpd` 추론은 GPU를 사용한다. |
| `input_channels` | 모델 입력 채널 수: 1 또는 3. 3채널이면 회색값을 RGB에 반복한다. |
| `input_min`, `input_max` | 원본 X-ray 값을 0~255로 고정 선형 변환하는 구간. 학습 시 전처리와 동일하게 설정한다. |
| `detector.size` | 영상의 `[width, height]`. |
| `detector.pixel_pitch_mm` | 검출기 `[x, y]` Pixel Pitch, mm. |
| `volume.size`, `volume.spacing_mm` | 3D 통합 격자의 `[x, y, z]` 크기와 Voxel 간격, mm. |
| `volume.center_mm` | 3D 통합 격자의 중심, mm. |
| `geometry.sod_mm`, `geometry.sdd_mm` | Source–Object 및 Source–Detector 거리, mm. `0 < SOD < SDD`. |
| `views[].gantry_angle_deg` | Rigel legacy DICOM `ConebeamGeometry`의 `[X, Y, Z]` Gantry 각도, degree. |
| `views[].detector_offset_mm`, `views[].source_offset_mm` | 선택적 검출기·광원 `[x, y]` offset, mm. |
| `volume_threshold` | 정규화된 3D 점수에 적용할 임계값. `score > threshold`인 Voxel을 선택한다. |
| `anomaly_score_max`, `weight_cam_by_score` | 메소드 1의 영상 이상 점수 정규화 상한 및 CAM 가중 적용 여부. |

입력 영상은 scalar uint8·uint16·int16·float32 TIFF/PNG 등 Rigel 지원 형식 또는 `.dcm`을 사용한다. Headerless RAW는 먼저 크기·dtype 정보를 이용해 Rigel 지원 영상으로 변환한다. 최소 두 시점을 입력해야 한다. 원본 영상의 크기가 검출기 크기와 다르면 오류로 처리한다.

좌표계는 Rigel `ConebeamGeometry`의 legacy DICOM convention이다. `createProjectionInfo`와 `createVolume`으로 detector/volume의 Origin·Spacing·Direction을 구성한다. **물체 회전각을 Gantry 각도로 그대로 넣기 전에 회전 축·부호·촬영 좌표계의 대응을 확인한다.** Crop, flip 또는 영상 리사이즈를 했다면 촬영 기하정보도 그에 맞춰 보정해야 한다.

## 처리 과정

1. Rigel로 X-ray 영상을 읽고 지정한 학습 전처리 구간으로 uint8 입력을 만든다.
2. NeuroR `PredictorV2(device, nrpd_path, true)`로 시점별 추론을 실행한다.
3. 메소드 1은 BGR CAM을 색상의 Hue에 따라 스칼라 점수로 변환하고, 선택적으로 `anomaly_score / anomaly_score_max`를 곱한다. 메소드 2는 선택된 클래스의 Contour 내부를 채우고 Hole을 제외한 0/1 Mask를 만든다. 여러 객체는 합집합으로 결합한다.
4. Rigel `rgBackprojection`으로 각 시점의 점수맵을 임시 3D Volume에 역투영한 뒤 적산한다. 시점별 검출기 범위 밖 값은 0으로 처리한다. 동일 기하에서 값 1의 영상도 역투영해 coverage를 적산한다.
5. `적산 점수 / 적산 coverage`로 정규화한다. 검출기 범위 밖 Voxel은 0으로 처리하며, 점수 최대값으로 매번 스케일을 바꾸지 않는다.
6. Threshold로 3D Mask를 만들고 Rigel `rgBinaryForwardProjection`으로 각 시점의 2D 검출 Mask를 생성한다. CPU·GPU의 foreground 값 차이는 저장 전에 0/255로 통일한다.

**메소드 1의 CAM은 색상으로 표현된 설명용 출력이므로 변환 결과는 보정된 픽셀 결함 확률이 아니다.** 첨부 Viewer의 BGR CAM·Hue 및 영상 이상 점수 활용 방식에 맞춰 구현했다. 다른 Palette를 사용한 모델이나 원시 픽셀별 anomaly map이 필요한 실험에는 해당 출력에 맞는 변환을 추가해야 한다. 기본 이상 점수 상한 100도 모델 출력 범위에 맞게 설정한다.

## 빌드 및 실행

VS Code에서 `Method1 Debug` 또는 `Method2 Debug`를 선택하고 F5를 누른다. 자동 빌드 후 Args 없이 고정 Config를 읽는다. 제공된 기본 Config는 실제 GGEMS 예제 영상 2장을 검증하는 `execution_mode: "validate"`다. 사용자 학습 `.nrpd` 모델은 포함하지 않는다.

실제 검출은 모델을 배치하고 `model_path`, 영상·전처리·기하 설정을 맞춘 다음 `execution_mode`를 `infer`로 변경한다. 예제 영상의 RigelSim world Y축 배치를 legacy ConebeamGeometry에 그대로 대응한다고 가정해서는 안 된다. 예제 입력 사양과 기하 제한은 [메소드 1 입력](../input/02_method_1/README.md)과 [메소드 2 입력](../input/03_method_2/README.md)에 기록했다.

```powershell
.\tools\build-release.ps1 -Test
.\tools\run-release.ps1 -App Method1
.\tools\run-release.ps1 -App Method2
# 빌드된 파일도 인자 없이 실행
.\Build\Release\method1.exe
```

`validate`는 설정과 영상 크기를 확인하며 Predictor를 로딩하지 않는다. `infer`는 모델 파일 존재·크기와 실제 Predictor 형식·모델 종류를 검사하고 검출을 수행한다. DLL은 빌드 시 SDK의 `bin`에서 실행 파일 폴더로 복사한다. 첨부 Viewer와 동일하게 SDK에 포함된 구형 MSVC runtime DLL 4종을 실행 폴더에서 제외하며 설치된 MSVC 2015–2022 x64 runtime을 사용한다.

CMake가 빌드 시 저장소 경로를 기록하므로 작업 디렉터리와 무관하게 같은 Config를 읽는다. 저장소를 이동하면 다시 빌드한다. 진단용 `[config.json] [--validate]`, 스크립트의 `-ConfigPath`·`-ValidateOnly`·`-ShowHelp`도 계속 지원하지만 일반 실행에는 필요 없다.

## 결과 파일

| 파일 | 내용 |
| --- | --- |
| `view_XXXX/score.tiff` | 시점별 float32 점수맵 또는 0/1 Segmentation Mask. |
| `view_XXXX/detection.png` | 다중 시점 통합 후 재투영한 0/255 검출 Mask. |
| `fused_score.raw`, `fused_mask.raw` | 통합 점수와 0/1 Mask의 float32 3D Volume. |
| `fused_score.json`, `fused_mask.json` | RAW의 크기·dtype·byte order·Spacing·Origin·Direction. |
| `config.json`, `run.json` | 실행 설정 및 시점별 추론·역투영·재투영 시간. |

추론 시간은 `PredictorV2::predict` 호출 시간이며, 다중 시점 통합 시간은 역투영·정규화·Threshold·재투영 계산 시간이다. 파일 읽기·쓰기와 모델 준비 시간은 해당 계산 시간에서 제외한다. 모델 준비 시간은 별도 기록한다. 출력 폴더를 재사용하면 같은 이름의 결과 파일을 덮어쓴다.

GT 기반 Precision·Recall·F1-score 및 객체 매칭 평가는 6단계 결과 해석 모듈에서 수행할 수 있도록 검출 Mask를 제공한다.

## API 근거 및 테스트

- Public headers: `RigelCore/RgImageIO.h`, `RigelCore/RgGeometricOperations.hpp`, `RigelRad/RgConebeamGeometry.h`, `RigelRad/RgRadUtil.h`, `RigelRad/RgBackprojection.h`, `RigelRad/RgForwardProjection.h`, `RigelImageProcessing/RgImageThreshold.h`, `NeuroR/lnclude/nrt.h`.
- Rigel 예제 패턴: `rad04.7 DynamicOnlineGeometricCalibrationEx.cpp`의 detector/volume 생성 및 시점 index 설정.
- Rigel 테스트 근거: `RigelPerformanceTests/rad/RgForwardAndBackprojectionTests.cpp`, `RigelRad.Tests/Testcases/RgBinaryForwardProjectionTests.cpp`. 예제·테스트는 Rigel 구현 스킬의 bundled reference에 포함된 소스다.
- 프로젝트 `tests/PipelineTests.cpp`는 설정 오류, CAM 변환, Contour 내부·경계·Hole·객체 합집합, 정상/결함 점수의 역투영·정규화·재투영, 검출기 밖 Voxel을 검증한다. CTest는 CPU 및 GPU 계산 경로를 각각 실행한다. 사용자 학습 모델을 이용한 정확도 검증은 별도 입력 모델·데이터가 필요하다.
