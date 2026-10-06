///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixIdentity.h

#pragma once




namespace rg
{
	template <uint Dim>
	class RIGELCORE_API MatrixIdentity
	{
	public:
		static Matrix<float, Dim, Dim>	execute();
	};
}



