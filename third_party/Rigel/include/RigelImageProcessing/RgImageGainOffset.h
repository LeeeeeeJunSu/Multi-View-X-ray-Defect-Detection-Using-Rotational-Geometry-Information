///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGainOffset.h

#pragma once





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	By using the given gain and offset values, the range of values of the input image if linearly transformed
	/// 		according to the following equations.
	/// 		
	/// 		out = (gain * in) + offset
	///
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of the image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGainOffset
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	 the range of values of the input image if linearly transformed according to the following equations.
		/// 		 
		/// 			 out = (gain * in) + offset
		///
		/// @param         	img   	The image.
		/// @param 		   	gain  	The gain.
		/// @param 		   	offset	The offset.
		/// @param         	dst   	Destination for the.
		/// @param         	mask  	The mask. This operation is performed only on the non-zero area of the image pixel. 

		static void execute(rg::Image<T, Dim>* img, float gain, const T& offset, rg::Image<T, Dim>* dst, rg::MaskImage<Dim>* mask);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	By using the given gain and offset values, the range of values of the input image if
/// 		linearly transformed according to the following equations.
/// 		
/// 		out = (gain * in)+ offset
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	input 	The input.
/// @param 		   	gain  	The gain.
/// @param 		   	offset	The offset.
/// @param         	mask  	(Optional) The mask. This operation is performed only on the non-zero area of the image pixel.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer		rgImageGainOffset(
	rg::Image<T, Dim>* input,	float gain, T offset, rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageGainOffset<T, Dim>::execute(input, gain, offset, output.get(), mask);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	By using the given gain and offset values, the range of values of the input image if
/// 		linearly transformed according to the following equations.
/// 		
/// 		out = (gain * in)+ offset
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	input 	The input.
/// @param 		   	gain  	The gain.
/// @param 		   	offset	The offset.
/// @param         	output	The output.
/// @param         	mask  	(Optional) The mask. This operation is performed only on the non-zero area of the image pixel. 

template <typename T, uint Dim>
void rgImageGainOffset(
	rg::Image<T, Dim>* input,
	float gain, T offset,
	rg::Image<T, Dim>* output, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageGainOffset<T, Dim>::execute(input, gain, offset, output, mask);
}
