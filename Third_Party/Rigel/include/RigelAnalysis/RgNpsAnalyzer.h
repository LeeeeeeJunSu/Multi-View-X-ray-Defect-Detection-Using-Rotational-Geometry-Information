#pragma once
#include "RigelAnalysis/RgNps.h"
#include "RigelCore/RgImage.h"
#include <vector>
#include <ostream>

namespace rg {

	rgPointerDeclaration(NpsAnalysisResult);

	/**
	 * @ingroup AnalClass
	 * @brief Result of NPS analysis
	 */
	class RIGELANALYSIS_API NpsAnalysisResult : public Object
	{
	public:
		using Self = NpsAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(NpsAnalysisResult);

	public:
		NpsAnalysisResult() = default;
		virtual ~NpsAnalysisResult() = default;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		void save(const String& filename) const;
		NpsPtr toNps() const;

	public:
		std::vector<float> nps_curve;   // 1D NPS curve (Ensemble averaged, mm^2)
		std::vector<float> freq_axis;   // Frequency axis (lp/mm)
		RgImageRegion2u roi = rgImageRegion2u(0, 0, 0, 0); // Actual analysis region after clipping
		std::vector<RgImageRegion2u> sub_rois; // Sub-ROIs used for ensemble averaging
		uint32_t sub_roi_size = 0;      // Actual sub-ROI size (N x N)
		uint32_t sub_roi_rows = 0;
		uint32_t sub_roi_cols = 0;
		uint32_t sub_roi_stride_x = 0;
		uint32_t sub_roi_stride_y = 0;
		uint32_t roi_count = 0;         // Number of sub-ROIs used for ensemble averaging
		double total_elapsed_ms = 0.0;
		double roi_prepare_elapsed_ms = 0.0;
		double detrending_elapsed_ms = 0.0;
		double window_elapsed_ms = 0.0;
		double fft_elapsed_ms = 0.0;
		double fft_shift_elapsed_ms = 0.0;
		double power_spectrum_elapsed_ms = 0.0;
		double radial_averaging_elapsed_ms = 0.0;
		double fitting_elapsed_ms = 0.0;
		
		float alpha = 0.0f;             // Power-law fitting: N(f) = alpha * f^(-beta)
		float beta = 0.0f;
		float fitting_rmse = 0.0f;
		double measurement_pitch_mm = 0.0;
		NpsNormalization normalization = NpsNormalization::Nps;
		/** alpha, beta, fitting_rmse가 유한하고 alpha > 0, fitting_rmse >= 0인 유효한 fit인지 나타낸다. */
		bool fitting_valid = false;
	};

	/**
	 * @ingroup AnalClass
	 * @brief Parameter for NPS analysis
	 */
	struct NpsAnalysisParam 
	{
		RgImageRegion2u roi = rgImageRegion2u(0, 0, 0, 0); // Region where sub-ROIs are placed. Empty means whole image.
		uint32_t roi_size = 0;          // Sub-ROI size. 0 selects 128/256 automatically for 5x5 layout.
		                                // Explicit values below 128 are rejected (empty result).
		double pixel_pitch_mm = 0.1;    // Pixel pitch in mm
		bool use_hann_window = true;    // Whether to apply Hann window
		bool use_detrending = true;     // Whether to apply 2nd-order surface detrending
		NpsNormalization output_normalization = NpsNormalization::Nnps;
	};

	/**
	 * @ingroup AnalClass
	 * @brief Noise Power Spectrum (NPS) Analyzer
	 * 
	 * Calculates NPS from an image by extracting multiple ROIs, 
	 * applying detrending/windowing, and ensemble averaging.
	 * Follows IEC 62220-1-1 standards and research best practices.
	 */
	template <typename T>
	class RIGELANALYSIS_API NpsAnalyzer {
	public:
		/**
		 * @brief Execute NPS analysis
		 * @param img Input image (can be on Host or GPU)
		 * @param param NPS parameters
		 * @return NpsAnalysisResultPtr Result object
		 */
		static NpsAnalysisResultPtr execute(rg::Image<T, 2>* img, const NpsAnalysisParam& param);
	};

} // namespace rg

/**
 * @ingroup AnalFunction
 * @brief Helper function for NPS analysis
 */
template <typename T>
inline rg::NpsAnalysisResultPtr rgNpsAnalyze(rg::Image<T, 2>* img, const rg::NpsAnalysisParam& param) {
	return rg::NpsAnalyzer<T>::execute(img, param);
}
