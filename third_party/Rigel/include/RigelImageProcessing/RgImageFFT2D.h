///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFFT2D.h

#pragma once
#include "RgImageFFTCommon.h"






namespace rg
{
	rgPointerDeclaration(FFTPlan);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A 2 Dimensional Fast Fourier Transform api.
	/// 		Computes the discrete Fourier transform (DFT) of the input image using a fast Fourier transform (FFT) algorithm.
	/// 		The frequency domain data is represented by a complex image.
	/// 		It is possible to convert between Real to Complex and Complex to Complex areas.
	/// 		
	class RIGELIMAGEPROCESSING_API ImageFFT2D
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a plan
		/// 		FFTPlan is intermediate data required in the FFT process.
		/// 		If it is necessary to repeatedly process FFT for images of the same size/type, 
		/// 		it is possible to obtain a significant performance improvement if it is created 
		/// 		in advance and transmitted repeatedly.
		///
		/// @param          image	The image.
		///
		/// @return	The new plan.

		static FFTPlanPtr createPlan(Image<RgComplex, 2>* image);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<uchar, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<float, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<ushort, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<short, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (Real to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<RgHalf, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Forward FFT (complex to complex)
		///
		/// @param          inputImage 	The input image.
		/// @param          outputImage	The output image.
		/// @param          plan	   	The plan.

		static void forward_transform(Image<RgComplex, 2>* inputImage, Image<RgComplex, 2>* outputImage, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<uchar, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<float, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<ushort, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<short, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Real)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<RgHalf, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);




		///-------------------------------------------------------------------------------------------------
		/// @brief	Perform Inverse FFT (Complex to Complex)
		///
		/// @param          inputImage			The input image.
		/// @param          outputImage			The output image.
		/// @param 		   	inplaceOperation	True to inplace operation.
		/// @param          plan				The plan.

		static void inverse_transform(Image<RgComplex, 2>* inputImage, Image<RgComplex, 2>* outputImage, bool inplaceOperation, FFTPlan* plan);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform Forward FFT
///
/// @tparam	T	Generic type parameter.
/// @param       input 	The input.
/// @param       output	The output.
/// @param       plan  	(Optional) The plan.

template <typename T>
inline void rgFFT2D(rg::Image<T, 2>* input, rg::Image<RgComplex, 2>* output, rg::FFTPlan* plan = nullptr)
{
	rg::ImageFFT2D::forward_transform(input, output, plan);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform Forward FFT
///
/// @tparam	T	Generic type parameter.
/// @param       input	The input.
/// @param       plan 	(Optional) The plan.
///
/// @return	A rg::Image&lt;RgComplex,2&gt; object poiner.

template <typename T>
inline typename rg::Image<RgComplex, 2>::Pointer rgFFT2D(rg::Image<T, 2>* input, rg::FFTPlan* plan = nullptr)
{
	typename rg::Image<RgComplex, 2>::Pointer output = rg::Image<RgComplex, 2>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageFFT2D::forward_transform(input, output.get(), plan);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform Inverse FFT
///
/// @tparam	T	Generic type parameter.
/// @param       input				The input.
/// @param       output				The output.
/// @param 		   	inplaceOperation	(Optional) True to inplace operation.
/// @param       plan				(Optional) The plan.

template <typename T>
inline void rgIFFT2D(rg::Image<RgComplex, 2>* input, rg::Image<T, 2>* output, bool inplaceOperation = true, rg::FFTPlan* plan = nullptr)
{
	rg::ImageFFT2D::inverse_transform(input, output, inplaceOperation, plan);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Perform Inverse FFT
///
/// @tparam	T	Generic type parameter.
/// @param       input				The input.
/// @param 		   	inplaceOperation	(Optional) True to inplace operation.
/// @param       plan				(Optional) The plan.
///
/// @return	A rg::Image&lt;T,2&gt; object poiner.

template <typename T = float>
inline typename rg::Image<T, 2>::Pointer rgIFFT2D(rg::Image<RgComplex, 2>* input, bool inplaceOperation = true, rg::FFTPlan* plan = nullptr)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageFFT2D::inverse_transform(input, output.get(), inplaceOperation, plan);
	return output;
}