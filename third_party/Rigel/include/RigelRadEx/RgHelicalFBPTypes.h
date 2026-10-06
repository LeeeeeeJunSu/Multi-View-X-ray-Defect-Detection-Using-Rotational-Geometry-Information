#pragma once

#include <cstddef>

namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief HelicalFBP 스트리밍 실행 계측. getStreamingStats() 로 조회한다.
		/// 		전송 뷰 수와 rebin 수행 뷰 수(마진 중복 포함)를 분리 집계한다.
		struct HelicalStreamingStats
		{
			unsigned long long TransferredViews = 0;   ///< source→GPU 전송 뷰 수
			unsigned long long TransferredBytes = 0;
			unsigned long long RebinnedViews = 0;      ///< rebin 수행 뷰 수 (ext 마진 중복 포함)
			double WeightSeconds = 0.0;                ///< weight 스택 생성 누적 시간
			double PrepareSeconds = 0.0;               ///< pull+rebin+ramp 누적 시간
			double BackprojectSeconds = 0.0;           ///< accumulate/finalize 누적 시간
			int NumSlabs = 0;
			int SlabSlices = 0;                        ///< 공칭 슬랩 두께 (z 슬라이스)
			int MaxWindowViews = 0;                    ///< 슬랩 뷰 창폭 최대값
			size_t EstimatedPeakBytes = 0;             ///< planner 예산 산식 추정치
		};
	}
}
