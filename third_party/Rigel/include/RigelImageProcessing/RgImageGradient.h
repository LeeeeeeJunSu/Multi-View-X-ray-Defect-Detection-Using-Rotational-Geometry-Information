///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGradient.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculate the gradient for each dimension of the image and store the result in a Vector type image.
	/// 		The dimensions of the resulting image pixels are determined according to the dimensions of the input image. 
	/// 		In the case of a 2D image, RgVec2f is the pixel format, and in the case of a 3D image, RgVec3f is the pixel format.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image.
	/// 
	/// @sa rg::ImageGradientMagnitude

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGradient
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Image Gradient
		///
		///
		/// @param         	input	  	The input.
		/// @param 		   	diffMethod	The difference method. 
		/// @param         	output	  	The output.

		static void execute(Image<T, Dim>* input, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing, Image<Vector<float,Dim>, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculate the gradient for each dimension of the image and store the result in a Vector type image.
///	 		The dimensions of the resulting image pixels are determined according to the dimensions of the input image.
///	 		In the case of a 2D image, RgVec2f is the pixel format, and in the case of a 3D image, RgVec3f is the pixel format.
///	 @image html "ip_DiscreteDifferenceMethod.png"
///  @image latex "ip_DiscreteDifferenceMethod.png" width=0.5\textwidth
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	  	The input.
/// @param 		   	diffMethod	The difference method.
/// @param         	output	  	The output.

template <typename T, uint Dim>
void rgImageGradient(rg::Image<T, Dim>* input, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing, rg::Image<rg::Vector<float, Dim>, Dim>* output)
{
	rg::ImageGradient<T, Dim>::execute(input, diffMethod, useImageSpacing, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculate the gradient for each dimension of the image and store the result in a Vector type image.
///	 		The dimensions of the resulting image pixels are determined according to the dimensions of the input image.
///	 		In the case of a 2D image, RgVec2f is the pixel format, and in the case of a 3D image, RgVec3f is the pixel format.
///
///	 @image html "ip_DiscreteDifferenceMethod.png"
///  @image latex "ip_DiscreteDifferenceMethod.png" width=0.5\textwidth
///	 		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	  	The input.
/// @param 		   	diffMethod	The difference method.
///
/// @return	A rg::Image&lt;rg::Vector&lt;float,Dim&gt;,Dim&gt; object pointer.

template <typename T, uint Dim>
typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer rgImageGradient(rg::Image<T, Dim>* input, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing)
{
	typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer output = rg::Image<rg::Vector<float, Dim>, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageGradient<T, Dim>::execute(input, diffMethod, useImageSpacing, output.get());
	return output;
}
