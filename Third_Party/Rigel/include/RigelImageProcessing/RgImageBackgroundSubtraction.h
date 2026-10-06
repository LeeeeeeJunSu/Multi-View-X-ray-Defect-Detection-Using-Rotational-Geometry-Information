///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBackgroundSubtraction.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	/// @ingroup IPEnum
	/// @brief	An enumeration for ImageBackgroundSubtraction Method.
	enum BackgroundSubtractionMethod {
		RollingBall,	///< Rolling ball background subtraction method
		Morphological	///< Morphological background subtraction method
	};


	/// @ingroup IPClass
	/// @brief	A ImageBackgroundSubtraction api.
	/// 		If the background of the image is not uniform due to lighting or X-ray conditions, the method for removing the background is removed.
	/// 		
	/// @sa @ref ip_Misc_BackgroundSubtraction "Background Subtraction"
	/// 		
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageBackgroundSubtraction
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	input		   	The input.
		/// @param 		   	method		   	The flatten algorithm. Rolling Ball and Morphological methods are supported.
		/// @param 		   	radius		   	The rolling ball radius in pixel unit.
		/// @param 		   	lightBackground	True if background is light.
		/// @param        	output		   	The output.
		/// @param        	scratchBuffer  	(Optional) If non-null, buffer for scratch data.

		static void execute(Image<T, 1>* input, BackgroundSubtractionMethod method, int radius, bool lightBackground, Image<T, 1>* output, ScratchBufferN<float, 1, 2>* scratchBuffer = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	input		   	The input.
		/// @param 		   	method		   	The flatten algorithm. Rolling Ball and Morphological methods are supported.
		/// @param 		   	radius		   	The rolling ball radius in pixel unit.
		/// @param 		   	lightBackground	True if background is light.
		/// @param        	output		   	The output.
		/// @param        	scratchBuffer  	(Optional) If non-null, buffer for scratch data.

		static void execute(Image<T, 2>* input, BackgroundSubtractionMethod method, int radius, bool lightBackground, Image<T, 2>* output, ScratchBufferN<float, 2, 2>* scratchBuffer = nullptr);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image background subtraction
/// 		If the background of the image is not uniform due to lighting or X-ray conditions, the method for removing the background is removed.
///
/// @param        	image		   	The image.
/// @param 		   	method		   	The flatten algorithm. Rolling Ball and Morphological methods are supported.
/// @param 		   	radius		   	The rolling ball radius in pixel unit.
/// @param 		   	lightBackground	True if background is light.
/// @param        	scratchBuffer  	(Optional) If non-null, buffer for scratch data.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer
/// 		
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageBackgroundSubtraction(rg::Image<T, Dim>* image, rg::BackgroundSubtractionMethod method, int radius, bool lightBackground, rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	typename rg::Image<T, Dim>::Pointer out = image->copy(RgCopyNoPixels);
	rg::ImageBackgroundSubtraction<T>::execute(image, method, radius, lightBackground, out.get(), scratchBuffer);
	return out;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image background subtraction
/// 		If the background of the image is not uniform due to lighting or X-ray conditions, the method for removing the background is removed.
///
/// @param        	image		   	The image.
/// @param 		   	method		   	The flatten algorithm. Rolling Ball and Morphological methods are supported.
/// @param 		   	radius		   	The rolling ball radius in pixel unit.
/// @param 		   	lightBackground	True if background is light.
/// @param        	out			   	The out.
/// @param        	scratchBuffer  	(Optional) If non-null, buffer for scratch data.
/// 				
template <typename T, uint Dim>
void rgImageBackgroundSubtraction(rg::Image<T, Dim>* image, rg::BackgroundSubtractionMethod method, int radius, bool lightBackground, rg::Image<T, Dim>* out, rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	rg::ImageBackgroundSubtraction<T>::execute(image, method, radius, lightBackground, out, scratchBuffer);
}
