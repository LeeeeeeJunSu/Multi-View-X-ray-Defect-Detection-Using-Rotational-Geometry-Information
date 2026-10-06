#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(MtfFileSinkTool);
	rgPointerDeclaration(MtfFileSinkToolFactory);

	class RIGELANALYSIS_API MtfFileSinkTool : public PipelineTool
	{
	public:
		using Self = MtfFileSinkTool;
		using Pointer = MtfFileSinkToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(MtfFileSinkTool);

	public:
		~MtfFileSinkTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setFileName(const String& filename);
		const String& getFileName() const;

		rgPipelineToolDefaultSerialization(MtfFileSinkTool);

	protected:
		MtfFileSinkTool();
	};

	class RIGELANALYSIS_API MtfFileSinkToolFactory : public PipelineToolFactory
	{
	public:
		using Self = MtfFileSinkToolFactory;
		using Pointer = MtfFileSinkToolFactoryPtr;
		rgNewMacro(Self);
		rgClassNameMacro(MtfFileSinkToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~MtfFileSinkToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		MtfFileSinkToolFactory();
	};
}

rgRegisterSerializableClass(rg::MtfFileSinkTool, rg::PipelineTool, 0);
