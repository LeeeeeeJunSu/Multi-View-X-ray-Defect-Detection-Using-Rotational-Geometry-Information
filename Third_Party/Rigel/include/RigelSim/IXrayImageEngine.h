#pragma once
#include "XraySourceConfig.h"
#include "XrayDetectorConfig.h"
#include "GeometryObject.h"
#include <functional>

// ---------------------------------------------------------------------------
//  IXrayImageEngine
//
//  XrayImageSimulation(공개 facade)의 몬테카를로 수송 백엔드 인터페이스.
//  현재 구현체는 Geant4ImageEngine(CPU, 기존 g4sim 코드) 이며, 향후
//  GgemsImageEngine(GPU) 이 같은 계약을 구현한다.
//
//  facade 는 이 인터페이스로만 엔진을 다루고, 결과 후처리(spacing/비율 계산)는
//  facade 에 남긴다. 따라서 엔진은 "수송 결과 5채널 영상 + 경과시간" 만 돌려준다.
//
//  분류 의미론(g4sim/PixelSD.cpp): photon 의 물체 내 마지막 상호작용 프로세스로
//  채널 결정. None=primary, Compton/Rayleigh/Pair, Photo=secondary(형광).
// ---------------------------------------------------------------------------

// 엔진 수송 결과(원시 영상 + 메타). 비율/spacing 등 후처리는 facade 담당.
struct XrayImageEngineResult
{
	RgImage2fPtr primaryImage;   // in keV
	RgImage2fPtr comptonImage;   // in keV
	RgImage2fPtr rayleighImage;  // in keV
	RgImage2fPtr pairProdImage;  // in keV
	RgImage2fPtr secondaryImage; // in keV (물체 내 광전흡수 유래 2차 방출)
	size_t numOfPhotons = 0;
	double elapsedTimeForSimul_sec = 0.0;
	bool canceled = false;
};


class IXrayImageEngine
{
public:
	virtual ~IXrayImageEngine() = default;

	// --- 수명주기 ---
	virtual void initialize() = 0;
	virtual void cleanUp() = 0;
	virtual bool isInitialized() const = 0;

	// --- 실행 ---
	virtual XrayImageEngineResult run(size_t numOfPhotons, float ganAngleInDegree) = 0;
	// 기본 구현은 blocking backend 호환 경로다. 실행 전/후 취소와 완료 표본만
	// 지원하며, GGEMS 실행 내부의 연속 진행률/즉시 취소는 제공하지 않는다.
	virtual XrayImageEngineResult run(size_t numOfPhotons, float ganAngleInDegree,
		const std::function<bool()>& isCanceled,
		const std::function<void(size_t, size_t)>& progress)
	{
		XrayImageEngineResult result;
		if (isCanceled && isCanceled())
		{
			result.canceled = true;
			return result;
		}
		result = run(numOfPhotons, ganAngleInDegree);
		if (result.canceled || (isCanceled && isCanceled()))
		{
			XrayImageEngineResult canceledResult;
			canceledResult.canceled = true;
			return canceledResult;
		}
		if (progress)
			progress(numOfPhotons, numOfPhotons);
		return result;
	}
	virtual void openInteractiveWindow(size_t numOfPhotons, float ganAngleInDegree) = 0;

	// --- 설정(초기화 전에 호출) ---
	virtual void setRandomSeed(long seed) = 0;
	virtual void setDetectorConfig(const XrayDetectorConfig& config) = 0;
	virtual void setXraySourceConfig(const XraySourceConfig& config) = 0;
	virtual XrayDetectorConfig& getDetectorConfig() = 0;
	virtual XraySourceConfig& getXraySourceConfig() = 0;

	// --- 지오메트리 ---
	virtual void setVolumeData(RgImage3bPtr indexVol, std::vector<rg::String> matNames) = 0;
	virtual void setVolumeData(const std::vector<GeometryObject::Pointer>& geoObjects) = 0;
	virtual void setBeamStopArray(GeometryBeamStopArray::Pointer val) = 0;
	virtual void reinitializeGeometry() = 0;
};
