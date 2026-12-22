# 메소드 1~4의 공통 평가와 모델 개발

`Tools/run-improved-method.py`는 로컬에 등록해 둔 모델을 실행한다. [최종 실험 코드](../Tools/final/README.md)는 별도의 설정을 포함한다. 모델, 분할과 평가 기준을 확인한 뒤 같은 조건에서 계산한 값끼리 비교한다.

## 평가 규약

- `protocol.json`의 볼륨 단위 TRAIN 60 / VALIDATION 20 / TEST 20을 모든 새 실험에 고정한다. 각 볼륨의 18개 투영은 항상 같은 분할에 속한다.
- 모델, 임계값, 후처리는 TRAIN/VALIDATION으로 선택한다. 선택한 조건을 고정한 뒤 TEST에서 평가한다.
- 이전 학습에 포함된 시편이 새 시험 집합에 섞이면 해당 모델을 초기 가중치로 사용하지 않는다. 같은 합성 자료를 개발 중에 확인했으므로 외부에서 새로 확보한 시험 집합에 대한 성능으로 해석할 수 없다.
- 시편의 결함 유무는 정상과 불량의 정답률을 평균한 균형 정확도로 평가한다. 기공별 중심 검출은 정답 반지름 이내인 예측을 거리가 짧은 순서로 연결한다. 지름이 다른 기공은 중심 거리를 정답 반지름으로 나누어 비교한다.
- 윤곽은 IoU 0.70 이상, 직사각형은 IoU 0.50 이상을 기준으로 비교한다. 메소드 3은 박스를 출력한다. 박스의 F1은 윤곽의 F1과 구분해 보고한다.
- 2D 픽셀과 3D 복셀의 전경 Dice는 격자 해상도에 영향을 받는다. 한 기공을 여러 시점에서 관찰하더라도 중심 검출에서는 한 개로 센다.

## 메소드 1과 2

메소드 1은 학습용 정상 시편의 CAM에서 위치별 기준 분포를 구한다. 관측 가능한 시점의 수로 보정하고 존재 판정과 위치 추정의 임계값을 검증 자료에서 따로 선택한다. 새 촬영의 CAM을 생성하는 단계에는 Neuro-T 환경이 필요하다.

메소드 2의 [공유 잔차 U-Net](../Implement/segmentation/README.md)은 학습용 정상 기준으로 표준화한 영상, 고정 범위의 밝기, 회전각의 사인과 코사인을 입력으로 쓴다. 픽셀별 기공 확률을 촬영 기하에 맞게 시편 내부에 역투영한다. 민감도 설정을 비교할 때는 기공 중심의 검출 수와 오검출, 큰 기공의 윤곽 변화를 함께 확인한다.

## 메소드 3과 4

- TRAIN 정상 30개만으로 만든 native 기준 영상으로 입력을 표준화한다.
- 공유 ResNet-50 C2(stride 4)와 C4(stride 16) 특징을 물리적으로 정렬해 결합한다.
- 기하 기반 3D 특징 통합, 3D RPN, ROI 분류/회귀 및 메소드 4 마스크 헤드를 유지한다.
- 희소 전경의 균형 손실과 어려운 음성 후보 선택을 사용한다.
- 새 공통 분할에서는 ImageNet 초기값부터 학습한다. 같은 공통 분할의 후속 모델만 계약·해시 검사를 거쳐 warm start할 수 있다.
- 매 epoch 모델·optimizer·RNG·기록·best weights를 저장한다. Windows 파일 잠금에는 원자 교체 재시도를 적용한다.
- 개발 학습의 `defer_inference=true`로 TEST 예측을 미룬다.

후속 모델은 영상별 표준화 신호의 평균, 분산, 최댓값을 추가로 사용한다. 박스 ROIAlign은 소수 복셀 좌표를 유지하고, 메소드 4의 마스크는 해당 영역에서 정답 형상을 표본화해 학습한다. [소형 후보 검출](method_3_4_small_defects.md)에서는 추가 검출이 기존 박스와 중복되는지도 확인한다.

## 실행

`Data/output/development_20261112` 아래의 분할과 정상 기준, 모델 및 선택 기록은 로컬 입력이다. 실행 스크립트의 `--help`로 경로와 선택 항목을 확인한다. 모델을 적용하는 명령은 해당 입력이 준비된 상태에서 저장소 루트에서 실행한다.

```powershell
python Tools/report-development-progress.py
python Tools/apply-improved-method.py --method1 --selection Data/output/development_20261112/method1/frozen_selection.json --partition test --output Data/output/development_20261112/applied_method1_test
python Tools/apply-improved-method.py --method2 --selection Data/output/development_20261112/method2/frozen_selection.json --partition test --output Data/output/development_20261112/applied_method2_test --device cuda
python -m unittest discover -s Tests -p "test_multiview*.py"
```

민감도 선택 예시

```powershell
python Tools/run-improved-method.py --method 2 --sensitivity --output Data/output/applied_method2_sensitivity
```

학습이나 추론을 실행하지 않고 저장된 예측만 검산할 때는 [최종 실행 안내](../Tools/final/README.md)의 재계산 절차를 따른다.
