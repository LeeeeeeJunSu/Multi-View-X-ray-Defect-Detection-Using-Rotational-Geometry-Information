///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCountIf.h

#ifndef __INTERNAL_IMAGE_COUNT_IF_HPP__
#define __INTERNAL_IMAGE_COUNT_IF_HPP__
#include "RigelCore/RgFunctional.hpp"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A ImageCountIf api. Count the number of pixels that satisfy the predicate
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam	Dim 	Type of the image dim.
	/// @tparam	Pred	Type of the predicate.

	template <typename T, uint Dim, typename Pred>
	class RIGELIMAGEPROCESSING_API ImageCountIf
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Count the number of pixels that satisfy the predicate
		/// 		
		///
		/// @param	img 	The image.
		/// @param	pred	The predicate. rg::Equal<T>,  rg::NotEqual<T>, rg::GreaterThan<T>, rg::GreaterThanEqual<T>, rg::LessThan<T>, rg::LessThanEqual<T> 등의 Predicate 을 사용할 수 있다.
		/// @param	mask	If the mask is not nullptr, it is performed only in the non-zero area.
		///
		/// @return	An uint.

		static uint execute(rg::Image<T, Dim>* img, Pred pred, rg::MaskImage<Dim>* mask);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value equal to a specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfEqual(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{ return rg::ImageCountIf<T, Dim, rg::Equal<T>>::execute(img, rg::Equal<T>(val), mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value that is different from the specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfNotEqual(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::NotEqual<T>>::execute(img, rg::NotEqual<T>(val), mask);
}

template <typename T, uint Dim>
uint64 rgImageCountIfNotFinite(rg::Image<T, Dim>* img, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::NotFinite<T>>::execute(img, rg::NotFinite<T>(), mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value greater than a specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfGreaterThan(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::GreaterThan<T>>::execute(img, rg::GreaterThan<T>(val), mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value greater than or equal to a specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfGreaterThanEqual(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::GreaterThanEqual<T>>::execute(img, rg::GreaterThanEqual<T>(val), mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value less than a specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfLessThan(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::LessThan<T>>::execute(img, rg::LessThan<T>(val), mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Counts pixels in an image that have a value less than or equal to a specified value
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param  img 	The image.
/// @param  val 	The value for comparison
/// @param  mask	(Optional) The mask.
///
/// @return	An uint64.

template <typename T, uint Dim>
uint64 rgImageCountIfLessThanEqual(rg::Image<T, Dim>* img, T val, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageCountIf<T, Dim, rg::LessThanEqual<T>>::execute(img, rg::LessThanEqual<T>(val), mask);
}



#endif
