#pragma once
#include "RigelCore/RgHistogram.h"


namespace rg
{
	struct HistogramPeak
	{
		uint histoIdx;
		float bin;
		uint freq;
		float modeMinimumBin;
		float modeMaximumBin;
		uint modeFreq;
	};

	class RIGELIMAGEPROCESSING_API HistogramPeakDetection
	{
	public:
		static std::vector<HistogramPeak> execute(Histogram* histo, uint minFreq, uint suppressRad, uint smoothLevel = 3);
	};
}


inline std::vector<rg::HistogramPeak> rgHistogramPeakDetection(rg::Histogram* histo, uint minFreq, uint suppressRad, uint smoothLevel = 1)
{return rg::HistogramPeakDetection::execute(histo, minFreq, suppressRad, smoothLevel);}
