#pragma once
#include "RgProjectionGeometry.hpp"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		class FanbeamGeometryImpl;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A FanbeamGeometry api.
		class RIGELRAD_API FanbeamGeometry : public ProjectionGeometry<2>
		{
		public:
			using Self = FanbeamGeometry;
			rgNewMacro(Self);
			rgClassNameMacro(FanbeamGeometry);

		public:
			virtual ~FanbeamGeometry();

		public:
			FanbeamGeometryPtr copy() const;
			bool equals(FanbeamGeometryPtr val) const;
			bool equals(FanbeamGeometry* val) const;
		
		public:
			void addProjection(const float sid, const float sdd, float gantryAngleZ, const float projOffsetX = 0.0f, const float sourceOffsetX = 0.0f);
			void addProjectionInRadians(const float sid, const float sdd, float gantryAngleZ, const float projOffsetX = 0.0f, const float sourceOffsetX = 0.0f);
			void clear();

		public:
			float	getSID(int idx) const;
			float	getSDD(int idx) const;
			float	getGantryAngleZ(int idx) const;
			float	getSourceOffsetX(int idx) const;
			float	getProjectionOffsetX(int idx) const;
			float	getSourceAngle(int idx) const;
			float	getGantryAngleZInRadian(int idx) const;
			float	getSourceAngleInRadian(int idx) const;
			RgPoint2f	getSourcePosition(int idx) const;
			std::vector<float> getAngularGaps() const;
			std::vector<float> getAngularWeights() const;
		public:
			const std::vector<float>&	getGantryAngles() const;
			const std::vector<float>&	getSourceAngles() const;

		private:
			FanbeamGeometry();

		public:
			std::unique_ptr<FanbeamGeometryImpl> m_impl;
		};
	}
}
