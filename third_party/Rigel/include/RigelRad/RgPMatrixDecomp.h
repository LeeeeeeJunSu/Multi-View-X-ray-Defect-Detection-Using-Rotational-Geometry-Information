#pragma once
#include "RigelCore/RgMatrixOperations.h"





namespace rg
{
	namespace rad
	{
		struct PMatrixDecompImpl;

		class RIGELRAD_API PMatrixDecomp
		{
		public:
			PMatrixDecomp(const RgMatrix3x4f& projectionMatrix, GeometryTypeConstants type);
			~PMatrixDecomp();

		public:
			RgVec2f getProjectionOffset() const;
			RgVec2f getSourceOffset() const;
			RgPoint3f getSourcePosition() const;
			float getSDD() const;
			float getSID() const;

		public:
			const RgMatrix3x3f& getIntrinsicMatrix() const;
			const RgMatrix3x4f& getExtrinsicMatrix() const;
			RgMatrix3x3f getRotationMatrix() const;

		private:
			std::unique_ptr<PMatrixDecompImpl> m_impl;
		};
	}
}
