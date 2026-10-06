#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgFFCAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(PipelineImage2DProviderDataObject);
	rgPointerDeclaration(FfcTool);
	rgPointerDeclaration(FfcToolFactory);

	class RIGELANALYSIS_API FfcTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = FfcTool;
		using Pointer = FfcToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FfcTool);

		~FfcTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setImageProvider(PipelineImage2DProviderDataObjectPtr provider);
		PipelineImage2DProviderDataObjectPtr getImageProvider() const;
		void setFlat10ImageIndex(int index);
		int getFlat10ImageIndex() const;
		void setFlat50ImageIndex(int index);
		int getFlat50ImageIndex() const;
		void setFlat80ImageIndex(int index);
		int getFlat80ImageIndex() const;
		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;

		/**
		 * @brief 마지막 실행의 FFC 분석 결과를 반환한다.
		 * @return FFC 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		FfcAnalysisResultPtr getFfcResult() const;

		rgPipelineToolDefaultSerialization(FfcTool);

	protected:
		FfcTool();
	};

	class RIGELANALYSIS_API FfcToolFactory : public PipelineToolFactory
	{
	public:
		using Self = FfcToolFactory;
		using Pointer = FfcToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FfcToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~FfcToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		FfcToolFactory();
	};
}

rgRegisterSerializableClass(rg::FfcTool, rg::PipelineTool, 0);
