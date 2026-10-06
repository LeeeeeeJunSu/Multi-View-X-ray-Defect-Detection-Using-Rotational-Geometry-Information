#pragma once
#include "RigelCore/RgPointSet.h"


namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageFindN
	{	
	public:
		static void highest(Image<T, Dim>* input, size_t N, float minVal, float maxVal, PointDataSet<T, float, Dim>* output);
		static void lowest(Image<T, Dim>* input, size_t N, float minVal, float maxVal, PointDataSet<T, float, Dim>* output);
	};
}


template <typename T, uint Dim>
void rgImageFindNHighest(rg::Image<T, Dim>* input, size_t N, float minVal, float maxVal, rg::PointDataSet<T, float, Dim>* output)
{
	rg::ImageFindN<T, Dim>::highest(input, N, minVal, maxVal, output);
}

template <typename T, uint Dim>
typename rg::PointDataSet<T, float, Dim>::Pointer rgImageFindNHighest(rg::Image<T, Dim>* input, size_t N, float minVal = 0.0f, float maxVal = 0.0f)
{
	typename rg::PointDataSet<T, float, Dim>::Pointer output = rg::PointDataSet<T, float, Dim>::New(input->getMemType(), input->getDeviceID());
	rg::ImageFindN<T, Dim>::highest(input, N, minVal, maxVal, output.get());
	return output;
}


template <typename T, uint Dim>
void rgImageFindNLowest(rg::Image<T, Dim>* input, size_t N, float minVal, float maxVal, rg::PointDataSet<T, float, Dim>* output)
{
	rg::ImageFindN<T, Dim>::lowest(input, N, minVal, maxVal, output);
}

template <typename T, uint Dim>
typename rg::PointDataSet<T, float, Dim>::Pointer rgImageFindNLowest(rg::Image<T, Dim>* input, size_t N, float minVal = 0.0f, float maxVal = 0.0f)
{
	typename rg::PointDataSet<T, float, Dim>::Pointer output = rg::PointDataSet<T, float, Dim>::New(input->getMemType(), input->getDeviceID());
	rg::ImageFindN<T, Dim>::lowest(input, N, minVal, maxVal, output.get());
	return output;
}

