///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageConvolve.h

#pragma once
#include "RgConvolutionKernel.h"
#include "RigelCore/RgMaskImage.h"



namespace rg
{
	/// @ingroup IPEnum
	/// @brief		Optimization method for image convolution
	enum RgOptimizationConstant 
	{ 
		MaximizeSpeed,	///< MaximizeSpeed
		MinimizeMemory	///< MinimizeMemory
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief		Convolves an image with the kernel.
	/// @details	The function applies an arbitrary linear filter to an image.
	///
	/// @tparam	T1	Generic type parameter for input image.
	/// @tparam	T2	Generic type parameter for output image.

	template <typename T1, typename T2>
	class RIGELIMAGEPROCESSING_API ImageConvolve
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convolves an 1-Dimensional image with the kernel.
		///
		/// @param		input	  	the input image.
		/// @param		output	  	the output image of the same size and the same number of channels as input.
		/// @param		kernel	  	The kernel.
		/// @param		BorderType	(Optional) Type of the border.
		/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
		/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		opt		  	(Optional) The option. You can select and use the version that minimizes memory usage or the version that maximizes speed.

		static void execute(rg::Image<T1, 1>* input, rg::Image<T2, 1>* output, rg::ConvolutionKernel<1>&kernel, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed, rg::MaskImage<1>* mask = nullptr);
		static void execute(rg::Image<T1, 1>* input, rg::Image<T2, 1>* output, rg::ConvolutionKernel<1>&kernel, rg::MaskImage<1>* mask, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convolves an 2-Dimensional image with the kernel.
		///
		/// @param		input	  	the input.
		/// @param		output	  	the output of the same size and the same number of channels as input.
		/// @param		kernel	  	The kernel.
		/// @param		BorderType	(Optional) Type of the border.
		/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
		/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		opt		  	(Optional) The option. You can select and use the version that minimizes memory usage or the version that maximizes speed.

		static void execute(rg::Image<T1, 2>* input, rg::Image<T2, 2>* output, rg::ConvolutionKernel<2>&kernel, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed, rg::MaskImage<2>* mask = nullptr);
		static void execute(rg::Image<T1, 2>* input, rg::Image<T2, 2>* output, rg::ConvolutionKernel<2>&kernel, rg::MaskImage<2>* mask, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convolves an 3-Dimensionalimage with the kernel.
		///
		/// @param        	input	  	the input.
		/// @param        	output	  	the output of the same size and the same number of channels as input.
		/// @param        	kernel	  	The kernel.
		/// @param		BorderType	(Optional) Type of the border.
		/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
		/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
		/// @param		opt		  	(Optional) The option. You can select and use the version that minimizes memory usage or the version that maximizes speed.

		static void execute(rg::Image<T1, 3>* input, rg::Image<T2, 3>* output, rg::ConvolutionKernel<3>&kernel, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed, rg::MaskImage<3>* mask = nullptr);
		static void execute(rg::Image<T1, 3>* input, rg::Image<T2, 3>* output, rg::ConvolutionKernel<3>&kernel, rg::MaskImage<3>* mask, RgConvolveBorderConstant BorderType = RgBorderReflect, T1 ConstValue = T1(), float minVal = 0.0f, float maxVal = 0.0f, RgOptimizationConstant opt = MaximizeSpeed);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief		Convolves an image with the kernel.
///				The function applies an arbitrary linear filter to an image.
///
/// @tparam		T1			Generic type parameter for input image.
/// @tparam		T2			Generic type parameter for output image.
/// @tparam		Dim			The dimension of image.
/// 						
/// @param		input	  	the input image.
/// @param		output	  	the output image of the same size and the same number of channels as input.
/// @param		kernel	  	The convolution kernel.
/// @param		BorderType	(Optional) Type of the border.
/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		opt		  	(Optional) The option. You can select and use the version that minimizes memory usage or the version that maximizes speed.


template <typename T1, typename T2, uint Dim>
void rgImageConvolve(
	rg::Image<T1, Dim>* input,
	rg::Image<T2, Dim>* output,
	rg::ConvolutionKernel<Dim>&kernel,
	RgConvolveBorderConstant BorderType = RgBorderReflect,
	T1 ConstValue = T1(),
	float minVal = 0.0f, float maxVal = 0.0f,
	rg::RgOptimizationConstant opt = rg::MaximizeSpeed,
	rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageConvolve<T1, T2>::execute(input, output, kernel, BorderType, ConstValue, minVal, maxVal, opt, mask);
}

template <typename T1, typename T2, uint Dim>
void rgImageConvolve(
	rg::Image<T1, Dim>* input,
	rg::Image<T2, Dim>* output,
	rg::ConvolutionKernel<Dim>&kernel,
	rg::MaskImage<Dim>* mask,
	RgConvolveBorderConstant BorderType = RgBorderReflect,
	T1 ConstValue = T1(),
	float minVal = 0.0f, float maxVal = 0.0f,
	rg::RgOptimizationConstant opt = rg::MaximizeSpeed)
{
	rg::ImageConvolve<T1, T2>::execute(input, output, kernel, BorderType, ConstValue, minVal, maxVal, opt, mask);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief		Convolves an image with the kernel.
///				The function applies an arbitrary linear filter to an image.
///
/// @tparam		T			Generic type parameter for input / output image.
/// @tparam		Dim			The dimension of image.
/// @param		input	  	the input image.
/// @param		kernel	  	The convolution kernel.
/// @param		BorderType	(Optional) Type of the border.
/// @param		ConstValue	(Optional) The constant value. This value is used when a constant value is required according to the Border Type (ex : RgBorderConstant).
/// @param		minVal	  	(Optional) The minimum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		maxVal	  	(Optional) The maximum value. Set this value when you want to limit the range of pixel values as a result of the operation. If not set, all values in the output image range are accepted.
/// @param		opt		  	(Optional) The option. You can select and use the version that minimizes memory usage or the version that maximizes speed.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer		
	rgImageConvolve(
		rg::Image<T, Dim>* input, 
		rg::ConvolutionKernel<Dim>&kernel,
		RgConvolveBorderConstant BorderType = RgBorderReflect,
		T ConstValue = T(), 
		float minVal = 0.0f, float maxVal = 0.0f, 
		rg::RgOptimizationConstant opt = rg::MaximizeSpeed,
		rg::MaskImage<Dim>* mask = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageConvolve<T, T>::execute(input, output.get(), kernel, BorderType, ConstValue, minVal, maxVal, opt, mask);
	return output;
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer
	rgImageConvolve(
		rg::Image<T, Dim>* input,
		rg::ConvolutionKernel<Dim>&kernel,
		rg::MaskImage<Dim>* mask,
		RgConvolveBorderConstant BorderType = RgBorderReflect,
		T ConstValue = T(),
		float minVal = 0.0f, float maxVal = 0.0f,
		rg::RgOptimizationConstant opt = rg::MaximizeSpeed)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageConvolve<T, T>::execute(input, output.get(), kernel, BorderType, ConstValue, minVal, maxVal, opt, mask);
	return output;
}
