#pragma once
#include "XrayImageSimulation.h"
#include "RigelRad/RgXraySpectrum.h"

// 산란 커널 측정에 필요한 영상 수송 및 판재 스택 설정.
// acquisition당 광자 수는 XraySpectrumSimulation과 동일하게 run() 인자로 받는다.
class RIGELSIM_API XrayScatterConfig
{
public:
	XrayImageSimulation::Engine engine = XrayImageSimulation::Engine::Geant4;
	long randomSeed = 0;

	rg::rad::XraySpectrumPtr spectrum;
	std::vector<rg::rad::XrayFilterMaterialInfo> acquisitionFilters;

	double sod_mm = 600.0;
	double sdd_mm = 900.0;

	RgSize2u detectorSize = rgSize2u(300, 300);
	rg::double2 detectorPitch_mm = rg::double2(2.24, 2.24);
	rg::String detectorMaterial = L"Galactic";
	double detectorThickness_mm = 1.0;

	rg::String sheetMaterial = L"PLEXIGLASS";
	RgSize2f sheetSize_mm = rgSize2f(800.0f, 800.0f);
	double sheetThickness_mm = 25.0;
	size_t numberOfSheets = 10;

	size_t numOfPhotonsPerBatch = 1000000;
};
