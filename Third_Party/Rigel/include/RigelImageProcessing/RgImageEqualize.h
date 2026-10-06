///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageEqualize.h

#pragma once
#include "RgImageStatistics.h"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	<a href="https://en.wikipedia.org/wiki/Histogram_equalization">Histogram equalization</a> is a method in image processing of contrast adjustment using the image's histogram.
	/// @details This method usually increases the global contrast of many images, especially when the image is represented by a narrow range of intensity values. Through this adjustment, the intensities can be better distributed on the histogram utilizing the full range of intensities evenly. This allows for areas of lower local contrast to gain a higher contrast. Histogram equalization accomplishes this by effectively spreading out the highly populated intensity values which are used to degrade image contrast.
	/// 		 The method is useful in images with backgrounds and foregrounds that are both bright or both dark. In particular, the method can lead to better views of bone structure in x-ray images.
	/// 		  A disadvantage of the method is that it is indiscriminate. It may increase the contrast of background noise, while decreasing the usable signal.
	///
	/// @tparam	T  	Generic type parameter of image pixel format.
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref ip03_3_HistogramEqualization "Equalization"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageEqualize
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes image equalization
		///
		/// @param	inputImage 	The input image.
		/// @param	rangeMin   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
		/// @param	rangeMax   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
		/// @param	outputImage	The output image.

		static void execute(Image<T, Dim>* inputImage, float rangeMin, float rangeMax, Image<T, Dim>* outputImage);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization
///
/// @tparam	T  	Generic type parameter of image pixel format.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param	inputImage 	The input image.
/// @param	rangeMin   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
/// @param	rangeMax   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
/// @param	outputImage	The output image.
/// 					
/// @sa @ref rg::ImageEqualize

template <typename T, uint Dim>
inline void rgImageEqualize(rg::Image<T, Dim>* inputImage, float rangeMin, float rangeMax, rg::Image<T, Dim>* outputImage)
{
	rg::ImageEqualize<T, Dim>::execute(inputImage, rangeMin, rangeMax, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization
///
/// @tparam	T  	Generic type parameter of image pixel format.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param	inputImage 	The input image.
/// @param	rangeMin   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
/// @param	rangeMax   	The range of input minimum intensity. This value is used to set the input image range for the histogram calculation
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageEqualize(rg::Image<T, Dim>* inputImage, float rangeMin, float rangeMax)
{
	typename rg::Image<T, Dim>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rgImageEqualize(inputImage, rangeMin, rangeMax, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization for unsigned char image.
/// 		Since uchar pixel format has a range of 0 to 255, there is no need to pass the input min/max value setting parameters. 
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param	inputImage 	The input image.
/// @param	outputImage	The output image.
///
/// @sa @ref rg::ImageEqualize

template <uint Dim>
inline void rgImageEqualize(rg::Image<uchar, Dim>* inputImage, rg::Image<uchar, Dim>* outputImage)
{
	rg::ImageEqualize<uchar, Dim>::execute(inputImage, 0, 255, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization for unsigned char image. Since uchar pixel format has a
/// 		range of 0 to 255, there is no need to pass the input min/max value setting
/// 		parameters.
///
/// @tparam	Dim	Dim	Dimension of image.
/// 			
/// @param inputImage	The input image.
///
/// @return	A rg::Image&lt;uchar,Dim&gt; object pointer
///
/// @sa rg::ImageEqualize

template <uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageEqualize(rg::Image<uchar, Dim>* inputImage)
{
	typename rg::Image<uchar, Dim>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageEqualize<uchar, Dim>::execute(inputImage, 0, 255, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization
/// 		This version of the function automatically calculates min/max and uses it.
/// 		Since it calculate the min/max every time it is called, the amount of computation is high compared to other versions.
/// 		Therefore, if you know the range of the image in advance, use a different version of the function.
/// 		
///
/// @tparam	T  	Generic type parameter of image pixel format.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param	inputImage 	The input image.
/// @param	outputImage	The output image.
/// 					
///	@sa rg::ImageEqualize

template <typename T, uint Dim>
inline void rgImageEqualize(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage)
{
	T min_val, max_val;
	rg::ReduceMinMax(inputImage, &min_val, &max_val);
	rg::ImageEqualize<T, Dim>::execute(inputImage, min_val, max_val, outputImage);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes image equalization
/// 		This version of the function automatically calculates min/max and uses it.
/// 		Since it calculate the min/max every time it is called, the amount of computation is high compared to other versions.
/// 		Therefore, if you know the range of the image in advance, use a different version of the function.
/// 		
///
/// @tparam	T  	Generic type parameter of image pixel format.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param	inputImage 	The input image.
/// 					
/// @return	A rg::Image&lt;uchar,Dim&gt; object pointer					
/// 		
/// @sa rg::ImageEqualize
template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageEqualize(rg::Image<T, Dim>* inputImage)
{
	T min_val, max_val;
	rg::ReduceMinMax(inputImage, &min_val, &max_val);
	typename rg::Image<T, Dim>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rgImageEqualize(inputImage, min_val, max_val, outputImage.get());
	return outputImage;
}


