#pragma once
#include "RigelCore/RgImage.h"
#include <vector>
#include <ostream>

namespace rg {

	rgPointerDeclaration(MtfAnalysisResult);
	rgPointerDeclaration(Mtf);

	class RIGELANALYSIS_API MtfAnalysisResult : public Object
    {
    public:
		using Self = MtfAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(MtfAnalysisResult);

    public:
		MtfAnalysisResult() = default;
		virtual ~MtfAnalysisResult() = default;

    protected:
    	void printSelf(std::wostream& os, Indent indent) const override;

    public:
    	void save(const String& filename) const;
		MtfPtr toMtf() const;

    public:        
        std::vector<float> mtf_curve;
        std::vector<float> freq_axis;
        float mtf50 = 0.0f;
        float mtf10 = 0.0f;
        float nyquist_freq = 0.0f;
        double detected_angle = 0.0;
        bool angle_valid = true;
        float inlier_ratio = 0.0f;
        bool sinc_compensated = true;

		std::vector<float> esf_curve;
		std::vector<float> lsf_curve;
		double bin_size = 0.0;
		int peak_index = -1;

		// 측정 신뢰성 플래그(끝에 append, 기존 오프셋 불변). mtf50/mtf10 은 0.0 센티널이
		// "매우 선명(교차 없음)"과 "측정 실패"를 구분하지 못하므로 교차 발견 여부를 명시한다.
		bool mtf50_valid = false;
		bool mtf10_valid = false;
		bool peak_valid = true;		// LSF 피크가 탐색 경계에 붙으면 false(저품질 측정)
		/** 실제 분석에 사용된 정수 좌표의 clipping 완료 ROI. 성공한 분석에서만 설정된다. */
		RgImageRegion2u roi = rgImageRegion2u(0, 0, 0, 0);
    };



    struct MtfAnalysisParam {
        RgImageRegion2u roi;
		bool apply_sinc_compensation = true;
        double detector_pitch_mm = 1.0;

		// LSF Tukey 창 반경[px]. Fixed 에서는 고정 반경, Auto 에서는 상한 캡으로 쓰인다.
		double lsf_window_radius_px = 15.0;
		// Fixed=현행 동작 완전 보존. Auto=노이즈 게이트로 blur 폭에 맞춰 창을 넓힌다.
		enum class LsfWindowMode { Fixed, Auto };
		LsfWindowMode lsf_window_mode = LsfWindowMode::Fixed;
	};

	template <typename T>
	class RIGELANALYSIS_API MtfAnalyzer {
	public:
		static MtfAnalysisResultPtr execute(rg::Image<T, 2>* img, const MtfAnalysisParam& param);
	};
} // namespace rg

template <typename T>
inline rg::MtfAnalysisResultPtr rgMtfAnalyze(rg::Image<T, 2>* img, const rg::MtfAnalysisParam& param)
{
	return rg::MtfAnalyzer<T>::execute(img, param);
}
