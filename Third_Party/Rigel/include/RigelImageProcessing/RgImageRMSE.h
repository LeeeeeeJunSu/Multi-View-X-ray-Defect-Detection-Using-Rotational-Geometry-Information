///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageRMSE.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculate a RMSE(Root Mean Squaired Error) value representing the difference between two images.
	/// 		It is mainly used to compare the results of certain processing.
	/// 		
	/// @image html "ip_rmse.png"
	/// @image latex "ip_rmse.png" width=0.5\textwidth
	/// 		
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageRMSE
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculate a value representing the difference between two images.
		/// 		Returns 0 if the two images are exactly the same.
		///
		/// @param 	src1	source image 1.
		/// @param 	src2	source image 2.
		///
		/// @return	A double.

		static double execute(Image<T, Dim>* src1, Image<T, Dim>* src2);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculate a value representing the difference between two images.
/// 		It is mainly used to compare the results of certain processing.
/// @image html "ip_rmse.png"
/// @image latex "ip_rmse.png" width=0.5\textwidth
/// 	   
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image
/// 			
/// @param 	src1	source image 1.
/// @param 	src2	source image 2.
///
/// @return	A RMSE value.

template <typename T, uint Dim>
inline double rgImageRMSE(rg::Image<T, Dim>* src1, rg::Image<T, Dim>* src2)
{
	return rg::ImageRMSE<T, Dim>::execute(src1, src2);
}