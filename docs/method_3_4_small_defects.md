# 메소드 3·4의 소형 기공 검출

[기본 박스 검출](method_3_4.md)에서 생성한 박스와 점수를 유지하고 `Implement/multiview_rcnn_small`에서 작은 후보를 따로 검사한다. 지름 2 mm인 기공의 허용 중심 거리는 1 mm다. 검출 수를 비교할 때 기존 기공의 중복 예측과 정상 시편의 오검출도 집계한다.

## 후보 생성과 학습

기존 3D RPN·ROI 경로를 동결하고 다음 소형 학습 경로를 추가했다.

1. 학습용 정상 시편으로 픽셀별 평균과 표준편차를 계산한다. 표준화한 신호를 촬영 기하에 따라 160³ 격자에 역투영해 평균, 분산과 최댓값을 구한다.
2. 정상 영상에서 정한 평균 신호와 가우시안 차분(DoG) 기준으로 후보를 찾고 물리 거리를 기준으로 가까운 후보를 정리한다. 국소 신호 중심 보정은 정답 없이 수행한다.
3. 각 후보의 8 mm 문맥을 17³으로 표본화해 13,511개 파라미터의 소형 분류·상자 회귀 헤드로 학습한다. 12개 절대 raw 특징을 함께 입력해 신호 진폭을 보존한다.
4. M4는 실제 검출 ROI에서 별도의 8³ 학습 마스크를 예측한다. 헤드의 파라미터는 16,568개다. 문맥 상자와 마스크 상자의 좌표를 구분한다.
5. 객체별 균등 양성 샘플, TRAIN 정상 hard negative, 원래 GT 내부 위상 이동, 좌표와 표적을 함께 바꾸는 회전·반사를 사용했다. 양성 GT는 바꾸지 않고 불확실한 표면 근처 음성만 학습에서 제외했다.
6. 검증 시편의 중심 검출 결과로 모델과 점수 기준을 선택한다. 메소드 4의 분류·위치 보정 가중치를 메소드 3으로 옮기는 조건과, 메소드 3의 분류와 위치 보정만 독립적으로 학습하는 조건을 구분한다. 독립 학습 경로는 [최종 실험 코드](../Tools/final/recipes/m3_independent_head.py)에 있다.

기존 박스 안의 후보는 제외한다. 중복 제거 후의 예측 중심과 정답을 일대일로 연결한다. 시편 분류의 균형 정확도, 개별 기공의 중심 검출, 영상에 투영한 박스와 윤곽의 일치도는 서로 다른 지표다.

## 등록된 모델 실행

로컬에 `Data/output/development_20261112/improved_methods.json`과 해당 목록이 참조하는 모델, 설정, 정상 기준 및 입력을 준비한다. 모델 선택 기록과 연결된 자산이 있어야 실행할 수 있다. 기본 목록의 위치는 `--manifest`로 바꿀 수 있다.

```powershell
python Tools/run-improved-method.py --method 3 --output Data/output/applied_small_method3
python Tools/run-improved-method.py --method 4 --output Data/output/applied_small_method4
```

기본 범위는 TEST이며 `--partition train|validation|test|all` 또는 `--volume-ids`를 사용할 수 있다. 출력은 새 폴더여야 한다. 추론에서는 정답 파일을 읽거나 재학습·재보정을 수행하지 않는다. 모델 실행에 Neurocle 라이선스는 필요하지 않다.

## 검증

저장소 루트에서 소형 후보 연산과 실행기의 단위 테스트를 실행한다.

```powershell
python -B -m unittest discover -s Tests -p "test_small*.py"
python -B -m unittest discover -s Tests -p "test_improved_launcher.py"
```

검증 항목에는 후보 위치와 물리 좌표 변환, 기존 박스 보존, 마스크 좌표, 학습 재개 및 설정 변경 감지가 포함된다. 저장된 예측을 채점하는 절차는 [최종 실험 안내](../Tools/final/README.md)를 참고한다.
