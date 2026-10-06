#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(NpsFileSinkTool);
	rgPointerDeclaration(NpsFileSinkToolFactory);

	class RIGELANALYSIS_API NpsFileSinkTool : public PipelineTool
	{
	public:
		using Self = NpsFileSinkTool;
		using Pointer = NpsFileSinkToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(NpsFileSinkTool);

	public:
		~NpsFileSinkTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setFileName(const String& filename);
		const String& getFileName() const;

		rgPipelineToolDefaultSerialization(NpsFileSinkTool);

	protected:
		NpsFileSinkTool();
	};

	class RIGELANALYSIS_API NpsFileSinkToolFactory : public PipelineToolFactory
	{
	public:
		using Self = NpsFileSinkToolFactory;
		using Pointer = NpsFileSinkToolFactoryPtr;
		rgNewMacro(Self);
		rgClassNameMacro(NpsFileSinkToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~NpsFileSinkToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		NpsFileSinkToolFactory();
	};
}

rgRegisterSerializableClass(rg::NpsFileSinkTool, rg::PipelineTool, 0);
