# 볼륨·3D 결함 위치 생성

`volume_generation.exe`는 피사체 형상·재질, 결함 생성 규칙, 물리 크기와 복셀 수를 받아 재질 번호 RAW와 3D 결함 주석을 만든다. 현재 Config는 반지름 125 mm·Z 길이 118 mm의 다층 원통, 138×138×59 복셀이다. 물리 크기는 275×275×118 mm이며 간격은 XY `275/138 ≈ 1.992754 mm`, Z `2 mm`다. 한 번 실행하면 정상 50개·결함 50개, 총 100개 볼륨을 생성한다. 결함 볼륨에는 구형 기공(Void)만 4–7개 생성하고 모두 중앙 Z=0 mm 촬영의 18각도 FOV 안에 완전히 들어가도록 배치한다. 요청 기공 직경은 0.625–5 mm이며, 2 mm 기준 올림 후 실제 직경은 2·4·6 mm다. 생성 수·정상 비율은 Config의 `volume_count`·`normal_sample_ratio`로 조절한다. 요청 수치와 구현 규칙은 [전체 모델 사양](volume_generation_spec.md)에서 함께 관리한다. `data_generation`은 새 볼륨 목록을 읽어 같은 촬영 기하에서 18각도의 RigelSim GGEMS GPU Monte Carlo 촬영과 2D 결함 위치 생성을 수행한다.

```text
VolumeGeneration: 생성 조건 → RAW 볼륨 목록 + 볼륨 정보 + 3D 결함 위치
DataGeneration: 볼륨 목록 + 촬영 조건 → 프로젝션 목록 + 프로젝션 위의 결함 위치
```

## 전체 모델 설정과 실행

기본 Config의 `object.shape`은 `layered_cylinder`다. 케이스 → 단열층 → 라이너 → 충전재를 각각 별도 재질 번호로 만들고 중앙에 유한 길이의 별형 공기 공간을 둔다. 현재 시뮬레이션 재질은 G4_Fe → G4_NEOPRENE → G4_PLEXIGLASS → G4_GLASS_PLATE이며 배경·결함은 G4_AIR다. Steel·Polyurethane·G10을 표준 순철·PMMA·판유리로 근사하며, 밀도는 엔진 값 7.874·1.23·1.19·2.4 g/cm³를 따른다.

| 설정 | 의미 |
| --- | --- |
| `volume_count` | 한 번 실행할 때 생성할 총 볼륨 수; 제공 Config는 100 |
| `normal_sample_ratio` | 요청 정상 비율 `[0,1]`; 정상 개수는 `volume_count × 비율`을 반올림하고 0.5는 올림 |
| `defect_placement.acquisition_config` | 선택적 촬영 Config 경로; 결함 전체의 FOV 포함을 검사. 상대 경로는 볼륨 Config 폴더 기준 |
| `defect_placement.visibility` | `all_views`: 모든 설정 각도에 완전 포함; `any_view`: 최소 한 각도에 완전 포함. 생략 시 `any_view`, 제공 Config는 `all_views` |
| `minimum_feature_mm` | 요청된 최소 표현 목표 메타데이터; 실제 층·결함 치수에는 별도로 복셀 간격 기준 올림 적용 |
| `physical_size_mm`, `volume_size`, `voxel_spacing_mm` | FOV, 복셀 수, 간격; 세 값의 일치 검증 |
| `object.layers` | 바깥부터 `case`, `insulation`, `liner`; 요청 두께와 재질 번호. 생성 시 반경 방향 복셀 간격 기준으로 올림 |
| `object.central_void.shape` | `star` 또는 `cylinder`; 생략한 기존 설정은 `cylinder`로 해석 |
| `object.central_void.diameter_mm`, `length_mm` | 외접 직경·Z 길이; 원형에서는 원통 직경·길이 |
| `object.central_void.point_count` | 별 끝 개수, 3–64의 정수; 별형 설정 필수 |
| `object.central_void.inner_diameter_mm` | 골 꼭짓점 원의 직경; 별형에서 `0 < inner_diameter_mm < diameter_mm`, 필수 |
| `object.central_void.rotation_deg` | XY 단면 회전각, degree; 기본 0° |
| `materials`, `material_densities_g_cm3` | 번호별 이름·밀도 |
| `defects` | `void`, `debonding`, `crack`, `inclusion` 중 사용할 종류의 개수·치수 범위·재질 번호. 제공 Config는 `void` 한 규칙이며 종류 중복은 거부 |
| `defects[].interfaces` | Debonding 지정 계면 목록 |
| `defects[].arc_to_length_ratio` | Debonding 원주 호 길이 / 축방향 길이; 기본 1.0 |
| `defects[].in_plane_aspect_ratio` | Crack 두 번째 면내 축 / 길이; 기본 1.0 |
| `allow_boundary_contact`, `allow_defect_overlap` | 현재 구현은 각각 `true`, `false` 지원 |
| `slab_depth` | 저장할 Z 슬라이스 묶음; 기본 16 |

