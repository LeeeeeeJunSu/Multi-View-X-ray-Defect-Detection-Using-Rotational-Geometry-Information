///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageColorOperation.h

#pragma once
#include "RgRGB.hpp"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the image of RGB channel into R,G,B channels
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param        	r	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b	 	If non-null, an Image&lt;uchar,Dim&gt; to process.

	template <uint Dim>
	RIGELCORE_API void split(Image<rgb, Dim>* input, Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits  the specified channel from the image of the RGB channel
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param 		   	ch   	The ch.
	/// @param        	dst  	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void split(Image<rgb, Dim>* input, int ch, Image<uchar, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	the image of RGBA channel into R,G,B,A channels
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param        	r	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	a	 	If non-null, an Image&lt;uchar,Dim&gt; to process.

	template <uint Dim>
	RIGELCORE_API void split(Image<rgba, Dim>* input, Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b, Image<uchar, Dim>* a);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	the image of RGBA channel into R,G,B channels (ignore Alpha channel)
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param        	r	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g	 	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b	 	If non-null, an Image&lt;uchar,Dim&gt; to process.

	template <uint Dim>
	RIGELCORE_API void split(Image<rgba, Dim>* input, Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the specified channel from the image of the RGBA channel
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param 		   	ch   	The ch.
	/// @param        	dst  	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void split(Image<rgba, Dim>* input, int ch, Image<uchar, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges images of R,G,B channels into RGB image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	r  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	dst	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void merge(Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b, Image<rgb, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Set the value of a specific channel among RGB images to the specified image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param 		   	ch   	The ch.
	/// @param        	dst  	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void merge(Image<uchar, Dim>* input, int ch, Image<rgb, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges images of R,G,B,A channels into RGBA image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	r  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	a  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	dst	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void merge(Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b, Image<uchar, Dim>* a, Image<rgba, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges  images of R,G,B channels into RGBA image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	r  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	g  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	b  	If non-null, an Image&lt;uchar,Dim&gt; to process.
	/// @param        	dst	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void merge(Image<uchar, Dim>* r, Image<uchar, Dim>* g, Image<uchar, Dim>* b, Image<rgba, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Set the value of a specific channel among RGBA images to the specified image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input.
	/// @param 		   	ch   	The ch.
	/// @param        	dst  	If non-null, destination for the.

	template <uint Dim>
	RIGELCORE_API void merge(Image<uchar, Dim>* input, int ch, Image<rgba, Dim>* dst);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Color Conversion
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgb2Bgr(RgImage2rgb* input, RgImage2rgb* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 BGR
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	RIGELCORE_API RgImage2rgbPtr rgb2Bgr(RgImage2rgb* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 bgra
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgba2Bgra(RgImage2rgba* input, RgImage2rgba* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 bgra
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	RIGELCORE_API RgImage2rgbaPtr rgba2Bgra(RgImage2rgba* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 RGB
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgba2Rgb(RgImage2rgba* input, RgImage2rgb* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 RGB
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	RIGELCORE_API RgImage2rgbPtr rgba2Rgb(RgImage2rgba* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 RGBA
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgb2Rgba(RgImage2rgb* input, RgImage2rgba* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 RGBA
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	RIGELCORE_API RgImage2rgbaPtr rgb2Rgba(RgImage2rgb* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 BGR
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgba2Bgr(RgImage2rgba* input, RgImage2rgb* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 BGR
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	RIGELCORE_API RgImage2rgbPtr rgba2Bgr(RgImage2rgba* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 bgra
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	RIGELCORE_API void rgb2Bgra(RgImage2rgb* input, RgImage2rgba* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 bgra
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	RIGELCORE_API RgImage2rgbaPtr rgb2Bgra(RgImage2rgb* input);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 RGB
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgr2Rgb(RgImage2rgb* input, RgImage2rgb* output) { rgb2Bgr(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 RGB
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	inline RgImage2rgbPtr bgr2Rgb(RgImage2rgb* input) { return rgb2Bgr(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 RGBA
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgra2Rgba(RgImage2rgba* input, RgImage2rgba* output) { rgba2Bgra(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 RGBA
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	inline RgImage2rgbaPtr bgra2Rgba(RgImage2rgba* input) { return rgba2Bgra(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 BGR
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgra2Bgr(RgImage2rgba* input, RgImage2rgb* output) { rgba2Rgb(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 BGR
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	inline RgImage2rgbPtr bgra2Bgr(RgImage2rgba* input) { return rgba2Rgb(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 bgra
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgr2Bgra(RgImage2rgb* input, RgImage2rgba* output) { rgb2Rgba(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 bgra
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	inline RgImage2rgbaPtr bgr2Bgra(RgImage2rgb* input) { return rgb2Rgba(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 RGB
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgra2Rgb(RgImage2rgba* input, RgImage2rgb* output) { rgba2Bgr(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Bgra 2 RGB
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbPtr.

	inline RgImage2rgbPtr bgra2Rgb(RgImage2rgba* input) { return rgba2Bgr(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 RGBA
	///
	/// @param        	input 	The input.
	/// @param        	output	The output.

	inline void bgr2Rgba(RgImage2rgb* input, RgImage2rgba* output) { rgb2Bgra(input, output); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	BGR 2 RGBA
	///
	/// @param        	input	The input.
	///
	/// @return	A RgImage2rgbaPtr.

	inline RgImage2rgbaPtr bgr2Rgba(RgImage2rgb* input) { return rgb2Bgra(input); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 gray
	///
	/// @tparam	T	Generic type parameter.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <typename T>
	RIGELCORE_API void rgb2Gray(RgImage2rgb* input, rg::Image<T, 2>* output);

	

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGB 2 gray
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of  rg::Image&lt;T,2&gt;.
	template <typename T>
	typename rg::Image<T, 2>::Pointer rgb2Gray(RgImage2rgb* input)
	{
		typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		rgb2Gray(input, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 gray
	///
	/// @tparam	T	Generic type parameter.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <typename T>
	RIGELCORE_API void rgba2Gray(RgImage2rgba* input, rg::Image<T, 2>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	RGBA 2 gray
	///
	/// @tparam	T	Generic type parameter.
	/// @param        	input	The input.
	///
	/// @return	A pointer of  rg::Image&lt;T,2&gt;.

	template <typename T>
	typename rg::Image<T, 2>::Pointer rgba2Gray(RgImage2rgba* input)
	{
		typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		rgba2Gray(input, output.get());
		return output;
	}
}