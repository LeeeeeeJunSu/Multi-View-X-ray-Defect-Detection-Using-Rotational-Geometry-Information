#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelImageProcessing/RgImageStatistics.h"

namespace rg
{
	rgPointerDeclaration(NADEInternalBuffer);

	enum class NADEExLevel
	{
		None = 0,
		Weak = 1,
		Medium = 2,
		Strong = 3
	};

	struct NADEExParam
	{
		float BackgroundContrast;
		float ContrastEqualization;
		NADEExLevel HighFrequencyBoost;
		NADEExLevel RangeCompression;
		float IntensityAdaptiveDenoising;
		float FlatRegionDenoising;
		float GaussianSigma = 1.0f;
		// 약한 디테일(미세 신호) 억제 강도. 정규화 0~1: 0 = NADE 원본(최대 대비·최대 노이즈),
		// 1 = 최대 억제. execute 에서 물리 크로스오버 c0/M = value*0.05 로 매핑된다.
		float Crossover = 0.2f;
	};

	struct NADEExFullParam
	{
		float ContrastEqualization;
		float HighFrequencyBoost;
		float RangeCompression;
		float NoiseThreshold;
		float NoiseDecreasingDelta;
		float NoiseMinLevel;
		float ActivityThreshold;
		float ActivityDecreasingDelta;
		float ActivityMinLevel;
		float HaloReductionFactor;
		float BackgroundContrast;
		float GaussianSigma = 1.0f;
		int NumLayer;
		// 약한 디테일(미세 신호) 억제 강도. 정규화 0~1: 0 = NADE 원본(최대 대비·최대 노이즈),
		// 1 = 최대 억제. execute 에서 물리 크로스오버 c0/M = value*0.05 로 매핑된다.
		float Crossover = 0.2f;
	};

	class RIGELIMAGEPROCESSING_API ImageNADEEx
	{
	public:
		static NADEInternalBufferPtr createScratchBuffer(RgImage2f* input);

		static bool valid(RgImage2f* input, NADEInternalBufferPtr scratch);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			const NADEExParam& param,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			const NADEExFullParam& param,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			float ContrastEqualization,
			NADEExLevel HighFrequencyBoost,
			NADEExLevel RangeCompression,
			float IntensityAdaptiveDenoising,
			float FlatRegionDenoising,
			float BackgroundContrast,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			float ContrastEqualization,
			NADEExLevel HighFrequencyBoost,
			NADEExLevel RangeCompression,
			float IntensityAdaptiveDenoising,
			float FlatRegionDenoising,
			float BackgroundContrast,
			float GaussianSigma,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr,
			float Crossover = 0.2f);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			float ContrastEqualization,
			float HighFrequencyBoost,
			float RangeCompression,
			float NoiseThreshold,
			float NoiseDecreasingDelta,
			float NoiseMinLevel,
			float ActivityThreshold,
			float ActivityDecreasingDelta,
			float ActivityMinLevel,
			float HaloReductionFactor,
			float BackgroundContrast,
			int NumLayer,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr);

		static void execute(
			RgImage2f* input,
			float inputMin,
			float inputMax,
			float ContrastEqualization,
			float HighFrequencyBoost,
			float RangeCompression,
			float NoiseThreshold,
			float NoiseDecreasingDelta,
			float NoiseMinLevel,
			float ActivityThreshold,
			float ActivityDecreasingDelta,
			float ActivityMinLevel,
			float HaloReductionFactor,
			float BackgroundContrast,
			float GaussianSigma,
			int NumLayer,
			bool AttenuationDomain,
			RgImage2f* output,
			NADEInternalBuffer* scratchBuffer = nullptr,
			float Crossover = 0.2f);
	};
}

inline void rgImageNADEEx(
	RgImage2f* input,
	const rg::NADEExParam& param,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	float min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageNADEEx::execute(
		input,
		min_val,
		max_val,
		param,
		AttenuationDomain,
		output,
		scratchBuffer);
}

inline void rgImageNADEEx(
	RgImage2f* input,
	float inputMin,
	float inputMax,
	const rg::NADEExParam& param,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	rg::ImageNADEEx::execute(
		input,
		inputMin,
		inputMax,
		param,
		AttenuationDomain,
		output,
		scratchBuffer);
}

