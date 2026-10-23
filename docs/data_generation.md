# 볼륨 목록의 GGEMS GPU Monte Carlo 촬영

`data_generation.exe`는 RAW 볼륨 목록, 각 볼륨의 정보와 3D 결함 위치를 받아 회전각·광자 수별 프로젝션과 영상 위의 결함 위치를 생성한다. 촬영은 공개 `XrayImageSimulation` facade에서 `Engine::GGEMS`를 명시적으로 선택한다. GGEMS/OpenCL 초기화나 촬영이 실패하면 오류로 종료한다.

## 입력과 실행

기본 Config는 `Data/input/data_generation/config.json`이며 `volumes_manifest`로 완료된 볼륨 목록을 읽는다. 촬영할 실행의 `dataset.json`을 지정하거나, 최신 성공 목록을 자동 선택하려면 `../../output/volume_generation/latest.json`을 지정한다. 이 입력 폴더에는 `config.json`만 두며 RAW·GT를 복사하지 않는다. VS Code의 `DataGeneration Debug`는 같은 Config로 실행한다.

제공 Config는 반지름 125 mm·길이 118 mm의 Z축 원통에 대해 SDO(SOD) 1,000 mm·SDD 1,194.75 mm, 단색 9,000 keV, 256×256 검출기·0.4 mm pitch를 사용한다. 유효 검출기 면적은 102.4×102.4 mm다. ODD(회전 중심–검출기 중심)는 194.75 mm이며 검출기 입사면의 회전 중심 거리는 194.625 mm로 회전 RAW의 외접 반경 194.454 mm 밖에 있다. 볼륨 중앙 Z=0 mm 한 위치에서 0°부터 340°까지 20° 간격의 18각도·각도당 10,000,000,000 광자로 총 18회 촬영한다. 회전 중심 평면의 FOV는 검출기 입사면 기준 약 85.717 mm이며 전체 원통을 한 컷에 담는 설정은 아니다.

볼륨 생성의 제공 Config는 실행당 정상 50개·결함 50개를 만들고 정상·결함 번호 순서는 시드로 섞는다. 결함 볼륨에는 구형 기공(Void)만 4–7개 생성한다. 요청 직경은 0.625–5 mm이며 세 축 간격 중 최댓값 2 mm로 올림한 실제 직경은 2·4·6 mm다. `defect_placement.acquisition_config`로 이 촬영 Config를 읽고 `visibility: "all_views"`를 적용해 각 기공의 실제 형상과 영향을 받는 복셀 셀 전체가 모든 18각도의 검출기 FOV에 포함되도록 배치한다. 기존 `any_view` 모드는 최소 한 각도의 완전 포함을 요구하며 `visibility` 생략 시 기본값이다. 기존 촬영 manifest 없이 볼륨부터 생성할 수 있고 해석한 촬영 기하와 모드를 실행 스냅샷에 보존한다. 이 조건은 기하학적 FOV 포함이며 잡음 속 검출 가능성은 판정하지 않는다. 촬영 조건을 바꾸면 볼륨을 다시 생성한 뒤 데이터 생성을 실행한다. 기본 100개 볼륨을 모두 촬영하면 1,800회 촬영한다.

볼륨 간격은 XY `275/138 ≈ 1.992754 mm`·Z `2 mm`, 검출기 pitch는 `0.4 mm`다. 제조사 검출기의 실물 사양은 `hardware_profile`에 참조값으로 보존한다. `response_assumptions.simulation_linear_scale`은 참조 사양에 대한 물리 길이 스케일 0.25이며 검출기 픽셀 수 비율을 뜻하지 않는다. 시뮬레이션 면적과 제조사 참조 면적은 각각 기록한다.

볼륨 생성의 `type`과 `cylindrical_sector` 주석을 읽고 2D 출력에 결함 종류·계면을 보존한다. 구·타원체는 정확한 접선 경계, 곡면 박리는 외접 구를 이용한 보수적 경계를 기록하며 결함별 `bounding_box_model`로 구분한다. 볼륨의 `material_densities_g_cm3`는 메타데이터이며 기존 RigelSim API가 사용하는 이름별 물성 조회를 재정의하지 않는다.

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

