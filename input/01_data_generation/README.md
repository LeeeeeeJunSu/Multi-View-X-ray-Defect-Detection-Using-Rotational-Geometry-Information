# 데이터 생성 입력

이 폴더에서 `config.json`, `config.example.json`, 입력 RAW·사양 JSON·스펙트럼을 관리한다. 기본 Config의 `input_volume_path`는 `material_volume.raw`, `output_directory`는 `../../output/01_data_generation`이며 상대 경로는 Config 폴더 기준이다. 촬영 결과와 로그는 `output/01_data_generation/`에 저장한다.

`material_volume.raw`는 32×32×32, uint8 재질 인덱스, 0.5 mm 간격의 알루미늄 직육면체다. 중앙에 반지름 1.5 mm 구형 공동을 RAW 자체에 미리 넣었다. 공동 내부 136개 복셀은 Galactic(0), 알루미늄은 Al(1)이다. X가 가장 빠르게 변하며 복셀 중심의 전체 중심은 원점이다. 배치·공동·SHA-256은 `material_volume.json`에 기록했다.

기본 Config는 이 폴더의 RAW를 읽는다. RAW 예제를 저장소에 포함하며 빌드 중 다른 위치에 복사하지 않는다.

`01_data_generation`은 입력을 바이트 그대로 보관하고 같은 입력 하나를 회전각·광자 수별로 촬영한다. 볼륨 변형이나 별도 정상/결함 케이스를 만들지 않는다. 일반적인 볼륨·결함·GT 생성 기능은 [00_volume_generation 계획](../../00_volume_generation/README.md)에 따라 나중에 구현한다.

기본 Config는 64×64 검출기, 시점당 10,000,000 광자, 단색 80 keV, 0°/90°로 입력 하나를 촬영한다. `config.example.json`은 256³ RAW, 36시점·광자 수 2종을 가정하는 큰 실험용 템플릿이므로 해당 사양의 RAW를 별도로 준비해야 한다. 상세 실행·설정·결과 계약은 [데이터 생성 가이드](../../01_data_generation/README.md)를 참고한다.

검증용 촬영 영상과 촬영 조건은 [메소드 1 입력](../02_method_1/README.md)·[메소드 2 입력](../03_method_2/README.md)에 보관한다. 각 프로젝트는 자기 입력 폴더의 Config·영상을 읽는다.
