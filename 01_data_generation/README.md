# RigelSim GPU Monte Carlo 데이터 생성

`data_generation.exe`는 고정 Config에 지정한 RAW 파일을 읽고 입력의 형상·재질 배치를 유지한 채 여러 회전각·광자 수에서 촬영한다. `XrayImageSimulation::Engine::GGEMS`를 명시적으로 선택한다. SDK가 GGEMS를 지원하지 않거나 OpenCL 실행에 실패하면 오류를 기록하고 종료한다.

## 입력과 실행

1. VS Code에서 `DataGeneration Debug`를 선택하고 F5를 누른다. Args 없이 저장소의 `input/01_data_generation/config.json`을 자동으로 읽는다. 작업 디렉터리와 무관하며 저장소 이동 시 다시 빌드한다.
2. 실행용 Config와 `input/01_data_generation/material_volume.raw` 예제가 이미 준비되어 있다. 예제는 32×32×32 uint8 재질 인덱스, 0.5 mm 간격이며 0은 Galactic, 1은 Al이다. 64×64 검출기, 10,000,000 광자, 입력 하나를 0°/90°로 총 2회 촬영한다. 예제 입력의 형상은 [입력 설명](../input/01_data_generation/README.md)에 기록했다.
3. 실제 데이터를 사용할 때 입력 폴더에 RAW를 두고 `input_volume_path`, `volume.size`, `spacing_mm`, `pixel_type`, 재질 매핑과 촬영 조건을 Config에서 수정한다. 같은 입력 폴더의 `config.example.json`은 큰 실험용 템플릿(72회 촬영)이다.
4. RAW는 파일 헤더 없이 X → Y → Z 순서로 저장돼 있어야 한다(X가 가장 빠르게 변화). `uint8`, `uint16`, `int16`, `float32`를 지원하며 다중 바이트 데이터는 little-endian이다. 파일 크기는 `X × Y × Z × 타입 크기`와 정확히 일치해야 한다.

```powershell
.\tools\run-release.ps1 -App DataGeneration
# 또는 빌드 후 직접 실행
.\Build\Release\data_generation.exe
```

`execution_mode`를 Config에서 선택한다. `validate`는 입력 RAW와 촬영 설정을 검증하고 파일을 생성하지 않는다. `prepare`는 입력 RAW의 원본 사본·촬영 작업·설정 스냅샷을 저장한다. `generate`는 준비와 GPU 촬영을 모두 수행한다. 실행마다 새로운 `run_<시간>_<프로세스 ID>` 디렉터리를 만든다. 진단 도구용 `[config.json] [--validate|--prepare]` 인자도 지원하지만 일반 실행에는 필요 없다.

RAW·사양 JSON·Config·스펙트럼은 `input/01_data_generation/`에 보관한다. 상대 경로는 Config 폴더 기준이며 기본 입력은 `material_volume.raw`, 기본 출력은 `../../output/01_data_generation`이다. 빌드 중 입력 파일을 다른 경로로 복사하지 않는다. 촬영 결과는 `output/01_data_generation/run_.../`, 런타임 로그는 `output/01_data_generation/logs/`에 저장한다. 메소드 1·2 검증용 촬영 영상은 각 메소드의 입력 폴더에 보관한다.

## RAW 값과 재질

`voxel_values: "material_index"`에서는 복셀 값이 `materials` 배열의 인덱스다. 예제의 0은 `Galactic`(진공), 1은 `Al`이다. 모든 타입에서 값이 정수 재질 번호여야 하며, 범위 밖 값이나 NaN을 거부한다.

CT/HU 또는 일반 강도값 RAW는 `voxel_values: "intensity"`와 `material_ranges`를 사용한다. 아래 구간은 설정 문법 예시이며 실제 재질 분류 기준은 사용자가 결정해야 한다.

```json
{
  "pixel_type": "int16",
  "byte_order": "little",
  "voxel_values": "intensity",
  "materials": ["Galactic", "Al"],
  "material_ranges": [
    {"min": -32768, "max_exclusive": 0, "material_index": 0},
    {"min": 0, "max_exclusive": 32768, "material_index": 1}
  ]
}
```

구간은 `[min, max_exclusive)`이며 서로 겹칠 수 없다. 실제 입력값 전체가 구간으로 매핑돼야 한다. 변환 후에는 SDK의 `setVolumeData(RgImage3bPtr, materialNames)` 계약에 맞는 연속 uint8 재질 볼륨을 전달한다. 강도값을 밀도 또는 감쇠계수로 자동 해석하지 않는다.

## 촬영 설정

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `generate`, `prepare`, `validate` |
| `input_volume_path` | Config 폴더 기준 입력 RAW 경로; 예제는 `material_volume.raw` |
| `volume.size`, `spacing_mm` | RAW 크기와 복셀 간격(mm) |
| `acquisition.view_count`, `start_angle_deg`, `angle_span_deg` | 반개구간 회전각; 36개·360°이면 0, 10, …, 350° |
| `acquisition.photon_counts` | 촬영마다 방출할 광자 수; 광자 수별 몬테카를로 잡음 비교 |
| `acquisition.random_seed` | 0이 아닌 기본 시드; 각 촬영은 기본 시드 + 촬영 인덱스 |
| `geometry.sod_mm`, `sdd_mm` | 광원–회전 중심 및 광원–검출기 거리(mm) |
| `detector.size`, `pixel_pitch_mm` | 검출기 크기와 픽셀 간격(mm) |
| `source.energy_keV`, `focal_spot_mm` | 단색 광자 에너지와 초점 크기 |
| `source.spectrum_file` | 비어 있으면 단색 광원; 지정하면 `rg::rad::loadSpectrumData`로 로드하는 Rigel spectrum 파일 |
| `output_directory` | 프로젝트 출력 폴더; 기본값 `../../output/01_data_generation` |

