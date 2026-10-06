#pragma once
#include "RigelRad/RgFanbeamGeometry.h"
#include "RigelRad/RgPreview.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	ADMM-TV(PWLS + prox-TV)의 α 프리뷰. 2D 팬빔 슬라이스에 대해 α_min~α_max 를 numOfPreview
		///			개로 나눠 각 α 결과를 생성한다(UI 선택용).
		///
		/// @ref MBIRLambdaPreview 와 동일한 Z-스택 트릭(슬라이스 = α 축)을 쓰되, 배치 코어는
		/// @ref AdmmTvFanbeamCore (per-slice alphaScale, 공유 데이터항)다. 각 슬라이스 alphaScale(v) =
		/// clamp01(α(v)) × @ref ADMMTV::fMax() 로 3D 제품층과 "같은 값 = 같은 의미"가 성립한다(f_max 공유).
		///
		/// @note **kMax 기본 50**: 3D @ref ADMMTV 기본(30)보다 크다. β coarse-to-fine 스케줄에서 TV 가 α 축을
		///       따라 단조가 되려면(프리뷰 게이트) 충분한 반복이 필요해 kMax ≥ ~50 로 잡았다. 최종 soft-threshold
		///       κ_final = alphaScale/(2·βbase) 는 kMax 와 무관하므로 α 의미(정규화 강도)는 kMax 와 독립이다.
		/// @note **FP 알고리즘**: 슬라이스별 전뷰 FP 는 ExactRayDriven, BP 는 PixelDriven 팬빔(3D 제품층과 동형).
		///
		/// @tparam	T	재구성 픽셀 타입 (float 권장)
		template <typename T>
		class RIGELRADEX_API ADMMTVPreview
		{
		public:
			ADMMTVPreview(int numOfPreview = 20);
			~ADMMTVPreview();

		public:
			/// @brief	ADMM 외부 반복 수 k_max. 기본 50(위 @note 참조, 3D 기본 30과 차이).
			int		getKMax() const;
			void	setKMax(int val);

			/// @brief	f-step 당 SPS 내부 반복 수. 기본 4(3D 와 동일).
			int		getNumberOfInnerIteration() const;
			void	setNumberOfInnerIteration(int val);

			/// @brief	내부 penalty base β (β_k = β·denMean·k/kMax). 기본 0.35(3D 제품 @ref ADMMTV 와 동일 —
			///			α 의미를 제품층과 일치시키기 위함). 고급.
			float	getBeta() const;
			void	setBeta(float val);

			/// @brief	PWLS 가중 W=e^{-p} 사용 여부. 기본 true(3D 와 동일).
			bool	getUseWeight() const;
			void	setUseWeight(bool val);

			/// @brief	α 프리뷰 범위 [0,1]. min==max 거부, min>max 스왑, [0,1] 밖 값(NaN 포함)도 거부
			///			(라벨-실적용 불일치 차단). 기본 [0, 1].
			void	setAlphaRange(float minVal, float maxVal);
			float	getAlphaMin() const;
			float	getAlphaMax() const;

			/// @brief	공유 데이터항 대각 근사 평균 denMean (**읽기 전용**, execute() 이후 유효).
			double	getDenMean() const;

		public:
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::ImageInfo<2>* sliceInfo, rg::Win32Event& stopEvent);
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::Image<T, 2>* slice, rg::Win32Event& stopEvent);

		public:
			RgSignal<void(float)>& progressEvent();

		private:
			const int NumOfPreview;
			RgSignal<void(float)> ProgressEvent;
			int		m_kMax;
			int		m_nInner;
			float	m_beta;
			bool	m_useWeight;
			float	m_alphaMin;
			float	m_alphaMax;
			double	m_denMean;
		};
	}
}
