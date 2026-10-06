///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgPointSetToImage.h

#pragma once
#include "RigelCore/RgPointSet.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Changes the values of pixels corresponding to coordinates given through PointSet in the image to values given through DataSet.
	///
	/// @tparam	DataType  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image.

	template <typename DataType, uint Dim>
	class RIGELIMAGEPROCESSING_API PointDataSetToImage
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Changes the values of pixels corresponding to coordinates given through PointSet in the image to values given through DataSet.
		///
		/// @param         	pointSet	The set of coordinates and values you want to change
		/// @param         	dst			output image.

		static void execute(PointSet<float, Dim>* pointSet, DataType* values, Image<DataType, Dim>* dst);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Changes the value of the pixel corresponding to the coordinates given through the PointSet in the image to a specific value.
		///
		/// @param         	pointSet	The set of coordinates you want to change
		/// @param 		   	val			The value to change.
		/// @param         	dst			output image.

		static void execute(PointSet<float, Dim>* pointSet, DataType val, Image<DataType, Dim>* dst);
	};



}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Point set to image
///
/// @tparam	DataType  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// @param         	pointSet	The set of coordinates and values you want to change
/// @param         	dst			output image.

template <typename DataType, uint Dim>
inline void rgPointDataSetToImage(rg::PointSet<float, Dim>* pointSet, DataType* values, rg::Image<DataType, Dim>* dst)
{	rg::PointDataSetToImage<DataType, Dim>::execute(pointSet, values, dst); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Point set to image
///
/// @tparam	DataType  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// @param         	pointSet	The set of coordinates you want to change
/// @param 		   	val			The value to change.
/// @param         	dst			output image.

template <typename DataType, uint Dim>
inline void rgPointDataSetToImage(rg::PointSet<float, Dim>* pointSet, DataType val, rg::Image<DataType, Dim>* dst)
{
	rg::PointDataSetToImage<DataType, Dim>::execute(pointSet, val, dst);
}