#pragma once
#include "RgThreeDGeometry.h"



namespace rg
{
	namespace rad
	{
		class RIGELRAD_API ResampleGeometry
		{
		public:
			static ThreeDGeometryPtr execute(ThreeDGeometryPtr orgGeometry, const std::vector<float>& gantryAngles);
			static ThreeDGeometryPtr execute(ThreeDGeometryPtr orgGeometry, double startIndex, double indexStep, int resultNumProj, bool circular);
		};
	}
}


RIGELRAD_API rg::rad::ThreeDGeometryPtr rgResampleGeometry(rg::rad::ThreeDGeometryPtr orgGeometry, const std::vector<float>& gantryAngles);
RIGELRAD_API rg::rad::ThreeDGeometryPtr rgResampleGeometry(rg::rad::ThreeDGeometryPtr orgGeometry, double startIndex, double indexStep, int resultNumProj, bool circular = false);
RIGELRAD_API double interpolateAngles(double angle1, double angle2, double r);
