#pragma once
#include "RgHelicalGeometry.h"




namespace rg
{
	class Stream;

	namespace rad
	{
		/// @brief	helical weight map 모드
		enum class HelicalWeightMode
		{
			Validity,   ///< 1(유효 rebin 샘플) / 0(스캔 범위 밖) — 정규화 마스크
			W2DHalf,    ///< 0.5 · validity (full-scan w2d 상수형)
			W3D,        ///< w3d · validity (cone angle 의존 3D weighting)
		};

		/// @brief	weight map 생성 옵션
		struct HelicalWeightOptions
		{
			HelicalWeightMode mode = HelicalWeightMode::Validity;
			double k = 0.0;   ///< w3d 지수. 0 이하 = 자동(k = 4/h — 유효 지수 k·h ≈ 4 유지).
			                  ///< 실장비 실측 근거: h=0.149→k≈27, h=0.496→k≈8 이 적정 대역과 일치.
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 의 cone-parallel 도메인 weight map 을 생성합니다.
		///
		/// 		w3d 는 nearest conjugate(multi-turn 포함) 대비 비율형으로 계산하며,
		/// 		특이점(α≈α_c≈0)은 0.5, conjugate 부재 구간은 1.0 으로 처리합니다.
		///
		/// @note	host/GPU(float) 를 지원합니다.
		class RIGELRAD_API HelicalWeightFilter
		{
		public:
			/// @brief	cone-parallel stack 과 동일 배열 [t][row][view] 의 weight stack 을
			/// 		지정한 메모리 타입에 직접 생성합니다.
			///
			/// @param	geometry		helical 기하 (h 및 conjugate 계산에 사용).
			/// @param	options			weight 모드와 w3d 지수 k. k ≤ 0 이면 k = 4/h 로 자동 결정합니다.
			/// @param	memType			생성할 weight stack 의 메모리 타입(Host/GPU).
			/// @param	deviceID		GPU 디바이스 ID (GPU 경로).
			/// @param	stream			비동기 실행용 스트림(선택, GPU 경로).
			/// @param	rowBandFirst	row 밴드 크롭: 출력 row 0 의 원 검출기 row. 전체면 0.
			/// @param	rowBandRows		밴드 row 수. ≤ 0 이면 nRows − rowBandFirst (전체).
			/// @param	viewFirst		뷰 서브구간 출력 (청크 처리): 시작 뷰. 음수면 전체.
			/// 						conjugate 탐색은 geometry 의 전체 스캔 범위 기준이므로,
			/// 						**창 전체 geometry** 에 서브구간을 지정해야 청크 합산이
			/// 						창 일괄 생성과 일치합니다 (청크 크롭 geometry 를 주면 안 됨).
			/// @param	viewLast		서브구간 끝 뷰 (포함). 음수면 전체.
			///
			/// @return	[t][row(밴드)][view(서브구간)] 배열의 weight stack.
			static RgImage3fPtr buildWeightStack(const HelicalGeometry& geometry, const HelicalWeightOptions& options,
				RgMemType memType = RgMemHost, int deviceID = 0, rg::Stream* stream = nullptr,
				int rowBandFirst = 0, int rowBandRows = 0, int viewFirst = -1, int viewLast = -1);
		};
	}
}
