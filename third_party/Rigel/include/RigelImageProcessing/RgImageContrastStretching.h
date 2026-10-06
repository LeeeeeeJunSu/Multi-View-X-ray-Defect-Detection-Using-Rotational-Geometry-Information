///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageContrastStretching.h

#pragma once


namespace rg
{
	/// @ingroup IPClass
	/// @brief	A ImageContrastStretching api.
	/// 		It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
	/// 		When detecting the range, after calculating the histogram of the image, the maximum/minimum is detected by excluding the specified % among the brightest and darkest pixels.
	/// 		
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageContrastStretching
	{
	public:
		rgClassNameMacro(ImageContrastStretching);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Using the input image and the specified Dark/White exclusion range, calculate the input range to use for contrast improvement.
		/// 		If you want to cut the upper and lower 1% by each, enter 0.01 and 0.01 in Low and high percentile respectively.
		///
		/// @param inputImage	  	The input image.
		/// @param lowPercentile 	The low percentile.
		/// @param highPercentile	The high percentile.
		/// @param inputMin	  		Minimum value of input range to use for histogram calculation
		/// @param inputMax	  		Maximum value of input range to use for histogram calculation
		///
		/// @return	The calculated image minimum maximum.

		static float2 calculateImageMinMax(Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float inputMin, float inputMax);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes contrast stretching\n
		/// 		It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
		///
		/// @param  inputImage	  	The input image.
		/// @param  lowPercentile 	Percentage of pixels to be excluded from the darkest areas of the image
		/// @param  highPercentile	Percentage of pixels to be excluded from the brightest areas of the image
		/// @param  outputMin	  	Minimum of output image
		/// @param  outputMax	  	Maximum of output image
		/// @param  outputImage   	The output image.

		static void execute(Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float outputMin, float outputMax, Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes contrast stretching\n It automatically detects the maximum/minimum range
		/// 		from the input image and adjusts the contrast to the output value in the specified
		/// 		range. This version of the function takes as input a range of pixels from the input
		/// 		image, and this value is used as the range to compute the Histogram. This version of
		/// 		the function should be used if the range of the input image is known in advance, as
		/// 		there are no unnecessary calculations and it can be processed the fastest.
		///
		/// @param        	inputImage	  	The input image.
		/// @param 		   	lowPercentile 	Percentage of pixels to be excluded from the darkest areas of
		/// 								the image.
		/// @param 		   	highPercentile	Percentage of pixels to be excluded from the brightest areas
		/// 								of the image.
		/// @param 		   	inputMin	  	Minimum value of input range to use for histogram calculation.
		/// @param 		   	inputMax	  	Maximum value of input range to use for histogram calculation.
		/// @param 		   	outputMin	  	Minimum of output image.
		/// @param 		   	outputMax	  	Maximum of output image.
		/// @param        	outputImage   	The output image.

		static void execute(Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float inputMin, float inputMax, float outputMin, float outputMax, Image<T, Dim>* outputImage);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
/// 		When detecting the range, after calculating the histogram of the image, the maximum/minimum is detected by excluding the specified % among the brightest and darkest pixels.
/// 		
///
/// @param  inputImage	  	The input image.
/// @param  lowPercentile 	Percentage of pixels to be excluded from the darkest areas of the image
/// @param  highPercentile	Percentage of pixels to be excluded from the brightest areas of the image
/// @param  outputMin	  	Minimum of output image
/// @param  outputMax	  	Maximum of output image
/// @param  outputImage   	The output image.
template <typename T, uint Dim>
inline void rgImageContrastStretching(rg::Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float outputMin, float outputMax, rg::Image<T, Dim>* outputImage)
{rg::ImageContrastStretching<T, Dim>::execute(inputImage, lowPercentile, highPercentile, outputMin, outputMax, outputImage);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
/// 		When detecting the range, after calculating the histogram of the image, the maximum/minimum is detected by excluding the specified % among the brightest and darkest pixels.
/// 		
///
/// @param  inputImage	  	The input image.
/// @param  lowPercentile 	Percentage of pixels to be excluded from the darkest areas of the image
/// @param  highPercentile	Percentage of pixels to be excluded from the brightest areas of the image
/// @param  outputMin	  	Minimum of output image
/// @param  outputMax	  	Maximum of output image
/// 						
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageContrastStretching(rg::Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float outputMin, float outputMax)
{
	typename rg::Image<T, Dim>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageContrastStretching<T, Dim>::execute(inputImage, lowPercentile, highPercentile, outputMin, outputMax, outputImage.get());
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes contrast stretching\n
/// 		It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
///
/// @param  inputImage	  	The input image.
/// @param  lowPercentile 	Percentage of pixels to be excluded from the darkest areas of the image
/// @param  highPercentile	Percentage of pixels to be excluded from the brightest areas of the image
/// @param inputMin	  		Minimum value of input range to use for histogram calculation
/// @param inputMax	  		Maximum value of input range to use for histogram calculation
/// @param  outputMin	  	Minimum of output image
/// @param  outputMax	  	Maximum of output image
/// @param  outputImage   	The output image.


template <typename T, uint Dim>
inline void rgImageContrastStretching(rg::Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float inputMin, float inputMax, float outputMin, float outputMax, rg::Image<T, Dim>* outputImage)
{
	rg::ImageContrastStretching<T, Dim>::execute(inputImage, lowPercentile, highPercentile, inputMin, inputMax, outputMin, outputMax, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes contrast stretching\n
/// 		It automatically detects the maximum/minimum range from the input image and adjusts the contrast to the output value in the specified range.
///
/// @param  inputImage	  	The input image.
/// @param  lowPercentile 	Percentage of pixels to be excluded from the darkest areas of the image
/// @param  highPercentile	Percentage of pixels to be excluded from the brightest areas of the image
/// @param inputMin	  		Minimum value of input range to use for histogram calculation
/// @param inputMax	  		Maximum value of input range to use for histogram calculation
/// @param  outputMin	  	Minimum of output image
/// @param  outputMax	  	Maximum of output image
/// 						
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageContrastStretching(rg::Image<T, Dim>* inputImage, float lowPercentile, float highPercentile, float inputMin, float inputMax, float outputMin, float outputMax)
{
	typename rg::Image<T, Dim>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageContrastStretching<T, Dim>::execute(inputImage, lowPercentile, highPercentile, inputMin, inputMax, outputMin, outputMax, outputImage.get());
	return outputImage;
}