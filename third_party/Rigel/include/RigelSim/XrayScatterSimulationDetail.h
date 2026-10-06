#pragma once
#include "XrayScatterConfig.h"
#include "GeometryObject.h"
#include "RigelRadEx/RgScatterKernel.h"
#include <functional>

namespace xrayscatterdetail
{
	struct AcquisitionChannels
	{
		RgImage2fPtr primary;
		RgImage2fPtr compton;
		RgImage2fPtr rayleigh;
		RgImage2fPtr pairProduction;
		RgImage2fPtr secondaryEmission;
		size_t numOfPhotons = 0;
		double elapsedTimeSec = 0.0;
	};

	struct LayerImages
	{
		RgImage2fPtr primary;
		RgImage2fPtr compton;
		RgImage2fPtr rayleigh;
	};

	struct WorkflowCallbacks
	{
		double stackCenter_mm = 0.0;
		double plateGap_mm = 0.0;
		bool centerStack = true;
		std::function<void(const std::vector<GeometryObject::Pointer>&)> configureGeometry;
		std::function<AcquisitionChannels(size_t, size_t, size_t, long)> acquire;
		std::function<double(const rg::String&, double)> attenuationPerMm;
		std::function<bool()> isCanceled;
		std::function<void(size_t, size_t)> reportProgress;
		std::function<void(size_t, const LayerImages&)> layerCompleted;
	};

	struct WorkflowResult
	{
		rg::rad::ScatterKernelStackPtr scatterKernels;
		size_t totalTransportedPhotons = 0;
		double simulationElapsedTimeSec = 0.0;
	};

	RIGELSIM_API long deriveScatterSeed(long baseSeed, size_t acquisitionIndex, size_t batchIndex);
	RIGELSIM_API rg::String validateScatterConfig(const XrayScatterConfig& config, size_t numOfPhotons,
		bool requireFittedKernels);
	RIGELSIM_API bool runScatterKernelWorkflow(const XrayScatterConfig& config, size_t numOfPhotons,
		const WorkflowCallbacks& callbacks, WorkflowResult& result);
}
