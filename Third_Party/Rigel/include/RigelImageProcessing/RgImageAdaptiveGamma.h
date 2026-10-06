///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageAdaptiveGamma.h

#pragma once
#include "RgImageStatistics.h"


namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageAdaptiveGamma
	{
	public:
		// contrast_enhance : 0.0f ~ 1.0f 
		static void execute(rg::Image<T, Dim>* input, float inputMin, float inputMax, float contrast_enhance, rg::Image<T, Dim>* output);
	};
}



template <typename T, uint Dim>
void rgImageAdaptiveGamma(rg::Image<T, Dim>* input, float inputMin, float inputMax, float contrast_enhance, rg::Image<T, Dim>* output)
{
	rg::ImageAdaptiveGamma<T, Dim>::execute(input, inputMin, inputMax, contrast_enhance, output);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageAdaptiveGamma(rg::Image<T, Dim>* input, float inputMin, float inputMax, float contrast_enhance)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageAdaptiveGamma<T, Dim>::execute(input, inputMin, inputMax, contrast_enhance, output.get());
	return output;
}



template <typename T, uint Dim>
void rgImageAdaptiveGamma(rg::Image<T, Dim>* input, float contrast_enhance, rg::Image<T, Dim>* output)
{
	T min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	rg::ImageAdaptiveGamma<T, Dim>::execute(input, (float)min_val, (float)max_val, contrast_enhance, output);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageAdaptiveGamma(rg::Image<T, Dim>* input, float contrast_enhance)
{
	T min_val, max_val;
	rgReduceMinMax(input, &min_val, &max_val);
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageAdaptiveGamma<T, Dim>::execute(input, (float)min_val, (float)max_val, contrast_enhance, output.get());
	return output;
}


