///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixDeterminant.h

#pragma once
#include "RgMatrix.hpp"
#include "RgMatrixX.h"


namespace rg
{
	template <typename T>
	class RIGELCORE_API MatrixDeterminant
	{
	public:
		static float execute(const Matrix<T, 1, 1>& M);

		static float execute(const Matrix<T, 2, 2>& M);

		static float execute(const Matrix<T, 3, 3>& M);

		static float execute(const Matrix<T, 4, 4>& M);
	};
}

template <typename T, uint Dim>
float rgMatrixDeterminant(const rg::Matrix<T, Dim, Dim>& M)
{return rg::MatrixDeterminant<T>::execute(M);}
