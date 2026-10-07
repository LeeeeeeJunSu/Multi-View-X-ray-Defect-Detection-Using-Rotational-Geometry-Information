///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageMedian.h

#pragma once





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 The median filter is a non-linear digital filtering technique, often used to remove noise from an image.
	/// 		Such noise reduction is a typical pre-processing step to improve the results of later processing 
	/// 		(for example, edge detection on an image). Median filtering is very widely used in digital image 
	/// 		processing because, under certain conditions, it preserves edges while removing noise.
	///
	/// 		Every pixel is filtered, including the ones near the image border. Window positions
	/// 		outside the image are mirrored back without repeating the edge pixel
	/// 		(`... c b | a b c d | c b a ...`), so an outlier sitting on the border is removed
	/// 		just like an interior one. An axis of size 1 has nothing to mirror onto and always
	/// 		refers to itself. The kernel size must be odd on every axis.
	/// @image html "ip_median_filter.png"
	/// @image latex "ip_median_filter.png" width=0.8\textwidth
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageMedian
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes N-dimensional median filtering.
		///
		/// @param         	img		  	The image.
		/// @param         	kernelSize	Size of the kernel.
		/// @param         	dst		  	If non-null, destination for the.

		static void execute(rg::Image<T, Dim>* img, const rg::Size<uint, Dim>& kernelSize, rg::Image<T, Dim>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image median
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// @param         	input	  	The input image.
/// @param         	kernelSize	Size of the kernel.
/// @param         	output	  	the output image.

template <typename T, uint Dim>
typename void rgImageMedian(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& kernelSize, rg::Image<T, Dim>* output)
{
	rg::ImageMedian<T, Dim>::execute(input, kernelSize, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image median
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// @param         	input	  	The input image.
/// @param         	kernelSize	Size of the kernel.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer	rgImageMedian(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& kernelSize){
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageMedian<T, Dim>::execute(input, kernelSize, output.get());
	return output;
}