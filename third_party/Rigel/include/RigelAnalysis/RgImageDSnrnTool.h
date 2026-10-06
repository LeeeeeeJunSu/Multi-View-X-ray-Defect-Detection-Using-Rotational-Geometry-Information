#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgDSnrnAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(Image2DDSnrnTool);
	rgPointerDeclaration(Image2DDSnrnToolFactory);

	class RIGELANALYSIS_API Image2DDSnrnTool : public ImagePair2DAnalysisToolBase
	{
	public:
		using Self = Image2DDSnrnTool;
		using Pointer = Image2DDSnrnToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDSnrnTool);

	public:
		~Image2DDSnrnTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;
		void setSrb(float srb);
		float getSrb() const;

		/**
		 * @brief 마지막 실행의 dSNR 분석 결과를 반환한다.
		 * @return dSNR 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		DSnrnAnalysisResultPtr getDSnrnResult() const;

		rgPipelineToolDefaultSerialization(Image2DDSnrnTool);

	protected:
		Image2DDSnrnTool();
	};

	class RIGELANALYSIS_API Image2DDSnrnToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DDSnrnToolFactory;
		using Pointer = Image2DDSnrnToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDSnrnToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DDSnrnToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DDSnrnToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DDSnrnTool, rg::PipelineTool, 0);
