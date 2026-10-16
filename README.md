# 회전 기하정보를 활용한 다중 시점 X-ray 결함 검출

**Multi-View X-ray Defect Detection Using Rotational Geometry Information**

융합시스템심화종합설계 7조의 프로젝트로, 여러 회전각에서 촬영한 X-ray 영상과 촬영 기하정보를 함께 활용해 결함 검출 성능을 높이는 것을 목표로 한다. 단일 영상에서 구분하기 어려운 저대비·미세 결함과 노이즈를 다중 시점의 기하학적 일관성을 이용해 구분하고, 오탐 감소 효과를 비교한다.

`volume_generation`은 다층 원통·별형 중앙 빈 공간과 Void·Debonding·Crack·Inclusion을 입력받아 재질 번호 RAW, 3D 결함 위치와 볼륨 정보를 생성한다. 전체 요청 사양은 외경 2,000 mm·길이 7,000 mm, 2 mm 복셀, 총 200개(정상 60개·결함 140개)이며 [전체 모델 사양](Docs/volume_generation_spec.md)에서 수치·생성 규칙을 관리한다. 시험 생성 수는 Config의 `volume_count`로 조절한다. 기존 단일 재질 원통·구·타원체 모드도 지원한다. `data_generation`은 이 목록과 촬영 조건으로 RigelSim GGEMS GPU Monte Carlo 촬영을 수행한다. 메소드 1·2는 촬영 결과를 직접 읽어 사용자 학습 `.nrpd`로 검출하고, `analysis_visualization`은 완료된 추론 결과를 형상 GT와 비교해 지표·대시보드를 만든다. Rigel 5.0이 영상 처리와 기하·3D 통합을, 뉴로클 NeuroR 5.0이 모델 추론을 담당한다.

## 프로젝트 구조

