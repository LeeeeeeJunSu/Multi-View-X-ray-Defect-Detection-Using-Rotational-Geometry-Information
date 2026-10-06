///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGradientMagnitude.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Compute the Image Gradient Magnitude.
	/// 		
	/// @image html "ip_3_4_EdgeGradientFormula.jpg"
	/// @image latex "ip_3_4_EdgeGradientFormula.jpg" width=0.7\textwidth
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// 			
	/// @sa @ref Ip3_Edge_Gradient "Image Gradient"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGradientMagnitude
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Compute the Image Gradient Magnitude.
		/// 		The resulting image stores the result of calculating the gradient magnitude for the input image in 32 single precision floating point format.
		///
		/// @param         	input 	The input image.
		/// @param         	output	The output image stores the result of calculating the gradient magnitude for the input image in 32 single precision floating point format.

		static void execute(Image<T, Dim>* input, Image<float, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image gradient magnitude
/// 		
/// @image html "ip_3_4_EdgeGradientFormula.jpg"
/// @image latex "ip_3_4_EdgeGradientFormula.jpg" width=0.7\textwidth
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// @param         	input 	The input image.
/// @param         	output	The output image stores the result of calculating the gradient magnitude for the input image in 32 single precision floating point format.
/// @sa @ref Ip3_Edge_Gradient "Image Gradient"

template <typename T, uint Dim>
void rgImageGradientMagnitude(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output)
{
	rg::ImageGradientMagnitude<T, Dim>::execute(input, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image gradient magnitude
///
/// @image html "ip_3_4_EdgeGradientFormula.jpg"
/// @image latex "ip_3_4_EdgeGradientFormula.jpg" width=0.7\textwidth
/// 	   
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// @param         	input	The input image.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer.
/// @sa @ref Ip3_Edge_Gradient "Image Gradient"

template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageGradientMagnitude(rg::Image<T, Dim>* input)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageGradientMagnitude<T, Dim>::execute(input, output.get());
	return output;
}
