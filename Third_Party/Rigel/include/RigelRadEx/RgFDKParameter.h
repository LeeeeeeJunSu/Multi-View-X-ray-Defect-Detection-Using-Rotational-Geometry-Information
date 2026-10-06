#pragma once

#include "RigelRad/RgRadDef.h"

namespace rg
{
	namespace rad
	{
		// FDK/InternalFDK 의 재구성 설정 파라미터 묶음.
		// I/O(projection source, volume sink, geometry, output projection)는 포함하지 않는다.
		// setFdkParameter 로 일괄 설정, getFdkParameter 로 일괄 조회하며 개별 setter/getter 도 그대로 유지된다.
		struct FDKParameter
		{
			bool  FDKWeighting = true;
			RampFilterType RampFilter = RampFilterType::RamLak;
			float RampFilterCutoffFrequency = 1.0f;
			bool  ShortScan = false;
			bool  OffsetScan = false;
			bool  LocalScan = false;
			bool  ForcePositivity = false;
			float TruncationCorrectionFactor = 0.1f;
			BackprojectionAlgorithmConstants BackprojectionAlgorithm = BackprojectionAlgorithmConstants::PixelDriven;
			bool  ShowExtraFOV = false;
		};
	}
}
