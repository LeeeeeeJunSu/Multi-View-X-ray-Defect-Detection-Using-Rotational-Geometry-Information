#pragma once
#include "RgBadPixelDetectionResult.h"




namespace rg
{
	enum class SearchingRange { Small, Medium, Large };
	
	class RIGELIMAGEPROCESSING_API BadPixelDetection
	{
	public:
		static BadPixelDetectionResultPtr execute(RgImage2us* image, SearchingRange range, float highThreshold = 1.3f, float lowThreshold = 0.6f);
	};
}

RIGELIMAGEPROCESSING_API rg::BadPixelDetectionResultPtr rgBadPixelDetection(RgImage2us* image, rg::SearchingRange range, float highThreshold = 1.3f, float lowThreshold = 0.6f);