```text
.
├── Implement/                 # 구현 소스
│   ├── volume_generation/     # RAW 볼륨·3D 결함 위치·볼륨 정보 생성
│   ├── data_generation/       # GGEMS GPU 촬영·2D 결함 위치 생성
│   ├── method_1/              # Anomaly Detection
│   ├── method_2/              # Segmentation
│   ├── analysis_visualization/ # 2D/3D GT 비교·지표·대시보드
│   └── common/                # 공통 설정·추론·기하·경로 처리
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

각 `Data/input/<stage>/`에는 `config.json`만 두고, 결과는 `Data/output/<stage>/`에 저장한다. `stage`는 `volume_generation`, `data_generation`, `method_1`, `method_2`, `analysis_visualization`이다. Config 안의 상대 경로는 해당 Config 폴더 기준이다. 데이터 생성은 볼륨 생성의 `latest.json` 볼륨 목록을 읽고, 메소드 1·2와 분석 단계는 앞 단계의 실행 폴더 또는 출력 루트를 참조한다. 외부 RAW·GT와 사용자 모델은 원래 저장 위치를 Config의 경로로 지정하며 TIFF·RAW·GT를 다음 단계의 입력 폴더로 복사할 필요가 없다. 데이터 생성과 메소드의 출력 루트 `latest.json`은 마지막 완료 실행을 가리킨다. 런타임 로그는 `Data/output/<stage>/logs/`, 빌드 산출물은 `Build/Debug`·`Build/Release`에서 관리한다.

```text
VolumeGeneration → DataGeneration → Method1 / Method2 → AnalysisVisualization
```

## VS Code에서 실행

VS Code의 실행 및 디버그에서 `VolumeGeneration Debug`, `DataGeneration Debug`, `Method1 Debug`, `Method2 Debug`, `AnalysisVisualization Debug` 중 하나를 선택하고 F5를 누른다. 자동 빌드 후 **Args나 경로 입력 없이** 다음 고정 Config를 읽는다.

| 프로젝트 | 고정 Config | 예제 기본 동작 |
| --- | --- | --- |
| VolumeGeneration | `Data/input/volume_generation/config.json` | 반지름 500 mm·길이 3,500 mm의 Z축 다층 원통·별형 공동, 모든 길이 0.5배·1 mm 복셀; 현재 시험용 1개 |
| DataGeneration | `Data/input/data_generation/config.json` | 자동 안전 Z 11곳에서 각각 18각도(0°~340°·20° 간격), 1,000,000,000 광자, 2048²·0.2 mm 검출기, SOD 4,000 mm·ODD 779 mm; 볼륨당 198회 |
| Method1 | `Data/input/method_1/config.json` | 완료된 데이터 생성 촬영·기하 검증; 모델 추론 없음 |
| Method2 | `Data/input/method_2/config.json` | 완료된 데이터 생성 촬영·기하 검증; 모델 추론 없음 |
| AnalysisVisualization | `Data/input/analysis_visualization/config.json` | 완료된 촬영·메소드 결과의 GT 지표·대시보드 생성 |

실행 파일도 인자 없이 호출할 수 있다. CMake가 빌드 시 저장소 경로를 기록하므로 작업 디렉터리가 달라도 같은 Config를 읽는다. 경로·RAW 크기/타입/간격·촬영 조건·모델·전처리·실행 모드는 Config에서 변경한다. 상대 데이터 경로는 해당 Config 폴더 기준이다. 저장소를 이동하면 다시 빌드한다.

볼륨 생성의 `execution_mode`는 `generate`/`validate`, 데이터 생성은 `generate`/`prepare`/`validate`, 메소드 1·2는 `infer`/`validate`, 분석 단계는 `analyze`/`validate`다. 사용자 학습 `.nrpd` 모델은 포함되어 있지 않아 메소드 기본값은 `validate`다. 저장소의 `models` 또는 별도 위치에 모델을 준비해 `model_path`로 지정하고 전처리·클래스·CAM 설정을 맞춘 뒤 `infer`로 실제 검출을 완료해야 분석할 수 있다. 기본 모델 경로 `../../../models/anomaly.nrpd`·`../../../models/segmentation.nrpd`는 저장소 루트의 `models`를 가리킨다. 검증만 수행한 메소드 결과는 분석 입력이 아니다.

문서는 `Docs`에서 한곳에 관리한다.

| 문서 | 내용 |
| --- | --- |
| [볼륨 생성](Docs/volume_generation.md) | 피사체·결함 설정, RAW·3D 위치 출력 계약 |
| [데이터 생성](Docs/data_generation.md) | GGEMS GPU Monte Carlo 촬영, 광원·검출기 확장, 프로젝션 출력 계약 |
| [메소드 1·2 구현](Docs/implementation.md) | 촬영 결과 입력, 모델 준비, 추론·3D 통합·재투영 |
| [분석 및 시각화](Docs/analysis_visualization.md) | GT 지표와 대시보드 |
| [개발 환경](Docs/development.md) | CMake·SDK 구성, 빌드·실행·VS Code·검사 도구 |
| [SDK 관리](Docs/third_party.md) | 벤더 폴더 구조와 버전·런타임 관리 |

## 볼륨 생성

`volume_generation.exe`는 `volume_count`, `normal_sample_ratio`, `physical_size_mm`, `volume_size`, `object`, 종류별 `defects`를 입력받아 재질 볼륨을 생성한다. 제공 Config는 원점 중심 Z축의 다층 원통이다. 케이스 6 mm·단열층 4 mm·라이너 1.5 mm와 충전재를 구분하며, 촬영에는 G4_Fe·G4_NEOPRENE·G4_PLEXIGLASS·G4_GLASS_PLATE 표준 근사 재질을 사용한다. 중앙에는 별 끝 외접 직경 300 mm·골 직경 150 mm·길이 3,400 mm의 6개 꼭짓점 별형 G4_AIR 공간을 둔다. 원통 반지름은 500 mm, 길이는 3,500 mm다. FOV는 1,100×1,100×3,600 mm, RAW 크기는 1,100×1,100×3,600 voxels다.

Void·Inclusion은 충전재 내부 구, Crack은 얇은 회전 타원체, Debonding은 지정 계면을 따르는 환형 부채꼴로 생성하며 모든 결함 재질은 Air다. 정상 샘플 수는 `volume_count × normal_sample_ratio`를 반올림하고 결함 샘플은 최소 한 개 결함을 포함한다. 기존 `object.shape: "cylinder"`·`"box"`와 `defect_shape`를 쓰는 단일 재질 구·타원체 모드도 유지한다. 복셀 간격은 FOV 물리 크기 / 복셀 수로 계산한다.

출력은 볼륨별 `volume.raw`, 공간·피사체·재질 정보 `volume.json`, 중심·주축 길이·XYZ 회전·복셀 수가 포함된 `defects.json`과 전체 `dataset.json`이다. 성공한 실행의 볼륨 목록은 `Data/output/volume_generation/latest.json`으로도 기록하며 데이터 생성이 직접 읽는다. Config를 바꾸면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행해야 새 조건을 적용한다. 설정·좌표 계약은 [볼륨 생성 가이드](Docs/volume_generation.md)를 참고한다.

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

데이터 생성의 완료 결과를 볼륨·광자 수별로 읽고 뉴로클 Anomaly Classification 모델의 CAM·점수를 3D로 통합한 뒤 2D 검출 Mask를 생성한다. `data_generation_directory`와 `projection_image`로 입력을 선택하며 크기·거리·각도는 데이터 생성 결과에서 가져온다. 사용자 학습 `anomaly.nrpd`가 필요하다.

## 메소드 2: Segmentation

같은 데이터 생성 촬영 목록을 사용자 학습 Segmentation 모델로 추론한다. 지정 클래스의 Contour를 Mask로 변환하고 시점별 결과를 3D로 통합·재투영한다. `segmentation.nrpd`와 학습 모델의 `defect_class_ids`를 준비한다. 메소드 1·2는 `(volume_id, photons)`별 결과를 `dataset.json`의 `groups`에 기록한다.

## 결과 해석 및 시각화

`analysis_visualization.exe`는 데이터 생성과 메소드 1·2의 완료 결과를 읽어 2D/3D 지표와 미리보기·대시보드를 만든다. 실패·부분·검증만 수행한 결과와 서로 다른 촬영 실행을 섞은 입력은 거부한다. 2D GT는 광선–결함 형상 교차로 실루엣을 계산하고, 3D GT는 원본 격자의 복셀 중심 포함 여부로 계산한다. 중심점이나 bbox에서 GT Mask를 만들지 않는다.

### 공통 평가 기준

- 최종 2D·3D Mask를 GT 합집합과 비교해 픽셀·복셀 TP/FP/FN/TN, Precision·Recall·F1·Dice·IoU를 계산한다. 정의할 수 없는 값은 `null`이다.
- 결함별 recall은 GT와 예측이 한 픽셀/복셀 이상 겹치면 hit이다. 2D는 visible·unclipped이며 샘플링 픽셀이 있는 결함, 3D는 샘플링 복셀이 있는 결함을 평가한다.
- `score_threshold`는 별도의 보조 `score_metrics`에 적용한다. 최종 Mask 지표는 실제 메소드가 만든 Mask를 사용한다.
- 원본 촬영과 2D 크기·3D 크기·간격·origin·direction이 일치해야 한다. 기하 GT는 noise·scatter·초점·blur의 실제 신호 영역을 뜻하지 않는다.
- `metrics.json`, `metrics.csv`, `dashboard.html`, `previews/*.png`에 결과를 저장한다. 모델의 실제 성능 측정에는 사용자 학습 모델과 그 모델에 맞는 데이터가 필요하다.

설정과 지표 정의는 [분석 및 시각화 가이드](Docs/analysis_visualization.md)에 있다.

## 진행 현황

| 문서 | 확인된 내용 |
| --- | --- |
| 제안서 | 문제 정의, 다중 시점·촬영 기하정보 활용 방향, 시뮬레이션 데이터 생성 계획 |
| 3주차 | Multi-view X-ray R-CNN 및 다중 시점 X-ray 객체 검출 선행 연구 조사 |
| 4주차 | 검출 방법 4종 및 평가 지표 정의 |
| 5주차 | 시뮬레이션 도구 선정과 입력 정보 확인; 차주 목표로 뉴로클 기반 두 검출 방법 구현 및 평가 제시 |

## 참고 자료

원본 PDF는 `Docs/reference/`에 보관한다.

- [프로젝트 제안서](Docs/reference/융합시스템심화종합설계+제안서_7조.pdf)
- [3주차 보고서](Docs/reference/융합시스템심화종합설계+3주차+보고서_7조.pdf)
- [4주차 보고서](Docs/reference/융합시스템심화종합설계+4주차+보고서_7조.pdf)
- [5주차 보고서](Docs/reference/융합시스템심화종합설계_5주차_보고서_7조.pdf)

선행 연구의 상세 내용과 출처는 3주차 및 4주차 보고서를 참고한다.
