#pragma once
#include "RigelCore/RgImage.h"

namespace rg {

	rgPointerDeclaration(DSnrnAnalysisResult);

	class RIGELANALYSIS_API DSnrnAnalysisResult : public Object
	{
	public:
		using Self = DSnrnAnalysisResult;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(DSnrnAnalysisResult);

	public:
		DSnrnAnalysisResult() = default;
		virtual ~DSnrnAnalysisResult() = default;

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		float dsnrn = 0.0f;
		float mean_gv = 0.0f;
		float mean_ov = 0.0f;
		float difference_stddev = 0.0f;
		float srb = 88.6f;
		bool is_valid = false;
		size_t pixel_count = 0;
		RgImageRegion2u roi;

	public:
		size_t getPixelCount() const;
	};

	struct DSnrnAnalysisParam
	{
		RgImageRegion2u roi;
		float srb = 1.0f;
	};

	template <typename T>
	class RIGELANALYSIS_API DSnrnAnalyzer
	{
	public:
		static DSnrnAnalysisResultPtr execute(rg::Image<T, 2>* firstImage,
			                                  rg::Image<T, 2>* secondImage,
			                                  const DSnrnAnalysisParam& param,
			                                  rg::Image<T, 2>* darkImage = nullptr);
	};

} // namespace rg

template <typename T>
inline rg::DSnrnAnalysisResultPtr rgDSnrnAnalyze(rg::Image<T, 2>* firstImage,
	                                             rg::Image<T, 2>* secondImage,
	                                             const rg::DSnrnAnalysisParam& param,
	                                             rg::Image<T, 2>* darkImage = nullptr)
{
	return rg::DSnrnAnalyzer<T>::execute(firstImage, secondImage, param, darkImage);
}
