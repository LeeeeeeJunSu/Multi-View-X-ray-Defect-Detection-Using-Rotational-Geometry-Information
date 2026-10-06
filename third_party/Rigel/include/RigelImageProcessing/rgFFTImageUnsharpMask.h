///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\rgFFTImageUnsharpMask.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RigelCore/RgComplex.hpp"


namespace rg
{	
	/// @ingroup IPClass
	/// @brief	A FFTImageUnsharpMask api.
	/// 		Unsharp mask filtering in frequency domain.
	/// 		The main idea of unsharp masking is that image blurring takes away details from an image, 
	/// 		but if we add those details back to the image scaled by a certain factor, the details would be 
	/// 		enchanced and we get a "sharper" image
	/// 		
	/// @image html "rgFFTImageUnsharpMask_Formula.png"
	/// @image latex "rgFFTImageUnsharpMask_Formula.png" width=0.3\textwidth
	/// 	   
	/// @sa		@ref Ip3_06
	/// 		
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API FFTImageUnsharpMask
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param			input					the input.
		/// @param			amplificationFactor 	The amplification factor(sharpening amount) that greater than 1.
		/// @param			normalizedKernelSize	Size of the normalized kernel (Blurring factor). This value is set within the range of 0 to 1.
		/// @param			output					the output.
		/// @param        	scratch					(Optional) The scratch buffer

		static void execute(rg::Image<T, Dim>* input,
			float amplificationFactor,		
			float normalizedKernelSize,	
			rg::Image<T, Dim>* output,
			rg::ScratchBuffer<RgComplex, Dim>* scratch = nullptr);
	};


}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image unsharp mask filtering in frequency domain
///
/// @param        	input					The input.
/// @param 		   	amplificationFactor 	The amplification factor.
/// @param 		   	normalizedKernelSize	Size of the normalized kernel.
/// @param        	output					The output.
/// @param        	scratch					(Optional) The scratch.
template <typename T, uint Dim>
void rgFFTImageUnsharpMask(
	rg::Image<T, Dim>* input,
	float amplificationFactor,
	float normalizedKernelSize,		// 0.0 ~ 1.0
	rg::Image<T, Dim>* output,
	rg::ScratchBuffer<RgComplex, Dim>* scratch = nullptr)
{
	rg::FFTImageUnsharpMask<T, Dim>::execute(input, amplificationFactor, normalizedKernelSize, output, scratch);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image unsharp mask filtering in frequency domain
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param        	input					The input.
/// @param 		   	amplificationFactor 	The amplification factor.
/// @param 		   	normalizedKernelSize	Size of the normalized kernel.
/// @param        	scratch					(Optional) The scratch.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgFFTImageUnsharpMask(
	rg::Image<T, Dim>* input,
	float amplificationFactor,
	float normalizedKernelSize,		// 0.0 ~ 1.0
	rg::ScratchBuffer<RgComplex, Dim>* scratch = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::FFTImageUnsharpMask<T, Dim>::execute(input, amplificationFactor, normalizedKernelSize, output.get(), scratch);
	return output;
}




