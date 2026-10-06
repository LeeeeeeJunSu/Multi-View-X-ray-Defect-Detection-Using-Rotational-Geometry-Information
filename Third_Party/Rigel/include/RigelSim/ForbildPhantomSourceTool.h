#pragma once
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace forbildphantomsource
{
	constexpr const wchar_t* PhantomGroup = L"phantom";
	constexpr const wchar_t* VoxelSpacingMmParameter = L"voxelSpacingMm";
	constexpr float MinimumVoxelSpacingMm = 1.0f;
	constexpr float MaximumVoxelSpacingMm = 5.0f;
}

rgPointerDeclaration(ForbildPhantomSourceTool);
rgPointerDeclaration(ForbildPhantomSourceToolFactory);

class RIGELSIM_API ForbildPhantomSourceTool : public rg::PipelineTool
{
public:
	using Self = ForbildPhantomSourceTool;
	using Pointer = ForbildPhantomSourceToolPtr;
	rgNewMacro(Self);
	rgClassNameMacro(ForbildPhantomSourceTool);

public:
	~ForbildPhantomSourceTool() override;

	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	rg::PipelineToolPtr copy() const override;
	void copyFrom(const rg::PipelineTool* rhs) override;

	rgPipelineToolDefaultSerialization(ForbildPhantomSourceTool);

protected:
	ForbildPhantomSourceTool();
};

class RIGELSIM_API ForbildPhantomSourceToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = ForbildPhantomSourceToolFactory;
	using Pointer = ForbildPhantomSourceToolFactoryPtr;
	rgNewMacro(Self);
	rgClassNameMacro(ForbildPhantomSourceToolFactory);

	/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
	bool isAvailableUnderCurrentLicense() const override { return true; }

public:
	~ForbildPhantomSourceToolFactory() override;

	rg::String getToolTypeId() const override;
	rg::PipelineToolPtr create() const override;

protected:
	ForbildPhantomSourceToolFactory();
};

rgRegisterSerializableClass(ForbildPhantomSourceTool, rg::PipelineTool, 0);