RAW 한 개는 1,123,596 bytes (1.123596 MB), 100개는 112,359,600 bytes (112.3596 MB)다. 정상·결함 순서는 시드로 섞으므로 번호 0–49와 50–99로 클래스를 구분하지 않는다. 현재 결함 샘플은 각각 기공 4–7개를 포함한다. 전체 생성은 슬라이스 스트리밍을 사용한다. `generateVolume()` C++ API는 작은 볼륨이나 충분한 메모리가 있는 경우 사용하는 dense 반환 API다.

원통 전체 깊이에서의 촬영 cone footprint는 `2 × 51.2 × (1000 + 125) / 1194.625 ≈ 96.432 mm`다. Z 길이 118 mm는 여기에 양끝 10 mm와 초점 V 여유 0.5 mm씩을 포함하며 59복셀·2 mm 간격으로 표현한다. 원통과 중앙 공동은 길이가 같아 양 끝이 열려 있다. 계산용 `axial_context_margin_mm`는 25 mm다.

층·결함의 유효 치수는 `max(1, ceil(요청 치수 / 기준 간격)) × 기준 간격`으로 계산한다. 층 두께와 박리의 반경 방향 두께·호 길이는 `max(X 간격, Y 간격)`, 박리의 Z 길이는 Z 간격, 임의 회전 구·타원체의 주축 치수는 세 축 간격의 최댓값을 기준으로 한다. 현재 XY 간격 기준 층 두께는 다음과 같다.

| 층 | 요청 두께 (mm) | 유효 두께 (mm) |
| --- | --- | --- |
| 케이스 | 1.5 | 약 1.992754 |
| 단열층 | 1 | 약 1.992754 |
| 라이너 | 0.375 | 약 1.992754 |

결함 규칙의 범위는 요청된 연속 샘플링 범위로 보존한다. 각 결함을 샘플링하고 축비를 적용한 뒤 실제 직경·폭·길이·호 길이와 타원체 주축을 올림하므로 유효 축비는 요청 비율과 달라질 수 있다. RAW와 `defects.json`은 같은 유효 형상을 사용한다. 올림한 형상이 지정 영역에 들어가지 않으면 오류로 종료하며, 빈 결함 마스크는 기존 재배치 절차로 최소 한 복셀을 바꾸도록 처리한다.

현재 격자에서 층은 모두 XY 기준 한 간격의 두께로 표현되고 기공 직경은 2·4·6 mm로 양자화된다. 복셀 간격보다 작은 층과 기공의 미세 형상은 재현하지 않는다.

별형의 기본값은 별 끝 6개, 외접 직경 75 mm, 골 직경 37.5 mm, 길이 118 mm다. 외측·내측 꼭짓점을 번갈아 직선으로 연결하고 Z 방향으로 압출한다. 꼭짓점 수와 골 직경은 검사 데이터용 선택값이며 실제 로켓의 설계 치수로 간주하지 않는다. `configuration.json`과 각 `volume.json`의 `object.central_void`에 형상·치수·회전각을 저장한다. 충전재 결함의 배치에서는 결함을 둘러싼 XY 원과 별형 다각형의 교차를 보수적으로 검사한다.

```json
"central_void": {
  "shape": "star",
  "point_count": 6,
  "diameter_mm": 75.0,
  "inner_diameter_mm": 37.5,
  "length_mm": 118.0,
  "rotation_deg": 0.0
}
```

제공 Config의 `volume_count: 100`, `normal_sample_ratio: 0.5`는 정상 50개·결함 50개를 생성한다. 정상 개수가 반올림되어 전체 개수와 같다면 모든 결함 종류의 개수 범위를 `[0,0]`으로 지정할 수 있다. 실제 정상·결함 개수는 `--validate` 출력과 실행 manifest에서 확인한다.

`defect_placement`는 현재 촬영 조건과 결함 배치를 연결하는 선택적 설정이다. 제공 Config는 다음 경로를 사용하며 기존 촬영 manifest는 필요하지 않다.

```json
"defect_placement": {
  "acquisition_config": "../data_generation/config.json",
  "visibility": "all_views"
}
```

결함을 올림한 실제 형상으로 배치하고 그 AABB에 각 축의 반 복셀 여유를 포함해 연속 형상과 영향을 받는 복셀 셀 전체의 FOV 포함 여부를 검사한다. 현재 `all_views` 설정은 기공 4–7개 각각이 모든 18각도의 검출기 입사면 cone 내부에 완전히 들어가도록 한다. Z 중심은 촬영 cone의 보수적인 축방향 범위에서 형상의 반길이와 반 복셀 여유를 뺀 구간에 샘플링한다. 조건을 만족시키지 못하면 결함을 버리거나 개수를 줄이지 않고 오류로 종료한다. 기존 `any_view` 모드는 최소 한 촬영 뷰에서 완전히 포함되면 허용하며, 횡단면 가장자리의 계면 박리처럼 모든 각도에 포함하기 어려운 결함에 사용할 수 있다.

