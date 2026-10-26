# 회전 기하정보를 활용한 다중 시점 X-ray 결함 검출

**Multi-View X-ray Defect Detection Using Rotational Geometry Information**

융합시스템심화종합설계 7조의 프로젝트로, 여러 회전각에서 촬영한 X-ray 영상과 촬영 기하정보를 함께 활용해 결함 검출 성능을 높이는 것을 목표로 한다. 단일 영상에서 구분하기 어려운 저대비·미세 결함과 노이즈를 다중 시점의 기하학적 일관성을 이용해 구분하고, 오탐 감소 효과를 비교한다.

`volume_generation`은 다층 원통·별형 중앙 빈 공간과 결함 생성 규칙을 입력받아 재질 번호 RAW, 3D 결함 위치와 볼륨 정보를 생성한다. 현재 사양은 외경 250 mm·Z 길이 118 mm, 138×138×59 복셀이며 간격은 XY 약 1.992754 mm·Z 2 mm다. 한 번 실행하면 총 100개(정상 50개·결함 50개)를 생성한다. 결함 볼륨에는 기공(Void)만 4–7개 만들고, 각 기공 전체가 현재 촬영 조건의 18각도 모두에서 검출기 FOV 안에 들어가도록 배치한다. [전체 모델 사양](Docs/volume_generation_spec.md)에서 수치·생성 규칙을 관리한다. 생성 수와 정상 비율은 Config의 `volume_count`·`normal_sample_ratio`로 조절한다. 다른 결함 종류와 기존 단일 재질 원통·구·타원체 모드도 지원한다. `data_generation`은 이 목록과 촬영 조건으로 RigelSim GGEMS GPU Monte Carlo 촬영을 수행한다. `preprocessing`은 완료된 촬영에 Rigel AIE 필터를 적용한다. 메소드 1·2는 전처리 결과에서 학습 데이터를 만들고 Neuro-T 엔진으로 학습한 모델을 NeuroR로 추론해 검출 결과를 저장한다. Rigel 5.0이 영상 처리와 기하·3D 통합을 담당하며 `analysis_visualization`은 완료된 추론 결과를 형상 GT와 비교해 지표·대시보드를 만든다.

## 프로젝트 구조

```text
.
├── Implement/                 # 구현 소스
│   ├── volume_generation/     # RAW 볼륨·3D 결함 위치·볼륨 정보 생성
│   ├── data_generation/       # GGEMS GPU 촬영·2D 결함 위치 생성
│   ├── preprocessing/         # 촬영 영상의 Rigel AIE 전처리
│   ├── method_1/              # Anomaly Detection
│   ├── method_2/              # Segmentation
│   ├── analysis_visualization/ # 2D/3D GT 비교·지표·대시보드
│   └── common/                # 공통 설정·학습 데이터·엔진 연동·추론·기하 처리
├── Docs/                      # 단계별 안내·개발·SDK 문서
│   ├── reference/             # 원본 제안서·주차별 보고서 PDF
│   └── third_party/           # Rigel·NeuroR API 문서와 SDK PDF
├── Data/
│   ├── input/<stage>/         # 단계별 config.json만 보관
│   └── output/<stage>/        # 실행 결과 및 logs/
├── Third_Party/               # 원본 Rigel 및 NeuroR SDK
├── Tools/                     # 빌드·실행·검사 스크립트
├── .vscode/                   # 빌드 Task 및 C++ 디버깅 설정
├── CMakeLists.txt
├── Sdk.cmake                  # SDK 연결 및 런타임 배치
└── README.md
```

구현은 `Implement`, 문서는 `Docs`, 실행 데이터는 `Data`에서 관리한다. 메소드 1·2의 이름은 4주차 보고서의 검출 방법 순서에 맞춘다. SDK의 헤더·라이브러리·바이너리 구조는 `Third_Party`에 유지하며 벤더 API 문서와 PDF는 `Docs/third_party`에서 관리한다.

