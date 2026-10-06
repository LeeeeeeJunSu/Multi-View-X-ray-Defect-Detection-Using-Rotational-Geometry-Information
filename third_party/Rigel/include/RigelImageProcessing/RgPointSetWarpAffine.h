///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgPointSetWarpAffine.h

#pragma once
#include "RigelCore/RgPointSet.h"



namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API PointSetWarpAffine
	{
	public:
		static void execute(PointSet<T, Dim>* pointSet, const Matrix<T, Dim, Dim + 1>& mat, PointSet<T, Dim>* dst);

		static void execute(PointSet<T, Dim>* pointSet, const Matrix<T, Dim + 1, Dim + 1>& mat, PointSet<T, Dim>* dst);
	};
}


template <typename T, uint Dim>
void rgPointSetWarpAffine(rg::PointSet<T, Dim>* pointSet, const rg::Matrix<T, Dim, Dim + 1>& mat, rg::PointSet<T, Dim>* dst)
{rg::PointSetWarpAffine<T, Dim>::execute(pointSet, mat, dst);}

template <typename T, uint Dim>
void rgPointSetWarpAffine(rg::PointSet<T, Dim>* pointSet, const rg::Matrix<T, Dim + 1, Dim + 1>& mat, rg::PointSet<T, Dim>* dst)
{rg::PointSetWarpAffine<T, Dim>::execute(pointSet, mat, dst);}



template <typename T, uint Dim>
typename rg::PointSet<T, Dim>::Pointer rgPointSetWarpAffine(rg::PointSet<T, Dim>* pointSet, const rg::Matrix<T, Dim, Dim + 1>& mat)
{
	typename rg::PointSet<T, Dim>::Pointer dst = rg::PointSet<T, Dim>::New(pointSet->getMemType(), pointSet->size(), pointSet->getDeviceID());
	rg::PointSetWarpAffine<T, Dim>::execute(pointSet, mat, dst.get());
	return dst;
}

template <typename T, uint Dim>
typename rg::PointSet<T, Dim>::Pointer rgPointSetWarpAffine(rg::PointSet<T, Dim>* pointSet, const rg::Matrix<T, Dim + 1, Dim + 1>& mat)
{
	typename rg::PointSet<T, Dim>::Pointer dst = rg::PointSet<T, Dim>::New(pointSet->getMemType(), pointSet->size(), pointSet->getDeviceID());
	rg::PointSetWarpAffine<T, Dim>::execute(pointSet, mat, dst.get());
	return dst;
}