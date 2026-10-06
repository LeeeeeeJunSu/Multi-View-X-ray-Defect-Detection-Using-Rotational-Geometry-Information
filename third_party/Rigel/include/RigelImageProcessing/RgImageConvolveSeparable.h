///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageConvolveSeparable.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgConvolutionKernel.h"







namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	<a href="https://en.wikipedia.org/wiki/Separable_filter">Separable convolution - Wikipedia</a>@n
	/// @details	A separable filter in image processing can be written as product of two more simple filters. 
	/// 			Typically a 2-dimensional convolution operation is separated into two 1-dimensional filters. This reduces the computational costs
	///
	/// @tparam	T1	Generic type parameter for input image.
	/// @tparam	T2	Generic type parameter for output image.

	template <typename T1, typename T2>
	class RIGELIMAGEPROCESSING_API ImageConvolveSeparable
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates 2-dimensional scratch buffer
		///
		/// @param input	The input image to convolve.
		///
		/// @return	The new scratch buffer.

		static ScratchBuffer<T1, 2> createScratchBuffer(Image<T1, 2>* input);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates 3-dimensionalscratch buffer
		///
		/// @param input	The input image to convolve.
		///
		/// @return	The new scratch buffer.

		static ScratchBuffer<T1, 3> createScratchBuffer(Image<T1, 3>* input);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the 2D separable convolution
		///
		/// @param		input	  	The input.
		/// @param		output	  	The output.
		/// @param		kernel	  	A two-dimensional separable convolution filter is implemented by two one-dimensional kernels.
		/// @param		BorderType	(Optional) Type of the border.
		/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
		/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		buffer	  	(Optional) The buffer.
		/// 					
		/// @sa rg::ImageConvolve

		static void execute(Image<T1, 2>* input, Image<T2, 2>* output, std::array<ConvolutionKernel<1>, 2> &kernel, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, ScratchBuffer<T1, 2>* buffer = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the 3D separable convolution
		///
		/// @param		input	  	The input.
		/// @param		output	  	The output.
		/// @param		kernel	  	A three-dimensional separable convolution filter is implemented by three one-dimensional kernels.
		/// @param		BorderType	(Optional) Type of the border.
		/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
		/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		buffer	  	(Optional) The scratch buffer to improve performance.
		/// 					
		/// @sa rg::ImageConvolve

		static void execute(Image<T1, 3>* input, Image<T2, 3>* output, std::array<ConvolutionKernel<1>, 3> &kernel, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, ScratchBuffer<T1, 3>* buffer = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes the separable convolution
///
/// @tparam		T1	Generic type parameter for input image.
/// @tparam		T2	Generic type parameter for output image.
/// @tparam		Dim	The dimension of image.
/// 				
/// @param		input	  	The input.
/// @param		output	  	The output.
/// @param		kernel	  	The x, y direction kernels.
/// @param		BorderType	(Optional) Type of the border.
/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		buffer	  	(Optional) The scratch buffer to improve performance.
/// 				
/// @sa rg::ImageConvolve
template <typename T1, typename T2, uint Dim>
inline void rgImageConvolveSeparable(
	rg::Image<T1, Dim>* input, 
	rg::Image<T2, Dim>* output, 
	std::array<rg::ConvolutionKernel<1>, Dim> &kernel, 
	RgConvolveBorderConstant BorderType = RgBorderReflect, 
	T1 ConstValue = T1(), 
	float minVal = 0.0f, 
	float maxVal = 0.0f, 
	rg::ScratchBuffer<T1, Dim>* buffer = nullptr)
{
	rg::ImageConvolveSeparable<T1, T2>::execute(input, output, kernel, BorderType, ConstValue, minVal, maxVal, buffer);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes the 2D separable convolution
///
/// @tparam	T	Generic type parameter for input/output image.
/// 			
/// @param		input	  	The input.
/// @param		kx		  	The x direction kernel.
/// @param		ky		  	The y direction kernel.
/// @param		BorderType	(Optional) Type of the border.
/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		buffer	  	(Optional) The scratch buffer to improve performance.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// 		
/// @sa rg::ImageConvolve

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageConvolveSeparable(rg::Image<T, 2>* input, 
	rg::ConvolutionKernel<1>&kx, rg::ConvolutionKernel<1>&ky, RgConvolveBorderConstant BorderType = RgBorderReflect, T ConstValue = T(), float minVal = 0.0f, float maxVal = 0.0f, rg::ScratchBuffer<T, 2>* buffer = nullptr)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageConvolveSeparable<T, T>::execute(input, output.get(), kx, ky, BorderType, ConstValue, minVal, maxVal, buffer);
	return output;
}
