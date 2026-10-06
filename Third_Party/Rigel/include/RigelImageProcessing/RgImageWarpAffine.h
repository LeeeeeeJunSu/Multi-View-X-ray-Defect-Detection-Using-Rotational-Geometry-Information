///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarpAffine.h

#pragma once
#include "RigelCore/RgMatrixOperations.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	An affine transformation is expressed as a matrix multiplication and a vector sum. 
	/// 		This can be expressed as a [Dim, Dim+1] matrix.
	/// 		An affine transformation is expressed as a matrix multiplication and a vector sum. 
	/// 		This can be expressed as a [Dim, Dim+1] matrix. 
	/// 		However, to facilitate conversion internally, we pass the [Dim+1, Dim+1] matrix as input. 
	/// 		The last row of this matrix is not used.
	/// 		
	/// 		There are many convenience functions for generating various transformation matrices, 
	/// 		such as translation, rotation, and scale transformation matrices. 
	/// 		The matrix generated in this way can be passed to the affine transformation function to 
	/// 		perform geometric position transformation.
	/// 		
	/// @code {.cpp}
	/// 	  	rg::Matrix<float, Dim + 1, Dim + 1> mat = rgMatrixTranslation(translate);
	///			rgImageWarpAffine(input, mat, imageDomain, output);
	/// @endcode
	/// 		
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref GeoTrAffine "Affine Transformation"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageWarpAffine
	{
	public:
		static void execute(Image<T, Dim>* image, const Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain, Image<T, Dim>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image warp affine
/// 		Transformations can be in the image pixel domain or in the physical location domain. 
/// 		If image domain transformation is performed, the transformation matrix is performed for indices 
/// 		representing pixel positions.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	mat		   	The transformation matrix.
/// @param 		   	imageDomain	True to image domain.
/// @param         	dst		   	The output image

template <typename T, uint Dim>
void rgImageWarpAffine(rg::Image<T, Dim>* input, const rg::Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain, rg::Image<T, Dim>* dst)
{
	rg::ImageWarpAffine<T, Dim>::execute(input, mat, imageDomain, dst);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image warp affine
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	mat		   	The matrix.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageWarpAffine(rg::Image<T, Dim>* input, const rg::Matrix<float, Dim + 1, Dim + 1>& mat, bool imageDomain = true)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageWarpAffine<T, Dim>::execute(input, mat, imageDomain, output.get());
	return output;
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the translation transform by using the ImageWarpAffine class.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// @param         	input	   	The input image.
/// @param         	translate  	The translation vector.
/// @param 		   	imageDomain	True to image domain.
/// @param         	output	   	The output image.

template <typename T, uint Dim>
void rgImageTranslate(rg::Image<T, Dim>* input, const rg::Vector<float, Dim>& translate, bool imageDomain, rg::Image<T, Dim>* output)
{
	rg::Matrix<float, Dim + 1, Dim + 1> mat = rgMatrixTranslation(translate);
	rg::ImageWarpAffine<T, Dim>::execute(input, mat, imageDomain, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the translation transform by using the ImageWarpAffine class.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// @param         	input	   	The input image.
/// @param         	translate  	The translation vector.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageTranslate(rg::Image<T, Dim>* input, const rg::Vector<float, Dim>& translate, bool imageDomain = true)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageTranslate(input, translate, imageDomain, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 2D rotation transform by using the ImageWarpAffine class.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	rad		   	The rotation angle in radians.
/// @param         	rotCenter  	The rotation center.
/// @param 		   	imageDomain	True to image domain.
/// @param         	output	   	The output image.

template <typename T>
void rgImageRotate(rg::Image<T, 2>* input, float rad, const rg::Point<float, 2>& rotCenter, bool imageDomain, rg::Image<T, 2>* output)
{
	RgMatrix3x3f mat = rgMatrixTranslation(rotCenter[0], rotCenter[1]) *
		rgMatrixRotation(rad) *
		rgMatrixTranslation(-rotCenter[0], -rotCenter[1]);
	rg::ImageWarpAffine<T, 2>::execute(input, mat, imageDomain, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 2D rotation transform by using the ImageWarpAffine class.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	rad		   	The rotation angle in radians.
/// @param         	rotCenter  	The rotation center.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer of output image.

template <typename T>
typename rg::Image<T, 2>::Pointer  rgImageRotate(rg::Image<T, 2>* input, float rad, const rg::Point<float, 2>& rotCenter, bool imageDomain = true)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageRotate(input, rad, rotCenter, imageDomain, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 2D rotation transform by using the ImageWarpAffine class.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	rad		   	The rotation angle in radians.
/// @param 		   	imageDomain	True to image domain.
/// @param         	output	   	The output image.

template <typename T>
void rgImageRotate(rg::Image<T, 2>* input, float rad, bool imageDomain, rg::Image<T, 2>* output)
{
	rgImageRotate(input, rad, rgPoint2f(input->Size[0] / 2.0f, input->Size[1] / 2.0f), imageDomain, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 2D rotation transform by using the ImageWarpAffine class.
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	rad		   	The rotation angle in radians.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer of output image.

template <typename T>
typename rg::Image<T, 2>::Pointer  rgImageRotate(rg::Image<T, 2>* input, float rad, bool imageDomain = true)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageRotate(input, rad, rgPoint2f(input->Size[0] / 2.0f, input->Size[1] / 2.0f), imageDomain, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 3D rotation transform by using the ImageWarpAffine class.
/// 		The rotation angle in the X, Y, and Z directions, the rotation order, and the rotation center position are passed as arguments.
/// 		
/// @image html "ip_rotation3D.png"
/// @image latex "ip_rotation3D.png" width=0.5\textwidth
///
/// @tparam	T	Generic type parameter of image.
/// 			
/// @param         	input	   	The input image.
/// @param 		   	radX	   	Angle of rotation in the X direction
/// @param 		   	radY	   	Angle of rotation in the Y direction
/// @param 		   	radZ	   	Angle of rotation in the Z direction
/// @param 		   	order	   	The order of rotation.
/// @param         	rotCenter  	The rotation center.
/// @param 		   	imageDomain	True to image domain.
/// @param         	output	   	The output image.

template <typename T>
void rgImageRotate(rg::Image<T, 3>* input, float radX, float radY, float radZ, rg::RotationOrder order, const rg::Point<float, 3>& rotCenter, bool imageDomain, rg::Image<T, 3>* output)
{
	RgMatrix4x4f mat = rgMatrixTranslation(rotCenter[0], rotCenter[1], rotCenter[2]) *
		rgMatrixRotation(radX, radY, radZ, order) *
		rgMatrixTranslation(-rotCenter[0], -rotCenter[1], -rotCenter[2]);
	rg::ImageWarpAffine<T, 3>::execute(input, mat, imageDomain, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 3D rotation transform by using the ImageWarpAffine class.
/// 		The rotation angle in the X, Y, and Z directions, the rotation order, and the rotation center position are passed as arguments.
/// 		
/// @image html "ip_rotation3D.png"
/// @image latex "ip_rotation3D.png" width=0.5\textwidth
///
/// @tparam	T	Generic type parameter of image.
/// @param         	input	   	The input image.
/// @param 		   	radX	   	Angle of rotation in the X direction
/// @param 		   	radY	   	Angle of rotation in the Y direction
/// @param 		   	radZ	   	Angle of rotation in the Z direction
/// @param 		   	order	   	The order of rotation.
/// @param         	rotCenter  	The rotation center.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,3&gt; object pointer of output image.

template <typename T>
typename rg::Image<T, 3>::Pointer  rgImageRotate(rg::Image<T, 3>* input, float radX, float radY, float radZ, rg::RotationOrder order, const rg::Point<float, 3>& rotCenter, bool imageDomain = true)
{
	typename rg::Image<T, 3>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageRotate(input, radX, radY, radZ, order, rotCenter, imageDomain, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 3D rotation transform by using the ImageWarpAffine class.
/// 		The rotation angles and rotation order in the X, Y, and Z directions are passed as arguments.
/// 		
/// @image html "ip_rotation3D.png"
/// @image latex "ip_rotation3D.png" width=0.5\textwidth
/// 
/// @tparam	T	Generic type parameter of image.
/// @param         	input	   	The input image.
/// @param 		   	radX	   	Angle of rotation in the X direction
/// @param 		   	radY	   	Angle of rotation in the Y direction
/// @param 		   	radZ	   	Angle of rotation in the Z direction
/// @param 		   	order	   	The order of rotation.
/// @param 		   	imageDomain	True to image domain.
/// @param         	output	   	The output image.

template <typename T>
void rgImageRotate(rg::Image<T, 3>* input, float radX, float radY, float radZ, rg::RotationOrder order, bool imageDomain, rg::Image<T, 3>* output)
{
	rgImageRotate(input, radX, radY, radZ, order, rgPoint3f(input->Size[0] / 2.0f, input->Size[1] / 2.0f, input->Size[2] / 2.0f), imageDomain, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the 3D rotation transform by using the ImageWarpAffine class.
/// 		The rotation angles and rotation order in the X, Y, and Z directions are passed as arguments.
/// 		
/// @image html "ip_rotation3D.png"
/// @image latex "ip_rotation3D.png" width=0.5\textwidth
///				
/// @tparam	T	Generic type parameter of image.
/// @param         	input	   	The input image.
/// @param 		   	radX	   	Angle of rotation in the X direction
/// @param 		   	radY	   	Angle of rotation in the Y direction
/// @param 		   	radZ	   	Angle of rotation in the Z direction
/// @param 		   	order	   	The order of rotation.
/// @param 		   	imageDomain	(Optional) True to image domain.
///
/// @return	A rg::Image&lt;T,3&gt; object pointer of output image.

template <typename T>
typename rg::Image<T, 3>::Pointer  rgImageRotate(rg::Image<T, 3>* input, float radX, float radY, float radZ, rg::RotationOrder order, bool imageDomain = true)
{
	typename rg::Image<T, 3>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageRotate(input, radX, radY, radZ, order, rgPoint3f(input->Size[0] / 2.0f, input->Size[1] / 2.0f, input->Size[2] / 2.0f), imageDomain, output.get());
	return output;
}

