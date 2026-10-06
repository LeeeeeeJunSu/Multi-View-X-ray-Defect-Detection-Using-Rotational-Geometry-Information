///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageToPointDataSet.h

#pragma once
#include "RigelCore/RgPointSet.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Fills the data list by reading the pixel value of the specified position in the PointSet list of PointDataSet from the image.
	///
	/// @tparam	DataType  		Generic type parameter of image.
	/// @tparam	PointElemType  	Generic type parameter of point element.
	/// @tparam	Dim	Dimension of image.

	template <typename DataType, typename PointElemType, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageToPointDataSet
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the data list by reading the pixel value of the specified position in the
		/// 		PointSet list of PointDataSet from the image.
		///
		/// @param		inputImage	The input image.
		/// @param		ps		  	The points set. By using the Point information of this data,
		/// 						the pixel value at the corresponding position in the image is
		/// 						read and stored in data set.
		/// @param		data	  	The data set. 
		/// @param 		im		  	The interpolation method.

		static void execute(Image<DataType, Dim>* inputImage, PointSet<PointElemType, Dim>*ps, DataType* data, InterpolationMethod im);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction.
/// @brief	Fills the data list by reading the pixel value of the specified position in the
/// 		PointSet list of PointDataSet from the image.
///
/// @tparam	DataType  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	inputImage	The input image.
/// @param         	ps		  	The point data set. By using the Point information of this data, the pixel value at the corresponding position in the image is read and stored in data.
/// @param 		   	im		  	(Optional) The interpolation method, linear or nearest
/// 							neighbor(default)

template <typename DataType, typename PointElemType, uint Dim>
inline void rgImageToPointDataSet(rg::Image<DataType, Dim>* inputImage, rg::PointSet<PointElemType, Dim>*ps, DataType* data, rg::InterpolationMethod im = rg::InterpolationMethod::NearestNeighbor)
{	rg::ImageToPointDataSet<DataType, PointElemType, Dim>::execute(inputImage, ps, data, im);}