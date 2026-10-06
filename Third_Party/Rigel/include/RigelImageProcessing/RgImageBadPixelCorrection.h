///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBadPixelCorrection.h

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A ImageBadPixelCorrection api. Based on the given Bad Pixel Map, calibration is
	/// 		performed for BadPixel.
	///
	/// @tparam	T	Generic type parameter.
	///
	/// @sa	rg::BadPixelMap

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageBadPixelCorrection
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Based on the given Bad Pixel Map, calibration is performed for BadPixel.
		/// 		Since in-place operation cannot be performed, src and dst cannot be the same image object.
		///
		/// @param        	src						If non-null, source for the.
		/// @param        	bpm						The bad pixel map.
		/// @param        	dst						If non-null, destination for this filter.
		/// @param 		   	maxDefectClusterSize	If the defect consists of several connected pixels, the maximum size of the defect to compensate for.

		static void execute(Image<T, 2>* src, Image<ushort, 2>* bpm, Image<T, 2>* dst, uint maxDefectClusterSize = 4);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Based on the given Bad Pixel Map, calibration is performed for BadPixel.
/// 		Since in-place operation cannot be performed, src and dst cannot be the same image object.
///
/// @param        	src						If non-null, source for the.
/// @param        	bpm						The bad pixel map.
/// @param        	dst						If non-null, destination for this filter.
/// @param 		   	maxDefectClusterSize	If the defect consists of several connected pixels, the maximum size of the defect to compensate for.

template <typename T>
void rgImageBadPixelCorrection(rg::Image<T, 2>* src, rg::Image<ushort, 2>* bpm, rg::Image<T, 2>* dst, uint maxDefectClusterSize = 4)
{
	rg::ImageBadPixelCorrection<T>::execute(src, bpm, dst, maxDefectClusterSize);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Based on the given Bad Pixel Map, calibration is performed for BadPixel.
/// 		Since in-place operation cannot be performed, src and dst cannot be the same image object.
///
/// @param        	src						If non-null, source for the.
/// @param        	bpm						The bad pixel map.
/// @param 		   	maxDefectClusterSize	If the defect consists of several connected pixels, the maximum size of the defect to compensate for.
///
/// @return	output image pointer

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageBadPixelCorrection(rg::Image<T, 2>* src, rg::Image<ushort, 2>* bpm, uint maxDefectClusterSize = 4)
{
	typename rg::Image<T, 2>::Pointer dst = src->copy(RgCopyNoPixels);
	rg::ImageBadPixelCorrection<T>::execute(src, bpm, dst.get(), maxDefectClusterSize);
	return dst;
}