# 회전 기하정보를 활용한 다중 시점 X-ray 결함 검출

**Multi-View X-ray Defect Detection Using Rotational Geometry Information**

융합시스템심화종합설계 7조의 프로젝트로, 여러 회전각에서 촬영한 X-ray 영상과 촬영 기하정보를 함께 활용해 결함 검출 성능을 높이는 것을 목표로 한다. 단일 영상에서 구분하기 어려운 저대비·미세 결함과 노이즈를 다중 시점의 기하학적 일관성을 이용해 구분하고, 오탐 감소 효과를 비교한다.

메소드 1·2는 사용자 학습 `.nrpd` 모델을 사용하는 C++ 실행 프로그램으로 구현한다. Rigel 5.0이 영상 처리와 촬영 기하·3D 통합을 담당하고, 뉴로클 NeuroR 5.0이 딥러닝 추론을 담당한다. 데이터 생성, 메소드 3·4, GT 기반 평가·시각화는 별도 단계다.

## 프로젝트 구조

```text
.
├── 01_data_generation/         # 1. 데이터 생성
├── 02_method_1/                # 2. 메소드 1: Anomaly Detection
├── 03_method_2/                # 3. 메소드 2: Segmentation
├── 04_method_3/                # 4. 메소드 3: Multi-view X-ray R-CNN
├── 05_method_4/                # 5. 메소드 4: Mask R-CNN 확장
├── 06_analysis_visualization/  # 6. 결과 해석 및 시각화
├── common/                    # 메소드 1·2 공통 추론·기하 통합 코드
├── models/                    # 사용자 학습 .nrpd 배치 위치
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

## 메소드 1·2 실행

1. 사용자 학습 모델을 `models/method1/anomaly.nrpd`, `models/method2/segmentation.nrpd`에 배치한다.
2. 각 메소드의 `config.example.json`을 `config.json`으로 복사하고 모델 경로·영상 경로·촬영 기하정보를 설정한다.
3. Windows x64 및 Visual Studio C++ 환경에서 `tools/setup-tools-env.ps1`로 개발 도구를 자동 탐색한다.
4. `tools/build-debug.ps1` 또는 `tools/build-release.ps1`로 빌드한다. 결과는 `Build/Debug` 또는 `Build/Release`에 생성된다.
5. `tools/run-debug.ps1 -App Method1` 또는 `tools/run-release.ps1 -App Method2`로 실행한다.

모델 출력 조건, 좌표계, 전처리, 결과 파일 설명은 [구현 및 실행 가이드](docs/implementation.md)를 참고한다. 예제 설정의 수치는 사용자의 촬영 조건으로 바꿔야 한다.

도구 탐색, 테스트, 정적 분석, VS Code 설정은 [개발 환경 및 워크플로우](docs/development.md)를 참고한다.

## 1. 데이터 생성

- **도구:** RADVIZ Rigel 5.0의 RigelSim 및 GGEMS 기반 GPU Monte Carlo X-ray 시뮬레이션.
- **데이터:** 재질별 3D Voxel Volume과 촬영 조건을 입력하고, 회전각을 바꾸며 정상·결함 영상을 생성한다.
- **실험:** 노이즈 수준과 결함 크기를 변화시키며 단일 시점 모델과 다중 시점 방법을 비교한다.
- **필요 정보:** 광원 Spectrum·위치·방향·Focal Spot, SOD·SDD·회전 중심·시점별 회전각, 피사체 및 결함의 형상·재질·Voxel 정보, 검출기 사양, 광자 수·Random Seed.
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
