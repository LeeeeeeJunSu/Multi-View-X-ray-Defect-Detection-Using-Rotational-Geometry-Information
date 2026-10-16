# 볼륨·3D 결함 위치 생성

`volume_generation.exe`는 피사체 형상·재질, 결함 생성 규칙, 물리 FOV와 복셀 수를 받아 재질 번호 RAW와 3D 결함 주석을 만든다. 현재 Config는 이전 모델의 모든 길이를 0.5배로 맞춘 반지름 500 mm·길이 3,500 mm의 Z축 다층 원통, 1 mm 복셀, 시험용 1개 볼륨이다. 층 두께·중앙 공동·결함 크기·FOV·최소 표현 목표를 함께 줄이고 복셀 수·형상 비율·밀도·재질·시드는 유지한다. 생성 수는 Config의 `volume_count`로 조절한다. 요청 수치와 구현 규칙은 [전체 모델 사양](volume_generation_spec.md)에서 함께 관리한다. `data_generation`은 이 출력 목록을 읽어 여러 Z 위치의 RigelSim GGEMS GPU Monte Carlo 촬영과 2D 결함 위치 생성을 수행한다.

```text
VolumeGeneration: 생성 조건 → RAW 볼륨 목록 + 볼륨 정보 + 3D 결함 위치
DataGeneration: 볼륨 목록 + 촬영 조건 → 프로젝션 목록 + 프로젝션 위의 결함 위치
```

## 전체 모델 설정과 실행

기본 Config의 `object.shape`은 `layered_cylinder`다. 케이스 → 단열층 → 라이너 → 충전재를 각각 별도 재질 번호로 만들고 중앙에 유한 길이의 별형 공기 공간을 둔다. 현재 시뮬레이션 재질은 G4_Fe → G4_NEOPRENE → G4_PLEXIGLASS → G4_GLASS_PLATE이며 배경·결함은 G4_AIR다. 사용자 승인으로 Steel·Polyurethane·G10을 표준 순철·PMMA·판유리로 근사하며, 밀도는 엔진 값 7.874·1.23·1.19·2.4 g/cm³를 따른다.

| 설정 | 의미 |
| --- | --- |
| `normal_sample_ratio` | 요청 정상 비율 `[0,1]`; 정상 개수는 `volume_count × 비율`을 반올림하고 0.5는 올림 |
| `minimum_feature_mm` | 최소 표현 목표 메타데이터; 작은 결함을 강제로 확대하지 않음 |
| `physical_size_mm`, `volume_size`, `voxel_spacing_mm` | FOV, 복셀 수, 간격; 세 값의 일치 검증 |
| `object.layers` | 바깥부터 `case`, `insulation`, `liner`; 두께와 재질 번호 |
| `object.central_void.shape` | `star` 또는 `cylinder`; 생략한 기존 설정은 `cylinder`로 해석 |
| `object.central_void.diameter_mm`, `length_mm` | 외접 직경·Z 길이; 원형에서는 원통 직경·길이 |
| `object.central_void.point_count` | 별 끝 개수, 3–64의 정수; 별형 설정 필수 |
| `object.central_void.inner_diameter_mm` | 골 꼭짓점 원의 직경; 별형에서 `0 < inner_diameter_mm < diameter_mm`, 필수 |
| `object.central_void.rotation_deg` | XY 단면 회전각, degree; 기본 0° |
| `materials`, `material_densities_g_cm3` | 번호별 이름·밀도; Air 밀도는 미지정 `null` |
| `defects` | `void`, `debonding`, `crack`, `inclusion`별 개수·치수 범위·재질 번호 |
| `defects[].interfaces` | Debonding 지정 계면 목록 |
| `defects[].arc_to_length_ratio` | Debonding 원주 호 길이 / 축방향 길이; 기본 1.0 |
| `defects[].in_plane_aspect_ratio` | Crack 두 번째 면내 축 / 길이; 기본 1.0 |
| `allow_boundary_contact`, `allow_defect_overlap` | 현재 구현은 각각 `true`, `false` 지원 |
| `slab_depth` | 저장할 Z 슬라이스 묶음; 기본 16 |

RAW 한 개는 4.356 GB, 200개는 871.2 GB다. 정상·결함 순서는 시드로 섞고 결함 샘플은 최소 1개 결함을 포함한다. 전체 생성은 슬라이스 스트리밍을 사용한다. `generateVolume()` C++ API는 작은 볼륨이나 충분한 메모리가 있는 경우 사용하는 dense 반환 API다.

