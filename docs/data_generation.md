# 볼륨 목록의 GGEMS GPU Monte Carlo 촬영

`data_generation.exe`는 RAW 볼륨 목록, 각 볼륨의 정보와 3D 결함 위치를 받아 회전각·광자 수별 프로젝션과 영상 위의 결함 위치를 생성한다. 촬영은 공개 `XrayImageSimulation` facade에서 `Engine::GGEMS`를 명시적으로 선택한다. GGEMS/OpenCL 초기화나 촬영이 실패하면 오류로 종료한다.

## 입력과 실행

기본 Config는 `Data/input/data_generation/config.json`이며 `volumes_manifest`로 볼륨 생성의 최신 성공 목록을 읽는다. 이 입력 폴더에는 `config.json`만 두며 RAW·GT를 복사하지 않는다. 먼저 볼륨을 생성한 뒤 촬영한다. VS Code에서는 `VolumeGeneration Debug` 후 `DataGeneration Debug`를 선택해 F5로 각각 실행한다. Args 입력은 필요 없다.

제공 Config의 촬영 조건은 Z축 회전으로 볼륨당 0°부터 350°까지 10° 간격의 36시점·시점당 1,000,000,000 광자, SDO 900 mm·SDD 1000 mm, 단색 150 keV, 512×512 검출기·0.2 mm pitch다. 볼륨 생성 기본값인 볼륨 10개를 생성하면 총 360회 촬영한다. Z축으로 세운 원통은 길이축을 중심으로 회전하며 영상에서 세로 방향을 유지한다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-release.ps1 -App DataGeneration
.\Tools\run-debug.ps1 -App DataGeneration -ValidateOnly
.\Tools\run-debug.ps1 -App DataGeneration -PrepareOnly
```

`execution_mode`는 `generate`, `prepare`, `validate`다. `validate`는 입력 RAW·볼륨 정보·결함 위치·촬영 조건을 검증한다. `prepare`는 입력 사본·작업·설정·2D 위치를 준비하며 transport를 실행하지 않는다. `generate`는 준비와 GPU 촬영을 수행한다. 시간·프로세스 ID·실행 카운터를 포함한 새로운 `run_...` 폴더를 사용해 같은 프로세스가 같은 초에 반복 실행해도 기존 결과를 덮어쓰지 않는다. 실행 파일의 진단용 `[config.json] [--validate|--prepare]` 인자도 지원한다.

입력은 다음 두 방식 중 **하나만** 지정한다. 볼륨 한 개도 목록의 항목 하나로 입력한다.

| 방식 | 계약 |
| --- | --- |
| `volumes_manifest` | 볼륨 생성의 `latest.json` 또는 특정 실행의 `dataset.json`; `status`가 `complete`인 목록 |
| `volumes` | Config에 직접 기록한 볼륨 객체 배열 |

Config 안의 상대 경로는 Config 폴더 기준이다. manifest 내부 `volume_path`, `metadata_path`, `defects_path`는 manifest 폴더 기준이다. 외부 RAW·볼륨 정보·GT를 직접 사용할 때는 실제 저장 위치를 `volumes` 항목에 지정한다. 다음은 외부 데이터 저장소 `D:/XrayData/part_001/`를 사용하는 경로 작성 예다.

```json
{
  "volumes": [
    {
      "id": "part_001",
      "volume_path": "D:/XrayData/part_001/volume.raw",
      "metadata_path": "D:/XrayData/part_001/volume.json",
      "defects_path": "D:/XrayData/part_001/defects.json",
      "view_count": 12
    }
  ]
}
```

`metadata_path` 대신 항목의 `volume` 객체에 RAW 사양을 직접 넣을 수 있다. `defects_path` 대신 항목의 `defects` 배열에 구·타원체 결함을 직접 넣을 수 있다. 각각 파일 방식과 inline 방식은 동시에 지정하지 않는다. `view_count`는 선택적 볼륨별 값이며 없으면 공통 `acquisition.view_count`를 사용한다.

외부 `defects.json`에는 `coordinate_system: "volume_centered_mm"`, `defects` 배열을 기록한다. 각 결함의 `shape`는 `sphere` 또는 `ellipsoid`이며 `id`, `center_mm: [x,y,z]`를 지정한다. 구는 `diameter_mm`을 사용한다. 타원체는 회전 전 X·Y·Z 주축 직경 `axis_diameters_mm`과 선택적 `rotation_deg`를 사용한다. `diameter_mm`을 함께 지정하면 가장 긴 주축과 같아야 하며, 생략하면 해당 길이에서 계산한다. `rotation_deg`가 없으면 `[0,0,0]`이다. 회전은 고정 X → Y → Z, `R = Rz × Ry × Rx`이고 파일 또는 결함 항목에 `rotation_convention`을 지정할 때는 `extrinsic_xyz_RzRyRx`를 사용한다.

`voxel_count`는 선택적이다. 명시적 빈 `defects: []`는 결함 없는 GT이며, 결함 정보가 빠진 RAW는 GT가 알려지지 않은 입력이다. 두 상태를 결과에서 구분한다. 볼륨 생성의 형상·축비·회전 Config를 바꿨다면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행해야 새 조건으로 촬영한다.

## RAW 사양과 재질

RAW는 헤더 없이 X → Y → Z 순서(X가 가장 빠르게 변화)이며 다중 바이트 데이터는 little-endian이다. `uint8`, `uint16`, `int16`, `float32`를 지원한다. 파일 크기는 복셀 수 × 타입 크기와 정확히 일치해야 한다. 볼륨 정보의 `physical_size_mm`가 있으면 `size × spacing_mm`와 일치해야 한다.

`voxel_values: "material_index"`이면 모든 값이 `materials` 배열의 정수 인덱스다. NaN·범위 밖 값은 거부한다. CT/HU 등 강도 RAW에는 `voxel_values: "intensity"`와 `material_ranges`를 명시한다. 아래는 문법 예제이며 재질 분류 기준은 사용자가 정한다.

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

구간은 `[min,max_exclusive)`이며 서로 겹치지 않고 모든 입력값을 매핑해야 한다. SDK에는 `setVolumeData(RgImage3bPtr, materialNames)`에 맞는 연속 uint8 재질 볼륨을 전달한다. 보관 RAW는 원래 dtype·값을 바이트 그대로 유지한다. 강도값을 밀도나 감쇠계수로 자동 해석하지 않는다.

현재 GGEMS 입력은 +X/+Y/+Z 축의 원점 중심 격자다. 첫 복셀 중심의 `origin_mm`은 축별 `-(size-1) × spacing / 2`, `direction_vectors`는 identity다. 다른 origin·direction을 선언한 입력은 거부한다.

볼륨 생성의 기본 RAW에는 64³ mm FOV 안에 길이 64 mm·직경 40 mm의 Z축으로 세운 원통이 들어 있으며 원통은 Z축 상하 끝면까지 채운다. 원통 내부는 Al, 외부와 공동은 Galactic이며 데이터 생성은 이 재질 배치를 그대로 촬영한다. 볼륨 정보의 `object` 및 host/background/defect 재질 번호는 촬영 단계의 볼륨 정보·설정에도 보존한다. 전체 FOV 크기와 원통 치수는 서로 다른 값이다.

## 촬영 설정과 확장

| 설정 | 의미 |
| --- | --- |
| `geometry.sdo_mm`, `sdd_mm` | 광원–회전 중심 및 광원–검출기 거리, mm; `0 < SDO < SDD` |
| `acquisition.view_count` | 공통 볼륨당 각도 수 |
| `acquisition.rotation_axis` | 현재 SDK 촬영은 볼륨 좌표의 `z`만 지원; 제공 Config와 생략 시 값 모두 `z` |
| `acquisition.start_angle_deg`, `angle_span_deg` | 시작각과 범위; 종료각 제외 |
| `acquisition.photon_counts` | 각 각도에서 촬영할 광자 수 목록 |
| `acquisition.random_seed` | 양의 기본 시드; 촬영마다 전체 촬영 인덱스를 더함 |
| `source.energy_keV`, `spectrum_file` | 단색 광자 에너지 또는 Rigel spectrum 파일 |
| `source.focal_spot_mm` | scalar 초점 크기, mm |
| `source.focal_spot_uv_mm` | 선택적 `[u,v]` 초점 크기; 지정하면 scalar 대신 사용 |
| `source.pencil_beam` | Pencil Beam 사용 여부 |
| `detector.size`, `pixel_pitch_mm` | 검출기 `[width,height]`, `[u,v]` 픽셀 간격, mm |
| `detector.material`, `thickness_mm` | 검출기 재질·두께, mm |
| `detector.blur.model` | `none`, `gaussian`, `mtf_curve` |
| `detector.blur.gaussian_sigma_mm` | Gaussian sigma, mm |
| `detector.blur.frequency_lp_mm`, `mtf` | 동일 길이의 주파수(lp/mm)·MTF 배열 |
| `detector.blur.includes_pixel_aperture`, `measurement_pitch_mm` | MTF의 픽셀 개구 포함 여부·측정 pitch |
| `output_directory` | 기본값 `../../output/data_generation` |

예를 들어 36개·360°이면 각도는 0,10,…,350°다. 총 촬영 수는 **볼륨별 각도 수 합계 × 광자 수 목록 길이**다. 서로 다른 볼륨의 RAW 크기·간격·재질·결함 목록을 각각 사용하며 광원·검출기 조건은 현재 Config에서 공통으로 적용한다.

현재 SDK의 Gaussian/MTF blur는 이상 에너지 스코어링 영상에 적용하므로 `detector.material: "Galactic"`일 때만 사용한다. MTF 배열은 최소 두 점, 0에서 시작하는 증가 주파수와 `[0,1]` 값으로 지정하며 0 주파수 값은 양수여야 한다. `measurement_pitch_mm: 0`이면 SDK가 검출기의 u pitch를 사용한다. Pencil Beam은 SDK에서 초점 크기 없이 실행한다.

광원·검출기 설정은 `XraySourceConfig`, `XrayDetectorConfig` 공개 API에 전달한다. Config의 최상위·source·detector에 있는 추가 JSON 필드는 실행 설정 스냅샷에 보존하며 현재 adapter에서는 해석하지 않는다. 향후 세부 정보를 추가할 때 이 adapter의 파싱·검증·facade 연결을 확장한다.

기본 광원 위치는 `(0,-SDO,0)`, 광선 방향은 +Y이며 검출기 위치는 `(0,SDD-SDO,0)`, normal은 -Y, up은 +Z다. 선택적 `source.position_mm`·`mean_direction`, `detector.position_mm`·`normal_direction`·`up_direction`도 읽지만 현재 번들 GGEMS는 이 canonical 배치만 지원하므로 다른 pose는 거부한다. 공개 설정 계약을 유지하면서 향후 SDK에 맞춰 지원 범위를 확장할 수 있다.

SDD는 검출기 solid의 **중심**까지의 거리다. 실제 GGEMS 에너지 scoring과 2D 결함 투영은 입사면 `SDD - detector.thickness_mm / 2`에서 계산한다. `defects_2d.json`의 `geometry.detector_thickness_mm`, `geometry.projection_plane_sdd_mm`과 `projection_plane_convention`에 이 정보를 기록한다.

`rotation_axis: "z"`로 SDK의 기존 갠트리 각도를 사용한다. 앱은 생성된 재질 볼륨을 축 재배열 없이 `setVolumeData(volume, materials)`에 전달하고 `run(photons,angleDeg)`에 각도를 직접 전달한다. 원통은 처음부터 Z축으로 세워서 생성하며 검출기 크기·pitch·초점 U/V와 저장 영상도 교환하거나 회전하지 않는다.

번들 GGEMS는 소스·디텍터를 고정하고 내부에서 팬텀을 `Rz(-angle)`로 회전한다. 2D 결함 위치와 역투영은 이와 동등한 gantry `Rz(+angle)` 기하를 사용한다. SDK의 world-Y 제한은 광선 방향이며, 프로젝트 볼륨 좌표의 회전축은 Z다. 출력 `motion_model`은 `fixed_source_detector_rotating_phantom`으로 실제 촬영 방식을 기록한다. 원통을 X축에서 Z축으로 세우는 변경은 새 볼륨 생성과 새 촬영이 필요하다.

## 결과와 결함 위치

```text
Data/output/data_generation/run_.../
  dataset.json                   # 전체 작업과 실행 상태
  projections.json               # 전체 볼륨·광자 수·시점의 프로젝션 목록
  volume_.../
    input_volume.raw             # 입력 RAW의 바이트 그대로 사본
    volume.json                  # RAW·공간·재질 정보
    defects.json                 # 알려진 3D 결함 위치의 보관본
    configuration.json           # 해당 보관 입력을 사용하는 worker 설정
    photons_.../view_.../
      job.json
      result.json
      defects_2d.json             # 구·회전 타원체의 투영 중심·범위·상태
      primary.tiff
      compton.tiff
      rayleigh.tiff
      pair_production.tiff
      secondary_emission.tiff
      energy_integration.tiff     # 픽셀별 누적 keV, float32
      energy_per_photon.tiff      # 누적 keV / 방출 광자 수, float32
