///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgFFTImageGaussianFilter.h

#pragma once
#include "RgImageFFT2D.h"


	
namespace rg
{
	/// @ingroup IPClass
	/// @brief	A FFTDesignGaussianFilter api.
	/// 		domain Gaussian Lowpass Filter (GLPF) is used for image smoothing in the frequency domain.
	///			It removes high-frequency noise from a digital image and preserves low-frequency components.
	///			
	/// @image html "RgFFTImageGaussianFilter_KernelShape.png" width=800px
	/// @image latex "RgFFTImageGaussianFilter_KernelShape.png" width=0.8\textwidth
	/// 		
	/// @sa		@ref Ip3_06
	/// 		
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API FFTDesignGaussianFilter
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Design lowpass filter and store it in the output image buffer.
		///
		/// @param 		   	sigma 	The sigma.
		/// @param        	output	The output.

		static void designLowpassFilter(const Vector<float, Dim>& sigma, Image<float, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Design highpass filter and store it in the output image buffer.
		///
		/// @param 		   	sigma 	The sigma.
		/// @param        	output	The output.

		static void designHighpassFilter(const Vector<float, Dim>& sigma, Image<float, Dim>* output);
	};
}


///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	FFT design gaussian lowpass filter
///
/// @param 		   	sigma 	The sigma.
/// @param        	output	The output.

template <uint Dim>
void rgFFTDesignGaussianLowpassFilter(const rg::Vector<float, Dim>& sigma, rg::Image<float, Dim>* output)
{
	rg::FFTDesignGaussianFilter<Dim>::designLowpassFilter(sigma, output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design gaussian highpass filter
///
/// @param 		   	sigma 	The sigma.
/// @param        	output	The output.

template <uint Dim>
void rgFFTDesignGaussianHighpassFilter(const rg::Vector<float, Dim>& sigma, rg::Image<float, Dim>* output)
{
	rg::FFTDesignGaussianFilter<Dim>::designHighpassFilter(sigma, output);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design gaussian lowpass filter
///
/// @param 		   	sigma  	The sigma.
/// @param        	size   	The size.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	(Optional) Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer
template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTDesignGaussianLowpassFilter(const rg::Vector<float, Dim>& sigma, rg::Size<uint, Dim>& size, RgMemType memType , int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(memType, size, devID);
	rg::FFTDesignGaussianFilter<Dim>::designLowpassFilter(sigma, output.get());
	return output;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT design gaussian highpass filter
///
/// @param 		   	sigma  	The sigma.
/// @param        	size   	The size.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	(Optional) Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer
template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTDesignGaussianHighpassFilter(const rg::Vector<float, Dim>& sigma, rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(memType, size, devID);
	rg::FFTDesignGaussianFilter<Dim>::designHighpassFilter(sigma, output.get());
	return output;
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image gaussian lowpass filter
///
/// @param        	input 	The input.
/// @param 		   	sigma 	The sigma.
/// @param        	output	The output.
template <uint Dim>
void rgFFTImageGaussianLowpassFilter(rg::Image<float, Dim>* input, const rg::Vector<float, Dim>& sigma, rg::Image<float, Dim>* output)
{
	rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignGaussianFilter<Dim>::designLowpassFilter(sigma, filter.get());

	rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image gaussian highpass filter
///
/// @param        	input 	The input.
/// @param 		   	sigma 	The sigma.
/// @param        	output	The output.
template <uint Dim>
void rgFFTImageGaussianHighpassFilter(rg::Image<float, Dim>* input, const rg::Vector<float, Dim>& sigma, rg::Image<float, Dim>* output)
{
	rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignGaussianFilter<Dim>::designHighpassFilter(sigma, filter.get());

	rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image gaussian lowpass filter
///
/// @param        	input	The input.
/// @param 		   	sigma	The sigma.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer

template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTImageGaussianLowpassFilter(rg::Image<float, Dim>* input, const rg::Vector<float, Dim>& sigma)
{
	rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignGaussianFilter<Dim>::designLowpassFilter(sigma, filter.get());

	rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT image gaussian highpass filter
///
/// @tparam	Dim	Dimension of image.
/// @param        	input	The input.
/// @param 		   	sigma	The sigma.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTImageGaussianHighpassFilter(rg::Image<float, Dim>* input, const rg::Vector<float, Dim>& sigma)
{
	rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::Image<float, Dim>::Pointer filter = input->copy(RgCopyNoPixels);
	rg::FFTDesignGaussianFilter<Dim>::designHighpassFilter(sigma, filter.get());

	rg::Image<complex, Dim>::Pointer freq = rgFFT2D(input);
	rg::mul(freq.get(), filter.get(), freq.get());
	rgIFFT2D(freq.get(), output.get());
	return output;
}