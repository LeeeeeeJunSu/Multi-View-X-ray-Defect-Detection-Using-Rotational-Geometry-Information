///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageSobel.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgImageConvolve.h"
#include "RgImageConvolveSeparable.h"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Create a kernel for the Sobel filter.
	/// 		Sobel is the most representative operator among differential operators, so it should have a flexible generation function.
	/// 		Various kernels can be created by setting the kernel size, differential order, normalization, etc.
	///
	/// @tparam	Dim	Dimension of image

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignSobelKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Generate an N-dimensional Sobel kernel.
		///
		/// @param	kernelRadius	The Sobel kernel radius.
		/// @param	Order			The differential order.
		/// @param	normalize   	If true, normalizes the sum of kernels to be 1.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> create(int kernelRadius, const Vector<int, Dim>& Order, bool normalize);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sobel is a separable kernel, it has a separate creation function for it. 
		/// 		If the kernel size is large, performance can be improved by using a detachable kernel.
		///
		/// @param	kernelRadius	The sobel kernel radius.
		/// @param	Order			The differential order.
		/// @param	normalize   	If true, normalizes the sum of kernels to be 1.
		///
		/// @return	The new separable.

		static std::array<ConvolutionKernel<1>, Dim> createSeparable(int kernelRadius, const Vector<int, Dim>& Order, bool normalize);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Sobel filter is used within edge detection algorithms where it creates an image emphasizing edges.
	///
	/// @tparam	T	Generic type parameter of image.
	/// @sa		DesignSobelKernel

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageSobel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Sobel operator
		///
		/// @param         	input		 	The input image
		/// @param         	output		 	The output image
		/// @param 		   	kernelRadius 	The sobel kernel radius.
		/// @param 		   	Order		 	The differential order.
		/// @param 		   	normalize	 	If true, normalizes the sum of kernels to be 1.
		/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.

		static void execute(Image<T, 2>* input, Image<float, 2>* output, int kernelRadius, const Vector<int, 2>& Order, bool normalize, ScratchBuffer<T, 2>* scratchBuffer = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Sobel operator
		///
		/// @param         	input		 	The input image
		/// @param         	output		 	The output image
		/// @param 		   	kernelRadius 	The sobel kernel radius.
		/// @param 		   	Order		 	The differential order.
		/// @param 		   	normalize	 	If true, normalizes the sum of kernels to be 1.
		/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.

		static void execute(Image<T, 3>* input, Image<float, 3>* output, int kernelRadius, const Vector<int, 3>& Order, bool normalize, ScratchBuffer<T, 3>* scratchBuffer = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Sobel filter is used within edge detection algorithms where it creates an image emphasizing edges.
/// 		Sobel is the most representative operator among differential operators, so it should have a flexible generation function.
/// 		Various kernels can be created by setting the kernel size, differential order, normalization, etc.
/// 		
/// @tparam	T  		Generic type parameter of image.
/// @tparam	Dim		Dimension of image
/// 			
/// @param         	input		 	The input image
/// @param         	output		 	The output image
/// @param 		   	kernelRadius 	The sobel kernel radius.
/// @param 		   	Order		 	The differential order.
/// @param 		   	normalize	 	If true, normalizes the sum of kernels to be 1.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
/// 
/// @sa		DesignSobelKernel
/// @sa		ImageSobel

template <typename T, uint Dim>
inline void rgImageSobel(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, int kernelRadius, const rg::Vector<int, Dim>& Order, bool normalize, rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr)
{
	rg::ImageSobel<T>::execute(input, output, kernelRadius, Order, normalize, scratchBuffer);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Sobel filter is used within edge detection algorithms where it creates an image emphasizing edges.
/// 		Sobel is the most representative operator among differential operators, so it should have a flexible generation function.
/// 		Various kernels can be created by setting the kernel size, differential order, normalization, etc.
/// 		
/// @tparam	T  		Generic type parameter of image.
/// @tparam	Dim		Dimension of image
/// 			
/// @param         	input		 	The input image
/// @param 		   	kernelRadius 	The sobel kernel radius.
/// @param 		   	Order		 	The differential order.
/// @param 		   	normalize	 	If true, normalizes the sum of kernels to be 1.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
///
/// @return	A rg::Image&lt;T,Dim&gt; point object
/// 
/// @sa		DesignSobelKernel
/// @sa		ImageSobel


template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageSobel(rg::Image<T, Dim>* input, int kernelRadius, const rg::Vector<int, Dim>& Order, bool normalize, rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID(), false);
	rg::ImageSobel<T>::execute(input, output.get(), kernelRadius, Order, normalize, scratchBuffer);
	return output;
}
