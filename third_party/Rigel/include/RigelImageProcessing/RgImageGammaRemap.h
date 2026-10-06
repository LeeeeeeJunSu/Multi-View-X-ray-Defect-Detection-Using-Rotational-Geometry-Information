///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGammaRemap.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	///  @ingroup IPClass
	/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
	/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
	/// 		 
	/// 		 range	   |   Description																										|
	/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
	/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
	/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
	/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
	/// 		 
	/// @image html "ip_3_1_gamma_function.jpg"
	/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
	/// 	   
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image
	/// 			
	/// @sa @ref ip03_3_GammaRemap "Gamma Remap"
	

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGammaRemap
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes gamma correction. 
		/// 		Input and output can be in any format, but they must be in the same format.
		///
		/// @param         	input	 	The input image
		/// @param 		   	inputMin 	The input minimum.
		/// @param 		   	inputMax 	The input maximum.
		/// @param 		   	outputMin	The output minimum.
		/// @param 		   	outputMax	The output maximum.
		/// @param 		   	gamma	 	The gamma.
		/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
		/// @param         	output   	The output image

		static void execute(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, float gamma, bool saturate, rg::Image<T, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes gamma correction
		/// 		Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
		///
		/// @param         	input   	The input image
		/// @param 		   	inputMin	The input minimum.
		/// @param 		   	inputMax	The input maximum.
		/// @param 		   	gamma   	The gamma.
		/// @param         	output  	The output image

		static void execute(rg::Image<T, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes gamma correction
		/// 		Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
		///
		/// @param         	input   	The input image
		/// @param 		   	inputMin	The input minimum.
		/// @param 		   	inputMax	The input maximum.
		/// @param 		   	gamma   	The gamma.
		/// @param         	output  	The output image
		/// @param         	colorMap	The color map. The Gamma-converted Gray value is converted again according to the color set in the Color Map.

		static void execute(rg::Image<T, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output, rg::Image<rgb, 1>* colorMap);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 gamma is a nonlinear operation used to encode and decode color values in image.
	/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
	/// 		 
	/// 		 range	   |   Description																										|
	/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
	/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
	/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
	/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
	/// 		 
	/// @image html "ip_3_1_gamma_function.jpg"
	/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
	/// 
	/// @tparam	Dim	Dimension of image
	/// 			
	/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGammaColorRemap
	{
	public:
		static void execute(rg::Image<rgb, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output);

		static void execute(rg::Image<rgba, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 		 
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	gamma	 	The gamma.
/// @param         	output   	The output image
/// 							
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim>
void rgImageGammaRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, float gamma, rg::Image<T, Dim>* output) 
{ 
	rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, gamma, true, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	gamma	 	The gamma.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageGammaRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, float gamma)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, gamma, true, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth

/// @ingroup IPFunction
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	gamma	 	The gamma.
/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
/// @param         	output   	The output image
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim>
void rgImageGammaRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, float gamma, bool saturate, rg::Image<T, Dim>* output)
{
	rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, gamma, saturate, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	gamma	 	The gamma.
/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageGammaRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, float gamma, bool saturate)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, gamma, saturate, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
/// @param         	output  	The output image
/// @param         	colorMap	(Optional) The color map. The color map. The Gamma-converted Gray value is converted again according to the color set in the Color Map.
/// 							Color Map is a table with 256 colors as elements.
/// @sa rg::ColorMap
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim>
void rgImageGammaRemapToRGBA(rg::Image<T, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output, rg::Image<rg::rgb,1>* colorMap = nullptr)
{
	if(nullptr == colorMap)
		rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, gamma, output);
	else
		rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, gamma, output, colorMap);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer.
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <typename T, uint Dim> 
typename rg::Image<rg::rgba, Dim>::Pointer rgImageGammaRemapToRGBA(rg::Image<T, Dim>* input, float inputMin, float inputMax, float gamma)
{
	auto output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageGammaRemap<T, Dim>::execute(input, inputMin, inputMax, gamma, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
/// @param         	output  	The output image
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <uint Dim>
void rgImageGammaRemapRGBToRGBA(rg::Image<rg::rgb, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output)
{
	rg::ImageGammaColorRemap<Dim>::execute(input, inputMin, inputMax, gamma, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		 
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer.
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgImageGammaRemapRGBToRGBA(rg::Image<rg::rgb, Dim>* input, float inputMin, float inputMax, float gamma)
{
	typename rg::Image<rg::rgba, Dim>::Pointer output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageGammaColorRemap<Dim>::execute(input, inputMin, inputMax, gamma, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 	
/// @image html "ip_3_1_gamma_function.jpg"
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   	 
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
/// @param         	output  	The output image
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <uint Dim>
void rgImageGammaRemapRGBAToRGBA(rg::Image<rg::rgba, Dim>* input, float inputMin, float inputMax, float gamma, rg::Image<rg::rgba, Dim>* output)
{
	rg::ImageGammaColorRemap<Dim>::execute(input, inputMin, inputMax, gamma, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 gamma is a nonlinear operation used to encode and decode gray values in image.
/// 		 Gamma correction is used to convert a value in the set input range to a value in the set output range.
/// 		 Since gamma conversion is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		 
/// 		 range	   |   Description																										|
/// 		 ----------|--------------------------------------------------------------------------------------------------------------------|
/// 		 gamma < 1 |	The range of values in the dark area is expanded, and the range of values in the light area is reduced.			|
/// 		 gamma = 1 |	Performs the same transformation as a linear transformation														|
/// 		 gamma > 1 |	The range of values in the bright area is expanded, and the range of values in the dark area is reduced.		|
/// 		
/// @image html "ip_3_1_gamma_function.jpg" 
/// @image latex "ip_3_1_gamma_function.jpg" width=0.3\textwidth
/// 	   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param 		   	gamma   	The gamma.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer.
/// @sa @ref ip03_3_GammaRemap "Gamma Remap"

template <uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgImageGammaRemapRGBAToRGBA(rg::Image<rg::rgba, Dim>* input, float inputMin, float inputMax, float gamma)
{
	typename rg::Image<rg::rgba, Dim>::Pointer output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageGammaColorRemap<Dim>::execute(input, inputMin, inputMax, gamma, output.get());
	return output;
}
