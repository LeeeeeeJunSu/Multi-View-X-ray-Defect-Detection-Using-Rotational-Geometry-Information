///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCLAHE.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Contrast Limited Adaptive Histogram Equalization (CLAHE).
	///
	/// CLAHE is a local contrast enhancement method that divides the image into small tiles,
	/// equalizes each tile independently, clips the local histogram to suppress over-amplification,
	/// and interpolates between neighboring tile mappings to reduce block artifacts.
	///
	/// This implementation interprets @c tileSize as the pixel size of a single tile, not the number
	/// of tiles. For example, @c tileSize=(256,256) means the image is partitioned into local regions
	/// of 256-by-256 pixels.
	///
	/// Reference:
	/// https://en.wikipedia.org/wiki/Adaptive_histogram_equalization
	///
	/// @tparam T		Pixel type.
	/// @tparam Dim	Image dimension.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageCLAHE
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	CLAHE parameters.
		///
		/// @note
		/// - @c tileSize is the pixel width/height(/depth) of one tile.
		/// - @c clipLimit follows the OpenCV-style normalized interpretation:
		///   @code
		///   actualClipLimit = max(1, clipLimit * numPixelsInTile / numBins)
		///   @endcode
		/// - When @c autoRange is true, the input minimum/maximum are measured first and used as the
		///   CLAHE operating range.

		struct Param
		{
			/// Tile size in pixels for one local region.
			/// Example: (128,128) means each local histogram is built from a 128x128 block.
			Size<uint, Dim> tileSize = Size<uint, Dim>(128);

			/// Number of histogram bins used for each tile.
			uint numBins = 256;

			/// Normalized clip limit for the local histogram.
			float clipLimit = 2.0f;

			/// Lower bound of the input intensity range used for histogram binning.
			float rangeMin = 0.0f;

			/// Upper bound of the input intensity range used for histogram binning.
			float rangeMax = 0.0f;

			/// If true, rangeMin/rangeMax are measured from the input image before CLAHE is applied.
			bool autoRange = true;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes CLAHE on the input image.
		///
		/// @param input		Input image.
		/// @param output	Output image. Must match input size, memory type, and device.
		/// @param param		CLAHE parameters.
		///
		/// @note
		/// - The operation is not in-place.
		/// - In 3D, the current behavior is slice-wise 2D CLAHE along the Z direction.

		static void execute(Image<T, Dim>* input, Image<T, Dim>* output, const Param& param = Param());
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies CLAHE to an existing output image.
///
/// @param input		Input image.
/// @param output	Output image.
/// @param param		CLAHE parameters.
///
/// @tparam T		Pixel type.
/// @tparam Dim	Image dimension.

template <typename T, uint Dim>
inline void rgImageCLAHE(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	const typename rg::ImageCLAHE<T, Dim>::Param& param = typename rg::ImageCLAHE<T, Dim>::Param())
{
	rg::ImageCLAHE<T, Dim>::execute(input, output, param);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Creates a new image and applies CLAHE.
///
/// @param input	Input image.
/// @param param	CLAHE parameters.
///
/// @return	New image containing the CLAHE result.
///
/// @tparam T		Pixel type.
/// @tparam Dim	Image dimension.

template <typename T, uint Dim>
inline void rgImageCLAHE(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	float clipLimit,
	float rangeMin = 0.0f,
	float rangeMax = 0.0f,
	uint numBins = 256,
	const rg::Size<uint, Dim>& tileSize = rg::Size<uint, Dim>(128))
{
	typename rg::ImageCLAHE<T, Dim>::Param param;
	param.clipLimit = clipLimit;
	param.rangeMin = rangeMin;
	param.rangeMax = rangeMax;
	param.numBins = numBins;
	param.tileSize = tileSize;
	param.autoRange = (rangeMin == 0.0f && rangeMax == 0.0f);
	rg::ImageCLAHE<T, Dim>::execute(input, output, param);
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageCLAHE(
	rg::Image<T, Dim>* input,
	const typename rg::ImageCLAHE<T, Dim>::Param& param = typename rg::ImageCLAHE<T, Dim>::Param())
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageCLAHE<T, Dim>::execute(input, output.get(), param);
	return output;
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageCLAHE(
	rg::Image<T, Dim>* input,
	float clipLimit,
	float rangeMin = 0.0f,
	float rangeMax = 0.0f,
	uint numBins = 256,
	const rg::Size<uint, Dim>& tileSize = rg::Size<uint, Dim>(128))
{
	typename rg::Image<T, Dim>::Pointer output = input->createNew(false);
	rgImageCLAHE(input, output.get(), clipLimit, rangeMin, rangeMax, numBins, tileSize);
	return output;
}

