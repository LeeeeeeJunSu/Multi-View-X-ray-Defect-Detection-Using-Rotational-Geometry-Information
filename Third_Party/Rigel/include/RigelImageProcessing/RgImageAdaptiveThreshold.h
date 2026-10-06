///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageAdaptiveThreshold.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPEnum
	/// @brief	Local adaptive thresholding method.
	enum AdaptiveThresholdMethod
	{
		AdaptiveThresholdMean,		///< Mean threshold. Uses the local mean directly as the threshold.
		AdaptiveThresholdBradley,	///< Bradley threshold. Uses mean * (1 - ratio).
		AdaptiveThresholdNiblack,	///< Niblack threshold. Uses mean + k * stddev.
		AdaptiveThresholdSauvola,	///< Sauvola threshold. Uses mean * (1 + k * (stddev / dynamicRange - 1)).
		AdaptiveThresholdWolfJolion,	///< Wolf-Jolion threshold. Uses mean + k * (stddev / dynamicRange - 1) * mean.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Adaptive local thresholding filter.
	///
	/// This filter computes a threshold for each pixel from statistics inside a local window.
	/// It is useful when illumination varies spatially and a single global threshold is not sufficient.
	///
	/// Supported methods:
	/// - Mean
	/// - Bradley
	/// - Niblack
	/// - Sauvola
	/// - Wolf-Jolion
	///
	/// The current implementation supports 2D directly. For 3D images, the operation is applied
	/// slice-wise as independent 2D thresholding along the Z direction.
	///
	/// References:
	/// - Bradley, D. and Roth, G., "Adaptive Thresholding Using the Integral Image", 2007.
	/// - Niblack, W., "An Introduction to Digital Image Processing", 1985.
	/// - Sauvola, J. and Pietikainen, M., "Adaptive document image binarization", 2000.
	///
	/// @tparam T		Pixel type.
	/// @tparam Dim	Image dimension.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageAdaptiveThreshold
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Adaptive threshold parameters.
		struct Param
		{
			/// Local window size in pixels.
			/// The threshold at each pixel is computed from the statistics inside this neighborhood.
			/// If a component is zero, an odd window size is selected automatically for that axis.
			Size<uint, Dim> windowSize = Size<uint, Dim>(15);

			/// Adaptive thresholding method.
			AdaptiveThresholdMethod method = AdaptiveThresholdSauvola;

			/// Bradley ratio term used by:
			/// threshold = mean * (1 - ratio)
			float ratio = 0.15f;

			/// Method-specific sensitivity constant used by Niblack and Sauvola.
			float k = 0.2f;

			/// Sauvola dynamic range constant R.
			/// Positive values are used as-is. Zero selects half of the current image intensity range.
			/// Negative values are invalid.
			float dynamicRange = 128.0f;

			/// Output value assigned when the pixel does not pass the local threshold.
			float lowValue = 0.0f;

			/// Output value assigned when the pixel passes the local threshold.
			float highValue = 1.0f;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes adaptive thresholding.
		///
		/// @param src		Input image.
		/// @param dst		Output image. Must match input size, memory type, and device.
		/// @param param	Adaptive threshold parameters.
		static void execute(Image<T, Dim>* src, Image<T, Dim>* dst, const Param& param = Param());
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies adaptive thresholding to an existing output image.
///
/// @param src		Input image.
/// @param dst		Output image.
/// @param param	Adaptive threshold parameters.
///
/// @tparam T		Pixel type.
/// @tparam Dim	Image dimension.
template <typename T, uint Dim>
inline void rgImageAdaptiveThreshold(rg::Image<T, Dim>* src, rg::Image<T, Dim>* dst, const typename rg::ImageAdaptiveThreshold<T, Dim>::Param& param = typename rg::ImageAdaptiveThreshold<T, Dim>::Param())
{
	rg::ImageAdaptiveThreshold<T, Dim>::execute(src, dst, param);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Creates a new image and applies adaptive thresholding.
///
/// @param src		Input image.
/// @param param	Adaptive threshold parameters.
///
/// @return	New image containing the thresholded result.
///
/// @tparam T		Pixel type.
/// @tparam Dim	Image dimension.
template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageAdaptiveThreshold(rg::Image<T, Dim>* src, const typename rg::ImageAdaptiveThreshold<T, Dim>::Param& param = typename rg::ImageAdaptiveThreshold<T, Dim>::Param())
{
	auto dst = src->copy(RgCopyNoPixels);
	rg::ImageAdaptiveThreshold<T, Dim>::execute(src, dst.get(), param);
	return dst;
}
