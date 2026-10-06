#pragma once
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace xraymaterialassignmenttool
{
	constexpr const wchar_t* MaterialsGroup = L"materials";
	constexpr const wchar_t* MaterialNamesParameter = L"materialNames";
}

// 세미콜론 구분 material list를 trim하여 파싱한다. 빈 token은 오류이며 중복
// 이름은 서로 다른 class가 같은 물질을 사용할 수 있도록 그대로 보존한다.
RIGELSIM_API bool parseXrayMaterialNames(
	const rg::String& text,
	std::vector<rg::String>& materialNames,
	rg::String& error);

rgPointerDeclaration(XrayMaterialAssignmentTool);
rgPointerDeclaration(XrayMaterialAssignmentToolFactory);

class RIGELSIM_API XrayMaterialAssignmentTool : public rg::PipelineTool
{
public:
	using Self = XrayMaterialAssignmentTool;
	using Pointer = XrayMaterialAssignmentToolPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayMaterialAssignmentTool);

public:
	~XrayMaterialAssignmentTool() override;

	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	rg::PipelineToolPtr copy() const override;
	void copyFrom(const rg::PipelineTool* rhs) override;

	rgPipelineToolDefaultSerialization(XrayMaterialAssignmentTool);

protected:
	XrayMaterialAssignmentTool();
};

class RIGELSIM_API XrayMaterialAssignmentToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = XrayMaterialAssignmentToolFactory;
	using Pointer = XrayMaterialAssignmentToolFactoryPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayMaterialAssignmentToolFactory);

	/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
	bool isAvailableUnderCurrentLicense() const override { return true; }

public:
	~XrayMaterialAssignmentToolFactory() override;

	rg::String getToolTypeId() const override;
	rg::PipelineToolPtr create() const override;

protected:
	XrayMaterialAssignmentToolFactory();
};

rgRegisterSerializableClass(XrayMaterialAssignmentTool, rg::PipelineTool, 0);