각 `Data/input/<stage>/`에는 `config.json`만 두고, 결과는 `Data/output/<stage>/`에 저장한다. `stage`는 `volume_generation`, `data_generation`, `preprocessing`, `method_1`, `method_2`, `analysis_visualization`이다. Config 안의 상대 경로는 해당 Config 폴더 기준이다. 데이터 생성은 완료된 볼륨 목록을 읽고, 전처리는 완료된 촬영 목록을 읽는다. 메소드 1·2는 완료된 전처리 결과를, 분석은 원본 촬영과 메소드 결과를 참조한다. 입력 실행은 각 Config의 경로로 선택한다. 외부 RAW·GT와 사용자 모델은 원래 저장 위치를 Config의 경로로 지정하며 TIFF·RAW·GT를 다음 단계의 입력 폴더로 복사할 필요가 없다. 데이터 생성·전처리·메소드의 출력 루트 `latest.json`은 마지막 완료 실행을 가리킨다. 런타임 로그는 `Data/output/<stage>/logs/`, 빌드 산출물은 `Build/Debug`·`Build/Release`에서 관리한다.

```text
VolumeGeneration → DataGeneration → Preprocessing → Method1 / Method2 → AnalysisVisualization
```

## VS Code에서 실행

VS Code의 실행 및 디버그에서 `VolumeGeneration Debug`, `DataGeneration Debug`, `Preprocessing Debug`, `Method1 Debug`, `Method2 Debug`, `AnalysisVisualization Debug` 중 하나를 선택하고 F5를 누른다. 자동 빌드 후 **Args나 경로 입력 없이** 다음 고정 Config를 읽는다.

| 프로젝트 | 고정 Config | 예제 기본 동작 |
| --- | --- | --- |
| VolumeGeneration | `Data/input/volume_generation/config.json` | 반지름 125 mm·길이 118 mm의 Z축 다층 원통·별형 공동, 138×138×59 복셀·XY 약 1.992754 mm/Z 2 mm; 정상 50개·결함 50개, 기공 4–7개를 모든 18각도 FOV 안에 배치 |
| DataGeneration | `Data/input/data_generation/config.json` | 볼륨 중앙 Z=0 mm 한 곳에서 18각도(0°~340°·20° 간격), 1,000,000,000 광자, 256²·0.4 mm 검출기, 유효 면적 102.4² mm, SOD 1,000 mm·ODD 194.75 mm; 총 1,800회 |
| Preprocessing | `Data/input/preprocessing/config.json` | 촬영 영상에 Rigel AIE 적용 후 학습·추론 입력 저장 |
| Method1 | `Data/input/method_1/config.json` | 정상 영상으로 Anomaly Classification 학습 후 CAM·점수 추론 및 3D 통합 |
| Method2 | `Data/input/method_2/config.json` | 결함 실루엣의 이진 라벨로 Segmentation 학습 후 추론 및 3D 통합 |
| AnalysisVisualization | `Data/input/analysis_visualization/config.json` | 완료된 촬영·메소드 결과의 GT 지표·대시보드 생성 |

실행 파일도 인자 없이 호출할 수 있다. CMake가 빌드 시 저장소 경로를 기록하므로 작업 디렉터리가 달라도 같은 Config를 읽는다. 경로·RAW 크기/타입/간격·촬영 조건·모델·전처리·실행 모드는 Config에서 변경한다. 상대 데이터 경로는 해당 Config 폴더 기준이다. 저장소를 이동하면 다시 빌드한다.

볼륨 생성의 `execution_mode`는 `generate`/`validate`, 데이터 생성은 `generate`/`prepare`/`validate`, 전처리는 `process`/`validate`, 메소드 1·2는 `train_infer`(기본값)/`train_prepare`/`infer`/`validate`, 분석 단계는 `analyze`/`validate`다. `train_infer`는 학습 데이터 준비 → Neuro-T 학습 → 모델 저장 → 추론·3D 통합을 실행한다. `train_prepare`는 엔진 연결 없이 학습 데이터만 저장하며, `infer`는 `model_path`의 기존 `.net` 또는 `.nrpd`를 사용한다. `validate`와 `-ValidateOnly`는 촬영 입력만 검증한다. 준비·검증 결과는 분석 입력이 아니다.

