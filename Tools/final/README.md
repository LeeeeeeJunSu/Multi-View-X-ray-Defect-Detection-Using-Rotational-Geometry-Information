# 다중시점 X-ray 기공 검출

한 시편의 18개 방향 영상을 같은 3차원 좌표에 대응시켜 기공을 찾는다. 기본 검출과 소형 후보를 추가한 조건, 각도마다 정상 기준을 둔 경우와 기준을 공유한 경우를 비교한다.

## 결과를 다시 계산하려면

과제용 결과물 사본의 `05_프로젝트`에서 `결과 보기.html`을 열거나, 그 폴더에서 아래 명령을 실행한다. Python 3.8 이상과 표준 라이브러리만 필요하다.

```text
python -B -X utf8 recompute.py
```

`replay/`에 같은 뷰어와 점수 계산 코드를 두었다. 이 소스 사본을 이용할 때는 해당 프로젝트 사본의 `data/`, `fonts/`와 `viewer/images/`를 같은 상대 위치에 둔다. 입력 영상, 정답과 예측은 이 코드 변경에 포함하지 않는다.

시편 판정, 기공 중심의 일대일 대응, 영상에 투영한 영역의 점수를 따로 계산한다. 중심 허용 거리는 정답 반지름이다. 윤곽은 IoU 0.70, M3의 박스는 IoU 0.50을 적용한다. 위치 비교에 사용한 M3는 분류와 박스 위치 보정을 독립적으로 학습한 모델이다.

## 소스 구성

| 경로 | 용도 |
| --- | --- |
| `Implement/common/` | 각도별 정상 모델, 이상 반응 처리와 융합 |
| `Implement/segmentation/` | 정상 밝기 차이와 촬영 각도를 입력하는 잔차 U-Net |
| `Implement/multiview_rcnn/` | 기하 투영, 3차원 박스 검출과 마스크 분할 |
| `Implement/multiview_rcnn_small/` | 소형 후보 탐색, 국소 특징, 분류와 위치 보정, 기본 박스 보존 |
| `Data/input/method_*/config.json` | 방법별 실행 설정 예제 |
| `Tools/` | 학습 및 평가 실행, 검증을 통한 설정 선택과 시험 결과 내보내기 |
| `Tools/final/recipes/` | 보고서 실험에 쓴 실행 순서와 독립 M3 선택 코드 |
| `Tests/` | 수치, 좌표, 데이터 분리, 선택 기록과 추론에 대한 단위 테스트 |

## 실험 환경과 범위

모델 코드는 `Implement/multiview_rcnn/requirements.txt`와 `Implement/segmentation/requirements.txt`의 Python 의존성을 사용한다. C++ 실행기는 Windows x64, Visual Studio와 CMake를 사용한다. Neuro-T Engine, NeuroR 및 영상 처리 SDK가 필요한 단계는 각 도구를 사용할 수 있는 환경에서 실행한다. 최종 M2 평가에는 PyTorch 분할 모델을 사용한다.

`recipes`는 실행 당시의 상대 경로를 보존한 스크립트다. 실험별 작업 폴더에서 읽고 쓰므로 소스 디렉터리에서 직접 실행하지 않는다. 별도 실험 사본에 `Data/output/report_rebuild_20261202`를 비워 두고 그 안으로 스크립트를 복사해 사용한다. 이 경로를 기준으로 준비해 둔 시편 단위 분할, 정상 기준, 이전 단계의 설정과 결과가 필요하다. 학습 데이터, 모델 가중치, 상용 SDK의 설치 파일과 실행 기록은 포함하지 않는다.

- `train_suite.py`에서 두 가지 정상 기준과 기본 모델의 실행 조건을 확인한다.
- M1과 M2의 각도별 평가는 `m1_independent_eval.py`와 `m2_independent_eval.py`에서, 공유 조건의 M2 후보 기준은 `grouped_m2_sensitivity.py`에서 처리한다.
- `evaluate_base.py`와 `evaluate_small.py`에서 기본 검출과 소형 후보를 분리한다. `m3_independent_head.py`는 M4에서 가중치를 옮긴 실험과 독립 M3를 구분한다.
- `build_report_evidence.py`와 `grouped_full_evidence.py`는 비교에 필요한 출력을 정리한다. 조건을 정할 때에는 학습과 검증 시편만 쓰며 시험 시편은 고정된 조건의 평가에만 사용한다.

저장소 루트에서 아래 명령으로 Python 단위 테스트를 실행할 수 있다.

```text
python -B -X utf8 -m unittest discover -s Tests -p "test_*.py"
```
