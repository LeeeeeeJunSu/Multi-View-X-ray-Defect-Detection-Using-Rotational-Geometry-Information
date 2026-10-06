///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFindIf.h

#ifndef __INTERNAL_IMAGE_FIND_IF_HPP__
#define __INTERNAL_IMAGE_FIND_IF_HPP__
#include "RigelCore/RgFunctional.hpp"
#include "RigelCore/RgPointSet.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Find the coordinates of all pixels that satisfy the given predicate.
	///
	/// @tparam	T   	Generic type parameter of image pixel format.
	/// @tparam	Dim 	Dimension of image.
	/// @tparam	Pred	Predicates such as rg::Equal rg::NotEqual, rg::GreaterThan, rg::GreaterThanEuqal, rg::LessThan, and  rg::LessThanEqual can be used..
	/// 				
	template <typename T, uint Dim, typename Pred>
	class RIGELIMAGEPROCESSING_API ImageFindIf
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Find the coordinates of all pixels that satisfy the given predicate.
		///
		/// @param		img 	The image.
		/// @param		pred	The predicate such as rg::Equal rg::NotEqual, rg::GreaterThan, rg::GreaterThanEuqal, rg::LessThan, and  rg::LessThanEqual can be used..
		/// @param		mask	(Optional) The mask. When a mask is passed, the search is performed only where the mask pixel is non-zero.
		///
		/// @return	A pointer of PointSet&lt;Dim&gt;.

		static typename PointSet<float, Dim>::Pointer execute(rg::Image<T, Dim>* img, Pred pred, rg::MaskImage<Dim>* mask = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Find the coordinates of all pixels that satisfy the given predicate.
		///
		/// @param		img   	The image.
		/// @param		pred  	The predicate such as rg::Equal rg::NotEqual, rg::GreaterThan, rg::GreaterThanEuqal, rg::LessThan, and  rg::LessThanEqual can be used..
		/// @param		output	The output.
		/// @param		mask  	(Optional) The mask. When a mask is passed, the search is performed only where the mask pixel is non-zero.
		///
		/// @return	A size_t.

		static size_t execute(rg::Image<T, Dim>* img, Pred pred, PointSet<float, Dim>* output, rg::MaskImage<Dim>* mask = nullptr);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The rgImageFindIf method extracts the coordinates of pixels for which the Predicate is satisfied from the image and returns it.
///
/// @param		img 	The image.
/// @param		pred	The predicate such as rg::Equal rg::NotEqual, rg::GreaterThan, rg::GreaterThanEuqal, rg::LessThan, and  rg::LessThanEqual can be used..
/// @param		mask	(Optional) The mask. Only works on non-zero pixels
///
/// @return	A pointer of rg::PointSet&lt;Dim&gt;.

template <typename T, uint Dim, typename Pred>
typename rg::PointSet<float, Dim>::Pointer rgImageFindIf(rg::Image<T, Dim>* img, Pred pred, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageFindIf<T, Dim, Pred>::execute(img, pred, mask);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The rgImageFindIf method extracts the coordinates of pixels for which the Predicate
/// 		is satisfied from the image and returns it.
///
/// @param		img   	The image.
/// @param		pred  	The predicate such as rg::Equal rg::NotEqual, rg::GreaterThan, rg::GreaterThanEuqal, rg::LessThan, and  rg::LessThanEqual can be used..
/// @param		output	The output.If the size of the output is greater than the
/// 						number of detected pixels, data is written to the output buffer
/// 						passed as an argument without creating a new one.
/// @param		mask  	(Optional) The mask. Only works on non-zero pixels
///
/// @return	A size_t The number of detected pixel.

template <typename T, uint Dim, typename Pred>
size_t rgImageFindIf(rg::Image<T, Dim>* img, Pred pred, rg::PointSet<float, Dim>* output, rg::MaskImage<Dim>* mask = nullptr)
{
	return rg::ImageFindIf<T, Dim, Pred>::execute(img, pred, output, mask);
}

#endif