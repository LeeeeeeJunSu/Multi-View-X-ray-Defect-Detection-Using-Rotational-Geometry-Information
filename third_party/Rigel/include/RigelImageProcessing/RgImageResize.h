///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageResize.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Operators for N-D image resizing
	///
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageResize
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Resize the size of the input image to match the size of the output image.
		/// 		Physical information is not adjusted, so if physical information needs to be adjusted, 
		/// 		it must be adjusted manually.
		///
		/// @param     	in 	The input image.
		/// @param     	out	The output image.

		static void execute(rg::Image<T, Dim>* in, rg::Image<T, Dim>* out);
	};
}
///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	This function resize the size of the input image to match the size of the output image.
/// 		Physical information is not adjusted, so if physical information needs to be adjusted, 
/// 		it must be adjusted manually.
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param     	in 	The input image.
/// @param     	out	The output image.

template <typename T, uint Dim>
void rgImageResize(typename rg::Image<T, Dim>* in, typename rg::Image<T, Dim>* out)
{
	rg::ImageResize<T, Dim>::execute(in, out);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	This function resize the size using the given factor.
/// 		Physical information is not adjusted, so if physical information needs to be adjusted, 
/// 		it must be adjusted manually.
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param     	in	  	The input image.
/// @param 		factor	The factor.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of resized image.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageResize(typename rg::Image<T, Dim>* in, const rg::Size<float, Dim>& factor)
{
	rg::Size<uint, Dim> outsize;
	for (int i = 0; i < Dim; i++)
		outsize[i] = uint((float)in->Size[i] * factor[i]);
	typename rg::Image<T, Dim>::Pointer out = rg::Image<T, Dim>::New(in->getMemType(), outsize, in->getDeviceID());
	rg::ImageResize<T, Dim>::execute(in, out.get());
	return out;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	This function resize the size using the given size.
/// 		Physical information is not adjusted, so if physical information needs to be adjusted, 
/// 		it must be adjusted manually.
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image
/// 			
/// @param     	in		   	The input image.
/// @param 		target_size	Size of the target image.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of resized image.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageResize(typename rg::Image<T, Dim>* in, const rg::Size<uint, Dim>& target_size)
{
	typename rg::Image<T, Dim>::Pointer out = rg::Image<T, Dim>::New(in->MemType, target_size, in->DeviceID);
	rg::ImageResize<T, Dim>::execute(in, out.get());
	return out;
}