학습 기본값은 Neuro-T REST `127.0.0.1:8002`, `normal` 네트워크, 512×512 입력, 100 epochs, 증강 사용이다. 배치 크기와 학습률은 엔진이 정한다. 메소드 1에는 정상 학습 10장·검증 3장·시험 3장 이상과 이상 시험 영상 1장 이상이 필요하다. 설정·분할·출력 계약은 [메소드 구현 가이드](Docs/implementation.md)에 있다.

문서는 `Docs`에서 한곳에 관리한다.

| 문서 | 내용 |
| --- | --- |
| [볼륨 생성](Docs/volume_generation.md) | 피사체·결함 설정, RAW·3D 위치 출력 계약 |
| [데이터 생성](Docs/data_generation.md) | GGEMS GPU Monte Carlo 촬영, 광원·검출기 확장, 프로젝션 출력 계약 |
| [AIE 전처리](Docs/preprocessing.md) | 촬영 결과 입력·AIE 파라미터·전처리 결과와 학습 연결 |
| [메소드 1·2 구현](Docs/implementation.md) | 학습 데이터·Neuro-T 학습, 모델 저장, 추론·3D 통합·재투영 |
| [분석 및 시각화](Docs/analysis_visualization.md) | GT 지표와 대시보드 |
| [개발 환경](Docs/development.md) | CMake·SDK 구성, 빌드·실행·VS Code·검사 도구 |
| [SDK 관리](Docs/third_party.md) | 벤더 폴더 구조와 버전·런타임 관리 |

## 볼륨 생성

`volume_generation.exe`는 `volume_count`, `normal_sample_ratio`, `physical_size_mm`, `volume_size`, `object`, 종류별 `defects`를 입력받아 재질 볼륨을 생성한다. 제공 Config는 원점 중심 Z축의 다층 원통이다. 케이스·단열층·라이너의 요청 두께는 1.5·1·0.375 mm이며, XY 간격 기준으로 올림해 세 층 모두 약 1.992754 mm로 생성한다. 촬영에는 G4_Fe·G4_NEOPRENE·G4_PLEXIGLASS·G4_GLASS_PLATE 표준 근사 재질을 사용한다. 중앙에는 별 끝 외접 직경 75 mm·골 직경 37.5 mm·길이 118 mm의 6개 꼭짓점 별형 G4_AIR 공간을 둔다. 원통 반지름은 125 mm, 길이는 118 mm다. 볼륨 물리 크기는 275×275×118 mm, RAW 격자는 138×138×59 voxels다. 복셀 간격은 `[275/138,275/138,2]` mm다. 원통과 중앙 공동의 Z 길이는 모두 118 mm이며 양 끝이 열려 있다.

현재 Config는 충전재 내부 구형 기공(Void)만 결함 볼륨당 4–7개 생성한다. 요청 직경 범위는 0.625–5 mm이며, 세 축 간격의 최댓값 2 mm 기준으로 올림한 실제 직경은 2·4·6 mm다. 올림한 형상으로 최소 한 복셀을 바꾸도록 배치하며 들어가지 않는 형상은 오류로 종료한다. 복셀 간격보다 작은 층과 기공의 미세 형상은 재현하지 않는다. 정상 샘플 수는 `volume_count × normal_sample_ratio`를 반올림하고 정상·결함 번호 순서는 시드로 섞는다. 다른 Config에서는 Void·Inclusion 구, Crack 회전 타원체, Debonding 계면 부채꼴 규칙을 선택해 사용할 수 있다. 기존 `object.shape: "cylinder"`·`"box"`와 `defect_shape`를 쓰는 단일 재질 구·타원체 모드에도 같은 결함 치수 올림을 적용한다. 복셀 간격은 볼륨 물리 크기 / 복셀 수로 계산한다.

