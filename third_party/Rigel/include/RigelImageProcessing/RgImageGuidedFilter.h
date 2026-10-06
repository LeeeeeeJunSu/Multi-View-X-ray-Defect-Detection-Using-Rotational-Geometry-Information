///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGuidedFilter.h

#pragma once


namespace rg
{
	/// @ingroup IPClass
	/// @brief	Self-guided edge-preserving smoothing filter.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGuidedFilter
	{
	public:
		static void execute(Image<T, Dim>* inputImage, uint radius, float epsilon, float strength, Image<T, Dim>* outputImage);
	};
}


template <typename T, uint Dim>
void rgImageGuidedFilter(rg::Image<T, Dim>* inputImage, uint radius, float epsilon, float strength, rg::Image<T, Dim>* outputImage)
{
	rg::ImageGuidedFilter<T, Dim>::execute(inputImage, radius, epsilon, strength, outputImage);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageGuidedFilter(rg::Image<T, Dim>* inputImage, uint radius, float epsilon, float strength = 1.0f)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageGuidedFilter<T, Dim>::execute(inputImage, radius, epsilon, strength, output.get());
	return output;
}
