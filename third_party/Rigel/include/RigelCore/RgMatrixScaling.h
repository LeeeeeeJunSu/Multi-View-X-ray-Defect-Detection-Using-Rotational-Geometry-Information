///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixScaling.h

#pragma once
#include "RgMatrix.hpp"



namespace rg
{
	template <uint Dim>
	class RIGELCORE_API MatrixScaling
	{
	public:
		static Matrix<float, Dim, Dim>		execute(const Vector<float, Dim>& scale);
		static Matrix<float, Dim+1, Dim+1> executeHomogeneous(const Vector<float, Dim>& scale);
	};
}

