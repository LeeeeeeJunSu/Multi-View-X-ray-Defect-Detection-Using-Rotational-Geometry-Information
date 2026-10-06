#pragma once
#include "RgHelicalGeometry.h"




namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 경량 슬라이스 재구성입니다 (부록 A-5 후속 — GeoCal/Preview 전용).
		///
		/// 		rebinned RAW cone-parallel 스택에서 슬라이스 z 의 2D parallel sinogram 을
		/// 		추출(임상 MDCT z-보간 계열의 2D 근사)하고, ramp 필터 후 2D parallel BP 로
		/// 		재구성합니다. multi-turn 중복은 (θ,t)별 weight-sum 정규화가 처리하므로
		/// 		뷰 창을 1회전까지 제한해도(computeViewWindowForSlab 의 maxTurns) 편향 없이
		/// 		잡음만 증가합니다.
		///
		/// 		경사 광선의 면내 근사이므로 cone 이 클수록 오차가 커집니다. 정확한 재구성
		/// 		값이 필요한 용도(artifact correction 등)는 슬랩 재구성 경로를 사용하십시오.
		///
		/// 		전형적 사용 (offset X 탐색 등 반복 평가):
		/// 		  rebin 1회 → extractSliceSinogram 1회 → rgRampFilter 1회
		/// 		  → 후보마다 backproject(offsetU) (2D, 밀리초급).
		/// 		ramp 는 t 방향 LTI 라 시프트와 교환되므로 offset 은 필터 후
		/// 		BP 의 t-주소 시프트로 적용한다 (부록 A-6).
		class RIGELRAD_API HelicalSliceReconstruction
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	rebinned RAW(비필터) cone-parallel 스택에서 슬라이스 z 의 parallel sinogram 을
			/// 		추출합니다. host 스택 전용.
			///
			/// @param	rebinnedStack	ConeParallelRebinning::rebin 결과 (필터 전, host 메모리).
			/// 						높이는 nRows 전체 또는 row 밴드(rowBandFirst 기준)일 수 있습니다.
			/// @param	geometry		(크롭된) helical 기하.
			/// @param	sliceZ			슬라이스 z (mm, world).
			/// @param	sinogram		[out] sinogram (t × views). ramp 필터를 적용해 backproject 에 넘깁니다.
			/// @param	weights			[out] 가중 sinogram (validity × cone각 삼각 가중).
			/// @param	rowBandFirst	스택이 row 밴드 크롭본이면 밴드 시작 원 검출기 row. 전체면 0.
			static void extractSliceSinogram(Image<float, 3>* rebinnedStack, const HelicalGeometry& geometry,
				double sliceZ, RgImage2fPtr& sinogram, RgImage2fPtr& weights, int rowBandFirst = 0);

			///-------------------------------------------------------------------------------------------------
			/// @brief	ramp 필터된 sinogram 을 weight-sum 정규화 2D parallel BP 로 재구성합니다.
			/// 		host 전용. 스케일 규약은 3D cone-parallel BP 와 동일 (π·SDD/SOD).
			///
			/// @param	filteredSinogram	ramp 필터된 sinogram (t × views).
			/// @param	weights				extractSliceSinogram 의 가중 sinogram.
			/// @param	geometry			(크롭된) helical 기하.
			/// @param	outputSlice			[out] 재구성 슬라이스. Origin/Spacing 은 호출측이 설정 (host).
			/// @param	offsetU				projection offset X (검출기-평면 mm, 부록 A-6) —
			/// 							회전축의 검출기상 투영 위치. manual calibration sweep 의
			/// 							후보 값. 0 = nominal.
			static void backproject(Image<float, 2>* filteredSinogram, Image<float, 2>* weights,
				const HelicalGeometry& geometry, Image<float, 2>* outputSlice, double offsetU = 0.0);
		};
	}
}
