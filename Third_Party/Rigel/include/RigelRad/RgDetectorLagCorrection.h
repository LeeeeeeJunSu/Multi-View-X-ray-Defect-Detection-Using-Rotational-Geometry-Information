#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	Detector lag(잔광) 보정 파라미터.
	/// 		임펄스 응답을 h(k) = b0·δ(k) + Σ_{n=1..N} bn·e^{−an·k} (N ≤ 4) 로 모델링한다.
	/// 		계수(an, bn)는 검출기 프레임레이트에 의존하므로 동일 프레임레이트에서 측정한 값을 사용해야 한다.
	///
	/// 		DC gain Σh = b0 + Σ bn/(1−e^{−an}) 는 1 이어야 raw count 스케일이 보존된다(air 정규화 유지).
	/// 		normalize=true 면 Σh ≠ 1 일 때 전체 계수(b0, bn)를 1/Σh 로 균일 스케일한다(IRF 모양 보존).
	/// 		normalize=false 이고 Σh ≠ 1 이면 예외를 던진다.
	/// 		Σh 판정 허용오차는 1e-4 이다: |Σh − 1| ≤ 1e-4 이면 normalize 여부와 무관하게 그대로 통과한다.
	///
	/// 		leadInFrames > 0 이면 스택의 앞 K 프레임으로 재귀 상태를 시딩한 뒤 첫 프레임부터 출력을
	/// 		계산한다(노출 선행/정상상태 시작 스캔용). 시딩하지 않으면 초기 상태 Sn=0(검출기 휴지 가정)로
	/// 		시작하므로, 정상상태에서 시작한 스택은 앞쪽 약 3/min(an) 프레임의 과도(transient) 구간에서
	/// 		참값과 편차가 생긴 뒤 수렴한다.
	struct RIGELRAD_API DetectorLagParams
	{
		static const int MaxExponentials = 4;

		float	b0 = 1.f;							///< δ(k) 항 계수 (b0 ≥ 0)
		int		numExponentials = 0;				///< 지수 항 개수 N (1 ≤ N ≤ 4)
		float	an[MaxExponentials] = { 0.f, 0.f, 0.f, 0.f };	///< 감쇠율 (an > 0, frame^-1)
		float	bn[MaxExponentials] = { 0.f, 0.f, 0.f, 0.f };	///< 지수 항 계수 (bn ≥ 0)
		bool	normalize = true;					///< Σh ≠ 1 일 때 전체 계수 균일 스케일(1/Σh) 적용 여부
		int		leadInFrames = 0;					///< 상태 시딩에 사용할 선행 프레임 수 (0 = 시딩 없음)
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	Hsieh 재귀 IIR 디컨볼루션에 의한 detector lag 보정 (view 축 z 방향).
	///
	/// 		x(k) = [ y(k) − Σ_n bn·Sn·e^{−an} ] / (b0 + Σ bn),  Sn ← x(k) + Sn·e^{−an},  Sn(0)=0
	///
	/// 		도메인은 raw counts 이며, per-view 스케일 보정(SourceFluctuationCorrection 등)이나
	/// 		rgRawToAttenuation 이전(raw 단계)에 적용해야 한다. per-pixel 정적 gain 보정과는 가환.
	///
	/// 		dark(또는 상수 offset) 입력을 주면 (raw − dark) 에 재귀를 적용하고, 중간값을 하한 1 로
	/// 		floor 한 뒤 dark 를 복원한다 (불변식: out − dark ≥ 1 → rgRawToAttenuation 의
	/// 		d ≤ 1e-6 캡핑에 의한 스트릭 방지). dark 가 없으면 raw 에 직접 적용하고 하한 1 을 유지한다.
	///
	/// 		DstT=float 오버로드는 ushort 반올림에 묻힐 수 있는 lag 꼬리 보정량(~1e-2 × 신호)을
	/// 		보존한다. DstT=ushort 출력은 반올림 후 [0, 65535] 로 clamp 한다. 같은 타입이면
	/// 		in-place(src == dst) 를 허용한다.
	template <typename T, typename DstT>
	class RIGELRAD_API DetectorLagCorrection
	{
	public:
		/// dark 입력 없음: raw 에 직접 재귀 적용 (중간값 하한 ≥ 1)
		static void execute(rg::Image<T, 3>* src, const DetectorLagParams& params, rg::Image<DstT, 3>* dst);

		/// 상수 offset(dark) 값: (raw − offset) 에 적용 → 하한 ≥ 1 → + offset 복원
		static void execute(rg::Image<T, 3>* src, const DetectorLagParams& params, float offset, rg::Image<DstT, 3>* dst);

		/// per-pixel dark 이미지: (raw − dark(x,y)) 에 적용 → 하한 ≥ 1 → + dark(x,y) 복원
		static void execute(rg::Image<T, 3>* src, const DetectorLagParams& params, rg::Image<T, 2>* dark, rg::Image<DstT, 3>* dst);
	};
}




template <typename T, typename DstT>
inline void rgDetectorLagCorrection(rg::Image<T, 3>* src, const rg::DetectorLagParams& params, rg::Image<DstT, 3>* dst)
{
	rg::DetectorLagCorrection<T, DstT>::execute(src, params, dst);
}


template <typename T, typename DstT>
inline void rgDetectorLagCorrection(rg::Image<T, 3>* src, const rg::DetectorLagParams& params, float offset, rg::Image<DstT, 3>* dst)
{
	rg::DetectorLagCorrection<T, DstT>::execute(src, params, offset, dst);
}


template <typename T, typename DstT>
inline void rgDetectorLagCorrection(rg::Image<T, 3>* src, const rg::DetectorLagParams& params, rg::Image<T, 2>* dark, rg::Image<DstT, 3>* dst)
{
	rg::DetectorLagCorrection<T, DstT>::execute(src, params, dark, dst);
}
