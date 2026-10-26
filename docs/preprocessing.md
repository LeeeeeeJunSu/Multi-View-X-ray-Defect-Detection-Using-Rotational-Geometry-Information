# Rigel AIE 전처리

완료된 촬영 영상을 Rigel AIE로 처리한 뒤 메소드 1·2의 학습·추론 입력으로 사용한다. 원본 촬영 기하와 GT는 유지한다.

## 실행

데이터 생성 완료 후, 메소드 실행 전에 전처리를 실행한다. VS Code에서는 `Preprocessing Debug`를 선택한다.

```powershell
.\Tools\run-release.ps1 -App Preprocessing
# 필터 적용 없이 입력 검증
.\Tools\run-release.ps1 -App Preprocessing -ValidateOnly
```

설정은 `Data/input/preprocessing/config.json`에서 관리하며 상대 경로는 Config 폴더 기준이다.

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `process` 또는 `validate` |
| `data_generation_directory` | 완료된 촬영 실행 폴더 또는 `latest.json`이 있는 출력 루트 |
| `projection_image` | `image_path`(누적 에너지) 또는 `normalized_image_path`(광자 수로 나눈 영상); 제공 Config는 `normalized_image_path` 사용 |
| `output_directory` | 전처리 결과 루트; 제공 Config는 `../../output/preprocessing` |
| `rigel_gpu`, `rigel_device` | GPU 사용 여부와 장치 번호 |
| `aie` | `gaussian_sigma: 1.0`, `contrast: 0.6`, `image_details: 0.7`, `contrast_enhance: 0.8` |

결과는 `Data/output/preprocessing/run_.../`에 float32 TIFF, `configuration.json`, `dataset.json`, `projections.json`으로 저장한다. 완료된 실행만 `latest.json`으로 갱신한다.

메소드의 기본 Config는 `preprocessing_directory`와 `projection_image: "preprocessed_image_path"`로 완료된 전처리 결과를 읽는다. 학습·추론 변환 구간은 [구현 가이드](implementation.md#학습-설정과-데이터-계약)를 참고한다.

## 외부 PC 촬영 결과 가져오기

다른 PC의 완료된 촬영 결과는 다음 명령으로 복사하고 내부 경로를 로컬 경로로 갱신한 뒤 전처리한다. 원본은 유지하며 복사 바이너리와 촬영 TIFF 체크섬을 검증한다.

```powershell
.\Tools\import-data-generation.ps1 -SourceDirectory D:/output -DestinationRoot Data/output/data_generation
```