별형의 기본값은 별 끝 6개, 외접 직경 300 mm, 골 직경 180 mm, 길이 6,800 mm다. 외측·내측 꼭짓점을 번갈아 직선으로 연결하고 Z 방향으로 압출한다. 꼭짓점 수와 골 직경은 검사 데이터용 선택값이며 실제 로켓의 설계 치수로 간주하지 않는다. `configuration.json`과 각 `volume.json`의 `object.central_void`에 형상·치수·회전각을 저장한다. 충전재 결함의 배치에서는 결함을 둘러싼 XY 원과 별형 다각형의 교차를 보수적으로 검사한다.

```json
"central_void": {
  "shape": "star",
  "point_count": 6,
  "diameter_mm": 300.0,
  "inner_diameter_mm": 180.0,
  "length_mm": 6800.0,
  "rotation_deg": 0.0
}
```

소량 시험 생성도 같은 비율 설정을 사용할 수 있다. `volume_count: 1`, `normal_sample_ratio: 0.3`이면 정상 0개·결함 1개, 200개이면 정상 60개·결함 140개다. 정상 개수가 반올림되어 전체 개수와 같다면 모든 결함 종류의 개수 범위를 `[0,0]`으로 지정할 수 있다. 실제 정상·결함 개수는 `--validate` 출력과 실행 manifest에서 확인한다.

```powershell
# 전체 사양 검증: RAW를 생성하지 않음
.\Tools\run-release.ps1 -App VolumeGeneration -ValidateOnly
# Config의 volume_count만큼 생성; 전체 데이터셋은 200으로 설정
.\Tools\run-release.ps1 -App VolumeGeneration
```

