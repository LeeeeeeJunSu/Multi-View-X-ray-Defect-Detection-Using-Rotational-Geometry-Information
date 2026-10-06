#pragma once
#include "RigelRadEx/RgScatterKernel.h"






class RIGELSIM_API SimUtil
{
public:
	SimUtil(XrayImageSimulation& s) : sim(s) {}
	virtual ~SimUtil() {}

public:
	void setBeamStopArray(GeometryBeamStopArray::Pointer beamStopArray) { m_beamStopArray = beamStopArray; }
	void setNumOfPhotonsPerFrame(size_t n) { m_numOfPhotonsPerFrame = n; }

	XrayImageSimulationResultPtr openFieldImage(int nFrames);
	XrayImageSimulationResultPtr singleShot(RgImage3bPtr indexVol, std::vector<rg::String> matNames);
	XrayImageSimulationResultPtr singleShot(const std::vector<GeometryObject::Pointer>& geoObjects);

	// centerStackAtBegin=true 이면 스택 전체 중심을 begin 에 고정한다(pmmaScatterKernel 과 동일 기하).
	// false(기본)이면 기존처럼 첫 plate 중심을 begin 으로 두고 위로 쌓는다.
	std::vector<XrayImageSimulationResultPtr> pmmaPhantomSeries(int numOfPlate, const RgSize3f& sheetSize, double begin, double gap, bool centerStackAtBegin = false);
	rg::rad::ScatterKernelStackPtr pmmaScatterKernel(int numOfPlate, const rg::String& sheetMaterialName, const RgSize3f& sheetSize, double begin, double gap,
		std::vector<RgImage2fPtr>& primary,
		std::vector<RgImage2fPtr>& cs,
		std::vector<RgImage2fPtr>& rs,
		bool centerStackAtBegin);
	rg::rad::ScatterKernelStackPtr pmmaScatterKernelWithBatch(int numOfPlate, const rg::String& sheetMaterialName, const RgSize3f& sheetSize, double begin, double gap,
		std::vector<RgImage2fPtr>& primary,
		std::vector<RgImage2fPtr>& cs,
		std::vector<RgImage2fPtr>& rs,
		bool centerStackAtBegin,
		size_t numOfBatchPhoton,
		const std::atomic_bool& isStop,
		std::atomic_size_t& currentProgressIndex,
		std::atomic_size_t& totalProgressCount);

	std::vector<RgImage2fPtr> calculateScatterCorrectionFactors(const std::vector<XrayImageSimulationResultPtr>& pmmaSeriesResults, rg::rad::ScatterKernelStackPtr scatterKernels, const RgSize2u& validSize = RgSize2u());


	std::vector<XrayImageSimulationResultPtr> ct(RgImage3bPtr indexVol, std::vector<rg::String> matNames, int numOfProj);
	std::vector<XrayImageSimulationResultPtr> ct(const std::vector<GeometryObject::Pointer>& geoObjects, int numOfProj);



	double getLinearAttenuationAtEnergy_keV(const rg::String& materialName, double energyKeV, rg::rad::LengthUnit lunit) const;



protected:
	XrayImageSimulation& sim;
	size_t m_numOfPhotonsPerFrame = 100000;
	GeometryBeamStopArray::Pointer m_beamStopArray;
};


enum PaddingMode
{
	Padding_Zero,
	Padding_Border,
	Padding_Mirror,
};


class RIGELSIM_API ConvUtil
{
public:
	static RgImage2fPtr convolveWithScatterKernel(RgImage2fPtr input, rg::rad::ScatterKernelPtr scatterKernel);

	static void applyPadding(RgImage2fPtr input, RgImage2fPtr output, PaddingMode mode, bool centerAlign);

	static RgImage2fPtr applyPadding(RgImage2fPtr input, RgSize2u outputSize, PaddingMode mode, bool centerAlign);

	static void applyFreqFilter(RgImage2fPtr input, RgImage2cPtr freqFilter, RgImage2fPtr output, PaddingMode paddingMode);

	static void spatialConvolveKernel(RgImage2fPtr proj, RgImage2fPtr spatialFilter, RgImage2fPtr output);
};