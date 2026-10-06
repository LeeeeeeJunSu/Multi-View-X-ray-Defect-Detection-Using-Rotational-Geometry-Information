#pragma once
#include "RigelRad/RgThreeDGeometry.h"





namespace rg
{
	namespace rad
	{
		class RIGELRAD_API SmoothGeometry
		{
		public:
			SmoothGeometry();
			~SmoothGeometry();

			void setMethod(SmoothGeometryMethod method);
			SmoothGeometryMethod getMethod() const;

			void setAllFlags(bool val);

			bool getProjOffsetX() const;
			void setProjOffsetX(bool val);

			bool getProjOffsetY() const;
			void setProjOffsetY(bool val);

			bool getSID() const;
			void setSID(bool val);

			bool getSDD() const;
			void setSDD(bool val);

			bool getInplaneRotationAngle() const;
			void setInplaneRotation(bool val);

			bool getOutOfPlaneRotation() const;
			void setOutOfPlaneRotation(bool val);

			bool getSourceOffsetX() const;
			void setSourceOffsetX(bool val);

			bool getSourceOffsetY() const;
			void setSourceOffsetY(bool val);

			void setSmoothIntensity(uint val);
			bool getSmoothIntensity(uint val) const;

			void setOutlierDetectionParameters(uint windowSize, double k);
			void setSavitzkyGolayParameters(uint halfWindow, uint polynomialDegree);

			rg::rad::ThreeDGeometryPtr execute(rg::rad::ThreeDGeometryPtr inputGeometry) const;
			rg::rad::ThreeDGeometryPtr execute(GeometryTypeConstants type, const std::vector<GeometryParameter>& params) const;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
