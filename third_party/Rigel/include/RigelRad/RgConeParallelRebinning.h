#pragma once
#include "RgHelicalGeometry.h"




namespace rg
{
	class Stream;

	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 의 row-wise fan-to-parallel(cone-parallel) rebinning 입니다.
		/// 		(설계 문서 §4.1(1), 부호 규약 θ = β + γ 는 Phase 1 실측 확정)
		///
		/// 		native g[view][row][col] ↔ cone-parallel s[θ][row][t] 를 상호 변환합니다.
		/// 		t 그리드 간격 Δt = detPitchU·SOD/SDD, θ 그리드는 β 그리드와 동일합니다.
		/// 		Row(v) 는 보간하지 않습니다 (in-plane 해상도 보존).
		///
		/// @note	host/GPU(float) 를 지원합니다. 입력 메모리 타입에 따라 디스패치됩니다.
		class RIGELRAD_API ConeParallelRebinning
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	native stack 을 cone-parallel stack 으로 변환합니다.
			/// 		출력은 입력과 같은 크기·메모리 타입이며, spacing[0] 은 Δt 로 설정됩니다.
			/// 		스캔 범위 밖 샘플은 0 으로 채워집니다.
			///
			/// @param	nativeStack	native g[view][row][col] 스택 (float).
			/// @param	geometry	helical 기하.
			/// @param	stream		비동기 실행용 스트림(선택, GPU 경로).
			///
			/// @return	cone-parallel s[θ][row][t] 스택.
			static RgImage3fPtr rebin(Image<float, 3>* nativeStack, const HelicalGeometry& geometry, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	cone-parallel stack 을 native stack 으로 역변환합니다(역-rebin).
			///
			/// @param	coneParallelStack	cone-parallel s[θ][row][t] 스택 (float).
			/// @param	geometry			helical 기하.
			/// @param	stream				비동기 실행용 스트림(선택, GPU 경로).
			///
			/// @return	native g[view][row][col] 스택.
			static RgImage3fPtr derebin(Image<float, 3>* coneParallelStack, const HelicalGeometry& geometry, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	스캔 양끝 뷰의 무효(0) 경계를 최근접 유효값으로 in-place 연장합니다.
			/// 		tangential ramp(비국소 필터) 적용 전에 호출해 hard-step 오염을 방지합니다.
			/// 		연장 구간은 이후 weight(validity) 마스킹으로 제거됩니다.
			///
			/// @param [in,out]	coneParallelStack	연장할 cone-parallel 스택 (제자리에서 갱신).
			/// @param			geometry			helical 기하.
			/// @param			stream				비동기 실행용 스트림(선택, GPU 경로).
			static void extendInvalidBoundary(Image<float, 3>* coneParallelStack, const HelicalGeometry& geometry, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	t 그리드 간격 Δt = detPitchU·SOD/SDD 를 반환합니다.
			/// @param	geometry	helical 기하.
			/// @return	Δt (mm).
			static double deltaT(const HelicalGeometry& geometry);

			///-------------------------------------------------------------------------------------------------
			/// @brief	t 인덱스 k 의 물리 t 좌표를 반환합니다.
			/// @param	geometry	helical 기하.
			/// @param	k			t 인덱스.
			/// @return	물리 t 좌표 (mm).
			static double tOf(const HelicalGeometry& geometry, int k);

			///-------------------------------------------------------------------------------------------------
			/// @brief	지정한 뷰의 유효 t 인덱스 구간을 산출합니다.
			/// @param		geometry	helical 기하.
			/// @param		viewIndex	뷰 인덱스.
			/// @param [out]	k0			유효 구간 시작 t 인덱스.
			/// @param [out]	k1			유효 구간 끝 t 인덱스.
			/// @return	유효 샘플이 하나라도 있으면 true, 없으면 false.
			static bool validColRange(const HelicalGeometry& geometry, int viewIndex, int& k0, int& k1);
		};
	}
}
