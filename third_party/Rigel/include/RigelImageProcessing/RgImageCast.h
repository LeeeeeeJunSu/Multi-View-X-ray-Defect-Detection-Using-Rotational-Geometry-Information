///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCast.h

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Casting a specific type of image to another type of image.
	/// 		The same role can be performed through the rg::Image::castFrom function.
	///
	/// @tparam	T1 	Generic type parameter for source image.
	/// @tparam	T2 	Generic type parameter for destination image.
	/// @tparam	Dim	Dimension of image.

	template <typename T1, typename T2, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageCast
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Casting a specific type of image to another type of image.
		///
		/// @param	src	source image.
		/// @param	dst	destination image.

		static void execute(rg::Image<T1, Dim>* src, rg::Image<T2, Dim>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Casting a specific type of image to another type of image.
/// 		The same role can be performed through the rg::Image::castFrom function.
///
/// @tparam	T1 	Generic type parameter for source image.
/// @tparam	T2 	Generic type parameter for destination image.
/// @tparam	Dim	Dimension of image.
/// @param	src	source image.
/// @param	dst	destination image.

template <typename T1, typename T2, uint Dim>
void rgImageCast(rg::Image<T1, Dim>* src, rg::Image<T2, Dim>* dst)
{
	rg::ImageCast<T1, T2, Dim>::execute(src, dst);
}