inline void rgImageNADEEx(
	RgImage2f* input,
	const rg::NADEExFullParam& param,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	float min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageNADEEx::execute(
		input,
		min_val,
		max_val,
		param,
		AttenuationDomain,
		output,
		scratchBuffer);
}

inline void rgImageNADEEx(
	RgImage2f* input,
	float inputMin,
	float inputMax,
	const rg::NADEExFullParam& param,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr)
{
	rg::ImageNADEEx::execute(
		input,
		inputMin,
		inputMax,
		param,
		AttenuationDomain,
		output,
		scratchBuffer);
}

inline void rgImageNADEEx(
	RgImage2f* input,
	float ContrastEqualization,
	rg::NADEExLevel HighFrequencyBoost,
	rg::NADEExLevel RangeCompression,
	float IntensityAdaptiveDenoising,
	float FlatRegionDenoising,
	float BackgroundContrast,
	float GaussianSigma,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr,
	float Crossover = 0.2f)
{
	float min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageNADEEx::execute(
		input,
		min_val,
		max_val,
		ContrastEqualization,
		HighFrequencyBoost,
		RangeCompression,
		IntensityAdaptiveDenoising,
		FlatRegionDenoising,
		BackgroundContrast,
		GaussianSigma,
		AttenuationDomain,
		output,
		scratchBuffer,
		Crossover);
}

inline void rgImageNADEEx(
	RgImage2f* input,
	float inputMin,
	float inputMax,
	float ContrastEqualization,
	rg::NADEExLevel HighFrequencyBoost,
	rg::NADEExLevel RangeCompression,
	float IntensityAdaptiveDenoising,
	float FlatRegionDenoising,
	float BackgroundContrast,
	float GaussianSigma,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr,
	float Crossover = 0.2f)
{
	rg::ImageNADEEx::execute(
		input,
		inputMin,
		inputMax,
		ContrastEqualization,
		HighFrequencyBoost,
		RangeCompression,
		IntensityAdaptiveDenoising,
		FlatRegionDenoising,
		BackgroundContrast,
		GaussianSigma,
		AttenuationDomain,
		output,
		scratchBuffer,
		Crossover);
}

inline void rgImageNADEExFull(
	RgImage2f* input,
	float ContrastEqualization,
	float HighFrequencyBoost,
	float RangeCompression,
	float NoiseThreshold,
	float NoiseDecreasingDelta,
	float NoiseMinLevel,
	float ActivityThreshold,
	float ActivityDecreasingDelta,
	float ActivityMinLevel,
	float HaloReductionFactor,
	float BackgroundContrast,
	float GaussianSigma,
	int NumLayer,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr,
	float Crossover = 0.2f)
{
	float min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageNADEEx::execute(
		input,
		min_val,
		max_val,
		ContrastEqualization,
		HighFrequencyBoost,
		RangeCompression,
		NoiseThreshold,
		NoiseDecreasingDelta,
		NoiseMinLevel,
		ActivityThreshold,
		ActivityDecreasingDelta,
		ActivityMinLevel,
		HaloReductionFactor,
		BackgroundContrast,
		GaussianSigma,
		NumLayer,
		AttenuationDomain,
		output,
		scratchBuffer,
		Crossover);
}

inline void rgImageNADEExFull(
	RgImage2f* input,
	float inputMin,
	float inputMax,
	float ContrastEqualization,
	float HighFrequencyBoost,
	float RangeCompression,
	float NoiseThreshold,
	float NoiseDecreasingDelta,
	float NoiseMinLevel,
	float ActivityThreshold,
	float ActivityDecreasingDelta,
	float ActivityMinLevel,
	float HaloReductionFactor,
	float BackgroundContrast,
	float GaussianSigma,
	int NumLayer,
	bool AttenuationDomain,
	RgImage2f* output,
	rg::NADEInternalBuffer* scratchBuffer = nullptr,
	float Crossover = 0.2f)
{
	rg::ImageNADEEx::execute(
		input,
		inputMin,
		inputMax,
		ContrastEqualization,
		HighFrequencyBoost,
		RangeCompression,
		NoiseThreshold,
		NoiseDecreasingDelta,
		NoiseMinLevel,
		ActivityThreshold,
		ActivityDecreasingDelta,
		ActivityMinLevel,
		HaloReductionFactor,
		BackgroundContrast,
		GaussianSigma,
		NumLayer,
		AttenuationDomain,
		output,
		scratchBuffer,
		Crossover);
}