외부 `defects.json`에는 `coordinate_system: "volume_centered_mm"`, `defects` 배열을 기록한다. 각 결함의 `shape`는 `sphere`, `ellipsoid`, `cylindrical_sector`이며 `id`, `center_mm: [x,y,z]`를 지정한다. 구는 `diameter_mm`을 사용한다. 타원체는 회전 전 X·Y·Z 주축 직경 `axis_diameters_mm`과 선택적 `rotation_deg`를 사용한다. `diameter_mm`을 함께 지정하면 가장 긴 주축과 같아야 하며 생략하면 해당 길이에서 계산한다. `rotation_deg`가 없으면 `[0,0,0]`이다. 회전은 고정 X → Y → Z, `R = Rz × Ry × Rx`이며 `rotation_convention`을 지정할 때는 `extrinsic_xyz_RzRyRx`를 사용한다. 환형 부채꼴은 볼륨 생성기가 기록하는 계면·내외경·중심각·각도 폭·호 길이·축방향 길이를 추가로 요구한다. 상세 필드는 [볼륨 생성 출력 계약](volume_generation.md#출력-계약)을 따른다.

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

볼륨 생성의 기본 RAW는 138×138×59 복셀, 물리 크기 275×275×118 mm이며 간격은 `[275/138,275/138,2]` mm다. 직경 250 mm·길이 118 mm의 다층 Z축 원통을 표현한다. Z 길이 118 mm는 원통 전체 깊이에서의 촬영 cone Z 범위 약 96.432 mm와 양끝 10 mm·초점 V 여유 0.5 mm씩을 포함한다. 중앙 별형 공동도 길이가 118 mm여서 양 끝이 열려 있다. 외부·중앙 공동·기공은 Air다. RAW 크기는 한 개 1,123,596 bytes, 100개 합계 112,359,600 bytes다. 거친 격자에서는 얇은 층과 작은 기공의 세부 형상이 손실된다. 볼륨 정보의 `object` 및 host/background/defect 재질 번호는 촬영 단계의 볼륨 정보·설정에도 보존한다. 볼륨의 물리 크기와 촬영 FOV는 서로 다른 값이다.

## 촬영 설정과 확장

| 설정 | 의미 |
| --- | --- |
| `geometry.sdo_mm`, `sdd_mm` | 광원–회전 중심 및 광원–검출기 거리, mm; `0 < SDO < SDD` |
| `acquisition.view_count` | 각 Z 위치당 각도 수 |
| `acquisition.z_scan.mode` | `auto` 또는 `manual`; 생략 시 Z=0 한 위치 |
| `acquisition.z_scan.position_count` | `auto`의 위치 수; 원통 끝 배경이 보이지 않는 범위에서 균등 배치하고 복셀 간격에 정렬 |
| `acquisition.z_scan.positions_mm` | `manual`의 볼륨 중심 기준 Z 위치 목록; 복셀 간격에 정렬된 서로 다른 값 |
| `acquisition.z_scan.avoid_background_air` | 수동 Z 위치에서도 피사체 외부 배경 노출을 검증; 자동 모드는 항상 안전 범위를 사용 |
| `acquisition.z_scan.air_margin_mm` | 원통 끝과 촬영 cone 사이 여유; 제공 Config 1.25 mm, 생략 시 5 mm |
| `acquisition.z_scan.axial_context_margin_mm` | 계산용 Z 구간 양끝의 추가 여유; 제공 Config 25 mm, 생략 시 100 mm |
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

예를 들어 18개·360°이면 각도는 0,20,…,340°다. 총 촬영 수는 **볼륨별 (Z 위치 수 × 각도 수) 합계 × 광자 수 목록 길이**다. `view_index`는 Z 위치 → 각도 순서로 펼친 유일 인덱스이고, `angle_index`, `z_position_index`, `scan_z_mm`를 별도로 저장한다. Z별 이미지는 기존 `view_...` 폴더에서 서로 다른 인덱스를 사용한다. 서로 다른 볼륨의 RAW 크기·간격·재질·결함 목록을 각각 사용하며 광원·검출기 조건은 현재 Config에서 공통으로 적용한다.

자동 Z 배치는 중심에 배치한 Z축 원통의 메타데이터가 필요하다. 검출기 반높이 H, 입사면 거리 D=SDD−두께/2, 원통 반지름 R, 반길이 L에 대해 `|Z| ≤ L − air_margin_mm − H × (SOD+R)/D`를 사용한다. 검출기 폭도 같은 깊이 범위에서 원통 반지름 안에 들어오는지 보수적으로 검사한다. 현재 길이 118 mm·Z 간격 2 mm에 정렬한 안전 범위는 −8…+8 mm다. 예를 들어 `auto` 모드에서 `position_count: 3`을 지정하면 `[-8,0,8]` mm로 배치되지만, 제공 Config는 `manual` 모드로 `[0]`만 지정한다. 수동 범위가 안전 구간을 넘으면 오류로 알려 주며 배경을 숨기는 영상 후처리는 하지 않는다. 중앙 공동과 결함의 Air는 보존한다.

제공 Config의 `acquisition.z_scan`은 다음과 같이 볼륨 중앙 한 위치만 선택한다. 다른 Z 위치가 필요하면 `positions_mm` 목록을 변경한다. 여유를 늘리려면 `air_margin_mm`를 높이고 자동 모드를 사용하거나 수동 위치를 안쪽으로 옮긴다.

```json
"z_scan": {
  "mode": "manual",
  "positions_mm": [0],
  "avoid_background_air": true,
  "air_margin_mm": 1.25,
  "axial_context_margin_mm": 25
}
```

번들 `XrayImageSimulation::setVolumeData(RgImage3bPtr, materials)`는 index RAW를 원점에 배치하므로 Origin만 옮겨서 Z 촬영을 구현할 수 없다. source/detector를 함께 Z 이동하는 방식도 현재 SDK에서 off-axis geometry로 거부된다. worker는 각 scan Z를 중심으로 고정 길이의 축방향 촬영 구간을 구성한다. 회전하는 전체 XY 격자 외접 반지름까지의 직접 투과 cone footprint, V 초점 크기의 보수적 여유, 양쪽 `axial_context_margin_mm` (제공 Config 25 mm, 생략 시 100 mm)를 사용한다. 입력과 출력 Z 격자의 짝수/홀수를 맞추어 복셀 위상을 유지하고, 입력 밖 구간만 배경 재질로 채운다. 원본 RAW와 3D GT는 재샘플링 없이 보관한다. 긴 입력은 계산 구간으로 절단하므로 먼 구간에서 돌아오는 산란이 생략될 수 있으며 context margin을 늘려 산란 민감도를 확인할 수 있다. 현재 118 mm 입력은 계산 구간 안에 전부 들어가고 나머지는 배경이다. window 크기는 Z 위치와 무관하며 제공 Config의 `simulation_volume_size`는 138×138×79, 총 1,504,476 voxels·Z 길이 158 mm다. GGEMS의 대형 격자 예외를 피하도록 계산 격자는 보수적으로 signed 32-bit voxel 수 이하로 제한한다. 2D 주석은 원본 결함 중심에서 Z를 빼서 투영하고, 메소드 역투영은 원본 좌표계에서 광원·검출기를 +Z에 배치한다. 설정 스냅샷은 자동 위치를 확정한 `manual` 목록을 보관한다.

제공 Config는 `G4_AIR` (0.00120479), `G4_Fe` (7.874), `G4_NEOPRENE` (1.23), `G4_PLEXIGLASS` (1.19), `G4_GLASS_PLATE` (2.4 g/cm³)를 사용한다. Steel은 순철, Polyurethane은 PMMA, G10은 판유리로 근사한다. 특히 G10의 원래 밀도 1.85와 유리의 2.4는 차이가 있으므로 정량적인 실물 물성 모델로 취급하지 않는다. `material_approximation`에는 대상 재질과 시뮬레이션 대체 재질의 밀도를 기록한다. `--validate`와 실제 generate는 RAW 로딩 전에 모든 재질 이름을 조회하고 실패한 이름을 한꺼번에 보고한다. `--prepare`는 물성 조회 없이 작업 구성을 보관한다.

Gaussian/MTF blur는 이상 에너지 스코어링 영상에 적용하므로 `detector.material: "Galactic"`일 때만 사용한다. MTF 배열은 최소 두 점, 0에서 시작하는 증가 주파수와 `[0,1]` 값으로 지정하며 0 주파수 값은 양수여야 한다. `measurement_pitch_mm: 0`이면 SDK가 검출기의 u pitch를 사용한다. Pencil Beam은 SDK에서 초점 크기 없이 실행한다.

광원·검출기 설정은 `XraySourceConfig`, `XrayDetectorConfig` 공개 API에 전달한다. Config의 최상위·source·detector에 있는 추가 JSON 필드는 실행 설정 스냅샷에 보존하며 현재 adapter에서는 해석하지 않는다. 향후 세부 정보를 추가할 때 이 adapter의 파싱·검증·facade 연결을 확장한다.

기본 광원 위치는 `(0,-SDO,0)`, 광선 방향은 +Y이며 검출기 위치는 `(0,SDD-SDO,0)`, normal은 -Y, up은 +Z다. 선택적 `source.position_mm`·`mean_direction`, `detector.position_mm`·`normal_direction`·`up_direction`도 읽지만 현재 번들 GGEMS는 이 canonical 배치만 지원하므로 다른 pose는 거부한다. 공개 설정 계약을 유지하면서 향후 SDK에 맞춰 지원 범위를 확장할 수 있다.

SDD는 검출기 solid의 **중심**까지의 거리다. 실제 GGEMS 에너지 scoring과 2D 결함 투영은 입사면 `SDD - detector.thickness_mm / 2`에서 계산한다. `defects_2d.json`의 `geometry.detector_thickness_mm`, `geometry.projection_plane_sdd_mm`과 `projection_plane_convention`에 이 정보를 기록한다.

`rotation_axis: "z"`로 앱에서 재질 볼륨을 직접 회전한다. 회전한 볼륨을 축 재배열 없이 `setVolumeData(volume, materials)`에 전달하고 SDK 호출은 `run(photons, 0.0f)`로 고정한다. 원통은 처음부터 Z축으로 세워서 생성하며 검출기 크기·pitch·초점 U/V와 저장 영상도 교환하거나 회전하지 않는다.

프로젝트 코드가 Z 스캔 창을 만든 뒤 재질 볼륨을 원점 기준 `Rz(-angle)`로 직접 회전하여 GGEMS에 전달한다. `simulation.run(photons, 0.0f)`로 SDK 갠트리 각도는 항상 0도로 고정한다. 회전은 물리 좌표(mm) 기준 최근접 보간으로 재질 ID를 보존하며, 회전 전후 볼륨 크기·spacing·origin·방향 벡터를 그대로 유지한다. 원통형 물체를 기존 격자 안에서 회전하며, 역변환 좌표가 입력 격자 밖이면 배경 재질로 채운다. 격자 밖으로 회전하는 내용은 잘린다. 2D 결함 위치와 역투영은 이와 동등한 gantry `Rz(+angle)` 기하를 사용한다. SDK의 world-Y 제한은 광선 방향이며, 프로젝트 볼륨 좌표의 회전축은 Z다. 출력 `motion_model`은 `fixed_source_detector_rotating_phantom`으로 실제 촬영 방식을 기록한다. `sdk_gantry_angle_deg: 0`, `volume_rotation_method: application_nearest_neighbor`를 함께 기록하고, 결과의 `volume_rotation_deg`는 실제 볼륨 회전각인 `-angle`이다. `gantry_angle_deg`는 기존 주석·역투영과 호환되는 등가 갠트리 각도를 유지한다.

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

모든 촬영이 완료된 뒤 출력 루트의 `latest.json`을 `{ "status": "complete", "dataset_path": "run_.../dataset.json" }`로 갱신한다. 메소드 1·2와 분석 단계는 특정 실행 폴더 또는 이 출력 루트를 `data_generation_directory`로 지정해 읽는다. 메소드 1·2의 기본 `data_generation_directory`는 `../../output/data_generation`이다. 준비만 수행하거나 실패·중단한 촬영은 마지막 완료 목록을 대체하지 않는다.

볼륨 한 개를 입력해도 위처럼 볼륨별 폴더를 사용한다. 알려진 결함 정보가 있을 때만 `defects.json`과 `defects_2d.json`을 만든다.

`projections.json`의 `projections` 배열은 `volume_id`, `volume_index`, `view_index`, `gantry_angle_deg`, `rotation_axis`, `photons`, `random_seed`, `job`, `result`, `image_path`, `normalized_image_path`, `has_defect_annotations`, 선택적 `defects_path`, `status`를 제공한다. 영상·작업·결함 파일 경로는 절대 경로다. `has_defect_annotations: false`는 GT가 알려지지 않은 입력이다. `prepare` 결과의 영상 경로는 예정 경로이며 파일은 `generate`가 완료된 뒤 존재한다. `dataset.json`과 `result.json`의 상태를 함께 확인한다.

`defects_2d.json`의 `defects` 항목에는 `id`, `shape`, `axis_diameters_mm`, `rotation_deg`, `rotation_convention`, `center_volume_mm`, `diameter_mm`, `center_detector_mm`, `center_pixels`, `bounding_box_pixels`, `projectable`, `center_inside_detector`, `visible`, `clipped`, `status`를 기록한다. 각 결함의 `rotation_convention`은 `extrinsic_xyz_RzRyRx`이며 최상위의 같은 이름 필드는 촬영 gantry의 회전 convention을 설명한다.

`center_pixels`는 **3D 결함 중심을 투영한 위치**다. 원근 투영한 타원체 실루엣의 타원 중심과 다를 수 있다. 저장 TIFF의 column은 gantry-local +X, row는 gantry-local +Z 방향으로 증가한다. 0°에서는 볼륨의 +X/+Z와 같다. 첫 픽셀 중심은 `(0,0)`이고 검출기 영역은 `[-0.5,width-0.5) × [-0.5,height-0.5)`다. bbox는 `[최소 column,최소 row,최대 column,최대 row]` 연속 픽셀 좌표이며 구 또는 회전 타원체의 **정확한 접선 범위를 검출기 경계로 자르지 않고** 저장한다. 검출기 밖 결함도 목록에서 삭제하지 않는다. 기하 투영이 불가능하면 좌표는 null이고 원인을 `status`에 기록한다.

위치 표시는 기록된 구·회전 타원체 기하와 이상적 점 광원 기준이다. 결함 자체의 방향에 데이터 생성의 촬영 회전을 적용한 뒤 검출기 입사면으로 투영한다. `visible`은 투영 기하가 검출기 영역과 겹치는지 나타내며 실제 광자 신호의 검출 가능성을 판정하지 않는다. RAW의 복셀 샘플링, Monte Carlo noise·scatter, 유한 초점 크기와 검출기 blur를 포함한 영상의 픽셀 segmentation GT는 아니다. 중심점이나 bbox에서 segmentation mask를 생성하지 않는다.

`energy_per_photon`은 광자 수로 정규화한 에너지이며 open-field 보정 transmission/attenuation은 아니다. 추가 Gaussian/Poisson noise와 프레임별 자동 대비 조정은 적용하지 않는다. Config의 검출기 blur는 별도로 SDK에 전달한다.

현재 `GgemsImageEngine.h`의 프로세스당 한 번 `run()` 계약 때문에 촬영마다 같은 실행 파일의 worker를 순차적으로 생성한다. 공개 facade와 GPU Monte Carlo 방식은 유지하며 단일 실행 guard를 우회하지 않는다. pair production과 secondary emission 채널의 지원 범위는 SDK 공개 계약을 따른다.

## 실행 환경

### Varex XRD 1621 xQ 프로파일

공식 근거는 [XRD 1621 xQ 사양서 20008895-000 Rev A, 04/2024](https://www.vareximaging.com/wp-content/uploads/2024/04/20008895_Rev.A_XRD1621_xQ_Datasheet.pdf)다. xN ES 등 다른 모델의 15 fps·lag 수치를 xQ의 값으로 사용하지 않는다. `detector.hardware_profile`은 축소하지 않은 제조사 사양 및 미확인 하드웨어 정보를 보관한다. `detector.response_assumptions`는 현재 영상 생성에 적용한 0.25 선형 스케일·시뮬레이션 면적·참조 면적과 미구현 응답을 명시한다. 두 객체 모두 설정 스냅샷에 보존한다.

| 항목 | 현재 값 | 적용 구분 |
| --- | --- | --- |
| 제조사 참조 센서 | a-Si, 2048×2048, 0.2 mm | 전체 실물 검출기 사양 |
| 제조사 참조 유효 면적 | 409.6×409.6 mm | `hardware_profile.active_area_mm`에 보존 |
| 시뮬레이션 검출기 | 256×256, 0.4 mm | 촬영 Config의 출력 크기·pitch |
| 시뮬레이션 유효 면적 | 102.4×102.4 mm | 실제 적용하는 size×pitch; 참조 면적의 축별 1/4 |
| Binning | 1×1 | 제조사 참조 모드; 현재 256×256 출력과 0.4 mm pitch는 별도 시뮬레이션 설정 |
| 최대 프레임 속도 | 40 fps | 해당 모드의 하드웨어 최대치; 촬영 시간이나 노출 시간이 아님 |
| 최소 프레임 주기 | 25 ms | 1/40 s에서 도출; 실제 노출 시간은 미확인 |
| ADC | 16 bit, 최대 코드 65535 | 제조사 ADC 사양; 현재 float32 keV 출력에 DN 양자화 적용 안 함 |
| 섬광체 | Gadox를 근사 모델로 선택 | 실제 장비 옵션은 미확인; 제조사는 CsI:Tl과 Gadox 옵션 제공 |
| Blur | Gaussian σ=0.05 mm | 0.2 mm 참고 근사의 1/4; xQ의 측정 MTF 값이 아님 |
| Blur FWHM | 약 0.118 mm | 선택 Gaussian에서 계산한 값; 제조사 공간 해상도가 아님 |
| Pixel aperture | GGEMS의 pixel binning | 별도 sinc blur를 추가하지 않음 |
| 초점 U/V | 0.5×0.5 mm | 2×2 mm 가속기용 참고 근사의 1/4; 실제 사용 광원 측정값이 아님 |
| 현재 광원 | 단색 9,000 keV | 현재 입력 유지; 9 MV 제동복사 스펙트럼을 의미하지 않음 |
| scoring 재질·두께 | Galactic, 0.25 mm | 수치적인 이상 에너지 scoring solid; 섬광체나 44 mm 하우징 두께가 아님 |

Gadox 섬광체 및 금속 변환층의 두께·흡수 효율, gain/offset, read noise, lag, MTF/DQE/NPS 측정값은 **정확한 정보 없음**으로 null을 보관한다. 제조사에서 지원한다는 실시간 offset/gain/불량 픽셀 보정은 제품 기능 기록이며 실제 보정 맵이나 전자 잡음 모델을 임의로 생성하지 않는다. 16 bit ADC를 모사하려면 고정된 keV→DN gain, offset, saturation과 noise 교정값이 필요하다. 프레임별 자동 min/max 정규화로 실제 DN을 대신하지 않는다.

초점의 2 mm 참조값은 [4/6 MeV 가속기와 XRD1621을 사용한 원 논문](https://www.sciencedirect.com/science/article/abs/pii/S0168900216313134)에서 선택한 surrogate이며 현재 시뮬레이션에는 이를 1/4로 줄인 0.5 mm를 적용한다. 해당 논문은 xQ 사양서 또는 현재 9 MeV 광원의 측정 결과가 아니다. Gadox와 Gaussian σ=0.05 mm는 시뮬레이션 근사 설정이다. 현재 검출기 pitch 0.4 mm에서 Gaussian σ는 0.125 pixel이다. `measurement_pitch_mm`도 길이 스케일에 맞춰 0.05 mm로 기록하지만 현재 blur 모드는 측정 MTF 대신 Gaussian 근사를 사용한다. 이 설정을 실제 검출기의 흡수율·DQE 재현으로 간주하지 않는다.

Gaussian 적용은 공개 `RigelImageProcessing/RgImageGaussianBlur.h`의 `rgImageGaussianBlur<float,2>`를 사용한다. σ(mm)를 축별 pitch로 나눈 pixel σ로 변환하고 정규화한 양수 공간 커널을 각 채널과 합산 영상에 각각 한 번 적용한다. 합산 영상의 광자 수 정규화는 blur 이후에 수행한다. 음수·NaN 검증은 유지하며 음수 신호를 임의로 잘라 숨기지 않는다. SDK Gaussian은 꺼서 이중 blur를 방지하고 MTF curve 모드는 기존 SDK 경로를 사용한다. 결과에는 `detector_response_model`, `detector_gaussian_sigma_mm`, `detector_adc_quantization_applied`를 기록한다.

공개 API 근거는 `RigelSim/XrayImageSimulation.h`, `XraySourceConfig.h`, `XrayDetectorConfig.h`, `GgemsImageEngine.h`, `RigelCore/RgImageIO.h`, `RigelRad/RgRadUtil.h`다. 촬영에는 GGEMS가 활성화된 RigelSim DLL·런타임·kernel·물질 데이터와 OpenCL GPU/드라이버가 필요하다. 벤더 API 문서와 SDK 폴더는 [SDK 관리 문서](third_party.md)를 참고한다.
