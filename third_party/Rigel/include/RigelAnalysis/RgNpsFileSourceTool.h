#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(NpsFileSourceTool);
	rgPointerDeclaration(NpsFileSourceToolFactory);

	class RIGELANALYSIS_API NpsFileSourceTool : public PipelineTool
	{
	public:
		using Self = NpsFileSourceTool;
		using Pointer = NpsFileSourceToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(NpsFileSourceTool);

	public:
		~NpsFileSourceTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setFileName(const String& filename);
		const String& getFileName() const;

		rgPipelineToolDefaultSerialization(NpsFileSourceTool);

	protected:
		NpsFileSourceTool();
	};

	class RIGELANALYSIS_API NpsFileSourceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = NpsFileSourceToolFactory;
		using Pointer = NpsFileSourceToolFactoryPtr;
		rgNewMacro(Self);
		rgClassNameMacro(NpsFileSourceToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~NpsFileSourceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		NpsFileSourceToolFactory();
	};
}

rgRegisterSerializableClass(rg::NpsFileSourceTool, rg::PipelineTool, 0);
