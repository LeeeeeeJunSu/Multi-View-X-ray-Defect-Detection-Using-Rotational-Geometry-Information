#pragma once
#include "RigelRad/RgFanbeamGeometry.h"
#include "RigelRad/RgPreview.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	ASD-POCS(제약형 TV)의 t_frac 프리뷰. 2D 팬빔 슬라이스에 대해 t_frac_min~t_frac_max 를
		///			numOfPreview 개로 나눠 한 번의 배치 재구성으로 각 t_frac 결과를 동시에 생성한다(UI 선택용).
		///
		/// @ref MBIRLambdaPreview 와 동일한 Z-스택 트릭(슬라이스 = t_frac 축)을 쓰되, 배치 코어는
		/// @ref AsdPocsFanbeamCore (per-slice t₀·per-slice 동결)다. t₀ 앵커는 3D @ref ASDPOCS 규약과 동일하게
		/// **TV(가우시안 σ 평활 FDK)**로 1회 측정하고(σ = @ref ASDPOCS::kT0AnchorSigma, FBP 로 대체), 각 슬라이스
		/// t₀(v) = clampTFrac(t_frac(v)) × t_anchor 로 정한다. t_frac clamp([1e-4, 5.0])와 σ 는 @ref ASDPOCS 의
		/// 공개 상수를 공유해 3D 제품층과 "같은 값 = 같은 의미"가 성립한다.
		///
		/// @note **FP 알고리즘 불일치**: 배치 POCS FP 는 preview_execute(SiddonForwardProjection 위임)라
		///       algorithm 선택이 불가하다(3D @ref ASDPOCS 는 ExactRayDriven). 파라미터 경향 탐색에는 무해하나
		///       절대 화질을 3D 제품 재구성과 1:1 비교할 때는 이 편차를 감안한다.
		///
		/// @tparam	T	재구성 픽셀 타입 (float 권장)
		template <typename T>
		class RIGELRADEX_API ASDPOCSPreview
		{
		public:
			ASDPOCSPreview(int numOfPreview = 20);
			~ASDPOCSPreview();

		public:
			/// @brief	외부 반복 상한. 기본 50(3D @ref ASDPOCS 와 동일).
			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);

			/// @brief	POCS(OS-SART) subset 수. 기본 10(3D 와 동일). subset 당 투영 수 >= 2.
			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);

			/// @brief	t_frac 프리뷰 범위. min==max 거부, min>max 스왑, clamp 도메인([1e-4, 5.0] 양단
			///			폐구간 — @ref ASDPOCS::clampTFrac 기준) 밖 값(NaN 포함)도 거부(라벨-실적용 불일치 차단).
			///			기본 [0.5, 3.0].
			void	setTFracRange(float minVal, float maxVal);
			float	getTFracMin() const;
			float	getTFracMax() const;

			/// @brief	POCS 초기 볼륨을 FBP 로 warm-start 할지(기본 false, flat=0 시작).
			///			3D @ref ASDPOCS::setInitializeWithFDK 대응. t₀ 앵커 측정용 FBP 를 재사용한다.
			bool	getInitializeWithFBP() const;
			void	setInitializeWithFBP(bool val);

			/// @brief	측정된 t₀ 앵커 = TV(가우시안 σ 평활 FBP) (**읽기 전용**, execute() 이후 유효).
			double	getT0Anchor() const;

		public:
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::ImageInfo<2>* sliceInfo, rg::Win32Event& stopEvent);
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::Image<T, 2>* slice, rg::Win32Event& stopEvent);

		public:
			RgSignal<void(float)>& progressEvent();

		private:
			const int NumOfPreview;
			RgSignal<void(float)> ProgressEvent;
			int		m_numOfIteration;
			int		m_numberOfSubset;
			float	m_tFracMin;
			float	m_tFracMax;
			bool	m_initFBP;
			double	m_tAnchor;
		};
	}
}
