///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarpLogPolar.h

#pragma once
#include "RgImageWarpPolar.h"	// reuse RgPolarTransformConstant



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Log-polar warp between the Cartesian and the log-polar coordinate system.
	/// 		Unlike ImageWarpPolar, the radial axis uses a logarithmic radius mapping
	/// 		r = exp(rho * logBase) with logBase = log(maxRadius) / rhoSize and a minimum radius of 1,
	/// 		so that a Cartesian scaling maps to a translation along the rho axis. Combined with the
	/// 		angular axis (a Cartesian rotation maps to a translation along the angle axis), this is the
	/// 		warp used by Fourier-Mellin rotation/scale estimation.
	///
	/// 		The output grid size is taken directly from the destination image (the log-polar image is
	/// 		the destination in the CartToPolar direction and the source in the PolarToCart direction);
	/// 		it is not forced to any particular size. The angular axis spans a full 2*pi. Sampled
	/// 		positions that fall outside the Cartesian image (including negative coordinates) or below
	/// 		the minimum radius are filled with the background value.
	///
	/// @tparam	T	Generic type parameter of image.

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageWarpLogPolar
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculates a reasonable default log-polar image size for the given Cartesian input.
		/// 		The rho axis size equals the maximum distance from the center to the image corners and the
		/// 		angle axis size is that distance multiplied by pi, matching ImageWarpPolar::getPolarImageSize.
		///
		/// @param	inputSize		   	Size of the Cartesian input image.
		/// @param	centerInImageDomain	The log-polar origin in image domain coordinates.
		///
		/// @return	The log-polar image size.

		static RgSize2u getLogPolarImageSize(const RgSize2u& inputSize, const RgPoint2f& centerInImageDomain);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert between the Cartesian and the log-polar coordinate system.
		///
		/// @param  src   	The input image.
		/// @param 	center	The log-polar origin in image domain coordinates.
		/// @param 	maxRadius	The maximum radius mapped by the log-radius axis. Must be greater than 1.
		/// @param 	dir   	The direction of transform.
		/// @param  dst   	The output image.

		static void execute(Image<T, 2>* src, const RgPoint2f& center, float maxRadius, RgPolarTransformConstant dir, Image<T, 2>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Converts a Cartesian image into a log-polar image.
///
/// @tparam	T	Generic type parameter of image.
/// @param  src   	The input image. (Cartesian coord)
/// @param 	center	The log-polar origin.
/// @param 	maxRadius	The maximum radius mapped by the log-radius axis.
/// @param  dst   	The output image. (Log-polar coord)

template <typename T>
void rgImageCartToLogPolar(rg::Image<T, 2>* src, const RgPoint2f& center, float maxRadius, rg::Image<T, 2>* dst)
{
	rg::ImageWarpLogPolar<T>::execute(src, center, maxRadius, RgPolarTransformConstant::CartToPolar, dst);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Converts a log-polar image back into a Cartesian image.
///
/// @tparam	T	Generic type parameter of image.
/// @param  src   	The input image. (Log-polar coord)
/// @param 	center	The log-polar origin.
/// @param 	maxRadius	The maximum radius mapped by the log-radius axis.
/// @param  dst   	The output image. (Cartesian coord)

template <typename T>
void rgImageLogPolarToCart(rg::Image<T, 2>* src, const RgPoint2f& center, float maxRadius, rg::Image<T, 2>* dst)
{
	rg::ImageWarpLogPolar<T>::execute(src, center, maxRadius, RgPolarTransformConstant::PolarToCart, dst);
}
