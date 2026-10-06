///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCanny.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelCore/RgMaskImage.h"


namespace rg
{
	/// @ingroup IPClass
	/// @brief	<a href="https://en.wikipedia.org/wiki/Canny_edge_detector">Canny edge detection - Wikipedia</a>@n
	/// 		Canny edge detection is a technique to extract useful structural information from different vision objects and dramatically reduce the amount of data to be processed. It has been widely applied in various computer vision systems
	/// 		Among the edge detection methods developed so far, Canny edge detection algorithm is one of the most strictly defined methods that provides good and reliable detection.
	/// 		The process of Canny edge detection algorithm can be broken down to five different steps:
	///
	///				1. Apply Gaussian filter to smooth the image in order to remove the noise
	///				2. Find the intensity gradients of the image
	///				3. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection (low threshold)
	///				4. Apply double threshold to determine potential edges (high threshold)
	///				5. Track edge by hysteresis : Finalize the detection of edges by suppressing all the other edges that are weak and not connected to strong edges.  
	/// 		
	/// 		
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageCanny
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates scratch buffer
		/// 		If repetitive processing is required, processing performance can be improved by initially creating a scratch buffer and 
		/// 		passing this buffer to all subsequent processing.
		///
		/// @param input	the input image to use for canny edge detection.
		///
		/// @return	The new scratch buffer.

		static ScratchBufferN<float, 2, 3> createScratchBuffer(Image<T, 2>* input);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes canny edge detection by the standard procedures listed above
		///
		/// @param  input			the input.
		/// @param  sigma			The sigma for Gaussian smoothing.
		/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
		/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
		/// @param  output			the output.
		/// @param  buffer			(Optional) The scratch buffer.Passing a pre-created scratch buffer can improve performance

		static void execute(Image<T, 2>* input, float sigma, float highThrshold, float lowThreshold, int suppressionRadius, Image<T, 2>* output, ScratchBufferN<float, 2, 3>* buffer = nullptr, MaskImage<2>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Canny is performed using the Gradient Vector Image delivered from the outside.
		/// 		You can use this version of the function when you have an image buffer that computes the gradient externally instead of the standard gradient calculation performed internally.
		///
		/// @param	dx				The dx. Gradient X image
		/// @param	dy				The dy. Gradient Y image
		/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
		/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
		/// @param   output			the output.

		static void execute(Image<float, 2>* dx, Image<float, 2>* dy, float highThrshold, float lowThreshold, int suppressionRadius, Image<T, 2>* output, MaskImage<2>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Canny is performed using the Gradient Vector Image delivered from the outside.
		/// 		You can use this version of the function when you have an image buffer that computes the gradient externally instead of the standard gradient calculation performed internally.
		///
		/// @param	dx				The dx. Gradient X image
		/// @param	dy				The dy. Gradient Y image
		/// @param  mag				The gradient magnitude.
		/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
		/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
		/// @param   output			the output.

		static void execute(Image<float, 2>* dx, Image<float, 2>* dy, Image<float, 2>* mag, float highThrshold, float lowThreshold, int suppressionRadius, Image<T, 2>* output, MaskImage<2>* mask = nullptr);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes canny edge detection by the standard procedures listed above
///
/// @param  input			the input.
/// @param  sigma			The sigma for Gaussian smoothing.
/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
/// @param  output			the output.
/// @param  buffer			(Optional) The scratch buffer.Passing a pre-created scratch buffer can improve performance
/// 						
template <typename T>
void rgImageCanny(rg::Image<T, 2>* input, float sigma, float highThrshold, float lowThreshold, int suppressionRadius, rg::Image<T, 2>* output, rg::ScratchBufferN<float, 2, 3>* buffer = nullptr, rg::MaskImage<2>* mask = nullptr)
{
	rg::ImageCanny<T>::execute(input, sigma, highThrshold, lowThreshold, suppressionRadius, output, buffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes canny edge detection by the standard procedures listed above
///
/// @param  input			the input.
/// @param  sigma			The sigma for Gaussian smoothing.
/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
/// @param  buffer			(Optional) The scratch buffer.Passing a pre-created scratch buffer can improve performance
/// 						
template <typename T>
typename rg::Image<T, 2>::Pointer rgImageCanny(rg::Image<T, 2>* input, float sigma, float highThrshold, float lowThreshold, int suppressionRadius, rg::ScratchBufferN<float, 2, 3>* buffer = nullptr, rg::MaskImage<2>* mask = nullptr)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageCanny(input, sigma, highThrshold, lowThreshold, suppressionRadius, output.get(), buffer, mask);
	return output;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Canny is performed using the Gradient Vector Image delivered from the outside.
/// 		You can use this version of the function when you have an image buffer that computes the gradient externally instead of the standard gradient calculation performed internally.
///
/// @param	dx				The dx. Gradient X image
/// @param	dy				The dy. Gradient Y image
/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
/// @param   output			the output.
template <typename T>
void rgImageCanny(rg::Image<float, 2>* dx, rg::Image<float, 2>* dy, float highThrshold, float lowThreshold, int suppressionRadius, rg::Image<T, 2>* output, rg::MaskImage<2>* mask = nullptr)
{
	rg::ImageCanny<T>::execute(dx, dy, highThrshold, lowThreshold, suppressionRadius, output, mask);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Canny is performed using the Gradient Vector Image delivered from the outside.
/// 		You can use this version of the function when you have an image buffer that computes the gradient externally instead of the standard gradient calculation performed internally.
///
/// @param	dx				The dx. Gradient X image
/// @param	dy				The dy. Gradient Y image
/// @param  mag				The gradient magnitude.
/// @param  highThrshold	The high threshold. Apply high threshold to determine potential edges
/// @param  lowThreshold	The low threshold. Apply gradient magnitude thresholding or lower bound cut - off suppression to get rid of spurious response to edge detection
/// @param   output			the output.
template <typename T>
void rgImageCanny(rg::Image<float, 2>* dx, rg::Image<float, 2>* dy, rg::Image<float, 2>* mag, float highThrshold, float lowThreshold, int suppressionRadius, rg::Image<T, 2>* output, rg::MaskImage<2>* mask = nullptr)
{
	rg::ImageCanny<T>::execute(dx, dy, mag, highThrshold, lowThreshold, suppressionRadius, output, mask);
}











