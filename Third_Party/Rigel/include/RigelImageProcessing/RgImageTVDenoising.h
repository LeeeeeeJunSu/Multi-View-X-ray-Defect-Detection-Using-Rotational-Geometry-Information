///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageTVDenoising.h

#pragma once


namespace rg
{
	template <uint Dim>
	struct TVScratchBuffer{
		typename Image<Vector<float, Dim>, Dim>::Pointer pxy;
		typename Image<float, Dim>::Pointer pu;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	TV (Total Variation) is an algorithm that can effectively remove noise in a flat region while preserving the edge region relatively well. 
	/// 		Internally, we try to restore the original ideal signal without noise from the noisy image by using variational optimization. 
	/// 		Since it is an algorithm that uses optimization, the optimal solution is found through several iterations, so the amount of computation is high.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Type of the dim.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageTVDenoising
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes TV denoising
		///
		/// @param  input		  	The input image.
		/// @param 	iteration	  	The iteration.
		/// @param 	lambda		  	The TV regularization weight.
		/// @param  output		  	The output image.
		/// @param  scratchBuffer 	(Optional) If non-null, buffer for scratch data.

		static void execute(Image<T, Dim>* input, uint iteration, float lambda, Image<T, Dim>* output, TVScratchBuffer<Dim>* scratchBuffer = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates scratch buffer to improve performance.
		///
		/// @param  size   	The size.
		/// @param 	memType	Type of the memory.
		/// @param 	devID  	Identifier for the device.
		///
		/// @return	The new scratch buffer.

		static TVScratchBuffer<Dim> createScratchBuffer(rg::Size<uint, Dim>&size, RgMemType memType, int devID);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	TV (Total Variation) is an algorithm that can effectively remove noise in a flat region while preserving the edge region relatively well. 
/// 		Internally, we try to restore the original ideal signal without noise from the noisy image by using variational optimization. 
/// 		Since it is an algorithm that uses optimization, the optimal solution is found through several iterations, so the amount of computation is high.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// @param         	inputImage	  	The input image.
/// @param 		   	iteration	  	The iteration.
/// @param 		   	lambda		  	The TV regularization weight.
/// @param         	outputImage   	The output image.
/// @param         	scratchBuffer 	(Optional) If non-null, buffer for scratch data.

template <typename T, uint Dim>
void rgImageTVDenoising(rg::Image<T, Dim>* inputImage, uint iteration, float lambda, rg::Image<T, Dim>* outputImage, rg::TVScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	rg::ImageTVDenoising<T, Dim>::execute(inputImage, iteration, lambda, outputImage, scratchBuffer);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	TV (Total Variation) is an algorithm that can effectively remove noise in a flat region while preserving the edge region relatively well. 
/// 		Internally, we try to restore the original ideal signal without noise from the noisy image by using variational optimization. 
/// 		Since it is an algorithm that uses optimization, the optimal solution is found through several iterations, so the amount of computation is high.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// @param         	inputImage	  	The input image.
/// @param 		   	iteration	  	The iteration.
/// @param 		   	lambda		  	The TV regularization weight.
/// @param         	scratchBuffer 	(Optional) If non-null, buffer for scratch data.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image..

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageTVDenoising(rg::Image<T, Dim>* inputImage, uint iteration, float lambda, rg::TVScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageTVDenoising<T, Dim>::execute(inputImage, iteration, lambda, output.get(), scratchBuffer);
	return output;
}
