///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGaussianBlur.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgImageConvolve.h"
#include "RgImageConvolveSeparable.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	The Gaussian filter is the most widely used filter among the linear smoothing filters and is very useful.
	/// 		To perform GaussianBlur, Convolution can be performed by using the ImageGaussianBlur convenience object or 
	/// 		by creating a kernel by the user. At this time, the kernel is created using the DesignGaussianKernel class.
	/// 		
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"


	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignGaussianKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Two parameters, sigma and size, are needed to configure the Gaussian kernel.
		///
		/// @param	sigma	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param	size 	The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> create(float sigma, uint size = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new ConvolutionKernel&lt;Dim&gt;
		/// 		This is an overloaded version that allows you to set a separate sigma and size for each dimension
		///
		/// @param	sigma	  	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param	size	  	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> create(const Vector<float,Dim> & sigma, const Size<uint, Dim> & size = Size<uint,Dim>());

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a separable 1D convolution kernels
		/// 		Since the Gaussian Kernel is a separable kernel, it can be expressed as multiple 1D kernels.
		///
		/// @param	sigma	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param	size 	The kernel size.
		///
		/// @return	The new separable kernel array.

		static std::array<ConvolutionKernel<1>, Dim> createSeparable(float sigma, uint size);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a separable 1D convolution kernels
		/// 		Since the Gaussian Kernel is a separable kernel, it can be expressed as multiple 1D kernels.
		///
		/// @param	sigma	  	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param	size	  	(Optional) The kernel size.
		///
		/// @return	The new separable kernel array

		static std::array<ConvolutionKernel<1>, Dim> createSeparable(const Vector<float, Dim> & sigma, const Size<uint, Dim> & size = Size<uint, Dim>());
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	The Gaussian filter is the most widely used filter among the linear smoothing filters and is very useful. 
	/// 		Gaussian filtering applies a normalized Gaussian kernel to each point in the input array and then sets the sum of them as output pixels.
	///
	/// @tparam T1 Generic type parameter for input image.
	/// @tparam	T2 Generic type parameter for output image.
	/// 			
	/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"
	template <typename T1, typename T2>
	class RIGELIMAGEPROCESSING_API ImageGaussianBlur
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Smoothing operation is performed using Gaussian Kernel.
		/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
		///
		/// @param         	input		 	The input image
		/// @param         	output		 	The output image.
		/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
		/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.

		static void execute(rg::Image<T1, 1>* input, rg::Image<T2, 1>* output, const Vector<float, 1>& sigma, const Size<uint, 1>& size = Size<uint, 1>(), ScratchBuffer<T1, 1>* scratchBuffer = nullptr, MaskImage<1>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Smoothing operation is performed using Gaussian Kernel.
		/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
		///
		/// @param         	input		 	The input image
		/// @param         	output		 	The output image.
		/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
		/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.

		static void execute(rg::Image<T1, 2>* input, rg::Image<T2, 2>* output, const Vector<float, 2>& sigma, const Size<uint, 2>& size = Size<uint, 2>(), ScratchBuffer<T1, 2>* scratchBuffer = nullptr, MaskImage<2>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Smoothing operation is performed using Gaussian Kernel.
		/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
		///
		/// @param         	input		 	The input image
		/// @param         	output		 	The output image.
		/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
		/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
		/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.

		static void execute(rg::Image<T1, 3>* input, rg::Image<T2, 3>* output, const Vector<float, 3>& sigma, const Size<uint, 3>& size = Size<uint, 3>(), ScratchBuffer<T1, 3>* scratchBuffer = nullptr, MaskImage<3>* mask = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Smoothing operation is performed using Gaussian Kernel.
/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
///
/// @tparam	T1 Generic type parameter for input image.
/// @tparam	T2 Generic type parameter for output image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param         	output		 	The output image.
/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"
template <typename T1, typename T2, uint Dim>
void rgImageGaussianBlur(rg::Image<T1, Dim>* input, rg::Image<T2, Dim>* output, float sigma, uint size = 0, rg::ScratchBuffer<T1, Dim>* scratchBuffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageGaussianBlur<T1, T2>::execute(input, output, rg::Vector<float, Dim>(sigma), rg::Size<uint, Dim>(size), scratchBuffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Smoothing operation is performed using Gaussian Kernel.
/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"
template <typename T, uint Dim>
typename rg::Image<T,Dim>::Pointer rgImageGaussianBlur(rg::Image<T, Dim>* input, float sigma, uint size = 0, rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageGaussianBlur(input, output.get(), sigma, size, scratchBuffer, mask);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Smoothing operation is performed using Gaussian Kernel.
/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
///
/// @tparam	T1 Generic type parameter for input image..
/// @tparam	T2 Generic type parameter for output image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param         	output		 	The output image.
/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"
template <typename T1, typename T2, uint Dim>
void rgImageGaussianBlur(rg::Image<T1, Dim>* input, rg::Image<T2, Dim>* output, const rg::Vector<float, Dim>& sigma, const rg::Size<uint, Dim>& size = rg::Size<uint, Dim>(), rg::ScratchBuffer<T1, Dim>* scratchBuffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageGaussianBlur<T1, T2>::execute(input, output, sigma, size, scratchBuffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Smoothing operation is performed using Gaussian Kernel.
/// 		Separable convolution is performed by passing the scratch buffer. If the size of the kernel is large, it can help to improve performance.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param 		   	sigma		 	The shape of the Gaussian kernel is determined through the sigma value.
/// @param 		   	size		 	(Optional) The kernel size. If the size is set to 0, the value (6 sigma + 1) is used as the default value.
/// @param         	scratchBuffer	(Optional) If non-null, buffer for scratch data.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// @sa @ref Ip3_Smoothing_Gaussian "Gaussian Smoothing"
/// 	
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageGaussianBlur(rg::Image<T, Dim>* input, const rg::Vector<float, Dim>& sigma, const rg::Size<uint, Dim>& size = rg::Size<uint, Dim>(), rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rgImageGaussianBlur(input, output.get(), sigma, size, scratchBuffer, mask);
	return output;
}