제공 Config는 `volume_count: 100`, `normal_sample_ratio: 0.5`이며 `defect_placement.acquisition_config: "../data_generation/config.json"`으로 촬영 기하를 읽는다. 기존 촬영 manifest 없이 볼륨을 먼저 만들 수 있다. `visibility: "all_views"`로 결함 형상에 반 복셀 여유를 포함해 영향을 받는 복셀 셀 전체가 모든 18각도 FOV 안에 들어가는지 검사한다. 이는 이상적인 점광원 기하의 포함 보장이며 잡음 속 검출 가능성을 판정하지 않는다. 기존 `any_view` 모드는 최소 한 각도의 완전 포함을 보장하며 `visibility` 생략 시 기본값이다. RAW 한 개는 1,123,596 bytes, 100개의 합계는 112,359,600 bytes다.

출력은 볼륨별 `volume.raw`, 공간·피사체·재질 정보 `volume.json`, 중심·주축 길이·XYZ 회전·복셀 수가 포함된 `defects.json`과 전체 `dataset.json`이다. 층의 `thickness_mm`은 유효 두께이고 `requested_thickness_mm`에 원래 요청을 보존한다. 실행 스냅샷의 결함 범위·비율은 원래 샘플링 규칙을 유지하며 `defects.json`은 올림한 실제 GT 치수를 기록한다. 성공한 실행의 볼륨 목록은 `Data/output/volume_generation/latest.json`으로도 기록하며 데이터 생성이 RAW와 유효 GT를 직접 읽는다. Config를 바꾸면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행해야 새 조건을 적용한다. 설정·좌표 계약은 [볼륨 생성 가이드](Docs/volume_generation.md)를 참고한다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-release.ps1 -App DataGeneration
```

## 데이터 생성

- **구현:** `data_generation.exe`가 `volumes_manifest` 또는 `volumes` 배열에서 RAW·볼륨 정보·3D 결함 위치를 읽는다. 결과는 `Data/output/data_generation/`에 저장한다.
- **실행:** `Tools/run-release.ps1 -App DataGeneration`. 볼륨별 다중 시점 영상, 원본 RAW 사본, 촬영 메타데이터와 `projections.json`을 저장한다. 입력 검증은 `-ValidateOnly`, 시뮬레이션 없이 데이터 준비는 `-PrepareOnly`를 사용한다.
- **가이드:** [데이터 생성 설정·결과·SDK 계약](Docs/data_generation.md).
- **도구:** RADVIZ Rigel 5.0의 RigelSim 및 GGEMS 기반 GPU Monte Carlo X-ray 시뮬레이션.
- **데이터:** 재질별 3D Voxel Volume과 촬영 조건을 입력하고, 입력의 형상과 재질을 유지하며 회전각별 영상을 생성한다.
- **실험:** 볼륨 생성에서 결함 수·직경별 입력을 만들고, 데이터 생성에서 광자 수·시점 조건을 바꿔 노이즈를 비교한다.
- **필요 정보:** 광원 Spectrum·Focal Spot·Pencil Beam, SDO·SDD·회전 중심·시점별 회전각, 입력 볼륨의 재질·Voxel 정보, 검출기 크기·재질·두께·Blur, 광자 수·Random Seed. 상세 광원·검출기 설정은 공개 RigelSim facade에 전달하며 확장 필드는 실행 설정에 보존한다.
- **실행 환경:** OpenCL 지원 GPU·드라이버, GGEMS 연동 RigelSim 모듈 및 물질 데이터. 시점별 영상과 촬영 기하정보를 함께 관리한다.

## 메소드 1: Anomaly Detection

전처리의 완료 결과에서 정상 영상을 분리해 Neuro-T Anomaly Classification 모델을 학습한다. 학습 모델의 CAM·점수를 3D로 통합한 뒤 2D 검출 Mask를 생성한다. `preprocessing_directory`와 `projection_image: "preprocessed_image_path"`로 입력을 선택하며 크기·거리·각도는 데이터 생성 결과에서 가져온다. 정상은 명시적인 빈 결함 목록으로 확인하고, 결함 주석이 없는 영상을 정상으로 취급하지 않는다.

## 메소드 2: Segmentation

3D 결함과 픽셀 중심 광선의 교차로 이진 Segmentation 라벨을 만들고 Neuro-T로 학습한다. 배경은 0, 결함은 1이며 학습 모드의 `defect_class_ids`는 `[1]`이다. 추론 Contour를 Mask로 변환해 시점별 결과를 3D로 통합·재투영한다. 메소드 1·2는 학습 자료·엔진 요청·학습 모델·Predictor를 실행 폴더에 보관하고 `(volume_id, photons)`별 결과를 `dataset.json`의 `groups`에 기록한다.

분할은 검증 20%·시험 20%·나머지 학습이며 메소드 1은 정상 자료에 이 비율을 적용하고 이상 영상은 전부 시험에 둔다. 가능한 경우 볼륨 단위로 나누며 볼륨 수가 부족하면 시점 단위로 나누고 독립적이지 않은 분할임을 기록한다. 같은 볼륨·시점의 광자 수 변형은 같은 분할에 둔다. 추론·3D 통합은 학습에 사용한 영상을 포함해 원본 촬영 전체에서 수행하므로 최종 분석 지표를 독립 시험 성능으로 해석할 수 없다.

## 결과 해석 및 시각화

`analysis_visualization.exe`는 데이터 생성과 메소드 1·2의 완료 결과를 읽어 2D/3D 지표와 미리보기·대시보드를 만든다. 실패·부분·검증만 수행한 결과와 서로 다른 촬영 실행을 섞은 입력은 거부한다. 2D GT는 광선–결함 형상 교차로 실루엣을 계산하고, 3D GT는 원본 격자의 복셀 중심 포함 여부로 계산한다. 중심점이나 bbox에서 GT Mask를 만들지 않는다.

### 공통 평가 기준

- 최종 2D·3D Mask를 GT 합집합과 비교해 픽셀·복셀 TP/FP/FN/TN, Precision·Recall·F1·Dice·IoU를 계산한다. 정의할 수 없는 값은 `null`이다.
- 결함별 recall은 GT와 예측이 한 픽셀/복셀 이상 겹치면 hit이다. 2D는 visible·unclipped이며 샘플링 픽셀이 있는 결함, 3D는 샘플링 복셀이 있는 결함을 평가한다.
- `score_threshold`는 별도의 보조 `score_metrics`에 적용한다. 최종 Mask 지표는 실제 메소드가 만든 Mask를 사용한다.
- 원본 촬영과 2D 크기·3D 크기·간격·origin·direction이 일치해야 한다. 기하 GT는 noise·scatter·초점·blur의 실제 신호 영역을 뜻하지 않는다.
- `metrics.json`, `metrics.csv`, `dashboard.html`, `previews/*.png`에 결과를 저장한다. 학습 실행의 `evaluation_scope`와 분할 출처를 함께 확인한다. 단일 볼륨의 시점 분할은 독립 시험이 아니다.

설정과 지표 정의는 [분석 및 시각화 가이드](Docs/analysis_visualization.md)에 있다.

## 참고 자료

원본 PDF는 `Docs/reference/`에 보관한다.

- [프로젝트 제안서](Docs/reference/융합시스템심화종합설계+제안서_7조.pdf)
- [3주차 보고서](Docs/reference/융합시스템심화종합설계+3주차+보고서_7조.pdf)
- [4주차 보고서](Docs/reference/융합시스템심화종합설계+4주차+보고서_7조.pdf)
- [5주차 보고서](Docs/reference/융합시스템심화종합설계_5주차_보고서_7조.pdf)

선행 연구의 상세 내용과 출처는 3주차 및 4주차 보고서를 참고한다.
