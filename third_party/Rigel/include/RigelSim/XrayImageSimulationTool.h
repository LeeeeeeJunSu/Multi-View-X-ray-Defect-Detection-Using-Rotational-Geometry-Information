#pragma once
#include "XrayImageSimulation.h"
#include "XrayVoxelDataObject.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelRad/RgXraySpectrum.h"
#include <vector>

namespace xrayimagesimulationtool
{
	constexpr const wchar_t* GeometryGroup = L"geometry";
	constexpr const wchar_t* SourceGroup = L"source";
	constexpr const wchar_t* DetectorGroup = L"detector";
	constexpr const wchar_t* SimulationGroup = L"simulation";

	constexpr const wchar_t* SourceObjectDistanceMmParameter = L"sourceObjectDistanceMm";
	constexpr const wchar_t* SourceDetectorDistanceMmParameter = L"sourceDetectorDistanceMm";
	constexpr const wchar_t* GantryAngleDegParameter = L"gantryAngleDeg";
	constexpr const wchar_t* SpectrumFileParameter = L"spectrumFile";
	constexpr const wchar_t* FocalSpotSizeMmParameter = L"focalSpotSizeMm";
	constexpr const wchar_t* WidthPixelsParameter = L"widthPixels";
	constexpr const wchar_t* HeightPixelsParameter = L"heightPixels";
	constexpr const wchar_t* PitchXmmParameter = L"pitchXmm";
	constexpr const wchar_t* PitchYmmParameter = L"pitchYmm";
	constexpr const wchar_t* MaterialParameter = L"material";
	constexpr const wchar_t* ThicknessMmParameter = L"thicknessMm";
	constexpr const wchar_t* BlurModelParameter = L"blurModel";
	constexpr const wchar_t* GaussianSigmaMmParameter = L"gaussianSigmaMm";
	constexpr const wchar_t* NumOfPhotonsMillionParameter = L"numOfPhotonsMillion";
	constexpr const wchar_t* RandomSeedParameter = L"randomSeed";
}

struct RIGELSIM_API XrayImageSimulationToolConfig
{
	double sourceObjectDistanceMm = 600.0;
	double sourceDetectorDistanceMm = 900.0;
	double focalSpotSizeMm = 0.0;
	RgSize2u detectorPixels = rgSize2u(240, 200);
	RgVec2f detectorPitchMm = rgVec2f(2.24f, 2.24f);
	rg::String detectorMaterial = L"Galactic";
	double detectorThicknessMm = 1.0;
	DetectorBlurModel blurModel = DetectorBlurModel::None;
	double gaussianSigmaMm = 0.0;
	std::vector<double> mtfFrequencyLpPerMm;
	std::vector<double> mtfValues;
	double mtfMeasurementPitchMm = 0.0;
	bool mtfIncludesPixelAperture = false;
	size_t numOfPhotons = 1000000;
	float gantryAngleDeg = 0.0f;
	long randomSeed = 0;
};

struct RIGELSIM_API XrayImageSimulationChannels
{
	RgImage2fPtr primary;
	RgImage2fPtr compton;
	RgImage2fPtr rayleigh;
	RgImage2fPtr pairProduction;
	RgImage2fPtr secondaryEmission;
	size_t numOfPhotons = 0;
	double elapsedTimeSec = 0.0;
};

enum class XrayImageSimulationBatchStatus
{
	Succeeded,
	Canceled
};

struct RIGELSIM_API XrayImageSimulationBatchResult
{
	XrayImageSimulationBatchStatus status =
		XrayImageSimulationBatchStatus::Succeeded;
	XrayImageSimulationChannels channels;
};

RIGELSIM_API XrayImageSimulationToolConfig makeXrayImageSimulationToolConfig(
	const rg::ParameterGroup& parameters);
RIGELSIM_API rg::String validateXrayImageSimulationToolConfig(
	const XrayImageSimulationToolConfig& config);
RIGELSIM_API long deriveXrayImageBatchSeed(long baseSeed, size_t batchIndex);

rgPointerDeclaration(XrayImageSimulationTool);
rgPointerDeclaration(XrayImageSimulationToolFactory);

class RIGELSIM_API XrayImageSimulationTool : public rg::PipelineTool
{
public:
	using Self = XrayImageSimulationTool;
	using Pointer = XrayImageSimulationToolPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayImageSimulationTool);

public:
	~XrayImageSimulationTool() override;

	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	rg::PipelineToolPtr copy() const override;
	void copyFrom(const rg::PipelineTool* rhs) override;
	float estimateProgressWeight() const override;

	rgPipelineToolDefaultSerialization(XrayImageSimulationTool);

protected:
	XrayImageSimulationTool();

	// 실제 MC를 기동하지 않고 배치 orchestration을 단위 테스트할 수 있는 seam.
	virtual void prepareSimulation(
		const XrayImageSimulationToolConfig& config,
		rg::rad::XraySpectrumPtr spectrum,
		XrayVoxelDataObjectPtr voxelData);
	virtual XrayImageSimulationBatchResult runSimulationBatch(
		size_t numOfPhotons,
		float gantryAngleDeg,
		long batchSeed,
		const XrayImageSimulation::CancelPredicate& isCanceled,
		const XrayImageSimulation::ProgressCallback& progress);
	virtual void restoreSimulationSeed(long baseSeed);
	virtual void releaseSimulation();
	// 6개 출력의 intensity metadata 생성 이후 commit gate를 검증하는 seam.
	virtual void onOutputsPrepared();

private:
	std::unique_ptr<XrayImageSimulation> m_simulation;
};

class RIGELSIM_API XrayImageSimulationToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = XrayImageSimulationToolFactory;
	using Pointer = XrayImageSimulationToolFactoryPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayImageSimulationToolFactory);

	/// 요구가 OR 조건(AAR 또는 MBIR)이라 rgToolRequiresFeatures 매크로로 표현할 수 없다.
	/// 값은 cpp 에 있다.
	bool isAvailableUnderCurrentLicense() const override;
	rg::String getLicenseRequirementMessage() const override;

public:
	~XrayImageSimulationToolFactory() override;

	rg::String getToolTypeId() const override;
	rg::PipelineToolPtr create() const override;

protected:
	XrayImageSimulationToolFactory();
};

rgRegisterSerializableClass(XrayImageSimulationTool, rg::PipelineTool, 0);
