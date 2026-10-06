///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFFT1D.h

#pragma once
#include "RgImageFFTCommon.h"

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @tparam T	Type of image (float or complex)
	/// @tparam Dim Dimension of image
	/// @brief	A 1 Dimensional Fast Fourier Transform api.
	/// 		Computes the discrete Fourier transform (DFT) of the input image using a fast Fourier transform (FFT) algorithm.
	/// 		The frequency domain data is represented by a complex image.
	/// 		It is possible to convert between Real to Complex and Complex to Complex areas.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageFFT1D
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param           inputImage 	The input image. 
		/// @param           outputImage	The output frequency-domain image.

		static void forward_transform(Image<T, Dim>* inputImage, Image<RgComplex, Dim>* outputImage);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param           inputImage 	The input frequency-domain image.
		/// @param           outputImage	The output image.

		static void inverse_transform(Image<RgComplex, Dim>* inputImage, Image<T, Dim>* outputImage);
	};
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	1 Dimensional forward FFT
/// 		The input/output image is an n-dimensional image, and 1D DFT is computed for every row.
///
/// @tparam	T  	Input image pixel format
/// @tparam	Dim	Dimension of image.
///
/// @param           input 	The input.
/// @param           output	The output.
template <typename T, uint Dim>
void rgFFT1D(rg::Image<T, Dim>* input, rg::Image<RgComplex, Dim>* output)
{
	rg::ImageFFT1D<T, Dim>::forward_transform(input, output);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	1 Dimensional forward FFT 
/// 		The input/output image is an n-dimensional image, and 1D DFT is computed for every row.
///
/// @tparam			T  		Input image pixel format
/// @tparam			Dim		Dimension of image.
/// 						
/// @param          input	The input.
///
/// @return	A rg::Image::Pointer.


template <typename T, uint Dim>
typename rg::Image<RgComplex, Dim>::Pointer rgFFT1D(rg::Image<T, Dim>* input)
{
	typename rg::Image<RgComplex, Dim>::Pointer output = rg::Image<RgComplex, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageFFT1D<T, Dim>::forward_transform(input, output.get());
	return output;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	1 Dimensional Inverse FFT 
/// 		The input/output image is an n-dimensional image, and 1D DFT is computed for every row.
///
/// @tparam			T  		Output image pixel format
/// @tparam			Dim		Dimension of image.
/// @param          input 	The input.
/// @param          output	The output.
/// 						
template <typename T, uint Dim>
void rgIFFT1D(rg::Image<RgComplex, Dim>* input, rg::Image<T, Dim>* output)
{
	rg::ImageFFT1D<T, Dim>::inverse_transform(input, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	1 Dimensional Inverse FFT 
/// 		The input/output image is an n-dimensional image, and 1D DFT is computed for every row.
///
/// @tparam		T  		Output image pixel format
/// @tparam		Dim		Dimension of image.
/// @param      input	The input.
///
/// @return	A rg::Image::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgIFFT1D(rg::Image<RgComplex, Dim>* input)
{
	typename rg::Image<T, Dim>::Pointer output = rg::Image<T, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageFFT1D<T, Dim>::inverse_transform(input, output.get());
	return output;
}

