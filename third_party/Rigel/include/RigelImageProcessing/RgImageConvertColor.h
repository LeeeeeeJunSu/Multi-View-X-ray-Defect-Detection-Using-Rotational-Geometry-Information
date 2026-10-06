///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageConvertColor.h

#pragma once
#include "RigelCore/RgImageColorOperation.h"

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 BGR
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgb2Bgr(RgImage2rgb* input, RgImage2rgb* output) { rg::rgb2Bgr(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 BGR
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageRgb2Bgr(RgImage2rgb* input) { return rg::rgb2Bgr(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 BGRA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgba2Bgra(RgImage2rgba* input, RgImage2rgba* output) { rg::rgba2Bgra(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 BGRA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageRgba2Bgra(RgImage2rgba* input) { return rg::rgba2Bgra(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 RGB
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgba2Rgb(RgImage2rgba* input, RgImage2rgb* output) { rg::rgba2Rgb(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 RGB
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageRgba2Rgb(RgImage2rgba* input) { return rg::rgba2Rgb(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 RGBA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgb2Rgba(RgImage2rgb* input, RgImage2rgba* output) { rg::rgb2Rgba(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 RGBA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageRgb2Rgba(RgImage2rgb* input) { return rg::rgb2Rgba(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 BGR
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgba2Bgr(RgImage2rgba* input, RgImage2rgb* output) { rg::rgba2Bgr(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 BGR
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageRgba2Bgr(RgImage2rgba* input) { return rg::rgba2Bgr(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 BGRA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageRgb2Bgra(RgImage2rgb* input, RgImage2rgba* output) { rg::rgb2Bgra(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 BGRA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageRgb2Bgra(RgImage2rgb* input) { return rg::rgb2Bgra(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 RGB
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgr2Rgb(RgImage2rgb* input, RgImage2rgb* output)	{ rgb2Bgr(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 RGB
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageBgr2Rgb(RgImage2rgb* input)	{ return rgb2Bgr(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 RGBA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgra2Rgba(RgImage2rgba* input, RgImage2rgba* output)	{ rgba2Bgra(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 RGBA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageBgra2Rgba(RgImage2rgba* input){ return rgba2Bgra(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 BGR
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgra2Bgr(RgImage2rgba* input, RgImage2rgb* output) { rgba2Rgb(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 BGR
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageBgra2Bgr(RgImage2rgba* input) { return rgba2Rgb(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 BGRA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgr2Bgra(RgImage2rgb* input, RgImage2rgba* output) { rgb2Rgba(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 BGRA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageBgr2Bgra(RgImage2rgb* input) { return rgb2Rgba(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 RGB
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgra2Rgb(RgImage2rgba* input, RgImage2rgb* output) { rgba2Bgr(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGRA 2 RGB
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbPtr.

inline RgImage2rgbPtr rgImageBgra2Rgb(RgImage2rgba* input) { return rgba2Bgr(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 RGBA
///
/// @param        	input 	The input.
/// @param        	output	The output.

inline void rgImageBgr2Rgba(RgImage2rgb* input, RgImage2rgba* output) { rgb2Bgra(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : BGR 2 RGBA
///
/// @param        	input	The input.
///
/// @return	A RgImage2rgbaPtr.

inline RgImage2rgbaPtr rgImageBgr2Rgba(RgImage2rgb* input) { return rgb2Bgra(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 gray
///
/// @tparam	T	Generic type parameter.
/// @param        	input 	The input.
/// @param        	output	The output.

template <typename T>	void rgImageRgb2Gray(RgImage2rgb* input, rg::Image<T, 2>* output) {	rg::rgb2Gray(input, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGB 2 gray
///
/// @tparam	T	Generic type parameter.
/// @param        	input	The input.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer

template <typename T>	typename rg::Image<T, 2>::Pointer rgImageRgb2Gray(RgImage2rgb* input) { return rg::rgb2Gray<T>(input); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 gray
///
/// @tparam	T	Generic type parameter.
/// @param        	input 	The input.
/// @param        	output	The output.

template <typename T>	void rgImageRgba2Gray(RgImage2rgba* input, rg::Image<T, 2>* output) { rg::rgba2Gray(input, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Convert Color : RGBA 2 gray
///
/// @tparam	T	Generic type parameter.
/// @param        	input	The input.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer

template <typename T>	typename rg::Image<T, 2>::Pointer rgImageRgba2Gray(RgImage2rgba* input) { return rg::rgba2Gray<T>(input); }