볼륨 그리드는 복셀 중심의 전체 중심이 원점이 되도록 배치한다. RAW 축은 +X/+Y/+Z이고, origin은 축별 `-(size-1) × spacing / 2`다. 광원은 `(0,-SOD,0)`, 검출기는 `(0,SDD-SOD,0)`, 초기 광선 방향은 +Y다. 검출기 normal은 -Y, up은 +Z이며 Galactic 이상 에너지 검출기를 사용한다. 이 Y축 배치는 현재 GGEMS DLL의 오류 메시지로 확인한 필수 조건이다. 회전각은 `run(photons, angleDeg)`에 그대로 전달한다. 메소드 1·2의 legacy `ConebeamGeometry` 각도와 같은 값이라고 가정하지 않는다. 두 좌표계 간 변환은 SDK의 실제 회전 convention에 맞게 검증해야 한다.

실험 템플릿 `config.example.json`은 입력 하나 × 광자 수 2종 × 36시점 = 72회 촬영이다. 광자 수를 바꾼 뒤 `energy_per_photon.tiff`로 비교하면 신호 스케일을 맞출 수 있다. 추가 Gaussian/Poisson 잡음이나 프레임별 자동 대비 조정은 적용하지 않는다.

## 결과

```text
output/01_data_generation/run_.../
  input_volume.raw               # 입력 RAW의 바이트 그대로 사본, 원래 dtype 유지
  volume.json                    # RAW 사양·공간·재질 정보
  configuration.json             # 보관한 입력을 가리키는 실행 설정
  dataset.json                   # 작업과 prepared/running/complete/failed 상태
  photons_1000000/view_0000/
    job.json                     # 회전각, 광자 수, 시드, 입력 및 설정 스냅샷
    result.json                  # 실제 광자 수, 처리 시간, 상태와 오류
    primary.tiff
    compton.tiff
    rayleigh.tiff
    pair_production.tiff
    secondary_emission.tiff
    energy_integration.tiff       # 검출기 픽셀별 누적 keV, float32
    energy_per_photon.tiff        # 누적 keV / 방출 광자 수, float32
```

모든 촬영은 동일한 보관 RAW를 사용한다. 외부 입력 파일이 준비 후 바뀌어도 이미 준비한 촬영 입력은 유지된다. `material_index` 입력은 복셀 재질 번호를 그대로 사용한다. `intensity` 입력은 선언된 구간으로 재질 표현만 변환하며 입력 RAW 사본은 원래 dtype과 값을 유지한다. `energy_per_photon`은 광자 수로 정규화한 에너지이며 open-field로 보정한 transmission이나 attenuation은 아니다.

현재 `GgemsImageEngine.h`는 프로세스당 한 번의 `run()`만 허용한다고 명시한다. 부모 프로그램이 촬영마다 같은 실행 파일의 별도 worker를 순차적으로 실행한다. 이 방식은 SDK 업데이트 후에도 공개 facade API를 그대로 사용한다. 멀티런 가드를 우회하는 환경 변수는 설정하지 않는다. GGEMS 헤더에서 pair production과 secondary emission은 현재 0 영상으로 설명되어 있으므로 이 채널의 지원 범위는 교체한 SDK에서 확인해야 한다.

## SDK 근거와 검증

- 공개 API: `third_party/Rigel/include/RigelSim/XrayImageSimulation.h`, `XraySourceConfig.h`, `XrayDetectorConfig.h`, `GgemsImageEngine.h` 및 `RigelCore/RgImage.h`, `RgImageIO.h`, `RigelRad/RgRadUtil.h`.
- Rigel 스킬의 번들 예제: `core01. Image2 - Save and Load/main_image2.cpp`의 typed image 생성·RAW load/save·TIFF 저장 패턴.
- 번들 테스트: `RigelCore.Tests/Testcases/RgImageIOTests.cpp`의 TIFF 왕복과 잘못된 파일 처리 계약. 번들에는 RigelSim 촬영 예제·테스트가 없어 촬영 연결은 공개 헤더를 바탕으로 구현했다.
- 현재 `rgLoadRawImageT`의 생성 함수 호출은 배포된 `Image::New` 선언과 맞지 않는다. 벤더 파일 수정 없이 `rg::Image<T,3>::New` + `load`를 직접 사용한다.
- 프로젝트 테스트: `tests/DataGenerationTests.cpp`가 RAW 타입 4종, 재질 매핑, 잘못된 파일·값·설정, 기존 입력의 바이트·재질·공간 정보 보존, 설정 왕복, 준비 단계, 실패 결과 기록을 검증한다. 이 테스트는 GGEMS transport를 호출하지 않는다.

```powershell
.\tools\build-debug.ps1 -App DataGeneration -Test
.\tools\build-release.ps1 -App DataGeneration -Test
.\Build\Release\data_generation_tests.exe --ggems
```

`--ggems`는 테스트 RAW를 사용해 10,000 광자·2시점을 별도 프로세스로 실제 촬영하고, float32 TIFF 저장·광자 수 정규화를 검증하는 선택 실행이다. 공백·한글 출력 경로도 검증한다. 기본 CTest에는 포함하지 않는다.

실제 촬영에는 GGEMS가 활성화된 RigelSim DLL, GGEMS 런타임·kernel·물질 데이터와 OpenCL GPU/드라이버가 필요하다. SDK 교체 시 include/lib/bin 전체를 맞춰 교체한다. `--validate` 통과는 GPU 엔진 실행 가능 여부를 의미하지 않는다.
