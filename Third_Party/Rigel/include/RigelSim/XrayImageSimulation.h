#pragma once
#include "XraySourceConfig.h"
#include "XrayDetectorConfig.h"
#include "GeometryObject.h"
#include "RigelRad/RgMaterial.h"
#include <functional>



rgPointerDeclaration(XrayImageSimulationResult);
class RIGELSIM_API XrayImageSimulation
{
public:
	using CancelPredicate = std::function<bool()>;
	using ProgressCallback = std::function<void(double)>;

	// 몬테카를로 수송 백엔드 선택. 기본은 Geant4(기존 동작 불변).
	// GGEMS 는 GPU(OpenCL) 엔진이며 현재 미구현 스텁이다(선택 시 초기화에서 예외).
	enum class Engine { Geant4, GGEMS };

public:
	XrayImageSimulation();
	~XrayImageSimulation();
	XrayImageSimulation(const XrayImageSimulation& rhs) = default;
	XrayImageSimulation& operator=(const XrayImageSimulation& rhs) = default;

public:
	// 엔진 선택. initialize() 이전에만 호출해야 한다(초기화 후 호출 시 예외).
	// 기본값 Geant4 → 기존 사용자 코드 동작 불변.
	void setEngine(Engine engine);
	Engine getEngine() const;

public:
	// 난수 시드 설정. 0(기본)이면 현재 시각 기반 시드 사용. initialize() 이전에 호출해야 함.
	// 재현 가능한 실행(회귀 비교)이 필요할 때 0이 아닌 값을 지정한다.
	void setRandomSeed(long seed);
	long getRandomSeed() const;

	void initialize();
	void cleanUp();
	bool isInitialized() const;
	XrayImageSimulationResultPtr run(size_t numOfPhotons, float ganAngleInDegree = 0.0f);
	XrayImageSimulationResultPtr run(size_t numOfPhotons, float ganAngleInDegree,
		const CancelPredicate& isCanceled,
		const ProgressCallback& progress);
	void openInteractiveWindow(size_t numOfPhotons, float ganAngleInDegree = 0.0f);

public:
	XrayDetectorConfig& getDetectorConfig() const;
	XraySourceConfig& getXraySourceConfig() const;
	void setDetectorConfig(const XrayDetectorConfig& config);
	void setXraySourceConfig(const XraySourceConfig& config);

	void setVolumeData(RgImage3bPtr indexVol, std::vector<rg::String> matNames);
	void setVolumeData(const std::vector<GeometryObject::Pointer>& geoObjects);
	void setBeamStopArray(GeometryBeamStopArray::Pointer val);
	void reinitializeGeometry();
	
private:
	struct impl;
	std::unique_ptr<impl> m_impl;
};




class RIGELSIM_API XrayImageSimulationResult : public rg::Object
{
public:
	using Self = XrayImageSimulationResult;
	using Pointer = std::shared_ptr<Self>;
	rgNewMacro(Self);
	rgClassNameMacro(XrayImageSimulationResult);

public:
	virtual ~XrayImageSimulationResult() = default;
	XrayImageSimulationResult(const XrayImageSimulationResult& rhs) = default;
	XrayImageSimulationResult& operator=(const XrayImageSimulationResult& rhs) = default;

public:
	double getElapsedTimeForSimulationSec() const { return m_elapsedTimeForSimul_sec; }
	double getElapsedTimeSec() const { return m_elapsedTimeForSimul_sec; }
	size_t getNumOfPhotons() const { return m_numOfPhotons; }
	RgImage2fPtr getPrimaryImage() const { return m_primaryImage; } // in keV
	RgImage2fPtr getComptonScatteredImage() const { return m_comptonImage; } // in keV
	RgImage2fPtr getRayleighScatteredImage() const { return m_rayleighImage; } // in keV
	RgImage2fPtr getPairProductionImage() const { return m_pairProdImage; } // in keV
	// 물체 내 광전흡수 유래 2차 방출(형광 등), in keV. 산란(Compton/Rayleigh) 영상에는 포함되지 않음.
	RgImage2fPtr getSecondaryEmissionImage() const { return m_secondaryImage; }
	RgImage2fPtr getEnergyIntegrationImage() const;


public:
	void saveImagesToDir(const rg::String& dirName, int idx, size_t targetPhotons = 0, bool accumulate = false, bool sameDir = false);

private:
	XrayImageSimulationResult() = default;

private:
	friend class XrayImageSimulation;
	RIGELSIM_API friend std::ostream& operator<<(std::ostream& os, const XrayImageSimulationResult& res);

	double m_elapsedTimeForSimul_sec = 0.0;
	double m_elapsedTimeTotal_sec = 0.0;
	size_t m_numOfPhotons = 0;
	RgImage2fPtr m_primaryImage;
	RgImage2fPtr m_comptonImage;
	RgImage2fPtr m_rayleighImage;
	RgImage2fPtr m_pairProdImage;
	RgImage2fPtr m_secondaryImage;
	double m_primaryRatio = 0.0;
	double m_comptonRatio = 0.0;
	double m_rayleighRatio = 0.0;
	double m_pairProdRatio = 0.0;
	double m_secondaryRatio = 0.0;
};

RIGELSIM_API std::ostream& operator<< (std::ostream& os, const XrayImageSimulationResult& res);

