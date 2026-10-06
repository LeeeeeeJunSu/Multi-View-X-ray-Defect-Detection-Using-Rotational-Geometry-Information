#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelImageProcessing/RgImageStatistics.h"




namespace rg
{
	rgPointerDeclaration(NADEInternalBuffer);

	//struct NADEParam
	//{
	//	float detail_contrast;
	//	float detail_sharpness;
	//	float suppress_low_freq;
	//	float NoiseThreshold;
	//	float NoiseDecreasingDelta;
	//	float NoiseMinLevel;
	//	float HaloReductionFactor;
	//	float base_contrast;
	//	int numLayer;
	//};


	class RIGELIMAGEPROCESSING_API ImageNADE
	{
	public:
		static NADEInternalBufferPtr createScratchBuffer(RgImage2f* input);

		static bool valid(RgImage2f* input, NADEInternalBufferPtr scratch);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			float detail_contrast,
			float detail_sharpness,
			float suppress_low_freq,
			float NoiseThreshold,
			float NoiseDecreasingDelta,
			float NoiseMinLevel,
			float HaloReductionFactor,
			float base_contrast,
			int numLayer,
			bool attenuation_domain,
			RgImage2f* output, 
			NADEInternalBuffer* scratchBuffer = nullptr);
	};
}


inline void rgImageNADE(
	RgImage2f* input,
	float detail_contrast,
	float detail_sharpness,
	float suppress_low_freq,

	float NoiseThreshold,
	float NoiseDecreasingDelta,
	float NoiseMinLevel,
	float HaloReductionFactor,

	float base_contrast,
	int numLayer,
	bool attenuation_domain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	float min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageNADE::execute(input, min_val, max_val, detail_contrast, detail_sharpness, suppress_low_freq, NoiseThreshold, NoiseDecreasingDelta, NoiseMinLevel, HaloReductionFactor, base_contrast, numLayer, attenuation_domain, output, scratchBuffer);
}


inline void rgImageNADE(RgImage2f* input,
	float inputMin,
	float inputMax,
	float detail_contrast,
	float detail_sharpness,
	float suppress_low_freq,

	float NoiseThreshold,
	float NoiseDecreasingDelta,
	float NoiseMinLevel,
	float HaloReductionFactor,

	float base_contrast,
	int numLayer,
	bool attenuation_domain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	rg::ImageNADE::execute(input, inputMin, inputMax, detail_contrast, detail_sharpness, suppress_low_freq, NoiseThreshold, NoiseDecreasingDelta, NoiseMinLevel, HaloReductionFactor, base_contrast, numLayer, attenuation_domain, output, scratchBuffer);
}



