///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageScharr.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include <array>
#include "RgImageConvolve.h"
#include "RgImageConvolveSeparable.h"
namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Creates Scharr derivative kernels.
	///
	/// Scharr is a fixed 3x3 derivative operator designed to improve rotational symmetry over Sobel
	/// for first-order image gradients. This implementation supports only first derivatives, so exactly
	/// one axis in @c order must be set to 1 and the others must be 0.
	///
	/// @tparam Dim	Image dimension.
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignScharrKernel
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates an N-dimensional dense Scharr kernel.
		///
		/// @param order		Derivative order. Exactly one component must be 1.
		/// @param normalize	If true, scales the response by 1/32 for 2D/3D separable construction.
		static ConvolutionKernel<Dim> create(const Vector<int, Dim>& order, bool normalize);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates separable 1D Scharr kernels.
		///
		/// @param order		Derivative order. Exactly one component must be 1.
		/// @param normalize	If true, scales the derivative response to the conventional normalized form.
		static std::array<ConvolutionKernel<1>, Dim> createSeparable(const Vector<int, Dim>& order, bool normalize);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Scharr derivative filter.
	///
	/// This filter applies the fixed Scharr operator to compute a first derivative along one axis.
	/// It is typically used for edge detection and gradient estimation when better isotropy than Sobel
	/// is desired.
	///
	/// @tparam T	Input pixel type.
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageScharr
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the 2D Scharr filter.
		///
		/// @param input			Input image.
		/// @param output		Output image in float precision.
		/// @param order			Derivative order. Exactly one component must be 1.
		/// @param normalize		If true, normalizes the derivative scale.
		/// @param scratchBuffer	(Optional) Scratch buffer for separable convolution reuse.
		static void execute(Image<T, 2>* input, Image<float, 2>* output, const Vector<int, 2>& order, bool normalize, ScratchBuffer<T, 2>* scratchBuffer = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the 3D Scharr filter.
		///
		/// @param input			Input image.
		/// @param output		Output image in float precision.
		/// @param order			Derivative order. Exactly one component must be 1.
		/// @param normalize		If true, normalizes the derivative scale.
		/// @param scratchBuffer	(Optional) Scratch buffer for separable convolution reuse.
		static void execute(Image<T, 3>* input, Image<float, 3>* output, const Vector<int, 3>& order, bool normalize, ScratchBuffer<T, 3>* scratchBuffer = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies the Scharr filter to an existing output image.
///
/// @param input			Input image.
/// @param output		Output image in float precision.
/// @param order			Derivative order. Exactly one component must be 1.
/// @param normalize		If true, normalizes the derivative scale.
/// @param scratchBuffer	(Optional) Scratch buffer.
///
/// @tparam T		Input pixel type.
/// @tparam Dim	Image dimension.
template <typename T, uint Dim>
inline void rgImageScharr(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, const rg::Vector<int, Dim>& order, bool normalize, rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr)
{
	rg::ImageScharr<T>::execute(input, output, order, normalize, scratchBuffer);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Creates a new float image and applies the Scharr filter.
///
/// @param input			Input image.
/// @param order			Derivative order. Exactly one component must be 1.
/// @param normalize		If true, normalizes the derivative scale.
/// @param scratchBuffer	(Optional) Scratch buffer.
///
/// @return	New float image containing the Scharr response.
///
/// @tparam T		Input pixel type.
/// @tparam Dim	Image dimension.
template <typename T, uint Dim>
inline typename rg::Image<float, Dim>::Pointer rgImageScharr(rg::Image<T, Dim>* input, const rg::Vector<int, Dim>& order, bool normalize, rg::ScratchBuffer<T, Dim>* scratchBuffer = nullptr)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID(), false);
	rg::ImageScharr<T>::execute(input, output.get(), order, normalize, scratchBuffer);
	return output;
}
