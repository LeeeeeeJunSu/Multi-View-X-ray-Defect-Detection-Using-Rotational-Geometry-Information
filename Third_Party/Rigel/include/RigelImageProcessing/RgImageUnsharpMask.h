///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageUnsharpMask.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgImageGaussianBlur.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Spatial-domain unsharp mask filter.
	///
	/// The filter first generates a blurred image, extracts the high-frequency detail component
	/// by subtracting the blur from the input, optionally suppresses weak detail by a smoothstep gain,
	/// and adds the amplified detail back to the input image.
	/// Internal intermediate images can be reused by passing a scratch buffer. This is recommended
	/// for real-time pipelines such as camera processing loops to avoid repeated temporary allocation.
	///
	/// @code
	/// detail = input - gaussianBlur(input)
	/// output = input + amount * detail
	/// @endcode
	///
	/// @tparam T	Pixel type.
	/// @tparam Dim	Image dimension.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageUnsharpMask
	{
	public:
		struct Param
		{
			Vector<float, Dim> sigma = Vector<float, Dim>(1.0f);
			Size<uint, Dim> kernelSize = Size<uint, Dim>();
			float amount = 1.0f;
			/// Smooth threshold upper bound. When abs(detail) reaches this value, the gain becomes 1.
			/// When set to 0, no detail suppression is applied.
			float threshold = 0.0f;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the unsharp mask filter.
		///
		/// @param	input        	The input image.
		/// @param	output       	The output image.
		/// @param	param        	Filter parameters.
		/// @param	scratchBuffer	(Optional) Reusable float scratch images. If null, an internal
		///                         scratch buffer is created once for this call. The buffer uses
		///                         four float images for input cast, blurred image, threshold mask,
		///                         and detail image reuse.

		static void execute(Image<T, Dim>* input, Image<T, Dim>* output, const Param& param = Param(), ScratchBufferN<float, Dim, 4>* scratchBuffer = nullptr);
	};
}


template <typename T, uint Dim>
inline void rgImageUnsharpMask(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	const typename rg::ImageUnsharpMask<T, Dim>::Param& param = typename rg::ImageUnsharpMask<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 4>* scratchBuffer = nullptr)
{
	rg::ImageUnsharpMask<T, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageUnsharpMask(
	rg::Image<T, Dim>* input,
	const typename rg::ImageUnsharpMask<T, Dim>::Param& param = typename rg::ImageUnsharpMask<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 4>* scratchBuffer = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageUnsharpMask<T, Dim>::execute(input, output.get(), param, scratchBuffer);
	return output;
}

template <typename T, uint Dim>
inline void rgImageUnsharpMask(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	float sigma,
	float amount = 1.0f,
	float threshold = 0.0f,
	uint kernelSize = 0,
	rg::ScratchBufferN<float, Dim, 4>* scratchBuffer = nullptr)
{
	typename rg::ImageUnsharpMask<T, Dim>::Param param;
	param.sigma = rg::Vector<float, Dim>(sigma);
	param.kernelSize = rg::Size<uint, Dim>(kernelSize);
	param.amount = amount;
	param.threshold = threshold;
	rg::ImageUnsharpMask<T, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageUnsharpMask(
	rg::Image<T, Dim>* input,
	float sigma,
	float amount = 1.0f,
	float threshold = 0.0f,
	uint kernelSize = 0,
	rg::ScratchBufferN<float, Dim, 4>* scratchBuffer = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rgImageUnsharpMask(input, output.get(), sigma, amount, threshold, kernelSize, scratchBuffer);
	return output;
}
