#pragma once
#include "RigelCore/RgImage.h"

namespace rg {

	rgPointerDeclaration(SnrAnalysisResult);

	class RIGELANALYSIS_API SnrAnalysisResult : public Object
	{
	public:
		using Self = SnrAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(SnrAnalysisResult);

	public:
		SnrAnalysisResult() = default;
		virtual ~SnrAnalysisResult() = default;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		float snr = 0.0f;
		float mean = 0.0f;
		float stddev = 0.0f;
		bool is_valid = false;
		size_t pixel_count = 0;
		RgImageRegion2u roi;

	public:
		size_t getPixelCount() const;
	};

	struct SnrAnalysisParam
	{
		RgImageRegion2u roi;
	};

	template <typename T>
	class RIGELANALYSIS_API SnrAnalyzer
	{
	public:
		static SnrAnalysisResultPtr execute(rg::Image<T, 2>* img, const SnrAnalysisParam& param);
	};	

} // namespace rg

template <typename T>
inline rg::SnrAnalysisResultPtr rgSnrAnalyze(rg::Image<T, 2>* img, const rg::SnrAnalysisParam& param)
{
	return rg::SnrAnalyzer<T>::execute(img, param);
}
