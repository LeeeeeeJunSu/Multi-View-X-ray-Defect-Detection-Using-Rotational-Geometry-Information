///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFFTShift.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Shift the zero frequency component (DC component) to the center of the spectrum
	///
	/// @tparam	Dim	Dimension of image
	/// @image html "ip_3_6_FourierTransform.jpg"
	/// @image latex "ip_3_6_FourierTransform.jpg" width=0.8\textwidth
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageFFTShift
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
		///
		/// @param       inputImage 	The input image.
		/// @param       outputImage	The output image.

		static void execute(Image<float, Dim>* inputImage, Image<float, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
		///
		/// @param       inputImage 	The input image.
		/// @param       outputImage	The output image.

		static void execute(Image<RgComplex, Dim>* inputImage, Image<RgComplex, Dim>* outputImage);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Perform the inverse transform of fftshift .
	/// 		Reorders the frequency-shifted Fourier transform image back to the original transform output. That is, ifftshift undoes the execution result of fftshift.
	///
	/// @tparam	Dim	Dimension of image
	/// @image html "ip_3_6_InverseFourierTransform.jpg"
	/// @image latex "ip_3_6_InverseFourierTransform.jpg" width=0.8\textwidth
	
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageIFFTShift
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform the inverse transform of fftshift .
		///
		/// @param       inputImage 	The input image.
		/// @param       outputImage	The output image.

		static void execute(Image<float, Dim>* inputImage, Image<float, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform the inverse transform of fftshift .
		///
		/// @param       inputImage 	The input image.
		/// @param       outputImage	The output image.

		static void execute(Image<RgComplex, Dim>* inputImage, Image<RgComplex, Dim>* outputImage);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Shift the zero frequency component (DC component) to the center of the spectrum
/// 		Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
///
/// @tparam	Dim	Dimension of image
/// @param       input 	The input.
/// @param       output	The output.

template <uint Dim>
void rgFFTShift(rg::Image<float, Dim>* input, rg::Image<float, Dim>* output){rg::ImageFFTShift<Dim>::execute(input, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Shift the zero frequency component (DC component) to the center of the spectrum
/// 		Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
///
/// @tparam		Dim		Dimension of image
/// @param      input 	The input.
/// @param      output	The output.

template <uint Dim>
void rgFFTShift(rg::Image<RgComplex, Dim>* input, rg::Image<RgComplex, Dim>* output) { rg::ImageFFTShift<Dim>::execute(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	FFT Shift the zero frequency component (DC component) to the center of the spectrum
/// 		Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
///
/// @tparam		Dim		Dimension of image
/// @param      input	The input.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.

template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgFFTShift(rg::Image<float, Dim>* input) { 
	typename rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageFFTShift<Dim>::execute(input, output.get()); 
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Shift the zero frequency component (DC component) to the center of the spectrum
/// 		Reorder the Fourier transformed image by moving the zero-frequency component to the center of the array.
///
/// @tparam		Dim		Dimension of image
/// @param      input	The input.
///
/// @return	A rg::Image&lt;RgComplex,Dim&gt; object pointer.

template <uint Dim>
typename rg::Image<RgComplex, Dim>::Pointer rgFFTShift(rg::Image<RgComplex, Dim>* input) { 
	typename rg::Image<RgComplex, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageFFTShift<Dim>::execute(input, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the inverse transform of fftshift .
///	 		Reorders the frequency-shifted Fourier transform image back to the original transform output. That is, ifftshift undoes the execution result of fftshift.
///
/// @tparam	Dim	Dimension of image
/// @param       input 	The input.
/// @param       output	The output.

template <uint Dim>
void rgIFFTShift(rg::Image<float, Dim>* input, rg::Image<float, Dim>* output) { rg::ImageIFFTShift<Dim>::execute(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the inverse transform of fftshift .
///	 		Reorders the frequency-shifted Fourier transform image back to the original transform output. That is, ifftshift undoes the execution result of fftshift.
///
/// @tparam		Dim		Dimension of image
/// @param      input 	The input.
/// @param      output	The output.

template <uint Dim>
void rgIFFTShift(rg::Image<RgComplex, Dim>* input, rg::Image<RgComplex, Dim>* output){rg::ImageIFFTShift<Dim>::execute(input, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the inverse transform of fftshift .
///	 		Reorders the frequency-shifted Fourier transform image back to the original transform output. That is, ifftshift undoes the execution result of fftshift.
///
/// @tparam		Dim		Dimension of image
/// @param      input	The input.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.

template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgIFFTShift(rg::Image<float, Dim>* input) {
	typename rg::Image<float, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageIFFTShift<Dim>::execute(input, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform the inverse transform of fftshift .
///	 		Reorders the frequency-shifted Fourier transform image back to the original transform output. That is, ifftshift undoes the execution result of fftshift.
///
/// @tparam		Dim		Dimension of image
/// @param      input	The input.
///
/// @return	A rg::Image&lt;RgComplex,Dim&gt; object pointer.

template <uint Dim>
typename rg::Image<RgComplex, Dim>::Pointer rgIFFTShift(rg::Image<RgComplex, Dim>* input) {
	typename rg::Image<RgComplex, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageIFFTShift<Dim>::execute(input, output.get());
	return output;
}

