///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBinning.h

#pragma once


namespace rg
{
	/// @ingroup IPEnum
	/// @brief	A BinningSize
	enum class BinningSize { 
		Bin2x2 = 2, ///< 2x2 binning
		Bin4x4 = 4, ///< 4x4 binning
		Bin8x8 = 8  ///< 8x8 binning
	};

	/// @ingroup IPClass
	/// @brief	<a href="https://en.wikipedia.org/wiki/Pixel_binning">Pixel Binning - Wikipedia</a>@n
	/// 		Pixel binning, often called binning, is the process of combining adjacent pixels throughout an image, by summing or averaging their values, during or after readout. Charge from adjacent pixels in CCD image sensors and some other image sensors can be combined during readout, increasing the line rate or frame rate.
	///			In the context of image processing, binning is the procedure of combining clusters of adjacent pixels, throughout an image, into single pixels.
	///			For example, in 2x2 binning, an array of 4 pixels becomes a single larger pixel, reducing the number of pixels to 1 / 4 and halving the image resolution in each dimension.
	///			The result can be the sum or average value of the cluster

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageBinning
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes binning process
		///
		/// @param input  	The input image.
		/// @param binSize	Size of the bin.
		/// @param avg	   	True to average. False to sum
		/// @param output 	The reduced size output image. If the size does not match, an InvalidArgument exception is raised.
		/// 				The size is determined by below formula and the rest should be discarded
		/// 				<p> InputImageSize / BinSize (2 or 4)</p>
		/// 				

		static void execute(Image<T, 2>* input, BinningSize binSize, bool avg, Image<T, 2>* output);


		static void execute(Image<T, 2>* input, uint binSize, bool avg, Image<T, 2>* output);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes binning process
///
/// @param input  	The input image.
/// @param binSize	Size of the bin.
/// @param avg	   	True to average. False to sum
/// @param output 	The reduced size output image. If the size does not match, an InvalidArgument exception is raised.
/// 				The size is determined by below formula and the rest should be discarded
/// 				<p> InputImageSize / BinSize (2 or 4)</p>
/// @sa rg::ImageBinning

template <typename T>
void rgImageBinning(rg::Image<T, 2>* input, rg::BinningSize binSize, bool avg, rg::Image<T, 2>* output)
{
	rg::ImageBinning<T>::execute(input, binSize, avg, output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes binning process. 
/// 		The output image is automatically generated.
///
/// @param input  	The input image.
/// @param binSize	Size of the bin.
/// @param avg	   	True to average. False to sum
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// @sa rg::ImageBinning

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageBinning(rg::Image<T, 2>* input, rg::BinningSize binSize, bool avg)
{
	rg::Size<uint, 2> OutputSize = input->Size / (uint)binSize;
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(input->MemType, OutputSize, input->DeviceID);
	rgImageBinning(input, binSize, avg, output.get());
	return output;
}






///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes binning process
///
/// @param input  	The input image.
/// @param binSize	Size of the bin.
/// @param avg	   	True to average. False to sum
/// @param output 	The reduced size output image. If the size does not match, an InvalidArgument exception is raised.
/// 				The size is determined by below formula and the rest should be discarded
/// 				<p> InputImageSize / BinSize (2 or 4)</p>
/// @sa rg::ImageBinning

template <typename T>
void rgImageBinning(rg::Image<T, 2>* input, uint binSize, bool avg, rg::Image<T, 2>* output)
{
	rg::ImageBinning<T>::execute(input, binSize, avg, output);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes binning process. 
/// 		The output image is automatically generated.
///
/// @param input  	The input image.
/// @param binSize	Size of the bin.
/// @param avg	   	True to average. False to sum
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// @sa rg::ImageBinning

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageBinning(rg::Image<T, 2>* input, uint binSize, bool avg)
{
	binSize = std::max<uint>(1, binSize);
	rg::Size<uint, 2> OutputSize = input->Size / binSize;
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(input->MemType, OutputSize, input->DeviceID);
	rgImageBinning(input, binSize, avg, output.get());
	return output;
}
