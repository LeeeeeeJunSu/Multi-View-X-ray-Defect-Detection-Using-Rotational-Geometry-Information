#pragma once
#include "RgAnalysisDef.h"
#include "RgBlobMap.h"
#include "RgContour.h"



namespace rg
{
	class RIGELANALYSIS_API FindContours
	{
	public:
		enum Mode { External, IncludeHoles };

		static std::vector<ContourPtr> execute(BlobMap<2>::Pointer blobmap, Mode mode, bool approximateSimple, rg::PixelConnectivityType connectivity);
	};
}


inline std::vector<rg::ContourPtr> rgFindContours(rg::BlobMap<2>::Pointer blobmap, rg::FindContours::Mode mode, bool approximateSimple, rg::PixelConnectivityType connectivity)
{return rg::FindContours::execute(blobmap, mode, approximateSimple, connectivity);}
