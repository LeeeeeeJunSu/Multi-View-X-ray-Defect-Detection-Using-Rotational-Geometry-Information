#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgNpsAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(NpsTool);
	rgPointerDeclaration(NpsToolFactory);

	class RIGELANALYSIS_API NpsTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = NpsTool;
		using Pointer = NpsToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(NpsTool);

		~NpsTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;
		void setRoiSize(int roiSize);
		int getRoiSize() const;
		void setUseHannWindow(bool use);
		bool getUseHannWindow() const;
		void setUseDetrending(bool use);
		bool getUseDetrending() const;
		void setOutputAsNNps(bool use);
		bool getOutputAsNNps() const;

		/**
		 * @brief 마지막 실행의 NPS 분석 결과를 반환한다.
		 * @return NPS 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		NpsAnalysisResultPtr getNpsResult() const;

		rgPipelineToolDefaultSerialization(NpsTool);

	protected:
		NpsTool();
	};

	class RIGELANALYSIS_API NpsToolFactory : public PipelineToolFactory
	{
	public:
		using Self = NpsToolFactory;
		using Pointer = NpsToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(NpsToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~NpsToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		NpsToolFactory();
	};
}

rgRegisterSerializableClass(rg::NpsTool, rg::PipelineTool, 0);
