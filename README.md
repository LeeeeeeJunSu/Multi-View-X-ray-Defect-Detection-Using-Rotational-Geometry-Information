# 회전 기하정보를 활용한 다중 시점 X-ray 결함 검출

**Multi-View X-ray Defect Detection Using Rotational Geometry Information**

융합시스템심화종합설계 7조의 프로젝트로, 여러 회전각에서 촬영한 X-ray 영상과 촬영 기하정보를 함께 활용해 결함 검출 성능을 높이는 것을 목표로 한다. 단일 영상에서 구분하기 어려운 저대비·미세 결함과 노이즈를 다중 시점의 기하학적 일관성을 이용해 구분하고, 오탐 감소 효과를 비교한다.

볼륨 생성은 `00_volume_generation`에서 추후 구현한다. `01_data_generation`은 입력 RAW를 그대로 촬영하는 RigelSim GGEMS GPU Monte Carlo C++ 실행 프로그램이다. 메소드 1·2는 사용자 학습 `.nrpd` 모델을 사용하는 C++ 실행 프로그램으로 구현한다. Rigel 5.0이 영상 처리와 촬영 기하·3D 통합을 담당하고, 뉴로클 NeuroR 5.0이 딥러닝 추론을 담당한다. 메소드 3·4, GT 기반 평가·시각화는 별도 단계다.

## 프로젝트 구조

```text
.
├── 00_volume_generation/       # 0. 볼륨·결함·GT 생성 계획 (추후 구현)
├── 01_data_generation/         # 1. 입력 볼륨의 X-ray 촬영
├── 02_method_1/                # 2. 메소드 1: Anomaly Detection
├── 03_method_2/                # 3. 메소드 2: Segmentation
├── 04_method_3/                # 4. 메소드 3: Multi-view X-ray R-CNN
├── 05_method_4/                # 5. 메소드 4: Mask R-CNN 확장
├── 06_analysis_visualization/  # 6. 결과 해석 및 시각화
├── common/                    # 메소드 1·2 공통 추론·기하 통합 코드
├── input/                     # 프로젝트별 Config·RAW·영상·사용자 모델
│   └── <projectname>/          # config.json, config.example.json 및 입력 자료
├── output/                    # 프로젝트별 결과·로그·테스트 임시 자료
│   └── <projectname>/          # 실행 결과 및 logs/
├── third_party/               # Rigel 및 NeuroR SDK
├── cmake/                     # SDK 참조 및 런타임 복사
├── tests/                     # 모델 없이 수행하는 처리 검증
├── tools/                     # 빌드 스크립트
├── .vscode/                   # 빌드·실행 Task 및 C++ 디버깅
├── docs/
│   └── reference/              # 제안서 및 주차별 보고서
├── CMakeLists.txt
└── README.md
```

메소드 번호는 4주차 보고서의 검출 방법 순서에 맞춘다. 각 폴더는 해당 단계의 구현과 자료를 정리하기 위한 기본 구조다.

모든 프로젝트의 입력은 `input/<projectname>/`, 출력은 `output/<projectname>/`에 둔다. `projectname`은 `00_volume_generation`부터 `06_analysis_visualization`까지 소스 폴더명과 같다. 소스 폴더에는 구현 코드와 가이드만 둔다. Config 안의 상대 경로는 해당 Config 폴더 기준이다. 예를 들어 `input/01_data_generation/config.json`의 입력은 `material_volume.raw`, 출력은 `../../output/01_data_generation`이다. 런타임 로그는 `output/<projectname>/logs/`에 저장한다. 빌드 산출물은 `Build/Debug`·`Build/Release`에서 관리한다.

## VS Code에서 실행

VS Code의 실행 및 디버그에서 `DataGeneration Debug`, `Method1 Debug`, `Method2 Debug` 중 하나를 선택하고 F5를 누른다. 자동 빌드 후 **Args나 경로 입력 없이** 다음 고정 Config를 읽는다. 실행용 Config와 예제 입력은 이미 배치되어 있다.

| 프로젝트 | 고정 Config | 예제 기본 동작 |
| --- | --- | --- |
| DataGeneration | `input/01_data_generation/config.json` | 입력 RAW 하나의 2시점 GGEMS GPU 촬영 |
| Method1 | `input/02_method_1/config.json` | 예제 영상·기하 설정 검증 |
| Method2 | `input/03_method_2/config.json` | 예제 영상·기하 설정 검증 |

실행 파일도 인자 없이 호출할 수 있다. CMake가 빌드 시 저장소 경로를 기록하므로 작업 디렉터리가 달라도 같은 Config를 읽는다. 경로·RAW 크기/타입/간격·촬영 조건·모델·전처리·실행 모드는 Config에서 변경한다. 상대 데이터 경로는 해당 Config 폴더 기준이다. 저장소를 이동하면 다시 빌드한다.

데이터 생성의 `execution_mode`는 `generate`/`prepare`/`validate`, 메소드 1·2는 `infer`/`validate`다. 사용자 학습 `.nrpd` 모델은 포함되어 있지 않아 메소드 기본값을 `validate`로 설정했다. 실제 검출은 모델을 배치하고 `model_path`, 전처리·촬영 기하를 맞춘 뒤 `execution_mode`를 `infer`로 변경한다.

예제 입력 설명은 [데이터 생성 입력](input/01_data_generation/README.md), [메소드 1 입력](input/02_method_1/README.md), [메소드 2 입력](input/03_method_2/README.md), 모델 출력 조건과 결과 설명은 [구현 및 실행 가이드](docs/implementation.md), 도구 탐색과 테스트는 [개발 환경 및 워크플로우](docs/development.md)를 참고한다.

