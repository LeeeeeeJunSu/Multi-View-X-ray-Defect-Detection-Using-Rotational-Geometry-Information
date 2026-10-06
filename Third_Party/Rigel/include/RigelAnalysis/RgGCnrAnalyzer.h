#pragma once
#include "RigelCore/RgImage.h"
#include <ostream>
#include <vector>

namespace rg {

	rgPointerDeclaration(GCnrAnalysisResult);

	enum class GCnrBackgroundMode
	{
		AstmAnnulus,
		SeparateRoi,
	};

	class RIGELANALYSIS_API GCnrAnalysisResult : public Object
	{
	public:
		using Self = GCnrAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(GCnrAnalysisResult);

	public:
		GCnrAnalysisResult() = default;
		virtual ~GCnrAnalysisResult() = default;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		float cnr = 0.0f;
		float foreground_mean = 0.0f;
		float background_mean = 0.0f;
		float background_stddev = 0.0f;
		bool cnr_is_valid = false;

		float gcnr = 0.0f;
		float overlap_area = 0.0f;
		float threshold = 0.0f;
		float p_f = 0.0f;
		float p_m = 0.0f;
		bool threshold_auto_selected = false;
		bool is_valid = false;

		size_t foreground_pixel_count = 0;
		size_t background_pixel_count = 0;

		GCnrBackgroundMode background_mode = GCnrBackgroundMode::AstmAnnulus;
		RgImageRegion2u foreground_roi;
		RgImageRegion2u background_roi;
		RgImageRegion2u inner_roi;
		RgImageRegion2u outer_roi;

		std::vector<float> foreground_pdf;
		std::vector<float> background_pdf;
		std::vector<float> bin_values;
	};

	struct GCnrAnalysisParam
	{
		RgImageRegion2u foreground_roi;
		GCnrBackgroundMode background_mode = GCnrBackgroundMode::AstmAnnulus;
		float inner_scale = 2.0f;
		float outer_scale = 4.0f;
		RgImageRegion2u background_roi;
		uint num_bins = 256;
		bool use_external_threshold = false;
		float threshold = 0.0f;
	};

	template <typename T>
	class RIGELANALYSIS_API GCnrAnalyzer
	{
	public:
		static GCnrAnalysisResultPtr execute(rg::Image<T, 2>* img, const GCnrAnalysisParam& param);
	};

} // namespace rg

template <typename T>
inline rg::GCnrAnalysisResultPtr rgGCnrAnalyze(rg::Image<T, 2>* img, const rg::GCnrAnalysisParam& param)
{
	return rg::GCnrAnalyzer<T>::execute(img, param);
}
