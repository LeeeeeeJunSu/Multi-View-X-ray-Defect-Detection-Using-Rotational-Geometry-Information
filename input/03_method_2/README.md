# 메소드 2 입력

`config.json`에서 영상·기하·모델·결함 클래스·실행 모드를 설정한다. `segmentation.nrpd` 사용자 모델과 X-ray 영상을 이 폴더에 배치한다. 상대 경로는 Config 폴더 기준이며 기본 출력은 `../../output/03_method_2`, 런타임 로그는 `output/03_method_2/logs/`다.

`view_0000.tiff`, `view_0001.tiff`는 [예제 RAW](../01_data_generation/material_volume.raw)를 RigelSim GGEMS GPU Monte Carlo로 실제 촬영한 64×64 float32 영상이다. 시점당 10,000,000 광자, 단색 80 keV, 0°/90° 촬영이며 누적 keV를 방출 광자 수로 나눴다. 조건·입력 및 영상 SHA-256은 `projections.json`에 있다.

기본 Config는 이 영상의 입력 검증을 위한 `validate` 모드다. 사용자 학습 모델은 포함하지 않는다. `config.example.json`은 별도로 준비할 512×512 영상 3장과 모델의 추론 설정 템플릿이다. RigelSim의 world Y축 촬영 기하와 legacy ConebeamGeometry 사이 각도·방향 변환은 실제 추론 전에 검증해야 한다. 예제 Gantry 각도는 설정 문법을 보여주는 값이다. 모델·결과 계약은 [구현 가이드](../../docs/implementation.md)를 참고한다.
