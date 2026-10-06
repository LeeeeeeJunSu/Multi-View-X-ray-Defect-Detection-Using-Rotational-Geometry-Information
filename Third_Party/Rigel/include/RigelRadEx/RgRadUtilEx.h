#pragma once
#include "RigelCore/RgImageBase.h"
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRad/RgFanbeamGeometry.h"



namespace rg
{
	namespace rad
	{
		RIGELRADEX_API void writeSiemensParameter(const String& dir, ImageInfo<2>::Pointer projInfo, ThreeDGeometryPtr geometry, ImageInfo<3>::Pointer volInfo,
			rg::String projNameTempl, int startIdx = 0, RgVec4i crop = RgVec4i());

		RIGELRADEX_API void writeMitosParameter(const String& dir, ImageInfo<2>::Pointer projInfo, ThreeDGeometryPtr geometry, ImageInfo<3>::Pointer volInfo);
	}
}


