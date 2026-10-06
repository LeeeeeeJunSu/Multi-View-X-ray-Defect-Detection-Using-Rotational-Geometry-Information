///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageExpandDim.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Extend a one-dimensional image to a two-dimensional image.
	/// 		The 2 dimensional image is created by copying the 1 dimensional image.
	///
	/// @tparam	T	Generic type parameter of image pixel format.
	/// 			
	/// @image html "ip_imageExpandDim.png" width=600px
	/// @image latex "ip_imageExpandDim.png" width=0.6\textwidth

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageExpandDim
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Extend a one-dimensional image to a two-dimensional image.
		///
		/// @param		src   		1-D image to expand
		/// @param		axis	 	The axis.(0 for X / 1 for Y)
		/// @param		numOfCopy	Number of copies.
		///
		/// @return	An pointer of Image&lt;T,2&gt;.

		static typename Image<T, 2>::Pointer execute(Image<T, 1>* src, int axis, int numOfCopy);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Extend a one-dimensional image to a two-dimensional image.
/// 		The 2 dimensional image is created by copying the 1 dimensional image.
///
/// @tparam	T	Generic type parameter of image pixel format.
///
/// @param		src   		1-D image to expand
/// @param		axis	 	The axis.(0 for X / 1 for Y)
/// @param		numOfCopy	Number of copies.
///
/// @return	A pointer of rg::Image&lt;T,Dim + 1&gt;.

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageExpandDim(rg::Image<T, 1>* src, int axis, int numOfCopy)
{
	return rg::ImageExpandDim<T>::execute(src, axis, numOfCopy);
}