## 0. 볼륨 생성 (추후 구현)

피사체 형상과 재질, 결함 위치·크기를 Config에서 정의해 정상/결함 RAW와 3D GT를 생성하는 단계로 계획한다. 현재는 실행 코드를 구현하지 않는다. 역할·Config·출력 계약·검증 계획은 [00_volume_generation 구현 계획](00_volume_generation/README.md)에 정리했다.

현재 예제 RAW에는 중앙 반지름 1.5 mm 구형 공동을 미리 넣었다. 이 입력 자체를 01에서 그대로 촬영한다.

## 1. 데이터 생성

- **구현:** `data_generation.exe`가 `input/01_data_generation/config.json`의 `input_volume_path`에서 RAW 볼륨을 로드한다. `input/01_data_generation/material_volume.raw`에 예제 파일을 배치했다. RAW 크기·타입·간격·재질 매핑과 촬영 조건은 Config에서 입력하며 결과는 `output/01_data_generation/`에 저장한다.
- **실행:** `tools/run-release.ps1 -App DataGeneration`. 입력 하나의 다중 시점 영상, 원본 RAW 사본 및 촬영 메타데이터를 저장한다. 입력 검증은 `-ValidateOnly`, 시뮬레이션 없이 데이터 준비는 `-PrepareOnly`를 사용한다.
- **가이드:** [데이터 생성 설정·결과·SDK 계약](01_data_generation/README.md).
- **도구:** RADVIZ Rigel 5.0의 RigelSim 및 GGEMS 기반 GPU Monte Carlo X-ray 시뮬레이션.
- **데이터:** 재질별 3D Voxel Volume과 촬영 조건을 입력하고, 입력의 형상과 재질을 유지하며 회전각별 영상을 생성한다.
- **실험:** 01에서 광자 수·시점 조건을 바꿔 노이즈를 비교하고, 결함 크기별 입력은 향후 00에서 준비한다.
- **필요 정보:** 광원 Spectrum·위치·방향·Focal Spot, SOD·SDD·회전 중심·시점별 회전각, 입력 볼륨의 재질·Voxel 정보, 검출기 사양, 광자 수·Random Seed.
- **실행 환경:** OpenCL 지원 GPU·드라이버, GGEMS 연동 RigelSim 모듈 및 물질 데이터. 시점별 영상과 촬영 기하정보를 함께 관리한다.

## 2. 메소드 1: Anomaly Detection

뉴로클 모델의 시점별 Heatmap → Back Projection → 단순 적산·정규화 → Threshold → Forward Projection → 2D 검출 영역 생성.

## 3. 메소드 2: Segmentation

뉴로클 모델의 시점별 Contour → 내부 영역 Mask 변환 → Back Projection → 단순 적산·정규화 → Threshold → Forward Projection → 2D 검출 영역 생성.

## 4. 메소드 3: Multi-view X-ray R-CNN

2D Feature 추출 → Back Projection → 3D Fast R-CNN → Forward Projection으로 2D 영상의 검출 위치를 결정한다.

## 5. 메소드 4: Mask R-CNN 확장

Multi-view X-ray R-CNN의 검출부를 Mask R-CNN 기반으로 확장하여 결함 영역을 추정한다.

## 6. 결과 해석 및 시각화

단일 시점 모델과 네 가지 다중 시점 방법의 검출 성능 및 오탐 감소 효과를 비교한다. 노이즈 수준·결함 크기에 따른 평가 지표, 검출 결과 및 처리 시간을 정리하고 시각화할 계획이다.

### 공통 평가 기준

- GT Contour와 검출 Contour 내부 영역의 **IoU ≥ 0.7**을 검출 성공으로 정의한다.
- 여러 객체가 있으면 기준을 충족하는 조합을 IoU가 높은 순서대로 GT와 검출 객체 간 1:1 매칭한다.
- 매칭된 객체는 TP, 미매칭 GT는 FN, 미매칭 검출 객체는 FP로 집계한다.
- `Precision = TP / (TP + FP)`, `Recall = TP / (TP + FN)`.
- `F1-score = 2 × Precision × Recall / (Precision + Recall)`.
- Accuracy는 영상 단위의 결함 유무 판정 정확도로 별도 평가한다. TN은 GT와 검출 객체가 모두 없는 영상이다.
- 학습 시간, 영상당 추론 시간, 다중 시점 통합 처리 시간을 함께 비교한다.

## 진행 현황

| 문서 | 확인된 내용 |
| --- | --- |
| 제안서 | 문제 정의, 다중 시점·촬영 기하정보 활용 방향, 시뮬레이션 데이터 생성 계획 |
| 3주차 | Multi-view X-ray R-CNN 및 다중 시점 X-ray 객체 검출 선행 연구 조사 |
| 4주차 | 검출 방법 4종 및 평가 지표 정의 |
| 5주차 | 시뮬레이션 도구 선정과 입력 정보 확인; 차주 목표로 뉴로클 기반 두 검출 방법 구현 및 평가 제시 |

## 참고 자료

원본 PDF는 `docs/reference/`에 보관한다.

- [프로젝트 제안서](docs/reference/융합시스템심화종합설계+제안서_7조.pdf)
- [3주차 보고서](docs/reference/융합시스템심화종합설계+3주차+보고서_7조.pdf)
- [4주차 보고서](docs/reference/융합시스템심화종합설계+4주차+보고서_7조.pdf)
- [5주차 보고서](docs/reference/융합시스템심화종합설계_5주차_보고서_7조.pdf)

선행 연구의 상세 내용과 출처는 3주차 및 4주차 보고서를 참고한다.
