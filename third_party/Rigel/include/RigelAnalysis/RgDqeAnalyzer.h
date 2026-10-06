#pragma once
#include "RgMtf.h"
#include "RgNps.h"

namespace rg {

	rgPointerDeclaration(DqeAnalysisResult);

	/**
	 * @ingroup AnalClass
	 * @brief Result of DQE analysis
	 */
	class RIGELANALYSIS_API DqeAnalysisResult : public Object
	{
	public:
		using Self = DqeAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(DqeAnalysisResult);

	public:
		DqeAnalysisResult() = default;
		virtual ~DqeAnalysisResult() = default;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		void save(const String& filename) const;

	public:
		std::vector<float> dqe_curve;   // 1D DQE curve (Dimensionless, 0~1)
		std::vector<float> freq_axis;   // Frequency axis (lp/mm)

		float exposure_x = 0.0f;        // Exposure (mR)
		float q_value = 0.0f;           // Photon fluence per exposure (1/mm^2*mR)
		float dqe_0 = 0.0f;             // Low-frequency representative DQE (at 0.5 lp/mm) — IEC 는 DQE(0) 직접 정의 없음
		MtfAngleValidity mtf_angle_validity = MtfAngleValidity::Unknown;
		bool clamped = false;           // DQE>1이 발생해 [0,1]로 잘린 구간이 있으면 true (X*q 오설정 신호)
		float raw_dqe_max = 0.0f;       // 클램프 전 원시 DQE 최대값 (진단용)
	};

	/**
	 * @ingroup AnalEnum
	 * @brief IEC 62220-1 standard RQA qualities
	 */
	enum class RqaStandard {
		RQA3,
		RQA5,
		RQA7,
		RQA9,
		CUSTOM
	};

	/**
	 * @ingroup AnalClass
	 * @brief Physical constants for DQE calculation
	 */
	struct RqaConstants {
		// Photon fluence per exposure (photons / mm^2 / mR)
		// 출처: IEC 62220-1 의 입력 SNR^2 (SNR_in^2, 단위 µGy^-1·mm^-2)
		//   RQA3/5/7/9 = 21759 / 30174 / 32362 / 31077.
		// 노출 단위를 mR 로 맞추기 위해 공기커마 환산계수 ≈8.7699 µGy/mR 를 곱한 값이다.
		//   예: RQA5 = 30174 × 8.7699 ≈ 264626 photons/mm^2/mR.
		// (setAirKerma() 는 µGy 입력을 동일 계수로 mR 로 되돌려 이 상수와 정합시킨다.)
		static constexpr float Q_RQA3 = 190826.0f;
		static constexpr float Q_RQA5 = 264626.0f;
		static constexpr float Q_RQA7 = 283815.0f;
		static constexpr float Q_RQA9 = 272545.0f;

		static float getPhotonFluence(RqaStandard standard) {
			switch (standard) {
			case RqaStandard::RQA3: return Q_RQA3;
			case RqaStandard::RQA5: return Q_RQA5;
			case RqaStandard::RQA7: return Q_RQA7;
			case RqaStandard::RQA9: return Q_RQA9;
			default: return 0.0f;
			}
		}
	};

	rgPointerDeclaration(DqeAnalyzer);

	/**
	 * @ingroup AnalClass
	 * @brief DQE (Detective Quantum Efficiency) Analyzer
	 * 
	 * Calculates DQE from MTF and NPS results.
	 * DQE(f) = MTF(f)^2 / (NNPS(f) * X * q)
	 */
	class RIGELANALYSIS_API DqeAnalyzer : public Object
	{
	public:
		using Self = DqeAnalyzer;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(DqeAnalyzer);

	public:
		DqeAnalyzer();
		virtual ~DqeAnalyzer() = default;

		void setMtf(MtfPtr mtf);
		void setNps(NpsPtr nps);

		void setExposure(float x_mR);
		void setAirKerma(float ka_uGy);   // 공기커마(µGy) 입력을 mR 로 환산해 setExposure 호출 (IEC 62220-1 관행)
		void setRqaStandard(RqaStandard standard);
		void setCustomQValue(float q);

		void update();
		DqeAnalysisResult::Pointer getOutput() const;

	protected:
		double interpolateNps(double targetFrequency,
			const std::vector<double>& npsFrequency,
			const std::vector<double>& npsValues) const;

	private:
		MtfPtr m_mtf;
		NpsPtr m_nps;
		DqeAnalysisResult::Pointer m_Output;

		float m_ExposureX;
		float m_QValue;
		RqaStandard m_RqaStandard;
	};

} // namespace rg

// 주의: standard=CUSTOM 전달 시 setRqaStandard 가 std::invalid_argument 를 던진다 (setCustomQValue 경로 사용).
inline rg::DqeAnalysisResult::Pointer rgDqeAnalyze(rg::MtfPtr mtf, rg::NpsPtr nps,
	float exposure, rg::RqaStandard standard = rg::RqaStandard::RQA5) {
	auto analyzer = rg::DqeAnalyzer::New();
	analyzer->setMtf(mtf);
	analyzer->setNps(nps);
	analyzer->setExposure(exposure);
	analyzer->setRqaStandard(standard);
	analyzer->update();
	return analyzer->getOutput();
}
