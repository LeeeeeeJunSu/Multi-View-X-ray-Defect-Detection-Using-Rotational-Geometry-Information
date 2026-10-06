///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixTranslation.h

#pragma once
#include"RgMatrix.hpp"



namespace rg
{
	template <uint Dim>
	class RIGELCORE_API MatrixTranslation
	{
	public:
		static Matrix<float, Dim+1, Dim+1> executeHomogeneous(const Vector<float, Dim>& v);
	};
}


