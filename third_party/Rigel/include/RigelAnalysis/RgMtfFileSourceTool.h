#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(MtfFileSourceTool);
	rgPointerDeclaration(MtfFileSourceToolFactory);

	class RIGELANALYSIS_API MtfFileSourceTool : public PipelineTool
	{
	public:
		using Self = MtfFileSourceTool;
		using Pointer = MtfFileSourceToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(MtfFileSourceTool);

	public:
		~MtfFileSourceTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setFileName(const String& filename);
		const String& getFileName() const;

		rgPipelineToolDefaultSerialization(MtfFileSourceTool);

	protected:
		MtfFileSourceTool();
	};

	class RIGELANALYSIS_API MtfFileSourceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = MtfFileSourceToolFactory;
		using Pointer = MtfFileSourceToolFactoryPtr;
		rgNewMacro(Self);
		rgClassNameMacro(MtfFileSourceToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~MtfFileSourceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		MtfFileSourceToolFactory();
	};
}

rgRegisterSerializableClass(rg::MtfFileSourceTool, rg::PipelineTool, 0);
