///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageAutoThreshold.h

#pragma once
#include "RigelCore/RgHistogram.h"





namespace rg
{
	/// @ingroup IPClass
	/// @brief	A OstuThreshold api.
	class RIGELIMAGEPROCESSING_API OstuThreshold
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	It calculates and returns the optimal threshold that can automatically separate Background / Foreground from the histogram.
		///
		/// @param	histo	The histogram.
		///
		/// @return	Optimal Threshold determined automatically.

		static float execute(HistogramPtr histo);
	};

	/// @ingroup IPClass
	/// @brief	It calculates and returns the optimal threshold that can automatically separate Background / Foreground from the image object
	/// 		
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageAutoThreshold
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The optimal threshold is calculated through the Ostu algorithm.
		/// 		Based on the distribution of the histogram, the threshold that can best separate the foreground / background is determined.
		/// 		You need to pass parameters for calculating the Histogram inside.
		///
		/// @param        	img	   	The image.
		/// @param 		   	minVal 	The minimum value of image pixel.
		/// @param 		   	maxVal 	The maximum value of image pixel.
		/// @param 		   	numBins	Number of bins.
		///
		/// @return		Optimal Threshold determined automatically.

		static float otsu(Image<T, Dim>* img, float minVal, float maxVal, uint numBins);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	It calculates and returns the optimal threshold that can automatically separate Background / Foreground from the histogram.
///
/// @param	histo	The histogram.
///
/// @return	Optimal Threshold determined automatically.

inline float rgImageThresholdOtsu(rg::HistogramPtr histo) {
	return rg::OstuThreshold::execute(histo);
}







///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The optimal threshold is calculated through the Ostu algorithm.
/// 		Based on the distribution of the histogram, the threshold that can best separate the foreground / background is determined.
/// 		You need to pass parameters for calculating the Histogram inside.
///
/// @param        	img	   	The image.
/// @param 		   	minVal 	The minimum value of image pixel.
/// @param 		   	maxVal 	The maximum value of image pixel.
/// @param 		   	numBins	Number of bins.
///
/// @return		Optimal Threshold determined automatically.


template <typename T, uint Dim>
float rgImageThresholdOtsu(rg::Image<T, Dim>* img, float minVal, float maxVal, uint numBins = 1024) {
	return rg::ImageAutoThreshold<T, Dim>::otsu(img, minVal, maxVal, numBins);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The optimal threshold is calculated through the Ostu algorithm.
/// 		Based on the distribution of the histogram, the threshold that can best separate the foreground / background is determined.
/// 		
/// @param        	img	The image.
///
/// @return		Optimal Threshold determined automatically.
/// 		
template <uint Dim>
float rgImageThresholdOtsu(rg::Image<uchar, Dim>* img) {
	return rg::ImageAutoThreshold<uchar, Dim>::otsu(img, 0, 256, 256);
}

