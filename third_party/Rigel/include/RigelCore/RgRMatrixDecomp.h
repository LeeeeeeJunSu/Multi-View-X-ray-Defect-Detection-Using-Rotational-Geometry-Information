///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgRMatrixDecomp.h

#pragma once
#include "RigelCore/RgMatrixOperations.h"



namespace rg
{
	class RIGELCORE_API RMatrixDecomp
	{
	public:
		static RgVec3f execute(const RgMatrix3x3f& mat, RotationOrder order);
		static RgVec3f execute(const RgMatrix3x4f& mat, RotationOrder order);
		static RgVec3f execute(const RgMatrix4x4f& mat, RotationOrder order);
		static RgVec3f execute(const MatrixXf& mat, RotationOrder order);
	};
}


