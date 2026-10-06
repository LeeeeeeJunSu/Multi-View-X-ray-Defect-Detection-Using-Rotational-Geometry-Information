///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageInvert.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Creates a reversed image
	///
	/// @tparam	T  	Generic type parameter of image. 
	/// @tparam	Dim	Dimension of image
	/// @remark Only 8-bit format images can be used as input and output images.(uchar, rgb or rgba)

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageInvert
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a reversed image
		///
		/// @param         	input 	The image image. 
		/// @param         	output 	The output image
		/// @param         	mask	The mask. If not null, the operation is performed only at non-zero positions among the pixels of the mask image.

		static void execute(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, rg::MaskImage<Dim>* mask);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Creates a reversed image
///
/// @tparam	T  		Generic type parameter of image.
/// @tparam	Dim		Dimension of image
/// 				
/// @param         	input	The input image.
/// @param         	mask 	(Optional) The mask. If not null, the operation is performed only at non-zero positions among the pixels of the mask image.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.
/// @remark Only 8-bit format images can be used as input and output images.(uchar, rgb or rgba)

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer	rgImageInvert(rg::Image<T, Dim>* input, rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageInvert<T, Dim>::execute(input, output.get(), mask);
	return output;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Creates a reversed image
///
/// @tparam	T  	Generic type parameter of image. 
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	input 	The input image. 
/// @param         	output	The output image.
/// @param         	mask  	(Optional) The mask. If not null, the operation is performed only at non-zero positions among the pixels of the mask image.
/// @remark Only 8-bit format images can be used as input and output images.(uchar, rgb or rgba)

template <typename T, uint Dim>
void	rgImageInvert(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageInvert<T, Dim>::execute(input, output, mask);
}