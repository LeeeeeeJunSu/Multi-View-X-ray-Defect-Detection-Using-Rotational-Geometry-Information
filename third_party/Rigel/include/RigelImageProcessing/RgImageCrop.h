#ifndef __RIGEL_IMAGE_CROP_HPP__
#define __RIGEL_IMAGE_CROP_HPP__
///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCrop.h




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Resamples an arbitrarily posed region of the input image into the destination image.
	///
	/// 		The destination image carries the region definition through its own image information
	/// 		(Origin, Spacing, Direction and Size). Every destination voxel is mapped to physical
	/// 		space and sampled from the input image with linear interpolation, so the region may be
	/// 		rotated, anisotropically spaced or sampled at a different resolution than the input.
	/// 		Destination voxels that fall outside the input image are filled with zero. If the
	/// 		region does not overlap the input at all, the whole destination is filled with zero.
	///
	/// 		The destination image information is preserved (unlike ImageWarpAffine, which copies
	/// 		the source information onto the destination).
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageCrop
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Crops the region described by @p dst image information out of @p input.
		///
		/// @param	input	The input image.
		/// @param	dst  	The destination image. Its image information defines the region to crop and
		/// 				is left untouched. It must be allocated and must have the same memory type
		/// 				and device id as @p input. In-place execution is not allowed.
		/// @param	s	 	(Optional) The stream. Currently ignored - the operation always runs
		/// 				synchronously. The parameter is kept for future asynchronous support.

		static void execute(rg::Image<T, Dim>* input, rg::Image<T, Dim>* dst, Stream* s = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Crops the region described by the destination image information out of the input image.
///
/// 		The destination image information (Origin, Spacing, Direction, Size) defines an
/// 		arbitrarily posed region in physical space. Samples outside the input image become zero.
///
/// @code {.cpp}
/// 		// A 30 degree rotated 64 x 48 region, sampled at the input resolution.
/// 		auto info = rg::ImageInfo<2>::New();
/// 		info->setSize(rgSize2u(64, 48));
/// 		info->setSpacing(input->getSpacing());
/// 		info->setDirection(rotation);   // direction cosine columns of the region axes
/// 		info->setOrigin(regionOrigin);  // physical position of the region pixel (0, 0)
///
/// 		auto patch = RgImage2f::New(input->getMemType(), info.get(), input->getDeviceID());
/// 		rgImageCrop(input, patch.get());
/// @endcode
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
///
/// @param	input	The input image.
/// @param	dst  	The output image. Its image information defines the region.
/// @param	s	 	(Optional) The stream. Currently ignored - the operation runs synchronously.

template <typename T, uint Dim>
inline void rgImageCrop(rg::Image<T, Dim>* input, rg::Image<T, Dim>* dst, rg::Stream* s = nullptr)
{
	rg::ImageCrop<T, Dim>::execute(input, dst, s);
}

#endif
