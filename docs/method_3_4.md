# 메소드 3·4: Multi-view X-ray R-CNN과 Mask R-CNN

메소드 3·4는 완료된 AIE 전처리 결과를 입력으로 사용한다. 두 방법의 PyTorch 모델은 메소드 1·2의 Neuro-T 엔진과 독립적이다. 저장소 전체의 CMake 구성에는 [외부 SDK 설정](development.md)이 필요하지만, 전처리가 끝난 입력으로 Python 진입점을 실행할 때는 NeuroR을 불러오지 않는다.

메소드 3은 ResNet-50의 시점별 2D 특징을 촬영 기하로 3D 특징 격자에 모은 뒤 3D RPN, 7×7×7 3D ROI pooling, 3D Fast R-CNN으로 결함 상자를 예측하고 각 시점에 재투영한다. 기본 설정은 ImageNet 사전학습 ResNet-50과 1×1 특징 채널 축소, 새로 학습하는 채널 축소 3D ResNet stage 4를 사용한다. 특징 통합은 복셀 중심을 검출기에 투영해 bilinear sampling하는 근사법이다. 원 논문의 beam-volume 교차 부피에 따른 pooling을 정확히 재현하지 않는다. `feature_grid: "detector_fov"`는 중심면 검출기 범위로 근사한 상자를 사용하며 Rigel의 정확한 reconstruction FOV 계산과 다르다.

메소드 4는 메소드 3의 시점별 특징·3D 통합·RPN·ROI 경로에 학습 가능한 ROI별 Conv3d 마스크 head를 추가한 다중 시점 3D Mask R-CNN이다. 특징 격자에서 예측한 인스턴스별 3D 확률 마스크를 원본 격자로 변환하고 각 시점에 투영한다. 같은 피사체의 시점과 광자 수 변형이 학습·검증·시험 사이에 섞이지 않도록 볼륨 단위로 분리한다. 두 메소드의 기하와 상자 GT는 world mm 기준이며, 메소드 4의 학습 마스크는 생성 결함 형상의 특징 격자 복셀 중심 포함 여부로 만든다.

작은 결함이 특징 격자의 복셀 중심을 하나도 포함하지 않으면 3D 상자 학습은 유지하고 해당 인스턴스를 마스크 loss에서 제외한다. 준비 manifest의 `unresolved_mask_instances`로 이 수를 확인하고 필요하면 `feature_grid_size`를 높인다. 격자에 들어오지 않는 결함은 `excluded_outside_grid`로 따로 기록한다.

현재 GT 입력은 world 축에 정렬된 볼륨의 구·회전 타원체 결함을 지원하며, 현재 생성 자료의 구형 기공을 포함한다. 지원하지 않는 결함 형상은 입력 검증에서 거부한다. `detector_fov` 특징 격자는 Z축 회전·단일 scan-Z 조건을 사용한다.

## 실행

Python에 [의존 패키지](../Implement/multiview_rcnn/requirements.txt)를 설치하고 기존 도구로 실행한다. GPU 실행에는 CUDA 지원 PyTorch가 필요하다. `XRAY_PYTHON` 환경 변수를 지정하면 CMake에서 찾은 Python 대신 해당 실행 파일을 사용한다.

```powershell
python -m pip install -r Implement/multiview_rcnn/requirements.txt
.\Tools\run-release.ps1 -App Method3 -ValidateOnly
.\Tools\run-release.ps1 -App Method4 -ValidateOnly
.\Tools\run-release.ps1 -App Method3
.\Tools\run-release.ps1 -App Method4
```

`Build/Release/method3.exe`·`method4.exe`를 인자 없이 실행하거나 VS Code의 `Method3 Debug`·`Method4 Debug`를 선택할 수도 있다. C++ 진입점은 저장소의 Python 백엔드를 실행하고 종료 코드를 전달한다. C++ 디버거는 Python 모델 내부를 단계 실행하지 않는다. 직접 실행은 아래와 같다.

```powershell
python Tools/run-learning-method.py --method 3
python Tools/run-learning-method.py --method 4 Data/input/method_4/config.json --validate
```

고정 설정은 `Data/input/method_3/config.json`과 `Data/input/method_4/config.json`이다. 상대 경로는 설정 파일 폴더를 기준으로 한다. `train_infer`는 학습 후 추론, `train_prepare`는 학습 자료·분할 준비, `infer`는 `model_path`의 `.pt` 체크포인트 추론, `validate`·`--validate`는 입력 검증이다. `train_prepare`는 사전학습 가중치를 다운로드하지 않는다. `pretrained: true`인 실제 학습의 첫 실행은 torchvision 가중치를 다운로드할 수 있다.

## 설정과 결과

기본 설정은 CUDA, 입력 256×256, ResNet-50, 100 epochs, 학습률 0.0001, weight decay 0.0001, 검증·시험 각 20%, 분할 시드 1729다. 두 메소드 모두 XYZ 80×80×80 특징 격자, 32 특징 채널, 특징 격자 기준 2·4·8 복셀 anchor와 최대 32 proposals를 사용한다. 작은 시험 전용 모델은 구현 검증에 사용하며 기본 실험 모델을 대신하지 않는다.

ResNet-50은 ImageNet 평균·표준편차 정규화를 적용하고 stem·첫 residual stage를 고정한다. 검출기 좌표는 입력 크기와 backbone stride 16을 거쳐 실제 C4 특징 좌표로 변환하며 가장자리에서는 마지막 특징값을 연장한다. 새 3D residual stage는 7³ ROI pooling 결과를 사용한다. `volume_ids` 배열로 명시한 실험 부분집합을 선택할 수 있으며, 선택 전에 원본 전체의 완료·경로·영상·기하 출처를 검증한다.

특징 격자가 너무 거칠면 작은 결함이 격자점 사이에 놓일 수 있다. `unresolved_mask_instances`를 확인하고 격자를 변경할 때는 실제 복셀 간격, 계산량과 GPU 메모리 사용량을 함께 확인한다.

출력은 각각 `Data/output/method_3/run_.../`·`method_4/run_.../`에 저장한다. 학습 체크포인트·분할 출처, 3D 예측 상자, 시점별 점수·검출 마스크, 원본 볼륨 격자의 little-endian float32 `fused_score.raw`·`fused_mask.raw`와 공간 메타데이터를 보관한다. 메소드 3의 3D Mask는 검출 상자 영역이며 정밀 분할 결과가 아니다.

기본 실행의 `evaluation.json`에서 시험 볼륨의 시점별 객체 대응과 결함 유무 판정을 확인한다. `analysis_visualization`은 메소드 1·2용이다. [공통 평가](methods_1_4_development.md)와 [최종 점수 계산](../Tools/final/README.md)에서는 중심 거리, 윤곽과 박스의 일치도를 별도로 구분한다.

## 테스트

```powershell
python -m unittest discover -s Tests -p "test_multiview*.py"
ctest --test-dir Build/Release --output-on-failure
```

CMake는 Python이 있으면 두 실행 파일의 `--help` 테스트를 등록하고, torch·torchvision·numpy·PIL을 읽을 수 있으면 Python 회귀 테스트도 등록한다. 회귀 테스트에서는 촬영 기하, 볼륨 단위 분할, 3D 박스 및 마스크 연산, 체크포인트와 추론의 일관성을 점검한다.

[소형 기공 검출](method_3_4_small_defects.md)은 기본 박스를 유지하면서 후보를 추가하는 별도 경로다.
