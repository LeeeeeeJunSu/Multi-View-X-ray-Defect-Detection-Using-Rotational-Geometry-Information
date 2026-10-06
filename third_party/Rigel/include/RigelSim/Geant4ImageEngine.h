#pragma once
#include "IXrayImageEngine.h"
#include "g4host/G4KernelRequest.h"

class G4RunManager;
namespace g4sim { class DetectorConstruction; class ActionInitialization; }

// ---------------------------------------------------------------------------
//  Geant4ImageEngine
//
//  기존 XrayImageSimulation::impl 의 Geant4 수송 코드를 그대로 이전한 백엔드.
//  로직 무변경(순수 이동). facade 는 이 엔진의 run() 결과에 spacing/비율 등
//  후처리를 적용한다.
// ---------------------------------------------------------------------------
class Geant4ImageEngine : public IXrayImageEngine
{
public:
	Geant4ImageEngine();
	~Geant4ImageEngine() override;

	void initialize() override;
	void cleanUp() override;
	bool isInitialized() const override;

	XrayImageEngineResult run(size_t numOfPhotons, float ganAngleInDegree) override;
	XrayImageEngineResult run(size_t numOfPhotons, float ganAngleInDegree,
		const std::function<bool()>& isCanceled,
		const std::function<void(size_t, size_t)>& progress) override;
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
	g4host::ImageRequestState m_requestState;
	G4RunManager* m_runManager = nullptr;
	g4sim::DetectorConstruction* m_det = nullptr;
	bool m_initialized = false;
	g4sim::ActionInitialization* m_actionInit = nullptr;
};
