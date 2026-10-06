#pragma once
#include "GeometryObject.h"

// ---------------------------------------------------------------------------
//  GeometryVoxelizer (P3 2차 / WP2)
//
//  GeometryObject 목록(Box/Cylinder/PatientTable)을 rigel 월드좌표의 물질
//  인덱스 볼륨(RgImage3b)으로 래스터라이즈한다. GGEMS 엔진의 geoObjects 경로가
//  사용하며, 검증 하네스에서도 직접 호출해 Geant4 네이티브 솔리드와의
//  복셀화 오차를 분리 측정한다.
//
//  변환 규약(Geant4GeometryObject.cpp 와 동일):
//   - 회전은 CLHEP rotateX→rotateY→rotateZ 순 누적(좌곱) = R = Rz·Ry·Rx (deg).
//   - G4PVPlacement 의 회전은 passive(모체→자식) 규약이므로 월드점 p 의
//     로컬 좌표는 local = R·(p − T) 이다.
//  솔리드 판정:
//   - Box: |local| <= size/2 (Geant4GeometryObject.cpp:84-124)
//   - Cylinder: 로컬 Z축 원통. r<=rOuter ∧ |z|<=h/2 → 벽물질,
//     r<=rInner 이면 내부물질로 덮어씀 (Geant4GeometryObject.cpp:128-188)
//   - PatientTable: 외/내 타원튜브 차집합 링 ∧ KeepLower 박스 교집합
//     (±1/±2mm 경계 여유 포함 그대로 복제, Geant4GeometryObject.cpp:190-250)
//  물질 인덱스: 0 = "G4_AIR"(배경), 이후 등장 순서대로 부여.
//  뒤에 오는 객체가 앞의 객체를 덮어쓴다(리스트 순서 = 배치 순서).
// ---------------------------------------------------------------------------

// objs 를 rigel 월드좌표 그리드로 래스터라이즈. outMatNames[0]="G4_AIR"(배경).
// spacing = voxel_mm(등방), 그리드 중심(rigel mm)은 outCenter(tight bbox 중심)로 반환.
// forceOriginCenter=true 면 그리드를 원점 중심 대칭으로 확장해 outCenter=(0,0,0) —
// 팬텀을 원점 중심으로 배치하는 레거시 indexVol 경로와의 직접 비교용.
RIGELSIM_API RgImage3bPtr rasterizeGeometryObjects(
	const std::vector<GeometryObject::Pointer>& objs,
	double voxel_mm, std::vector<rg::String>& outMatNames, rg::double3& outCenter,
	bool forceOriginCenter = false);


// ---------------------------------------------------------------------------
//  STL 메시 → 복셀 볼륨
//
//  STL 삼각형 수프를 point-in-mesh 판정으로 복셀 인덱스 볼륨(RgImage3b)으로
//  래스터라이즈한다. 산출물은 setVolumeData(RgImage3b, matNames) 복셀 경로로
//  흘러 양 엔진(Geant4 G4PhantomParameterisation / GGEMS 복셀 팬텀)이 소비한다.
//  파싱↔복셀화 분리: loadStl* 로 StlMesh 를 얻고, rasterizeStlToVolume 이 조립.
//  (후속 GeometryMesh leaf 가 StlMesh + G4TessellatedSolid 로 재사용 예정.)
// ---------------------------------------------------------------------------

// STL 삼각형(로컬 좌표, mm 가정). normal 은 신뢰 불가라 저장하지 않는다
// (point-in-mesh parity 는 winding 무관).
struct RIGELSIM_API StlTriangle
{
	rg::double3 v[3];
};

struct RIGELSIM_API StlMesh
{
	std::vector<StlTriangle> triangles;
	rg::double3 bbMin = rg::double3(0, 0, 0); // STL 로컬 AABB (파싱 1패스 누적)
	rg::double3 bbMax = rg::double3(0, 0, 0);
	bool watertight = true;                   // 모서리 공유 카운트 검사 결과(경고용)
	size_t triangleCount() const { return triangles.size(); }
};

// STL 파싱. binary/ASCII 자동 판별(파일크기 == 84+50N 이면 binary).
RIGELSIM_API StlMesh loadStl(const rg::String& path);
RIGELSIM_API StlMesh loadStlFromBuffer(const unsigned char* data, size_t nbytes);

// STL 을 복셀 인덱스 볼륨으로 래스터화. outMatNames = {"G4_AIR", materialName}.
// 배치: 정점 → scale(등방) → passive 회전(R=Rz·Ry·Rx) → translation → rigel 월드 mm.
// forceOriginCenter=true(기본): 원점대칭 그리드 — 복셀 경로가 볼륨 중심을 isocenter 에
// 배치하고 outCenter 를 무시하므로, translation 은 이 모드에서만 콘텐츠 오프셋으로 보존된다.
RIGELSIM_API RgImage3bPtr rasterizeStlToVolume(
	const rg::String& stlPath,
	double voxel_mm,
	const rg::String& materialName,
	std::vector<rg::String>& outMatNames,
	rg::double3& outCenter,
	double scale = 1.0,
	const RgVec3f& translation_mm = rgVec3f(0.f, 0.f, 0.f),
	const RgVec3f& rotation_deg = rgVec3f(0.f, 0.f, 0.f),
	bool forceOriginCenter = true);
