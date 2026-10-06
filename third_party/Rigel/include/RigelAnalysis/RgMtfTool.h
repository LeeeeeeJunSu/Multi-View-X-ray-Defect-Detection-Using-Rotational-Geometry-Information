#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgMtfAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(MtfTool);
	rgPointerDeclaration(MtfToolFactory);

	class RIGELANALYSIS_API MtfTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = MtfTool;
		using Pointer = MtfToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(MtfTool);

	public:
		~MtfTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;
		void setApplySincCompensation(bool apply);
		bool getApplySincCompensation() const;

		/**
		 * @brief 마지막 실행의 MTF 분석 결과를 반환한다.
		 * @return MTF 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		MtfAnalysisResultPtr getMtfResult() const;

		rgPipelineToolDefaultSerialization(MtfTool);

	protected:
		MtfTool();
	};

	class RIGELANALYSIS_API MtfToolFactory : public PipelineToolFactory
	{
	public:
		using Self = MtfToolFactory;
		using Pointer = MtfToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(MtfToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~MtfToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		MtfToolFactory();
	};
}

rgRegisterSerializableClass(rg::MtfTool, rg::PipelineTool, 0);
