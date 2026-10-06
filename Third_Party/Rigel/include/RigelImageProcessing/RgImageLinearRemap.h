///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLinearRemap.h

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 linear remap is used to convert a value in the set input range to a value in the set output range.
	/// 		 
	/// @image html "ip_3_1_linear_function_formula.png"
	/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
	///	@image html "ip_3_1_linear_function.png"
	/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
	/// 		  
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image
	/// 			
	/// @sa @ref ip03_3_LinearRemap "Linear Remap"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageLinearRemap
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes linear remap
		///
		/// @param         	input	 	The input image.
		/// @param 		   	inputMin 	The input minimum.
		/// @param 		   	inputMax 	The input maximum.
		/// @param 		   	outputMin	The output minimum.
		/// @param 		   	outputMax	The output maximum.
		/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
		/// @param         	output   	The output image.

		static void execute(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, bool saturate, Image<T, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes linear remap
		/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
		/// 		Since linear remap is often used for screen output, the output image format implements the rgb / rgba version separately.
		///
		/// @param         	input   	The input image.
		/// @param 		   	inputMin	The input minimum.
		/// @param 		   	inputMax	The input maximum.
		/// @param         	output  	The output image.

		static void execute(Image<T, Dim>* input, float inputMin, float inputMax, Image<rgba, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes linear remap
		/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
		/// 		Since linear remap is often used for screen output, the output image format implements the rgb / rgba version separately.
		///
		/// @param         	input   	The input image.
		/// @param 		   	inputMin	The input minimum.
		/// @param 		   	inputMax	The input maximum.
		/// @param         	output  	The output image.
		/// @param         	colorMap	The color map.The color map. The converted gray value is converted again according to the color set in the colorMap.
		///  							colorMap is a table with 256 colors as elements.
		///  							
		/// @sa rg::ColorMap

		static void execute(Image<T, Dim>* input, float inputMin, float inputMax, Image<rgba, Dim>* output, Image<rgb,1>* colorMap);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 linear remap is used to convert a value in the set input range to a value in the set output range.
	/// 		 When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
	/// 		 
	/// @image html "ip_3_1_linear_function_formula.png"
	/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
	///	@image html "ip_3_1_linear_function.png"
	/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
	/// 		 
	/// @tparam	Dim	Dimension of image

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageLinearColorRemap
	{
	public:
		static void execute(Image<rgb, Dim>* input, float inputMin, float inputMax, Image<rgba, Dim>* output);
		
		static void execute(Image<rgba, Dim>* input, float inputMin, float inputMax, Image<rgba, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param         	output   	The output image.
/// 							
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <typename T, uint Dim>
void rgImageLinearRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, rg::Image<T, Dim>* output)
{
	rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, true, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap
///
/// @image html "ip_3_1_linear_function_formula.png".
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageLinearRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, true, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
/// @param         	output   	The output image.
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <typename T, uint Dim>
void rgImageLinearRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, bool saturate, rg::Image<T, Dim>* output)
{
	rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, saturate, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param 		   	saturate 	When the saturation value is true, all values outside the input min/max range are limited to within min/max, and mapping is performed.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageLinearRemap(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, bool saturate)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, saturate, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
/// 		Since linear remap is often used for screen output, the output image format implements the rgb / rgba version separately.
/// 		
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param         	output  	The output image.
/// @param         	colorMap	The color map.The color map. The converted gray value is converted again according to the color set in the colorMap.
///								colorMap is a table with 256 colors as elements.
/// @sa rg::ColorMap
/// @sa @ref ip03_3_LinearRemap "Linear Remap"
template <typename T, uint Dim>
void rgImageLinearRemapToRGBA(rg::Image<T, Dim>* input, float inputMin, float inputMax, rg::Image<rg::rgba, Dim>* output, rg::Image<rg::rgb, 1>* colorMap = nullptr)
{
	if(nullptr == colorMap)
		rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, output);
	else
		rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, output, colorMap);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
/// 		Since linear remap is often used for screen output, the output image format implements the rgb / rgba version separately.
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <typename T, uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgImageLinearRemapToRGBA(rg::Image<T, Dim>* input, float inputMin, float inputMax)
{ 
	typename rg::Image<rg::rgba, Dim>::Pointer output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageLinearRemap<T, Dim>::execute(input, inputMin, inputMax, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap RGB to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param         	output  	The output image.
/// @sa @ref ip03_3_LinearRemap "Linear Remap"


template <uint Dim>
void rgImageLinearRemapRGBToRGBA(rg::Image<rg::rgb, Dim>* input, float inputMin, float inputMax, rg::Image<rg::rgba, Dim>* output){rg::ImageLinearColorRemap<Dim>::execute(input, inputMin, inputMax, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap RGB to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgImageLinearRemapRGBToRGBA(rg::Image<rg::rgb, Dim>* input, float inputMin, float inputMax)
{
	typename rg::Image<rg::rgba, Dim>::Pointer output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageLinearColorRemap<Dim>::execute(input, inputMin, inputMax, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap RGBA to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
/// @param         	output  	The output image.
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <uint Dim>
void rgImageLinearRemapRGBAToRGBA(rg::Image<rg::rgba, Dim>* input, float inputMin, float inputMax, rg::Image<rg::rgba, Dim>* output) { rg::ImageLinearColorRemap<Dim>::execute(input, inputMin, inputMax, output); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes linear remap RGBA to RGBA
/// 		When the output is rgb or rgba, Output Min /Max is set to 0/255, so it is not necessary to pass it as an argument.
///
/// @image html "ip_3_1_linear_function_formula.png"
/// @image latex "ip_3_1_linear_function_formula.png" width=0.6\textwidth
///	@image html "ip_3_1_linear_function.png"
/// @image latex "ip_3_1_linear_function.png" width=0.5\textwidth
///		   
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input   	The input image.
/// @param 		   	inputMin	The input minimum.
/// @param 		   	inputMax	The input maximum.
///
/// @return	A rg::Image&lt;rg::rgba,Dim&gt; object pointer
/// @sa @ref ip03_3_LinearRemap "Linear Remap"

template <uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgImageLinearRemapRGBAToRGBA(rg::Image<rg::rgba, Dim>* input, float inputMin, float inputMax)
{
	typename rg::Image<rg::rgba, Dim>::Pointer output = rg::Image<rg::rgba, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageLinearColorRemap<Dim>::execute(input, inputMin, inputMax, output.get());
	return output;
}
