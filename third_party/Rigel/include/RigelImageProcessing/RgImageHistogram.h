#pragma once
#include "RigelCore/RgHistogram.h"
#include "RigelCore/RgMaskImage.h"






namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Compute the histogram from the image. The input image can be in any format.
	/// 		Therefore, before calculating the Image Histogram, a Histogram object must be created and initialized.
	/// 		When initializing the Histogram object, information such as range and number of bins must be passed.
	/// 		The ImageHistogram class uses this information to construct histogram data.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref Histogram "Histogram"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageHistogram
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Compute the histogram from the image.
		///			
		/// @param         	src		  	input image to calculate histogram.
		/// @param 		   	histogram 	The histogram. Before calculating the Image Histogram, a Histogram object must be created and initialized.
		/// 							When initializing the Histogram object, information such as range and number of bins must be passed.
		/// 							The Image Histogram class uses this information to construct histogram data.
		/// @param 		   	accumulate	(Optional) If true, the data of the Histogram object is accumulated without emptying it.
		/// @param 		   	mask		(Optional) If set, only non-zero mask pixels are included.
		static void execute(Image<T, Dim>* src, HistogramPtr histogram, bool accumulate = false);
		static void execute(Image<T, Dim>* src, HistogramPtr histogram, bool accumulate, MaskImage<Dim>* mask);
		static void execute(Image<T, Dim>* src, HistogramPtr histogram, MaskImage<Dim>* mask) = delete;
	};

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API SampledImageHistogram
	{
	public:
		static void execute(Image<T, Dim>* src, HistogramPtr histogram, uint sampleStride, bool accumulate = false);
	};




	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageColorHistogram
	{
	public:
		static void execute(Image<T, Dim>* src, HistogramPtr histogram, bool accumulate);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Compute the histogram from the image.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	img		  	the image.
/// @param 		   	histogram 	The histogram. Before calculating the Image Histogram, a Histogram object must be created and initialized.
///								When initializing the Histogram object, information such as range and number of bins must be passed.
///								The Image Histogram class uses this information to construct histogram data./// @param 		   	accumulate	(Optional) If true, the data of the Histogram object is accumulated without emptying it.
/// @param 		   	mask		(Optional) If set, only non-zero mask pixels are included.
///								
/// @sa @ref Histogram "Histogram"

template <typename T, uint Dim>
void rgImageHistogram(rg::Image<T, Dim>* img, rg::HistogramPtr histogram, bool accumulate = false, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageHistogram<T, Dim>::execute(img, histogram, accumulate, mask);
}

template <typename T, uint Dim>
void rgImageHistogram(rg::Image<T, Dim>* img, rg::HistogramPtr histogram, rg::MaskImage<Dim>* mask) = delete;

template <typename T, uint Dim>
void rgImageSampledHistogram(rg::Image<T, Dim>* img, rg::HistogramPtr histogram, uint sampleStride, bool accumulate = false)
{
	rg::SampledImageHistogram<T, Dim>::execute(img, histogram, sampleStride, accumulate);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Compute the histogram from the image.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	img	   	The input image.
/// @param 		   	numBins	Number of bins.
/// @param 		   	mask	(Optional) If set, only non-zero mask pixels are included.
///
/// @return	A rg::HistogramPtr.
/// 			
/// @sa @ref Histogram "Histogram"

template <typename T, uint Dim>
rg::HistogramPtr rgImageHistogram(rg::Image<T, Dim>* img, uint numBins, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::HistogramPtr histogram = rg::Histogram::New();
	histogram->create(numBins, 0, static_cast<float>(numBins));
	rg::ImageHistogram<T, Dim>::execute(img, histogram, false, mask);
	return histogram;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Compute the histogram from the image.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	img	   	The image.
/// @param 		   	numBins	Number of bins.
/// @param 		   	minBin 	The minimum bin.
/// @param 		   	maxBin 	The maximum bin.
/// @param 		   	mask	(Optional) If set, only non-zero mask pixels are included.
///
/// @return	A rg::HistogramPtr.
/// 			
/// @sa @ref Histogram "Histogram"


template <typename T, uint Dim>
rg::HistogramPtr rgImageHistogram(rg::Image<T, Dim>* img, uint numBins, float minBin, float maxBin, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::HistogramPtr histogram = rg::Histogram::New();
	histogram->create(numBins, minBin, maxBin);
	rg::ImageHistogram<T, Dim>::execute(img, histogram, false, mask);
	return histogram;
}

template <typename T, uint Dim>
rg::HistogramPtr rgImageSampledHistogram(rg::Image<T, Dim>* img, uint numBins, float minBin, float maxBin, uint sampleStride)
{
	rg::HistogramPtr histogram = rg::Histogram::New();
	histogram->create(numBins, minBin, maxBin);
	rg::SampledImageHistogram<T, Dim>::execute(img, histogram, sampleStride, false);
	return histogram;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Compute the histogram from the image.
///
/// @tparam	T  	Generic type parameter of image. (rgb or rgba)
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	img		  	The image.
/// @param 		   	histogram 	The histogram. 
/// @param 		   	accumulate	(Optional) If true, the data of the Histogram object is accumulated without emptying it.
/// 			
/// @sa @ref Histogram "Histogram"


template <typename T, uint Dim>
void rgImageColorHistogram(rg::Image<T, Dim>* img, rg::HistogramPtr histogram, bool accumulate = false)
{
	rg::ImageColorHistogram<T, Dim>::execute(img, histogram, accumulate);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Compute the histogram from the image.
///
/// @tparam	T  	Generic type parameter of image. (rgb or rgba)
/// @tparam	Dim	Dimension of image.
/// @param         	img	The image.
///
/// @return	A rg::HistogramPtr.
/// 			
/// @sa @ref Histogram "Histogram"

template <typename T, uint Dim>
rg::HistogramPtr rgImageColorHistogram(rg::Image<T, Dim>* img)
{
	rg::HistogramPtr histogram = rg::Histogram::New();
	rg::ImageColorHistogram<T, Dim>::execute(img, histogram, false);
	return histogram;
}
