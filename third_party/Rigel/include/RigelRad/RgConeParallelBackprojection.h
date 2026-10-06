#pragma once
#include "RgHelicalGeometry.h"




namespace rg
{
	class Stream;

	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 의 cone-parallel 도메인 직접 backprojection 입니다.
		/// 		(Tang 2006 식 (6), 설계 문서 §4.1(4))
		///
		/// 		역-rebin 없이 filtered cone-parallel stack 을 voxel-driven 으로 역투영합니다.
		/// 		거리가중 R/√(R²+Z²), 정규화는 voxel 별 weight-sum
		/// 		(f = Σ(wdist·W·s̃)/Σ(wdist·W) × viewsPerRotation, multi-turn 일반화).
		///
		/// @note	입력 filtered stack 은 cosine pre-weight **없이** tangential ramp 만 적용된
		/// 		것이어야 합니다 (Tang 2006 식 (7) — cone 방향 가중은 BP 의 R/√(R²+Z²) 담당).
		/// @note	host/GPU(float) 를 지원합니다. 세 이미지는 같은 메모리 타입이어야 합니다.
		class RIGELRAD_API ConeParallelBackprojection
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	cone-parallel stack 을 볼륨에 역투영합니다.
			///
			/// @param	filteredStack	tangential ramp 적용된 cone-parallel stack (cos pre-weight 없음)
			/// @param	weightStack  	HelicalWeightFilter::buildWeightStack 결과 (동일 크기/메모리)
			/// @param	geometry	 	helical 기하
			/// @param	outputVolume 	재구성 볼륨. 기존 내용은 덮어씁니다.
			/// 						direction 은 축 정렬(대각 ±1)이어야 합니다.
			/// @param	stream		 	비동기 실행용 스트림(선택, GPU 경로).
			/// @param	rowBandFirst 	스택이 row 밴드 크롭본이면 밴드 시작 원 검출기 row (부록 A-5). 전체면 0.
			static void execute(Image<float, 3>* filteredStack, Image<float, 3>* weightStack,
				const HelicalGeometry& geometry, Image<float, 3>* outputVolume, rg::Stream* stream = nullptr,
				int rowBandFirst = 0);

			///-------------------------------------------------------------------------------------------------
			/// @brief	정규화 없이 num += Σ(wdist·W·s̃), den += Σ(wdist·W) 를 누적합니다 (부록 A-5).
			/// 		뷰 청크 분할 처리용: 청크마다 accumulate 를 호출하고 마지막에 finalize.
			/// 		weight-sum 정규화가 분할과 교환되므로 청크 합산 결과는 일괄 처리와 일치합니다
			/// 		(float 중간 저장 반올림 수준 차이).
			///
			/// @param	filteredStack	청크의 filtered cone-parallel stack.
			/// @param	weightStack  	청크의 weight stack — **창 전체 geometry** 로
			/// 						buildWeightStack(viewFirst/viewLast) 생성한 것 (conjugate 일관성).
			/// @param	geometry	 	청크 geometry (cropViews 결과).
			/// @param	numVolume	 	[in/out] 분자 누적 볼륨. 최초 호출 전 0 으로 초기화할 것.
			/// @param	denVolume	 	[in/out] 분모 누적 볼륨. 최초 호출 전 0 으로 초기화할 것.
			/// @param	stream		 	비동기 실행용 스트림(선택, GPU 경로).
			/// @param	rowBandFirst 	청크 스택의 row 밴드 시작 원 검출기 row. 전체면 0.
			static void accumulate(Image<float, 3>* filteredStack, Image<float, 3>* weightStack,
				const HelicalGeometry& geometry, Image<float, 3>* numVolume, Image<float, 3>* denVolume,
				rg::Stream* stream = nullptr, int rowBandFirst = 0);

			///-------------------------------------------------------------------------------------------------
			/// @brief	누적을 종료합니다: outputVolume = num/den × π·(SDD/SOD).
			///
			/// @param	numVolume	 	accumulate 로 누적한 분자 볼륨.
			/// @param	denVolume	 	accumulate 로 누적한 분모 볼륨.
			/// @param	geometry	 	helical 기하 (스케일 상수).
			/// @param	outputVolume 	[out] 재구성 볼륨 (num/den 과 동일 크기/메모리).
			/// @param	stream		 	비동기 실행용 스트림(선택, GPU 경로).
			static void finalize(Image<float, 3>* numVolume, Image<float, 3>* denVolume,
				const HelicalGeometry& geometry, Image<float, 3>* outputVolume, rg::Stream* stream = nullptr);
		};
	}
}
