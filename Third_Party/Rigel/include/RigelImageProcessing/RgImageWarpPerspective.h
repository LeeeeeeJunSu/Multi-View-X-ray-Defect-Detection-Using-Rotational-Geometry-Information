///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarpPerspective.h

#ifndef __RIGEL_IMAGE_WARP_PERSPECTIVE__
#define __RIGEL_IMAGE_WARP_PERSPECTIVE__
#include "RigelCore/RgMatrixOperations.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Perform a perspective transform.
	/// 		To perform perspective transformation, a perspective matrix must be obtained in advance. 
	/// 		For information on the perspective matrix, refer to the rgMatrixPerspective function.
	/// 		The following is an example code that performs perspective transformation using Perspective Transform after obtaining it.
	/// 		
	/// @code{.cpp}
	///		#include "stdafx.h"
	///		#include "RigelCore/RgTestHelper.h"
	///		#include "RigelCore/RgMatrixOperations.h"
	///		#include "RigelCore/RgImageIO.h"
	///		#include "RigelImageProcessing/RgImageWarpAffine.h"
	///		
	///		int main()
	///		{
	///			rgInit();
	///			RgImage2rgbPtr in = RgImage2rgb::New(RgMemGpu, 0);
	///			rgLoadImage(L"..\\data\\PerspectiveTransform.png", in);
	///
	///			std::vector<RgPoint2f> srcpts = { rgPoint2f(56, 76), rgPoint2f(225, 64)  , rgPoint2f(258, 258) , rgPoint2f(67, 278) };
	///			std::vector<RgPoint2f> dstpts = { rgPoint2f(0, 0), rgPoint2f(190, 0) , rgPoint2f(190, 210) , rgPoint2f(0, 210) };
	///
	///			RgMatrix3x3f matrix = rgMatrixPerspective(srcpts, dstpts);
	///			RgImage2rgbPtr result = rgImageWarpPerspective(in.get(), matrix, true);
	///			rg::String OutputPath = rg::test::getOutputPath(L"\\Transform_Perspective\\");
	///
	///			rgSaveImage(OutputPath + L"\\PerspectiveTransformResult.png", result);
	///			rgExit();
	///
	///			return 0;
	///		}
	///
	///	@endcode
	///
	/// @image html "ip_3_9_Transform_Perspective.jpg"
	/// @image latex "ip_3_9_Transform_Perspective.jpg" width=0.8\textwidth
	/// 	   
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref GeoTrPerspective "Perspective Transform"
	/// @sa rgMatrixPerspective

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageWarpPerspective
	{
	public:
		static void execute(Image<T, Dim>* image, const Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain, Image<T, Dim>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform a perspective transform.
/// 		To perform perspective transformation, a perspective matrix must be obtained in advance. 
/// 		For information on the perspective matrix, refer to the rgMatrixPerspective function.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	mat		   	The matrix representing Perspective Transform
/// @param 		   	imageDomain	True to image domain.
/// @param         	dst		   	The output image.
/// 				
/// @sa rg::ImageWarpPerspective
/// @sa @ref GeoTrPerspective "Perspective Transform"
/// @sa rgMatrixPerspective

template <typename T, uint Dim>
void rgImageWarpPerspective(rg::Image<T, Dim>* input, const rg::Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain, rg::Image<T, Dim>* dst)
{
	rg::ImageWarpPerspective<T, Dim>::execute(input, mat, imageDomain, dst);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform a perspective transform.
/// 		To perform perspective transformation, a perspective matrix must be obtained in advance. 
/// 		For information on the perspective matrix, refer to the rgMatrixPerspective function.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	mat		   	The matrix representing Perspective Transform
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image..
/// 		
/// @sa rg::ImageWarpPerspective		
/// @sa @ref GeoTrPerspective "Perspective Transform"
/// @sa rgMatrixPerspective

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageWarpPerspective(rg::Image<T, Dim>* input, const rg::Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain = true)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageWarpPerspective<T, Dim>::execute(input, mat, imageDomain, output.get());
	return output;
}

#endif