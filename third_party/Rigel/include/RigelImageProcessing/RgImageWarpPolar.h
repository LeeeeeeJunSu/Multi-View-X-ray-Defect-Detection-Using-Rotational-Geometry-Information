///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarpPolar.h

#pragma once

///-------------------------------------------------------------------------------------------------
/// @ingroup IPEnum
/// @brief	An enum representing the direction of transform.
///
enum class RgPolarTransformConstant
{
	CartToPolar,	///< Cartesian to polar coordinate
	PolarToCart,	///< Polar to Cartesian coordinate
};



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Convert between Cartesian coordinate system and Polar coordinate system.
	/// 		In case of Catesian to polar transform, the sampling interval is determined according to the Y size of the polar space image object.
	/// 		If the Y axis size of the output image is 360, sampling at an interval of 1 degree is applied when converting to polar space.
	/// 		The optimal size can be calculated through the getPolarImageSize function.
	/// 		The following is an example code that loads an image in Cartesian coordinate system, converts it to polar coordinate system, and then 
	/// 		converts it to Cartesian coordinate system and saves it, and the resulting image.
	/// 		
	///	@code{.cpp }
	///
	///		#include "stdafx.h"
	///		#include "RigelCore/RgTestHelper.h"
	///		#include "RigelCore/RgImageIO.h"
	///		#include "RigelImageProcessing/RgImageWarpPolar.h"
	///
	///
	///		int main()
	///		{
	///			using namespace rg;
	///			rgInit();
	///		
	///			RgImage2usPtr img = rgLoadImageT<ushort>(L"..\\data\\PolarToCartImg.tif", RgMemGpu);
	///			RgPoint2f center = rgPoint2f((float)img->Size[0] / 2, (float)img->Size[1] / 2.0f);
	///			RgImage2usPtr restored = img->copy(RgCopyNoPixels);
	///		
	///		
	///			// Cartesian to polar coordinate conversion
	///			RgImage2usPtr polar = rgImageCartToPolar(img.get(), center);
	///		
	///			// Polar to Cartesian coordinate conversion
	///			rgImagePolarToCart(polar.get(), center, restored.get());
	///		
	///			String outputPath = L"..\\_testResult\\ImageProcessing";
	///			if (false == Directory::exists(outputPath))
	///				Directory::create(outputPath);
	///		
	///			rgSaveImage(outputPath + L"\\CartToPolar.tif", polar);
	///			rgSaveImage(outputPath + L"\\PolarTocart.tif", restored);
	///		
	///			cout << "Finished successfully" << endl;
	///			rgExit();
	///		
	///			return 0;
	///		}
	///		
	/// @endcode
	///
	/// @image html "ip_3_9_CartToPolar.jpg"
	/// @image latex "ip_3_9_CartToPolar.jpg" width=0.9\textwidth
	/// 		
	/// @tparam	T	Generic type parameter of image.

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageWarpPolar
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculate the size of the output image required to transform the input image when converting from 
		/// 		the Cartesian coordinate system to the Polar coordinate system. The image created using this size 
		/// 		is passed to the output image.
		///
		/// @param	inputSize		   	Size of the input.
		/// @param	centerInImageDomain	The center in image domain.
		///
		/// @return	The polar image size.

		static RgSize2u getPolarImageSize(const RgSize2u& inputSize, const RgPoint2f& centerInImageDomain);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert between Cartesian coordinate system and Polar coordinate system.
		///
		/// @param  src   	The input image
		/// @param 	center	The origin of polar coordinate..
		/// @param 	dir   	the direction of transform.
		/// @param  dst   	The output image

		static void execute(Image<T, 2>* src, const RgPoint2f& center, RgPolarTransformConstant dir, Image<T, 2>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Converts an image expressed in Catesian coordinates into an image expressed in Polar coordinates.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param  src   	The input image. (Cartesian coord)
/// @param 	center	The origin of polar coordinate.
/// @param  dst   	The output image. (Polar coord)

template <typename T>
void rgImageCartToPolar(rg::Image<T, 2>* src, const RgPoint2f& center, rg::Image<T, 2>* dst)
{
	rg::ImageWarpPolar<T>::execute(src, center, RgPolarTransformConstant::CartToPolar, dst);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Converts an image expressed in polar coordinates into an image expressed in Cartesian coordinates.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param  src   	The input image. (Polar coord)
/// @param 	center	The origin of polar coordinate.
/// @param  dst   	The output image. (Cartesian coord)

template <typename T>
void rgImagePolarToCart(rg::Image<T, 2>* src, const RgPoint2f& center, rg::Image<T, 2>* dst)
{
	rg::ImageWarpPolar<T>::execute(src, center, RgPolarTransformConstant::PolarToCart, dst);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Converts an image expressed in Catesian coordinates into an image expressed in Polar coordinates.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param      src   	The input image. (Cartesian coord)
/// @param 		center	The origin of polar coordinate.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer of output image. (Polar coord)

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageCartToPolar(rg::Image<T, 2>* src, const RgPoint2f& center)
{
	RgSize2u dstSize = rg::ImageWarpPolar<T>::getPolarImageSize(src->Size, center);
	typename rg::Image<T, 2>::Pointer dst = rg::Image<T, 2>::New(src->getMemType(), dstSize, src->getDeviceID());
	rg::ImageWarpPolar<T>::execute(src, center, RgPolarTransformConstant::CartToPolar, dst.get());
	return dst;
}