`--validate`는 설정 수치·비율·치수·계면을 검증하며 결함 패킹, 실제 재질 물성, 디스크 여유 공간까지 보장하지 않는다. 촬영 전에 [전체 사양의 연동 범위](volume_generation_spec.md#5-정밀도와-촬영-연동-범위)를 확인한다.

## 기존 단일 재질 모드

`object.shape: cylinder`와 `box`는 기존 단일 재질 형상과 구·타원체 설정을 계속 지원한다. 아래 표와 예시는 이 호환 모드에 해당한다. 기본 Config는 위의 전체 다층 모델이다.

인자 없이 실행하면 `Data/input/volume_generation/config.json`을 읽는다. 이 입력 폴더에는 `config.json`만 두며 생성된 RAW·GT는 출력 폴더에 저장한다. 상대 경로는 Config 폴더 기준이다. VS Code의 `VolumeGeneration Debug`도 Args 없이 같은 Config를 사용한다.

```powershell
.\Tools\run-release.ps1 -App VolumeGeneration
.\Tools\run-debug.ps1 -App VolumeGeneration -ValidateOnly
.\Build\Release\volume_generation.exe
```

| 설정 | 의미 |
| --- | --- |
| `execution_mode` | `generate`는 생성, `validate`는 설정만 검증 |
| `volume_count` | 생성할 볼륨 수 |
| `defect_count_range` | `[최소, 최대]` 결함 수, 양 끝 포함 |
| `defect_diameter_mm_range` | `[최소, 최대]` 결함의 **가장 긴 주축 직경**, mm; 결함마다 균등 샘플링 |
| `defect_shape` | 호환 모드 필수 형상: `sphere` 또는 `ellipsoid` |
| `defect_min_axis_ratio` | 타원체의 최소 축비 하한, `(0,1]`; 기본 0.5 |
| `defect_rotation_deg_ranges` | 타원체의 X·Y·Z 회전각 범위 `[[min,max],[min,max],[min,max]]`, degree; 각 범위 폭 ≤360°, 기본 각 축 `[0,360]` |
| `physical_size_mm` | 볼륨의 `[X,Y,Z]` 전체 외곽/FOV 크기, mm; 피사체 치수와 별개 |
| `volume_size` | `[X,Y,Z]` 복셀 수; 간격은 `physical_size_mm / volume_size` |
| `object.shape` | 필수 피사체 형상: `cylinder` 또는 `box`; `box`는 전체 FOV를 host 재질로 채움 |
| `object.axis` | 원통의 길이 방향: `x`, `y`, `z` |
| `object.length_mm`, `diameter_mm` | 원통 길이·직경, mm; 원점 중심으로 배치 |
| `materials` | RAW 재질 인덱스에 대응하는 순서가 고정된 재질 이름 목록 |
| `host_material_index`, `defect_material_index` | 피사체와 결함에 사용할 서로 다른 재질 번호 |
| `background_material_index` | 피사체 외부 재질 번호; 기본 0(Galactic), 결함 재질과 같아도 됨 |
| `random_seed` | 생성 난수 시드 |
| `output_directory` | 출력 루트; 기본값 `../../output/volume_generation` |

`config.json`에서 `object`와 `defect_shape`를 명시한다. 원통 내부는 host 재질, 원통 밖은 background 재질로 채운 뒤 원통 내부의 결함 영역을 defect 재질로 치환한다. 원통 전체가 FOV 안에 들어가야 한다. `object.shape: "box"`이면 전체 FOV를 host 재질로 채운다. RAW 입력이나 임의 피사체 형상은 이 단계의 현재 입력에 포함하지 않는다.

단일 재질 예시는 64×64×64 mm FOV에 길이 64 mm·직경 40 mm의 Z축 원통을 생성한다. 원통 길이가 Z축 FOV와 같아 상하 끝면까지 채운다. SDK의 갠트리 회전축과 원통 길이축이 같아 길이축 회전으로 촬영된다. 아래 설정은 알루미늄 원통과 진공 배경·공동을 만든다. `axis`를 `x` 또는 `y`로 바꾸면 길이 방향을 바꿀 수 있다.

```json
{
  "physical_size_mm": [64, 64, 64],
  "volume_size": [256, 256, 256],
  "object": {
    "shape": "cylinder",
    "axis": "z",
    "length_mm": 64,
    "diameter_mm": 40
  },
  "materials": ["Galactic", "Al"],
  "host_material_index": 1,
  "background_material_index": 0,
  "defect_material_index": 0
}
```

타원체는 결함마다 X·Y·Z 주축 중 하나를 무작위로 가장 긴 축으로 선택하고, 나머지 두 축의 길이 비율을 `[defect_min_axis_ratio,1]`에서 각각 샘플링한다. 세 회전각도 각 범위에서 독립적으로 샘플링한다. 결함 중심을 기준으로 고정 X축 → Y축 → Z축 순서로 회전하며 `R = Rz × Ry × Rx`다. 이 값은 결함 자체의 방향이며 데이터 생성의 볼륨 촬영 각도와 별개다.

| `defect_min_axis_ratio` | 가장 긴 축 / 가장 짧은 축의 상한 |
| --- | --- |
| `0.5` | 2:1 |
| `0.8` | 1.25:1 |
| `1.0` | 세 축이 같아 구와 같은 형상 |

예를 들어 아래 설정은 너무 길쭉하지 않은 타원체를 만들고 세 축으로 무작위 회전한다. 특정 축의 회전을 고정하려면 그 범위의 최소·최대 값을 같게 지정한다.

```json
{
  "defect_shape": "ellipsoid",
  "defect_diameter_mm_range": [1.0, 3.0],
  "defect_min_axis_ratio": 0.5,
  "defect_rotation_deg_ranges": [[0, 360], [0, 360], [0, 360]]
}
```

`sphere`는 세 축 길이를 `diameter_mm`, 회전각을 `[0,0,0]`으로 기록한다. 원통에서는 회전한 결함 전체가 피사체 안에 들어가도록 검사한다. 양 끝면은 결함의 정확한 축별 반경을, 옆면은 회전 타원체의 반경 방향 형상을 포함하는 보수적 외접 원을 사용한다. 원통의 길이 방향으로 길어진 타원체도 두 조건을 만족하면 허용한다. 중심만 확인하거나 원통 밖 부분을 잘라 저장하지 않는다. 이 보수적 검사 때문에 실제로는 들어갈 수 있는 일부 벽 근처 배치도 거부할 수 있다.

결함끼리는 가장 긴 축을 직경으로 하는 외접 구로 간격을 검사하므로 실제 타원체끼리 겹치지 않는 조밀한 배치도 거부할 수 있다. 복셀 중심이 실제 회전 형상 안에 있는 host 복셀만 치환한다. 작은 결함도 적어도 한 복셀을 바꾸도록 재배치하며, 실패하면 요청된 결함 수를 줄이지 않고 오류로 종료한다. 동일 설정·시드를 사용하면 재현할 수 있다.

## 출력 계약

다층 모드의 `volume.json`에는 층별 반경·두께·재질·밀도, 중앙 빈 공간과 `sample_class`가 추가된다. `defects.json`은 `type`, `material_index`로 종류와 재질을 구분하며, 곡면 박리는 `shape: cylindrical_sector`, `interface`, `interface_radius_mm`, `inner_radius_mm`, `outer_radius_mm`, `angle_deg`, `angular_span_deg`, `length_mm`, `arc_length_mm`, `thickness_mm`를 함께 기록한다. `diameter_mm`은 기록된 세 치수의 최댓값이며 박리의 실제 외접 구 직경은 아니다. `dataset.json`·`latest.json`의 각 볼륨에도 `sample_class`를 기록한다.

```text
Data/output/volume_generation/
  latest.json                    # 마지막으로 성공한 전체 볼륨 목록
  logs/
  run_.../
    configuration.json
    dataset.json                 # 실행 상태 및 볼륨 목록
    volume_.../
      volume.raw                 # uint8 재질 인덱스, X가 가장 빠르게 변화
      volume.json                # size/spacing/physical/origin/object/재질 정보
      defects.json               # 구·타원체 형상과 3D 위치 목록
```

`volume.json`은 RAW 크기·dtype·byte order·복셀 간격·FOV 물리 크기·origin·direction·재질 목록, `object`와 host/background/defect 재질 번호를 기록한다. 원통 크기는 `object.length_mm`·`diameter_mm`, 전체 볼륨 크기는 `physical_size_mm`으로 구분한다. 피사체와 배경 설정은 실행 스냅샷에도 보존한다. 볼륨 좌표는 +X/+Y/+Z이며 전체 복셀 중심의 중심이 원점이다. FOV 물리 크기는 `size × spacing`, 첫 복셀 중심의 origin은 축별 `-(size-1) × spacing / 2`다. RAW는 헤더 없이 X → Y → Z 순서로 저장한다.

`defects.json`은 최상위에 `coordinate_system: "volume_centered_mm"`, `rotation_convention: "extrinsic_xyz_RzRyRx"`를 선언하며 각 결함에 `id`, `shape`, `center_mm`, `center_voxel`, `diameter_mm`, `axis_diameters_mm`, `rotation_deg`, `voxel_count`를 기록한다. `axis_diameters_mm`은 회전 전 주축 X·Y·Z의 직경이며 크기순 정렬 목록이 아니다. `diameter_mm`은 가장 긴 주축의 직경이다. `rotation_deg`는 X·Y·Z 각도이며 고정 X → Y → Z 회전을 의미한다.

`center_mm`은 원점 중심의 볼륨 좌표이며 `center_voxel`은 연속 복셀 인덱스, `voxel_count`는 해당 결함 때문에 치환된 복셀 수다. 형상·중심은 명목상 연속 기하이고 실제 RAW는 복셀 중심 포함 여부로 샘플링한 결과다.

`dataset.json`과 `latest.json`의 볼륨 목록은 다음 계약을 사용한다.

```json
{
  "status": "complete",
  "volumes": [
    {
      "id": "volume_0000",
      "volume_path": "run_.../volume_0000/volume.raw",
      "metadata_path": "run_.../volume_0000/volume.json",
      "defects_path": "run_.../volume_0000/defects.json"
    }
  ]
}
```

파일 경로는 **그 경로를 담은 manifest 파일의 폴더** 기준이다. 실행 폴더의 `dataset.json`과 출력 루트의 `latest.json`은 각각 자기 위치에 맞는 상대 경로를 기록한다. 모든 볼륨 생성이 성공한 뒤에만 `latest.json`을 갱신한다. 따라서 실패한 새 실행이 이전 성공 목록을 대체하지 않는다.

## 데이터 생성으로 전달하기

데이터 생성의 기본 Config는 `volumes_manifest: "../../output/volume_generation/latest.json"`을 사용한다. RAW·정보·결함 파일을 입력 폴더로 복사할 필요 없이 볼륨 생성을 먼저 실행하고 데이터 생성을 실행한다. 특정 실행을 촬영하려면 그 실행의 `dataset.json`을 지정한다.

Config를 바꿔도 이미 생성한 결과는 바뀌지 않는다. 새 피사체 크기·재질·결함 형상·축비·회전 조건을 반영하려면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행한다. 기존 결과 폴더는 보존하고 최신 성공 목록을 갱신한다.

데이터 생성의 상세 촬영 입력과 결과는 [데이터 생성 가이드](data_generation.md)에 기록했다. 2D 출력은 3D 결함 중심의 투영과 구·타원체의 정확한 접선 범위, 곡면 박리의 보수적 외접 구 범위다. 픽셀별 결함 segmentation은 별도 계약이다.
