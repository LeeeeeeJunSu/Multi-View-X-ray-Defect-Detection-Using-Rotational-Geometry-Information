///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBilateral.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	/// @ingroup IPClass
	/// @brief	A ImageBilateral filter api.
	/// 		A bilateral filter is a non-linear, edge-preserving, and noise-reducing smoothing filter for images. 
	/// 		It replaces the intensity of each pixel with a weighted average of intensity values from nearby pixels. This weight can be based on a Gaussian distribution. Crucially, the weights depend not only on Euclidean distance of pixels, but also on the radiometric differences (e.g., range differences, such as color intensity, depth distance, etc.). This preserves sharp edges.
	/// 		
	/// @sa @ref Ip3_Smoothing_Bilateral "Bilateral Filter"
	/// 		
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageBilateral
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes bilateral filter
		///
		/// @param			src				source image 
		/// @param 		   	spatialSigma	The spatial sigma. (Euclidean domain)
		/// @param 		   	rangeSigma  	The range sigma. (Intensity domain)
		/// @param 		   	radius			The Kernel radius.
		/// @param dst		destination image .

		static void execute(rg::Image<T, Dim>* src, float spatialSigma, float rangeSigma, int radius, rg::Image<T, Dim>* dst, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the separable operation
		///
		/// @param src		source image 
		/// @param 		   	spatialSigma	The spatial sigma. (Euclidean domain)
		/// @param 		   	rangeSigma  	The range sigma. (Intensity domain)
		/// @param 		   	radius			The Kernel radius.
		/// @param			dst				destination image .
		/// @param			buffer			(Optional) The buffer.

		static void executeSeparable(rg::Image<T, Dim>* src, float spatialSigma, float rangeSigma, int radius, rg::Image<T, Dim>* dst, ScratchBuffer<T, Dim>* buffer = nullptr, Stream* s = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 A bilateral filter is a non-linear, edge-preserving, and noise-reducing smoothing filter for images.
/// 		It replaces the intensity of each pixel with a weighted average of intensity values from nearby pixels. This weight can be based on a Gaussian distribution. Crucially, the weights depend not only on Euclidean distance of pixels, but also on the radiometric differences (e.g., range differences, such as color intensity, depth distance, etc.). This preserves sharp edges.
///
/// @param			src				If non-null, source for the.
/// @param 		   	spatialSigma	The spatial sigma. (Euclidean domain)
/// @param 		   	rangeSigma  	The range sigma. (Intensity domain)
/// @param 		   	radius			The Kernel radius.
/// @param			output			The output.
/// @param			buffer			(Optional) The scratch buffer.
/// 				
template <typename T, uint Dim>
void rgImageBilateral(rg::Image<T, Dim>* src, float spatialSigma, float rangeSigma, int radius, rg::Image<T, Dim>* output, rg::ScratchBuffer<T, Dim>* buffer = nullptr, rg::Stream* s = nullptr)
{
	if(nullptr == buffer)
		rg::ImageBilateral<T, Dim>::execute(src, spatialSigma, rangeSigma, radius, output, s);
	else
		rg::ImageBilateral<T, Dim>::executeSeparable(src, spatialSigma, rangeSigma, radius, output, buffer, s);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 A bilateral filter is a non-linear, edge-preserving, and noise-reducing smoothing filter for images.
/// 		It replaces the intensity of each pixel with a weighted average of intensity values from nearby pixels. This weight can be based on a Gaussian distribution. Crucially, the weights depend not only on Euclidean distance of pixels, but also on the radiometric differences (e.g., range differences, such as color intensity, depth distance, etc.). This preserves sharp edges.
///
/// @param			src				If non-null, source for the.
/// @param 		   	spatialSigma	The spatial sigma. (Euclidean domain)
/// @param 		   	rangeSigma  	The range sigma. (Intensity domain)
/// @param 		   	radius			The Kernel radius.
/// @param			buffer			(Optional) The scratch buffer.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageBilateral(rg::Image<T, Dim>* src, float spatialSigma, float rangeSigma, int radius, rg::ScratchBuffer<T, Dim>* buffer = nullptr)
{
	auto output = src->copy(RgCopyNoPixels);
	rgImageBilateral(src, spatialSigma, rangeSigma, radius, output.get(), buffer);
	return output;
}