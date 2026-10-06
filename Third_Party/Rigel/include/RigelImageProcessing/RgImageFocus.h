///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFocus.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A ImageFocus api. Measure the sharpness of the image
	/// 
	/// @tparam	T	Generic type parameter.

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageFocus
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Measure the sharpness of the image
		/// 		The higher the sharpness of the image, the larger the value is obtained.
		///
		/// @param        input	The input.
		/// @param        mask 	(Optional) The mask.
		///
		/// @return	A double.

		static double execute(Image<T, 2>* input, Image<uchar, 2>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Measure the sharpness of the image
		/// 		The higher the sharpness of the image, the larger the value is obtained.
		///
		/// @param        input	The input.
		/// @param        mask 	(Optional) The mask.
		///
		/// @return	A double.

		static double execute(Image<T, 3>* input, Image<uchar, 3>* mask = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 Measure the sharpness of the image
/// 		 The higher the sharpness of the image, the larger the value is obtained.
///
/// @tparam	T	Generic type parameter.
/// 			
/// @param      input	The input.
/// @param      mask 	(Optional) The mask.
///
/// @return	A double.

template <typename T>
double rgImageFocus(rg::Image<T, 2>* input, rg::Image<uchar, 2>* mask = nullptr){return rg::ImageFocus<T>::execute(input, mask);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 Measure the sharpness of the image. 
/// 		 The higher the sharpness of the image, the larger the value is obtained.
///
/// @tparam	T	Generic type parameter.
/// 			
/// @param      input	The input.
/// @param      mask 	(Optional) The mask.
///
/// @return	A double.

template <typename T>
double rgImageFocus(rg::Image<T, 3>* input, rg::Image<uchar, 3>* mask = nullptr){return rg::ImageFocus<T>::execute(input, mask);}