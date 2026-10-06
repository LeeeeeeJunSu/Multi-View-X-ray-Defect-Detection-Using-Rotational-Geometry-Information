#pragma once
#include "RigelRad/RgFanbeamGeometry.h"
#include "RigelRad/RgPreview.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MBIR(가산형 OS-SPS/PWLS)의 λ 프리뷰. 2D 팬빔 슬라이스에 대해 λ_min~λ_max 를
		///			numOfPreview 개로 나눠 한 번의 재구성으로 각 λ 결과를 동시에 생성한다(UI 선택용).
		///
		/// @ref SIRLambdaPreview 와 동일한 Z-스택 트릭(슬라이스 = λ, 데이터항/기하 공유, 정규화만 슬라이스별
		/// β)을 쓰되, 데이터항은 곱셈형 OS-EM 대신 **PWLS-SPS 가산형**이다:
		///   x <- [ x - (M·Aᵀ[w(l-p)] + β·gradR) / (M·Aᵀ[w·L] + β·denomR) ]+ ,  w=e^{-p}, L=A·1, l=Ax
		/// 정규화는 @ref Regularizer (Fessler SPS De Pierro) 의 in-plane·슬라이스별 β 경로를 쓴다(MBIR 와 동일 계열).
		/// β = λ × f_max(reg) × denMean 으로 λ∈[0,1] 의미가 MBIR 본 재구성과 일치한다.
		///
		/// @note PWLS-SPS 가산형은 데이터항 곡률로 **보수적 최대곡률(Aᵀ[w·L])**을 써서 곱셈형 OSL
		///       (@ref SIRLambdaPreview) 보다 penalty 수렴이 훨씬 느리다. 단독 λ 미리보기는 ≈30~40 iter 로도
		///       경향을 보여주지만, **실제 3D MBIR 재구성과 동일한 평활 강도**를 같은 λ 에서 재현하려면
		///       ≈100+ iter 가 필요하다(검증: 120 iter 에서 3D 대비 λ=0.3 절대 std 0.000105 vs 0.000100 일치).
		///       근본 개선은 optimal curvature(스텝↑, 수렴↑) 도입이다 — 후속 과제.
		///
		/// @tparam	T	재구성 픽셀 타입 (float 권장)
		template <typename T>
		class RIGELRADEX_API MBIRLambdaPreview
		{
		public:
			MBIRLambdaPreview(int numOfPreview = 20);
			~MBIRLambdaPreview();

		public:
			bool	getOffsetScan() const;
			void	setOffsetScan(bool val);

			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);

			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);

			RegularizationType getRegularizationType() const;
			void setRegularizationType(RegularizationType val);

			void 	setLambdaRange(float minVal, float maxVal);
			float	getLambdaMin() const;
			float	getLambdaMax() const;

			/// Huber 정규화의 에지 임계 δ (RegularizationType::Huber 에서만 사용, 기본 0.001)
			void	setDelta(float val);
			float	getDelta() const;

			void	resumeFromPreviousResult(bool val);

			/// 데이터 항 분모 M·Aᵀ[w·L] 평균 (읽기 전용, iter0/subset0 캡처). λ∈[0,1] → penalty 세기 환산 기준.
			double	getDataTermDenominatorMean() const;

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
			RegularizationType m_regularizationType;
			float	m_regularizationFactorMin;
			float	m_regularizationFactorMax;
			float	m_delta;
			double	m_denMean;
			bool	m_offsetScan;
			bool	m_resumeFromPreviousResult;
		};

		/// @deprecated RgMBIRLambdaPreview 로 개명됨. 하위 호환용 별칭이며 신규 코드는 MBIRLambdaPreview 를 직접 사용한다.
		template <typename T>
		using POSIRLambdaPreview = MBIRLambdaPreview<T>;
	}
}
