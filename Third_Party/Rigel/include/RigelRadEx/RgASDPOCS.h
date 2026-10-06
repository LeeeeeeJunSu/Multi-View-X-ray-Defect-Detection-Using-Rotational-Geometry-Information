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
		/// @brief	ASD-POCS — Adaptive-Steepest-Descent POCS 제약형 TV 반복 재구성기(제품 층).
		///
		/// Sidky-Pan(2008/2010) 의 @f$ \min\|Xf-g\|^2\ \text{s.t.}\ \|f\|_{TV}\le t_0,\ f\ge 0 @f$ 를 POCS
		/// 스텝(데이터 충실, OS-SART) 과 TV steepest-descent(정규화) 의 교대로 근사한다. 극희박뷰(sparse-view)·
		/// 저선량에서 streak 을 억제하는 **정찰/상보 모드**이다.
		///
		/// @note **통계 모델이 없는 순수 L2 데이터항 + TV 제약**이다(통계 가중 없음). 통계 우도를 최적화하는
		///       @ref MBIR (PWLS/TL) 의 **대체가 아니라 상보 모드**다 — 저선량 통계 정확도가 필요하면 MBIR,
		///       극희박뷰 TV 정찰이 필요하면 ASD-POCS 를 쓴다. 시스템 광학(스펙트럼/focal spot) forward model 은
		///       포함하지 않는다(MBIR 아님).
		///
		/// @par 범위 한정(현재)
		/// - **single-pass / 단일 활성 GPU 전용**. TV steepest-descent 는 전볼륨이 한 디바이스에 상주해야
		///   이웃 결합이 성립한다. multi-pass(z-slab)·multi-GPU 는 후속 범위다(@ref MBIR 초기 전략과 동일).
		/// - T=float 만 지원.
		///
		/// @par 파라미터 규약
		/// - 사용자 노출: @ref setTFrac "t_frac" — 내부 FDK 를 가우시안(σ≈1.5 voxel) 평활한 볼륨의 TV 를
		///   앵커 @f$ t_{FDK} @f$ 로 1회 측정하고 @f$ t_0 = t\_frac \times t_{FDK} @f$ 로 상한을 정한다.
		///   **앵커=TV(평활 FDK)**: 원본 TV(FDK)는 sparse-view streak·노이즈로 부풀려져 뷰수 −40%·노이즈
		///   +12% 로 조건 의존이 크지만, streak/노이즈를 평활로 제거한 TV(평활 FDK)는 뷰수 −12%·노이즈
		///   +0.3% 로 강건해 **고정 t_frac 이 뷰수/노이즈 조건 간 이식 가능**하다(4종 비교 실험 §9.2/§11,
		///   2026-07-10). 평활 앵커는 TV(참값)의 ~0.55× 라 t_frac 는 통상 1 을 넘는다(t₀≈TV(참값)이려면
		///   t_frac≈1.7). 작을수록 강한 TV 제약(더 평활). 반복수 상한도 노출한다.
		/// - 고급(기본값 고정): beta0/betaRed/betaMin/rhoMin/rhoMax/gammaRed 는 setter 로 노출하되 기본값을 쓴다.
		///
		/// @par 사용 예
		/// @code
		/// auto cs = ASDPOCS<float>::New();
		/// cs->setComputationDevices(devs);
		/// cs->setProjectionSource(attenuationSource);   // Raw/Transmission/Attenuation 모두 가능
		/// cs->setVolumeSink(attenuationVolumeSink);      // 또는 HUVolumeSink
		/// cs->setGeometry(geometry);
		/// cs->setNumberOfIteration(50);
		/// cs->setNumberOfSubset(10);
		/// cs->setTFrac(1.7f);                            // t0 = 1.7 * TV(평활 FDK) ≈ TV(참값)
		/// cs->execute(stopEvent);
		/// @endcode
		///
		/// @sa SART, MBIR, AsdPocsCore, RawProjectionSource, AttenuationProjectionSource, HUVolumeSink
		template <typename T>
		class RIGELRADEX_API ASDPOCS : public Recon<T>
		{
		public:
			using Self = ASDPOCS;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ASDPOCS);
			rgNewMacro(Self);

		public:
			virtual ~ASDPOCS();

		public:
			///-------------------------------------------------------------------------------------------------
			/// @name t₀ 앵커 규약 상수(공개 단일 소스 — 프리뷰 @ref RgASDPOCSPreview 와 공유)
			///@{
			/// @brief	t₀ 앵커 평활 Gaussian σ(voxel). 앵커 = TV(가우시안 σ 평활 FDK). 상수.
			static constexpr float kT0AnchorSigma = 1.5f;

			/// @brief	t_frac 유효 범위 clamp([1e-4, 5.0] 양단 폐구간). setTFrac 및 프리뷰 t_frac 축이 공유.
			static float clampTFrac(float val)
			{
				const float lo = 1e-4f, hi = 5.0f;
				return val < lo ? lo : (val > hi ? hi : val);
			}
			///@}

			/// @brief	외부 반복 상한(각 반복 = POCS sweep 1회 + TV steepest-descent). 기본 50.
			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);		///< @copydoc getNumberOfIteration

			/// @brief	POCS 스텝(OS-SART)의 ordered subset 수. subset 당 투영 수 >= 2 권장. 기본 10.
			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);			///< @copydoc getNumberOfSubset

			/// projector 선택 (기본 ExactRayDriven=Siddon + PixelDriven BP)
			rg::rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;
			void	setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);
			/// matched(전치) BP 옵션 (기본 false, FP=DistanceDriven 에서만 유효)
			bool	getMatchedBackprojectionEnabled() const;
			void	setMatchedBackprojectionEnabled(bool val);

			/// @brief	TV 상한 비율 t_frac. **[1e-4, 5.0] 로 clamp** (@ref clampTFrac). 기본 1.7(균형점 — 에지 보존 우선).
			///
			/// @f$ t_0 = t\_frac \times t_{FDK} @f$, 여기서 @f$ t_{FDK} @f$ = TV(가우시안 σ≈1.5 평활 FDK).
			/// 내부에서 FDK 1회 실행 후 평활본의 TV 를 자동 측정한다. 작을수록 강한 TV 제약(평활↑).
			/// 앵커가 TV(참값)의 ~0.55× 라 t_frac 는 통상 >1 이다(t₀≈TV(참값)이려면 ≈1.7). 60뷰 Poisson
			/// 스윕 기준 **기본 1.7 은 균형점**(에지≈MBIR, RMSE 우수). 스펙클 억제(평탄) 우선이면 ≈1.5 권장
			/// (t₀≈0.86×TV(참값), 균일영역 std 최소). 4종 비교 실험 §12(2026-07-10).
			float	getTFrac() const;
			void	setTFrac(float val);				///< @copydoc getTFrac

			/// @brief	POCS 스텝의 초기 볼륨을 FDK 로 warm-start 할지 여부. 기본 false(f=0, Sidky 규약).
			///			t_FDK 산출용 FDK 재구성을 재사용하므로 추가 비용 없음.
			///			t_frac<1 이면 FDK 는 통상 TV>t0(infeasible)이므로, 코어가 반복 진입 전 근사 TV-사영으로
			///			TV≤t0 까지 feasible 화한 뒤 시작한다(@ref AsdPocsCore 참조).
			bool	getInitializeWithFDK() const;
			void	setInitializeWithFDK(bool val);		///< @copydoc getInitializeWithFDK

			/// @name 고급 파라미터 (기본값 고정 권장)
			///@{
			float	getBeta0() const;
			void	setBeta0(float val);				///< POCS 완화계수 초기값. 기본 1.0.
			float	getBetaReduction() const;
			void	setBetaReduction(float val);		///< TV 경계 & ρ<ρ_min 시 beta 감소 배율. 기본 0.7.
			float	getRhoMin() const;
			void	setRhoMin(float val);				///< 적응 임계 ρ_min. 기본 1.1.
			float	getRhoMax() const;
			void	setRhoMax(float val);				///< ρ 확대 상한. 기본 2.0.
			float	getGammaReduction() const;
			void	setGammaReduction(float val);		///< TV steepest-descent 백트래킹 배율. 기본 0.8.
			///@}

			///-------------------------------------------------------------------------------------------------
			/// @brief	축별 방향성 TV 가중치 ω=(ωx,ωy,ωz). 기본 (1,1,1)(등방). opt-in.
			///
			/// 의미론: **ω_i↑ = i축 차분 페널티↑ = i축 방향 평활↑**. 내부에서 mean(ω)=1 정규화(ω′=3ω/Σω)라
			/// (1,1,1)은 기존 동작과 비트 동일하다. laminography/limited-angle 의 kz missing wedge 대응이 대표
			/// 용도다. **합성 laminography(POSIR 원판 팬텀 실험, 틸트 33°, Z축 360° 스윕) 기준 잠정:
			/// z-에지 보존에는 ω_z<1** (예: (1,1,0.25), ω_z↑ 는 z-에지를 더 흐림). 효과 크기는 작다 —
			/// 실측 BGA(제품 λ, POSIR 실험)에서는 측정 한계 이하. RigelRadEx.Playground
			/// CS/DirectionalTVTests.cpp, CS/DirectionalTVBGATests.cpp 참조.
			/// ω_z<1 권장은 laminography z-에지 보존 목적 한정이며, 면내 극결손(스트릭 지배)에서는 반대로
			/// 결손 축 가중 >1 이 우위였다(DISABLED_LimitedAngleDemo 참조).
			/// @note 기본 t_frac(1.7)에서는 반복 중 TV 경계에 닿지 않아 TV steepest-descent 가 발동하지 않을
			///       수 있고, 그 경우 ω 는 실효가 없다(합성·BGA 실측 공통 관찰). ω 실험은 t_frac 을 낮춰
			///       TV 제약이 활성인 동작점에서 할 것.
			/// @note ω 는 **주 반복의 하강 방향(∇TV)에만** 적용된다. warm-start feasible 화와 t₀ 예산
			///       (@ref getT0, rgReduceTotalVariation 앵커)은 **비가중 isotropic TV 기준**이다 —
			///       따라서 강한 이방성에서 t₀ 예산이 방향 세기를 완전히 반영하지는 않는다(하강 방향만 가중).
			/// @note 음수는 0 으로 clamp 되고, 셋 다 0 이면 예외.
			void	setDirectionalWeights(float wx, float wy, float wz);
			rg::Vector<float, 3> getDirectionalWeights() const;		///< @copydoc setDirectionalWeights

			/// @brief	사용한 TV 상한 t0 = t_frac × t_FDK (**읽기 전용**, execute() 이후 유효).
			double	getT0() const;
			/// @brief	측정된 t₀ 앵커 = TV(가우시안 σ≈1.5 평활 FDK) (**읽기 전용**, execute() 이후 유효).
			///			원본 TV(FDK) 가 아니라 평활본 TV 임에 주의(뷰수·노이즈 강건 앵커).
			double	getTFDK() const;
			/// @brief	마지막 외부 반복의 cosα 수렴 지표 (**읽기 전용**). 최적 −1, 실무 < −0.5.
			float	getLastCosAlpha() const;

		protected:
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			ASDPOCS();
			ASDPOCS(const ASDPOCS& rhs) = delete;
			ASDPOCS& operator=(const ASDPOCS& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



	}
}
