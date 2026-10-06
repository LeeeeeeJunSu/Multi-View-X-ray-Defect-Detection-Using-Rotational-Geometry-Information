#pragma once
#include "XrayDetectorConfig.h"

namespace rg
{
	rgPointerDeclaration(FFTPlan); // RigelImageProcessing/RgImageFFT2D.h 와 동일 선언(전방)
}


// 검출기 blur(MTF/PSF) 후처리 스테이지.
//
// 엔진(Geant4/GGEMS)이 만든 이상 스코어링 픽셀 에너지 영상에, 검출기의
// 2차 캐리어 확산(신틸레이터 광확산/전하 공유)에 해당하는 MTF 를 주파수
// 도메인 컨볼루션으로 적용한다. XrayImageSimulation::run() 후처리에서
// 호출되며 엔진 코드와 무관하다(엔진 중립).
//
// 파이프라인: Mirror 패딩(centerAlign) -> FFT -> 위상 0 real 필터 곱
//             -> IFFT -> 중앙 ROI 추출.
// 위상 0 필터 + 중앙 정렬 조합이라 출력 시프트가 없다
// (ConvUtil::applyFreqFilter 는 "좌상단 배치 PSF 의 FFT" 계약이라 여기선 부적합).
//
// 주의: 이산 필터 곱은 f < Nyquist 대역에서만 물리적 pre-sampling blur 와
// 등가다(post-sampling 근사). 픽셀 aperture 적분은 시뮬레이션의 픽셀
// binning 이 이미 수행하므로 여기서는 곱하지 않는다.
class RIGELSIM_API DetectorBlur
{
public:
	DetectorBlur() = default;
	~DetectorBlur() = default;

	// img 에 cfg 의 blur 설정을 in-place 적용한다. blurModel 이 None 이면 no-op.
	// 같은 (영상 크기, 피치, 모델 파라미터) 조합이 반복되면(예: CT 다중 프레임)
	// 주파수 필터와 FFT plan 을 재사용한다. 파라미터 키는 호출마다 비교하므로
	// getDetectorConfig() 참조 경로로 설정이 바뀌어도 안전하다.
	void apply(RgImage2fPtr img, const XrayDetectorConfig& cfg);

private:
	// 전처리 완료된 intrinsic radial MTF 곡선(정규화/Nyquist 절단/aperture 제거 후)
	struct RadialMtf
	{
		std::vector<double> freq_lpmm;	// 오름차순
		std::vector<double> value;
		double eval(double f_lpmm) const; // 선형 보간, 범위 밖 clamp
	};

	bool isCacheValid(const RgSize2u& imgSize, const rg::double2& pitch, const XrayDetectorConfig& cfg) const;
	void rebuildFilter(const RgSize2u& imgSize, const rg::double2& pitch, const XrayDetectorConfig& cfg);

	// LUT 전처리(순서 고정): MTF(0)=1 정규화 -> Nyquist(1/(2*측정피치)) 절단
	// -> (presampled 입력이면) 1D |sinc(pi*f*측정피치)| 나눔 -> 범위 밖은
	// 나눈 후의 마지막 값(intrinsic(Nyq))으로 clamp.
	// slanted-edge presampled MTF 는 측정축 1개의 sinc 만 포함하므로 나눗셈은
	// 1D 단계에서 완결한다(2D separable 나눔은 대각 고주파 증폭 오답).
	static RadialMtf buildIntrinsicCurve(const XrayDetectorConfig& cfg, double defaultPitch_mm);

	static size_t hashLut(const std::vector<double>& freq, const std::vector<double>& val);

private:
	// 캐시 키 (호출마다 비교)
	RgSize2u m_cachedImgSize = rgSize2u(0, 0);
	rg::double2 m_cachedPitch = rg::double2(0, 0);
	DetectorBlurModel m_cachedModel = DetectorBlurModel::None;
	double m_cachedSigma_mm = 0.0;
	size_t m_cachedLutHash = 0;
	bool m_cachedIncludesAperture = false;
	double m_cachedMeasPitch_mm = 0.0;

	// 캐시된 리소스
	RgSize2u m_paddedSize = rgSize2u(0, 0);
	RgImage2cPtr m_freqFilter;		// 위상 0 real 필터 (Hermitian: real 짝함수)
	rg::FFTPlanPtr m_fftPlan;		// 같은 크기 반복 FFT 용
};
