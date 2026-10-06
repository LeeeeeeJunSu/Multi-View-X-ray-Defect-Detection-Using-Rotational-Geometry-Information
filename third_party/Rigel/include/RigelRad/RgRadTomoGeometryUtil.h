#pragma once
#include "RigelRad/RgThreeDGeometry.h"




namespace rg
{
	namespace rad
	{
		RIGELRAD_API rg::rad::ThreeDGeometryPtr readRadTomoGeometry(rg::String filename, rg::rad::GeometryTypeConstants type);
		RIGELRAD_API void writeRadTomoGemetry(rg::String filename, rg::rad::ThreeDGeometryPtr geometry);
	}
}