```

모든 촬영이 완료된 뒤 출력 루트의 `latest.json`을 `{ "status": "complete", "dataset_path": "run_.../dataset.json" }`로 갱신한다. 메소드 1·2와 분석 단계는 특정 실행 폴더 또는 이 출력 루트를 `data_generation_directory`로 지정해 읽는다. 기본 경로 `../../output/data_generation`은 `Data/input/<stage>/config.json`에서 `Data/output/data_generation`을 가리킨다. 준비만 수행하거나 실패한 촬영은 마지막 완료 목록을 대체하지 않는다.

볼륨 한 개를 입력해도 위처럼 볼륨별 폴더를 사용한다. 알려진 결함 정보가 있을 때만 `defects.json`과 `defects_2d.json`을 만든다.

`projections.json`의 `projections` 배열은 `volume_id`, `volume_index`, `view_index`, `gantry_angle_deg`, `rotation_axis`, `photons`, `random_seed`, `job`, `result`, `image_path`, `normalized_image_path`, `has_defect_annotations`, 선택적 `defects_path`, `status`를 제공한다. 영상·작업·결함 파일 경로는 절대 경로다. `has_defect_annotations: false`는 GT가 알려지지 않은 입력이다. `prepare` 결과의 영상 경로는 예정 경로이며 파일은 `generate`가 완료된 뒤 존재한다. `dataset.json`과 `result.json`의 상태를 함께 확인한다.

`defects_2d.json`의 `defects` 항목에는 `id`, `shape`, `axis_diameters_mm`, `rotation_deg`, `rotation_convention`, `center_volume_mm`, `diameter_mm`, `center_detector_mm`, `center_pixels`, `bounding_box_pixels`, `projectable`, `center_inside_detector`, `visible`, `clipped`, `status`를 기록한다. 각 결함의 `rotation_convention`은 `extrinsic_xyz_RzRyRx`이며 최상위의 같은 이름 필드는 촬영 gantry의 회전 convention을 설명한다.

`center_pixels`는 **3D 결함 중심을 투영한 위치**다. 원근 투영한 타원체 실루엣의 타원 중심과 다를 수 있다. 저장 TIFF의 column은 gantry-local +X, row는 gantry-local +Z 방향으로 증가한다. 0°에서는 볼륨의 +X/+Z와 같다. 첫 픽셀 중심은 `(0,0)`이고 검출기 영역은 `[-0.5,width-0.5) × [-0.5,height-0.5)`다. bbox는 `[최소 column,최소 row,최대 column,최대 row]` 연속 픽셀 좌표이며 구 또는 회전 타원체의 **정확한 접선 범위를 검출기 경계로 자르지 않고** 저장한다. 검출기 밖 결함도 목록에서 삭제하지 않는다. 기하 투영이 불가능하면 좌표는 null이고 원인을 `status`에 기록한다.

위치 표시는 기록된 구·회전 타원체 기하와 이상적 점 광원 기준이다. 결함 자체의 방향에 데이터 생성의 촬영 회전을 적용한 뒤 검출기 입사면으로 투영한다. `visible`은 투영 기하가 검출기 영역과 겹치는지 나타내며 실제 광자 신호의 검출 가능성을 판정하지 않는다. RAW의 복셀 샘플링, Monte Carlo noise·scatter, 유한 초점 크기와 검출기 blur를 포함한 영상의 픽셀 segmentation GT는 아니다. 중심점이나 bbox에서 segmentation mask를 생성하지 않는다.

`energy_per_photon`은 광자 수로 정규화한 에너지이며 open-field 보정 transmission/attenuation은 아니다. 추가 Gaussian/Poisson noise와 프레임별 자동 대비 조정은 적용하지 않는다. Config의 검출기 blur는 별도로 SDK에 전달한다.

현재 `GgemsImageEngine.h`의 프로세스당 한 번 `run()` 계약 때문에 촬영마다 같은 실행 파일의 worker를 순차적으로 생성한다. 공개 facade와 GPU Monte Carlo 방식은 유지하며 단일 실행 guard를 우회하지 않는다. pair production과 secondary emission 채널의 지원 범위는 SDK 공개 계약을 따른다.

## 실행 환경

공개 API 근거는 `RigelSim/XrayImageSimulation.h`, `XraySourceConfig.h`, `XrayDetectorConfig.h`, `GgemsImageEngine.h`, `RigelCore/RgImageIO.h`, `RigelRad/RgRadUtil.h`다. 촬영에는 GGEMS가 활성화된 RigelSim DLL·런타임·kernel·물질 데이터와 OpenCL GPU/드라이버가 필요하다. 벤더 API 문서와 SDK 폴더는 [SDK 관리 문서](third_party.md)를 참고한다.
