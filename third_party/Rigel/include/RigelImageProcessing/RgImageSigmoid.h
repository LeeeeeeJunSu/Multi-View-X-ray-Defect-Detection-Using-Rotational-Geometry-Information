///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageSigmoid.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Sigmoid is a nonlinear operation used to encode and decode gray values in image.
	/// 		The sigmoid function has a very smooth transition function and is continuously differentiable.
	/// 		
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image.
	/// 			
	/// @sa @ref ip03_3_SigmoidRemap "Sigmoid"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageSigmoid
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sigmoid is a nonlinear operation used to encode and decode gray values in image.
		/// 		The general sigmoid function changes the operation through parameter control of the exponent part of
		///	 		the exponent function, which is difficult for general users to intuitively accept
		///	 		So, in order to increase the usability of the sigmoid function, the range of the input image for
		///	 		transition and the range of the output image after the change are designated so that it can be used easily.
		///	 		
		///	 @image html "ip_3_1_sigmoid_function.png"
		///  @image latex "ip_3_1_sigmoid_function.png" width=0.7\textwidth
		///
		/// @param         	input	 	The input image.
		/// @param 		   	inputMin 	The input minimum.
		/// @param 		   	inputMax 	The input maximum.
		/// @param 		   	outputMin	The output minimum.
		/// @param 		   	outputMax	The output maximum.
		/// @param         	output   	The output image.

		static void execute(Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, Image<T, Dim>* output);
	};
}


  




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Sigmoid is a nonlinear operation used to encode and decode gray values in image.
/// 		The sigmoid function has a very smooth transition function and is continuously differentiable.
/// 		The general sigmoid function changes the operation through parameter control of the exponent part of
///	 		the exponent function, which is difficult for general users to intuitively accept
///	 		So, in order to increase the usability of the sigmoid function, the range of the input image for
///	 		transition and the range of the output image after the change are designated so that it can be used easily.
///	 		
///	 @image html "ip_3_1_sigmoid_function.png"
///  @image latex "ip_3_1_sigmoid_function.png" width=0.7\textwidth
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
/// @param         	output   	The output image.
/// 							
/// @sa @ref ip03_3_SigmoidRemap "Sigmoid"

template <typename T, uint Dim>
void rgImageSigmoid(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax, rg::Image<T, Dim>* output)
{
	rg::ImageSigmoid<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Sigmoid is a nonlinear operation used to encode and decode gray values in image.
/// 		The sigmoid function has a very smooth transition function and is continuously differentiable.
/// 		The general sigmoid function changes the operation through parameter control of the exponent part of
///	 		the exponent function, which is difficult for general users to intuitively accept
///	 		So, in order to increase the usability of the sigmoid function, the range of the input image for
///	 		transition and the range of the output image after the change are designated so that it can be used easily.
///	 		
///	 @image html "ip_3_1_sigmoid_function.png"
///  @image latex "ip_3_1_sigmoid_function.png" width=0.7\textwidth
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input	 	The input image.
/// @param 		   	inputMin 	The input minimum.
/// @param 		   	inputMax 	The input maximum.
/// @param 		   	outputMin	The output minimum.
/// @param 		   	outputMax	The output maximum.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 		
/// @sa @ref ip03_3_SigmoidRemap "Sigmoid"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageSigmoid(rg::Image<T, Dim>* input, float inputMin, float inputMax, float outputMin, float outputMax)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageSigmoid<T, Dim>::execute(input, inputMin, inputMax, outputMin, outputMax, output.get());
	return output;
}


/// @}