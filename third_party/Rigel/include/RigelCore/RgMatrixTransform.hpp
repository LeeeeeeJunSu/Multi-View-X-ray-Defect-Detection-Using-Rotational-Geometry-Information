///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixTransform.hpp

#ifndef __RIGE_MATRIX_TRANSFORM_HPP__
#define __RIGE_MATRIX_TRANSFORM_HPP__
#include"RgMatrix.hpp"


namespace rg
{
	template <typename T>
	_DEV_HOST_DEVICE_ rg::Vector<T, 2>  affineTransformPoint(const rg::Matrix<T, 2, 3> &mat, T x, T y)
	{
		rg::Vector<T, 2> ret;
		ret[0] += mat.data_[0][0] * x;
		ret[0] += mat.data_[0][1] * y;
		ret[0] += mat.data_[0][2];

		ret[1] += mat.data_[1][0] * x;
		ret[1] += mat.data_[1][1] * y;
		ret[1] += mat.data_[1][2];
		return ret;
	}

	template <typename T>
	_DEV_HOST_DEVICE_ rg::Vector<T, 3>  affineTransformPoint(const rg::Matrix<T, 3, 4> &mat, T x, T y, T z)
	{
		rg::Vector<T, 3> ret;

		ret[0] += mat.data_[0][0] * x;
		ret[0] += mat.data_[0][1] * y;
		ret[0] += mat.data_[0][2] * z;
		ret[0] += mat.data_[0][3];

		ret[1] += mat.data_[1][0] * x;
		ret[1] += mat.data_[1][1] * y;
		ret[1] += mat.data_[1][2] * z;
		ret[1] += mat.data_[1][3];

		ret[2] += mat.data_[2][0] * x;
		ret[2] += mat.data_[2][1] * y;
		ret[2] += mat.data_[2][2] * z;
		ret[2] += mat.data_[2][3];
		return ret;
	}






	template <typename T>
	_DEV_HOST_DEVICE_ rg::Vector<T, 2>  perspectiveTransformPoint(const rg::Matrix<T, 3, 3> &mat, T x, T y)
	{
		float z = 1.0f / ((mat.data_[2][0] * x) + (mat.data_[2][1] * y) + (mat.data_[2][2]));
		rg::Vector<T, 2> ret;
		ret[0] = ((mat.data_[0][0] * x) + (mat.data_[0][1] * y) + (mat.data_[0][2])) * z;
		ret[1] = ((mat.data_[1][0] * x) + (mat.data_[1][1] * y) + (mat.data_[1][2])) * z;
		return ret;
	}

	template <typename T>
	_DEV_HOST_DEVICE_ rg::Vector<T, 3>  perspectiveTransformPoint(const rg::Matrix<T, 4, 4> &mat, T x, T y, T z)
	{
		float w = 1.0f / ((mat.data_[2][0] * x) + (mat.data_[2][1] * y) + (mat.data_[2][2] * z) + (mat.data_[2][3]));
		rg::Vector<T, 3> ret;
		ret[0] = ((mat.data_[0][0] * x) + (mat.data_[0][1] * y) + (mat.data_[0][2] * z) + (mat.data_[0][3])) * w;
		ret[1] = ((mat.data_[1][0] * x) + (mat.data_[1][1] * y) + (mat.data_[1][2] * z) + (mat.data_[1][3])) * w;
		ret[2] = ((mat.data_[2][0] * x) + (mat.data_[2][1] * y) + (mat.data_[2][2] * z) + (mat.data_[2][3])) * w;
		return ret;
	}
}



#endif