#pragma once
#include "RigelRadEx/RgRecon.h"




namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @tparam	T	재구성 픽셀 타입 (float 만 지원. @ref SART 와 동일 사유 — 분모 near-0 정밀도 리스크).
		///
		/// @brief	ADMM-TV — PWLS 가중 통계항 + 엄밀 prox-TV 압축센싱 반복 재구성기(제품 층).
		///
		/// Mory(2014) 의 @f$ \min_f \|W^{1/2}(Rf-p)\|^2 + \alpha\,\mathrm{TV}(f) @f$ 를 변수분리(g=∇f) ADMM
		/// 으로 푼다: f-step(대각 전처리 SPS 경사하강 고정 반복 — inexact ADMM), g-step(voxel-wise vector
		/// soft-threshold), d-step(dual 갱신). 데이터항 가중 @f$ W=\mathrm{diag}(e^{-p}) @f$ 는 통계 가중
		/// (PWLS 계승)이고, β coarse-to-fine 스케줄과 결합한 엄밀 prox-TV 로 **희박뷰(sparse-view)에서 더
		/// 적은 뷰로 동등 화질**을 목표로 한다.
		///
		/// @note 통계 가중(W)과 엄밀 TV proximal 을 함께 쓴다. 순수 L2 + TV 제약인 @ref ASDPOCS (정찰/상보
		///       모드)와 달리 통계항을 최적화하며, 평활 TV subgradient 를 쓰는 @ref MBIR 대비 **에지 보존**을
		///       기대한다(엄밀 group-shrinkage prox — noisy 정량 검증은 4종 비교 실험으로 이연). 시스템 광학
		///       (스펙트럼/focal spot) forward model 은 포함하지 않는다(MBIR 아님).
		///
		/// @note Mory 원문의 f-step 은 CG 이나, Rigel 의 현재 3D 투영 경로(ExactRayDriven FP + PixelDriven BP)
		///       는 정확한 수반쌍이 아니어서 시스템 행렬이 비대칭이다(실측 상대오차 ≈0.28, 상세는
		///       @ref AdmmTvCore doxygen 과 ADMMTVTests.OperatorAdjointMismatch). 따라서 f-step 은 SPS
		///       경사하강(SART majorizer 전처리, @ref MBIR 와 동일 전략)으로 근사한다(inexact ADMM).
		///
		/// @par 범위 한정(현재)
		/// - **단일 활성 GPU 전용**(위반 시 예외). multi-GPU 는 후속 범위다.
		/// - 볼륨이 GPU 에 상주하지 못하면 **multi-pass z-slab** 으로 자동 전환한다(사용자 설정 없음).
		///   f-step 이 매 내부 반복 전볼륨 FP/BP 를 요구하므로 왕복 비용이 큰 것은 여전하다 — 재구성
		///   결과는 같고 시간만 늘어난다. 상세는 @ref AdmmTvCore.
		/// - T=float 만 지원. 3D 전용(2D 팬빔 코어 U2·λ 프리뷰 U3 는 M4 로 이관 — @ref ASDPOCS 와 동일 방침).
		///
		/// @par 파라미터 규약
		/// - 사용자 노출: @ref setAlpha "alpha ∈ [0,1]" TV 정규화 강도. 내부에서 @f$ \alpha_{eff}=\alpha\times
		///   f_{max}\times\bar d @f$ 로 스케일한다(@f$ \bar d @f$=denMean, 데이터항 대각 근사 평균, iter0 캡처).
		///   **f_max=3e-4** 는 128^3 Shepp-Logan 4종 비교(2026-07-10)로 교정한 값이다 — sweet spot 이 α≈0.1~0.5
		///   에 오도록 잡았다. muScale~0.02 데이터 스케일 의존이라 대역이 크게 다르면 재교정이 필요하다.
		///   **기본 α=0.3 은 평탄(스펙클 억제) 프리셋**이다: RMSE 최적은 α≈0.1 이나 그 동작점은 최종
		///   soft-threshold @f$ \kappa_{final}=\alpha f_{max}/(2\beta) @f$ 가 작아 균일영역 스펙클을 통과시킨다
		///   (평탄도 진단 §10, 2026-07-10). α=0.3 은 균일영역 std 를 ~1.8× 개선(스펙클 소멸)하고 대가는
		///   RMSE +21%·에지 −6% 로 경미하다. RMSE 최우선이면 α=0.1, MBIR 급 완전 균일도가 필수면 MBIR 권장.
		/// - @ref setKMax "k_max"(외부 반복, 기본 30), @ref setNumberOfInnerIteration "내부 반복"(f-step SPS, 기본 4).
		/// - @ref setBeta "beta"(내부 penalty base, 기본 0.35 — @f$ \beta_k=\beta\cdot\bar d\cdot k/k_{max} @f$).
		/// - @ref setUseWeight "W 경로"(true=PWLS e^{-p}, false=W=I 순수 L2). @ref setInitializeWithFDK,
		///   @ref setNonnegativity.
		///
		/// @par 사용 예
		/// @code
		/// auto cs = ADMMTV<float>::New();
		/// cs->setComputationDevices(devs);
		/// cs->setProjectionSource(attenuationSource);
		/// cs->setVolumeSink(attenuationVolumeSink);
		/// cs->setGeometry(geometry);
		/// cs->setAlpha(0.5f);
		/// cs->setKMax(30);
		/// cs->execute(stopEvent);
		/// @endcode
		///
		/// @sa MBIR, ASDPOCS, AdmmTvCore, AttenuationProjectionSource, HUVolumeSink
		template <typename T>
		class RIGELRADEX_API ADMMTV : public Recon<T>
		{
		public:
			using Self = ADMMTV;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ADMMTV);
			rgNewMacro(Self);

		public:
			virtual ~ADMMTV();

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	alpha → alphaScale 변환 상수 f_max (alphaScale = alpha × f_max). 공개 단일 소스 —
			///			프리뷰(@ref RgADMMTVPreview)가 α 축을 코어 alphaScale 로 환산할 때 공유한다.
			///
			/// f_max=3e-4 는 128^3 Shepp-Logan 4종 비교(2026-07-10)로 교정한 값이다(sweet spot α≈0.1~0.5).
			/// muScale~0.02 데이터 스케일 의존이라 대역이 크게 다르면 재교정이 필요하다.
			static float fMax() { return 3e-4f; }

			/// @brief	ADMM 외부 반복 수 k_max (β coarse-to-fine 스케줄 길이). 기본 30.
			int		getKMax() const;
			void	setKMax(int val);					///< @copydoc getKMax

			/// projector 선택 (기본 ExactRayDriven=Siddon + PixelDriven BP)
			rg::rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;
			void	setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);
			/// matched(전치) BP 옵션 (기본 false, FP=DistanceDriven 에서만 유효)
			bool	getMatchedBackprojectionEnabled() const;
			void	setMatchedBackprojectionEnabled(bool val);

			/// @brief	f-step 당 고정 SPS 경사하강 내부 반복 수. 기본 4.
			int		getNumberOfInnerIteration() const;
			void	setNumberOfInnerIteration(int val);	///< @copydoc getNumberOfInnerIteration

			/// @brief	TV 정규화 강도 alpha ∈ [0,1]. **[0,1] 로 clamp.** 기본 0.3(평탄 프리셋). 클수록 강한 평활.
			float	getAlpha() const;
			void	setAlpha(float val);				///< @copydoc getAlpha

			/// @brief	내부 penalty base beta (@f$ \beta_k=\beta\cdot\bar d\cdot k/k_{max} @f$). 기본 0.35(고급).
			float	getBeta() const;
			void	setBeta(float val);					///< @copydoc getBeta

			/// @brief	데이터항 PWLS 가중 W 사용 여부. true=W=e^{-p}(통계), false=W=I(순수 L2). 기본 true.
			bool	getUseWeight() const;
			void	setUseWeight(bool val);				///< @copydoc getUseWeight

			/// @brief	초기 볼륨을 FDK 로 warm-start 할지. 기본 false(f=0 flat).
			bool	getInitializeWithFDK() const;
			void	setInitializeWithFDK(bool val);		///< @copydoc getInitializeWithFDK

			/// @brief	외부 반복 종료 시 [f]+ 비음수 클램프. 기본 true. (Mory 원형엔 없음 — 코어 doxygen 참조.)
			bool	getNonnegativity() const;
			void	setNonnegativity(bool val);			///< @copydoc getNonnegativity

			/// @brief	iter0 캡처한 데이터항 대각 근사 평균 denMean (**읽기 전용**, execute() 이후 유효).
			double	getDenMean() const;
			/// @brief	실효 TV 가중 alpha_eff = alpha×f_max×denMean (**읽기 전용**, execute() 이후 유효).
			double	getAlphaEff() const;

		public:
			void	setFixedNumberOfPass(int val); // Internal Use !!!
			int		getFixedNumberOfPass() const; // Internal Use !!!

		protected:
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			ADMMTV();
			ADMMTV(const ADMMTV& rhs) = delete;
			ADMMTV& operator=(const ADMMTV& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



	}
}