FOV 연동은 Z축 `layered_cylinder`와 중앙 Z=0 mm의 단일 `manual` 촬영을 지원한다. `auto`, 0이 아닌 촬영 Z, 기본 배치와 다른 source/detector pose는 오류로 처리한다. `defect_placement`를 생략하면 기존 배치 규칙을 사용한다.

이 보장은 이상적인 점광원 기하의 FOV 포함을 의미한다. 산란·잡음·감쇠·초점·blur를 포함한 실제 영상의 검출 가능성은 판정하지 않는다. 실행 스냅샷의 `defect_placement`에는 `visibility`, 출처 Config의 절대 경로인 `acquisition_config`, 해석한 `resolved_acquisition`(실제 각도·수동 Z 위치), `resolved_geometry`(SDO·SDD), `resolved_detector`(크기·pitch·두께)를 보관한다. 스냅샷을 다시 읽을 때는 원본 촬영 Config를 읽지 않는다. 촬영 Config를 변경하면 그 조건으로 볼륨을 다시 생성해야 같은 보장을 적용할 수 있다.

```powershell
# 전체 사양 검증: RAW를 생성하지 않음
.\Tools\run-release.ps1 -App VolumeGeneration -ValidateOnly
# 제공 Config로 정상 50개·결함 50개, 총 100개 생성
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
| `defect_diameter_mm_range` | `[최소, 최대]` 요청된 **가장 긴 주축 직경**, mm; 결함마다 균등 샘플링 후 실제 주축 치수를 복셀 간격 기준으로 올림 |
| `defect_shape` | 호환 모드 필수 형상: `sphere` 또는 `ellipsoid` |
| `defect_min_axis_ratio` | 올림 전 타원체의 요청 최소 축비 하한, `(0,1]`; 기본 0.5 |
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

타원체는 결함마다 X·Y·Z 주축 중 하나를 무작위로 가장 긴 축으로 선택하고, 나머지 두 축의 길이 비율을 `[defect_min_axis_ratio,1]`에서 각각 샘플링한다. 세 회전각도 각 범위에서 독립적으로 샘플링한다. 샘플링 후 각 주축 직경을 복셀 간격 기준으로 올림하고 `diameter_mm`은 유효 주축의 최댓값으로 기록한다. 아래 축비 표는 올림 전 요청 형상의 기준이며 실제 축비는 올림에 따라 달라질 수 있다. 결함 중심을 기준으로 고정 X축 → Y축 → Z축 순서로 회전하며 `R = Rz × Ry × Rx`다. 이 값은 결함 자체의 방향이며 데이터 생성의 볼륨 촬영 각도와 별개다.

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

다층 모드의 `volume.json`에는 층별 유효 반경·두께·재질·밀도, 중앙 빈 공간과 `sample_class`가 추가된다. 층의 `thickness_mm`은 올림한 유효 두께이며 `requested_thickness_mm`에 원래 요청 두께를 보존한다. `configuration.json`에도 요청 두께와 유효 두께를 함께 저장하고 결함 규칙의 원래 샘플링 범위·비율을 보존한다. `defects.json`의 치수는 샘플링 후 올림한 실제 GT 형상이다. `type`, `material_index`로 종류와 재질을 구분하며, 곡면 박리는 `shape: cylindrical_sector`, `interface`, `interface_radius_mm`, `inner_radius_mm`, `outer_radius_mm`, `angle_deg`, `angular_span_deg`, `length_mm`, `arc_length_mm`, `thickness_mm`를 함께 기록한다. 박리의 반경 포함 구간은 레이어와 동일한 `inner_radius_mm < r <= outer_radius_mm`이며 `radial_boundary_model`로 기록한다. RAW와 공통 GT 포함 판정에 같은 경계 규칙을 적용해 안쪽의 세 번째 재질을 침범하지 않는다. `diameter_mm`은 기록된 세 치수의 최댓값이며 박리의 실제 외접 구 직경은 아니다. `data_generation`은 저장된 유효 형상과 RAW를 그대로 읽어 촬영·2D 주석에 사용한다. `dataset.json`·`latest.json`의 각 볼륨에도 `sample_class`를 기록한다.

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

데이터 생성의 `volumes_manifest`에는 촬영할 완료 실행의 `dataset.json`을 지정한다. 최신 성공 실행을 자동 선택하려면 `../../output/volume_generation/latest.json`을 지정할 수 있다. RAW·정보·결함 파일을 입력 폴더로 복사할 필요 없이 볼륨 생성을 먼저 실행하고 데이터 생성을 실행한다.

Config를 바꿔도 이미 생성한 결과는 바뀌지 않는다. 새 피사체 크기·재질·결함 형상·축비·회전 조건을 반영하려면 볼륨 생성을 다시 실행한 뒤 데이터 생성을 실행한다. 기존 결과 폴더는 보존하고 최신 성공 목록을 갱신한다.

데이터 생성의 상세 촬영 입력과 결과는 [데이터 생성 가이드](data_generation.md)에 기록했다. 2D 출력은 3D 결함 중심의 투영과 구·타원체의 정확한 접선 범위, 곡면 박리의 보수적 외접 구 범위다. 픽셀별 결함 segmentation은 별도 계약이다.
