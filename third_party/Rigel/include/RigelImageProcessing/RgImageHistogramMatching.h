#pragma once

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Matches the intensity distribution of a source image to a reference image.
	///
	/// Histogram matching, also called histogram specification, remaps source pixel values so that
	/// the cumulative histogram of the output follows the cumulative histogram of the reference image.
	/// Source and reference images must have the same memory type and device ID. The output must have
	/// the same memory type, device ID, and size as the source image.
	///
	/// Example:
	/// @code
	/// auto src = RgImage2us::New(RgMemGpu, rgSize2u(width, height), devID);
	/// auto ref = RgImage2us::New(RgMemGpu, rgSize2u(width, height), devID);
	/// auto out = src->copy(RgCopyNoPixels);
	///
	/// rg::ImageHistogramMatching<ushort, 2>::execute(src.get(), ref.get(), 1024, out.get());
	/// @endcode
	///
	/// @tparam	T	Gray pixel type.
	/// @tparam	Dim	Image dimension.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageHistogramMatching
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes histogram matching into a caller-provided output image.
		///
		/// The algorithm builds source and reference histograms over the shared global intensity range,
		/// compares their cumulative distribution functions, and remaps each source bin to the closest
		/// reference bin. For example, if a dark projection image should follow the contrast distribution
		/// of a brighter reference projection, pass the dark image as src and the brighter image as ref.
		///
		/// @param	src		Source image whose intensities will be remapped.
		/// @param	ref		Reference image that provides the target histogram shape.
		/// @param	numBins	Number of histogram bins used to estimate the mapping. More bins preserve
		/// 				more intensity detail, while fewer bins produce a coarser mapping.
		/// @param	output	Output image. It must match src memory type, device ID, and size.
		static void execute(rg::Image<T, Dim>* src, rg::Image<T, Dim>* ref, uint numBins, rg::Image<T, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Matches the source image histogram to the reference image histogram.
///
/// This convenience function writes into a caller-provided output image.
///
/// Example:
/// @code
/// rgImageHistogramMatching(src.get(), reference.get(), 1024, output.get());
/// @endcode
///
/// @tparam	T	Gray pixel type.
/// @tparam	Dim	Image dimension.
/// @param	src		Source image whose intensities will be remapped.
/// @param	ref		Reference image that provides the target histogram shape.
/// @param	numBins	Number of histogram bins used to estimate the mapping.
/// @param	output	Output image. It must match src memory type, device ID, and size.
template <typename T, uint Dim>
void rgImageHistogramMatching(rg::Image<T, Dim>* src, rg::Image<T, Dim>* ref, uint numBins, rg::Image<T, Dim>* output)
{
	rg::ImageHistogramMatching<T, Dim>::execute(src, ref, numBins, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Matches the source image histogram to the reference image histogram and returns a new image.
///
/// The returned image keeps the source image metadata and allocates a new pixel buffer.
///
/// Example:
/// @code
/// auto matched = rgImageHistogramMatching(src.get(), reference.get(), 1024);
/// @endcode
///
/// @tparam	T	Gray pixel type.
/// @tparam	Dim	Image dimension.
/// @param	src		Source image whose intensities will be remapped.
/// @param	ref		Reference image that provides the target histogram shape.
/// @param	numBins	Number of histogram bins used to estimate the mapping.
/// @return	A new image containing the histogram-matched result.
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageHistogramMatching(rg::Image<T, Dim>* src, rg::Image<T, Dim>* ref, uint numBins)
{
	auto output = src->copy(RgCopyNoPixels);
	rg::ImageHistogramMatching<T, Dim>::execute(src, ref, numBins, output.get());
	return output;
}
