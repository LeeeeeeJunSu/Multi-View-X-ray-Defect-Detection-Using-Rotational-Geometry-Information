#pragma once
#include "IXrayImageEngine.h"
#include <memory>

// ---------------------------------------------------------------------------
//  GgemsImageEngine (P3: 실구현)
//
//  GGEMS(GPU Monte Carlo, OpenCL) 백엔드. libggems.dll 을 delay-load 로 링크하고
//  (ggems.props), GGEMS C API 를 재선언(GgemsProbe 패턴)해 호출한다. GGEMS 헤더는
//  <CL/opencl.hpp> 등 무거운 OpenCL 헤더와 min/max 매크로 충돌을 유발하므로
//  직접 include 하지 않는다.
//
//  범위(P3 2차):
//   - 표준 축상 지오메트리(RigelSim 표준 씬: 소스-팬텀(원점)-검출기 일직선)만
//     정확히 매핑한다. 임의 방향(normal/up) 검출기는 명확한 예외로 막는다.
//   - 팬텀 3경로:
//     (1) setVolumeData(indexVol, matNames): RgImage3b 인덱스 볼륨(원점 중심).
//     (2) setVolumeData(geoObjects): GeometryVoxelizer 로 래스터라이즈
//         (기본 1mm, env RIGELSIM_GGEMS_VOXEL_MM 오버라이드). 그리드는 tight
//         bbox 중심에 배치되고 갠트리 회전 시 isocenter 기준 강체 회전을
//         유지하도록 pos' = R_y(-θ)·pos_ggems 를 적용한다.
//     (3) 팬텀 없음(open field): GGEMS 팬텀 생성을 생략한다(2026-07-07
//         smoke_openfield.py 로 팬텀 0개 + CT navigator 씬 정상 동작 확인).
//   - primary/compton/rayleigh 3채널 채움. pairProd/secondary 는 0 영상
//     (진단 대역 물리적 0 + GGEMS 형광 미생성 — 확인된 사실).
//
//  수명주기: GGEMS 는 싱글톤 구조이고 delete_ggems 가 싱글톤(물질/네비게이터/
//  소스 매니저)을 정리하지 않아, in-process 2번째 세션은 중복 등록으로 조용한
//  오답을 낼 수 있다. 따라서 본 엔진은 프로세스당 1회 run() 만 허용하고
//  2회째 run() 은 명확한 예외를 던진다(1 process = 1 acquisition).
//  env RIGELSIM_GGEMS_ALLOW_MULTIRUN 설정 시에만 가드를 우회한다(비권장).
//  RIGELSIM_HAVE_GGEMS 미정의 빌드에서는 모든 진입점이 예외를 던진다.
// ---------------------------------------------------------------------------
class GgemsImageEngine : public IXrayImageEngine
{
public:
	using IXrayImageEngine::run;
	GgemsImageEngine();
	~GgemsImageEngine() override;

	void initialize() override;
	void cleanUp() override;
	bool isInitialized() const override;

	XrayImageEngineResult run(size_t numOfPhotons, float ganAngleInDegree) override;
	void openInteractiveWindow(size_t numOfPhotons, float ganAngleInDegree) override;

	void setRandomSeed(long seed) override;
	void setDetectorConfig(const XrayDetectorConfig& config) override;
	void setXraySourceConfig(const XraySourceConfig& config) override;
	XrayDetectorConfig& getDetectorConfig() override;
	XraySourceConfig& getXraySourceConfig() override;

	void setVolumeData(RgImage3bPtr indexVol, std::vector<rg::String> matNames) override;
	void setVolumeData(const std::vector<GeometryObject::Pointer>& geoObjects) override;
	void setBeamStopArray(GeometryBeamStopArray::Pointer val) override;
	void reinitializeGeometry() override;

private:
	XrayDetectorConfig m_detectorConfig;
	XraySourceConfig m_xraySourceConfig;
	RgImage3bPtr m_indexVol;
	std::vector<rg::String> m_matNames;
	std::vector<GeometryObject::Pointer> m_geoObjects; // 비어있지 않으면 복셀화 경로
	long m_randomSeed = 0;   // 0이면 time 기반 시드
	bool m_initialized = false;
	// 다중 run 차단 가드 카운터는 엔진 멤버가 아니라 run() 내부의 프로세스 전역
	// static(std::atomic<int>) 이다 — 위험의 스코프가 GGEMS 프로세스 싱글톤이라
	// facade 의 cleanUp()→initialize()(엔진 재생성)나 별도 sim 객체로 카운터가
	// 리셋되면 가드가 조용히 우회되기 때문.

	// 세션 팬텀 상태(writeSessionInputs 가 채움):
	//  m_sessionHasPhantom=false 면 open field(팬텀 생략).
	//  m_phantomCenter_rigel 은 팬텀 그리드 중심(rigel mm; indexVol 경로는 원점).
	bool m_sessionHasPhantom = false;
	rg::double3 m_phantomCenter_rigel = rg::double3(0, 0, 0);

	// 임시 파일(materials.txt, phantom.mhd/.raw, range.txt, spectrum.dat, output basename)
	// 을 담는 세션 폴더. initialize()에서 생성, cleanUp()에서 삭제.
	rg::String m_tempDir;

	// GGEMS 세션을 구성/실행하고 readback 결과로 result 를 채운다.
	XrayImageEngineResult runGgemsSession(size_t numOfPhotons, float ganAngleInDegree);
	// 임시 입력 파일(materials/phantom/range/spectrum)을 생성한다.
	void writeSessionInputs();
};
