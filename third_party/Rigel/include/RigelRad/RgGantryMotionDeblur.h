#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	각도 타임스탬프 컨벤션. 기기마다 다르므로 실측으로 확인해 설정한다.
	/// 		- MidExposure : GantryAngle 이 프레임 적분 구간의 중심 각도를 가리킴 (기본값, 대칭 rect → 실수 H)
	/// 		- StartOfFrame: GantryAngle 이 적분 시작 각도를 가리킴 (인과적 rect → 반-view 선형 위상 보정 포함)
	enum class GantryAngleStamp
	{
		MidExposure,
		StartOfFrame,
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	view 축 경계 처리.
	/// 		- Periodic: 360° full scan (view 축이 자연 주기)
	/// 		- Reflect : short scan 등 비주기 스캔 — view 축을 half-sample mirror 로 2·nz 까지 패딩
	enum class GantryViewBoundary
	{
		Periodic,
		Reflect,
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	Gantry motion deblur 파라미터.
	/// 		연속 X선 스캔에서 프레임 적분 중 갠트리 회전(Δθ)이 만드는 view 방향 rect 블러를
	/// 		Wiener 역필터로 보정한다. 균일 각도 샘플링·일정 프레임레이트 가정.
	///
	/// 		- dutyCycle d ∈ (0, 1]: view 샘플 단위 rect 폭 (연속 X선 = 1). d ≤ 1 이면
	/// 		  H(f) = sinc(πfd) 는 Nyquist 까지 영점이 없다 (|H| ≥ 0.64 at d=1).
	/// 		- epsilon ε ≥ 0: Wiener 정칙화 G = conj(H)·(1+ε)/(|H|²+ε). (1+ε) 인자는 DC gain 을
	/// 		  ε 와 무관하게 정확히 1 로 고정한다 (flat/air count 보존). ε 는 노이즈-분해능
	/// 		  트레이드오프 (저선량은 보수적으로 크게, d=1·ε=0 에서 노이즈 증폭 상한 ~1.6x).
	struct RIGELRAD_API GantryMotionDeblurParams
	{
		float				dutyCycle = 1.f;								///< rect 폭 d ∈ (0, 1] (view 샘플 단위)
		float				epsilon = 0.01f;								///< Wiener 정칙화 ε ≥ 0
		GantryAngleStamp	angleStamp = GantryAngleStamp::MidExposure;		///< 각도 타임스탬프 컨벤션
		GantryViewBoundary	boundary = GantryViewBoundary::Periodic;		///< view 축 경계 모드
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	프레임 적분 중 갠트리 회전에 의한 view 방향 rect 블러의 Wiener 역필터 (view 축 z FFT).
	///
	/// 		도메인은 raw counts(intensity) 이며, DetectorLagCorrection(Phase A) 이후·per-view 보정
	/// 		(SourceFluctuationCorrection 등)·rgRawToAttenuation 이전에 적용한다. A→B 직렬 적용 시
	/// 		중간 버퍼는 float 사용을 권장한다(양자화 회피).
	///
	/// 		dark(또는 상수 offset) 입력을 주면 (raw − dark) 에 역필터를 적용하고, 중간값을 하한 1 로
	/// 		floor 한 뒤 dark 를 복원한다 (불변식: out − dark ≥ 1). dark 를 빼지 않으면 ~ε·dark 의
	/// 		상수 bias 가 남을 수 있으므로 dark 가 있으면 반드시 전달한다.
	///
	/// 		비균일 Δθ 스캔은 가정 위반 — Reflect 폴백 또는 본 필터 생략(MBIR forward model 로 대체)을
	/// 		권장한다. DstT=ushort 출력은 반올림 후 [0, 65535] clamp, 같은 타입이면 in-place 허용.
	template <typename T, typename DstT>
	class RIGELRAD_API GantryMotionDeblur
	{
	public:
		/// dark 입력 없음: raw 에 직접 적용 (중간값 하한 ≥ 1)
		static void execute(rg::Image<T, 3>* src, const GantryMotionDeblurParams& params, rg::Image<DstT, 3>* dst);

		/// 상수 offset(dark) 값: (raw − offset) 에 적용 → 하한 ≥ 1 → + offset 복원
		static void execute(rg::Image<T, 3>* src, const GantryMotionDeblurParams& params, float offset, rg::Image<DstT, 3>* dst);

		/// per-pixel dark 이미지: (raw − dark(x,y)) 에 적용 → 하한 ≥ 1 → + dark(x,y) 복원
		static void execute(rg::Image<T, 3>* src, const GantryMotionDeblurParams& params, rg::Image<T, 2>* dark, rg::Image<DstT, 3>* dst);
	};
}




template <typename T, typename DstT>
inline void rgGantryMotionDeblur(rg::Image<T, 3>* src, const rg::GantryMotionDeblurParams& params, rg::Image<DstT, 3>* dst)
{
	rg::GantryMotionDeblur<T, DstT>::execute(src, params, dst);
}


template <typename T, typename DstT>
inline void rgGantryMotionDeblur(rg::Image<T, 3>* src, const rg::GantryMotionDeblurParams& params, float offset, rg::Image<DstT, 3>* dst)
{
	rg::GantryMotionDeblur<T, DstT>::execute(src, params, offset, dst);
}


template <typename T, typename DstT>
inline void rgGantryMotionDeblur(rg::Image<T, 3>* src, const rg::GantryMotionDeblurParams& params, rg::Image<T, 2>* dark, rg::Image<DstT, 3>* dst)
{
	rg::GantryMotionDeblur<T, DstT>::execute(src, params, dark, dst);
}
