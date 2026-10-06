///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgFFTImageButterworthFilter.h

#pragma once
#include "RgImageFFT2D.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A FFTDesignButterworthFilter api.
	/// 		Butterworth Lowpass Filter (BLPF) is used for image smoothing in the frequency domain.
	///			It removes high-frequency noise from a digital image and preserves low-frequency components.
	/// 		
	/// @image html "RgFFTImageButterworthFilter_Order.png" width=800px
	/// @image latex "RgFFTImageButterworthFilter_Order.png" width=0.8\textwidth
	/// 	   
	/// @sa		@ref Ip3_06
	/// 		
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API FFTDesignButterworthFilter
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	 Create a Lowpass Filter Kernel and store it in the output image buffer.
		///
		/// @param 		   	cutoff	The cutoff. Enter a different value according to the image size
		/// @param 		   	order 	The order. The larger the Order value, the sharper it decreases. Ringing Artifact can occur from n > 2. order is suitable between 1 and 10
		/// @param        	output	The output.

		static void designLowpassFilter(float cutoff, int order, Image<float, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create a Highpass Filter Kernel and store it in the output image buffer.
		/// 		Butterworth Highpass Filter (BHPF) is used for image sharpening in the frequency domain. 
		/// 		Image Sharpening is a technique to enhance the fine details and highlight the edges in a digital image. 
		/// 		It removes low-frequency components from an image and preserves high-frequency components.
		/// 		
		/// 		This Butterworth highpass filter is the reverse operation of the Butterworth lowpass filter. 
		/// 		It can be determined using the relation-  BHPF(u, v) = 1- BLPF(u, v)
		///
		/// @param 		   	cutoff	The cutoff frequency. Enter a different value according to the image size
		/// @param 		   	order 	The order. The larger the Order value, the sharper it decreases. Ringing Artifact can occur from n > 2. order is suitable between 1 and 10
		/// @param        	output	The output.

		static void designHighpassFilter(float cutoff, int order, Image<float, Dim>* output);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design butterworth lowpass filter
///
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
/// @param        	output	The output.

template <uint Dim>
void rgFFTDesignButterworthLowpassFilter(float cutoff, int order, rg::Image<float, Dim>* output)
{
	rg::FFTDesignButterworthFilter<Dim>::designLowpassFilter(cutoff, order, output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design butterworth highpass filter
///
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
/// @param        	output	The output.
template <uint Dim>
void rgFFTDesignButterworthHighpassFilter(float cutoff, int order, rg::Image<float, Dim>* output)
{
	rg::FFTDesignButterworthFilter<Dim>::designHighpassFilter(cutoff, order, output);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design butterworth lowpass filter
///
/// @param 		   	cutoff 	The cutoff.
/// @param 		   	order  	The order.
/// @param        	size   	The size.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	(Optional) Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.
template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTDesignButterworthLowpassFilter(float cutoff, int order, rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(memType, size, devID);
	rg::FFTDesignButterworthFilter<Dim>::designLowpassFilter(cutoff, order, output.get());
	return output;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design butterworth highpass filter
///
/// @param 		   	cutoff 	The cutoff.
/// @param 		   	order  	The order.
/// @param        	size   	The size.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	(Optional) Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.
template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTDesignButterworthHighpassFilter(float cutoff, int order, rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(memType, size, devID);
	rg::FFTDesignButterworthFilter<Dim>::designHighpassFilter(cutoff, order, output.get());
	return output;
}





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image butterworth lowpass filter
///
/// @param        	input 	The input.
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
/// @param        	output	The output.
template <uint Dim>
void rgFFTImageButterworthLowpassFilter(rg::Image<float, Dim>* input, float cutoff, int order, rg::Image<float, Dim>* output)
{
	typename rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignButterworthFilter<Dim>::designLowpassFilter(cutoff, order, filter.get());

	typename rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image butterworth highpass filter
///
/// @param        	input 	The input.
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
/// @param        	output	The output.
template <uint Dim>
void rgFFTImageButterworthHighpassFilter(rg::Image<float, Dim>* input, float cutoff, int order, rg::Image<float, Dim>* output)
{
	typename rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignButterworthFilter<Dim>::designHighpassFilter(cutoff, order, filter.get());

	typename rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image butterworth lowpass filter
///
/// @param        	input 	The input.
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.
template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTImageButterworthLowpassFilter(rg::Image<float, Dim>* input, float cutoff, int order)
{
	typename rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	typename rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignButterworthFilter<Dim>::designLowpassFilter(cutoff, order, filter.get());

	typename rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image butterworth highpass filter
///
/// @tparam	Dim	Dimension of image.
/// @param        	input 	The input.
/// @param 		   	cutoff	The cutoff.
/// @param 		   	order 	The order.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.

template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTImageButterworthHighpassFilter(rg::Image<float, Dim>* input, float cutoff, int order)
{
	typename rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	typename rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignButterworthFilter<Dim>::designHighpassFilter(cutoff, order, filter.get());

	typename rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output.get());
	return output;
}