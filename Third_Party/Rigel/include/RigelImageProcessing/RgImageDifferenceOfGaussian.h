///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageDifferenceOfGaussian.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelCore/RgMaskImage.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	<a href="https://en.wikipedia.org/wiki/Difference_of_Gaussians">Difference of Gaussian - Wikipedia</a>
	/// 		
	/// @details difference of Gaussians (DoG) is a feature enhancement algorithm that involves the subtraction of one Gaussian blurred version of an original image from another, less blurred version of the original.
	/// 		 he blurred images are obtained by convolving the original grayscale images with Gaussian kernels having differing width (standard deviations). Blurring an image using a Gaussian kernel suppresses only high-frequency spatial information. Subtracting one image from the other preserves spatial information that lies between the range of frequencies that are preserved in the two blurred images.
	/// 		 Thus, the DoG is a spatial band-pass filter that attenuates frequencies in the original grayscale image that are far from the band center
	/// 		 
	/// @tparam	T  	Generic type parameter for image format.
	/// @tparam	Dim	Dimension of Image.(1, 2 or 3)

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageDifferenceOfGaussian
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Difference of gaussian
		///
		/// @param		input 	The input.
		/// @param		sigma1	The first sigma.
		/// @param		sigma2	The second sigma.
		/// @param		output	The output image.
		/// @param		buffer	The scratch buffer to improve performance.

		static void execute(Image<T, Dim>* input, float sigma1, float sigma2, Image<float, Dim>* output, ScratchBufferN<float, Dim, 2>* buffer, rg::MaskImage<Dim>* mask = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image difference of gaussian
///
/// @tparam		T  	Generic type parameter for image format.
/// @tparam		Dim	Dimension of Image.(1, 2 or 3)
/// 			
/// @param		input 	The input.
/// @param		sigma1	The first sigma.
/// @param		sigma2	The second sigma.
/// @param		output	The output image.
/// @param		buffer	The scratch buffer to improve performance.

template <typename T, uint Dim>
void rgImageDifferenceOfGaussian(rg::Image<T, Dim>* input, float sigma1, float sigma2, rg::Image<float, Dim>* output, rg::ScratchBufferN<float, Dim, 2>* buffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageDifferenceOfGaussian<T, Dim>::execute(input, sigma1, sigma2, output, buffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image difference of gaussian
///
/// @tparam		T  	Generic type parameter for image format.
/// @tparam		Dim	Dimension of Image.(1, 2 or 3)
/// 				
/// @param		input 	The input.
/// @param		sigma1	The first sigma.
/// @param		sigma2	The second sigma.
/// @param		buffer	The scratch buffer to improve performance.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageDifferenceOfGaussian(rg::Image<T, Dim>* input, float sigma1, float sigma2, rg::ScratchBufferN<float, Dim, 2>* buffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageDifferenceOfGaussian<T, Dim>::execute(input, sigma1, sigma2, output.get(), buffer, mask);
	return output;
}
