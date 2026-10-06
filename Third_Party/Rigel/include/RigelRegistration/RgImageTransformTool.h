#pragma once

#include "RgImageRegistrationTransformDataObject.h"
#include "RigelPipeline/RgPipelineToolGroup.h"

namespace rg
{
	rgPointerDeclaration(Image2DTransformTool);
	rgPointerDeclaration(Image2DTransformToolFactory);

	class RIGELREGISTRATION_API Image2DTransformTool : public PipelineTool
	{
	public:
		using Self = Image2DTransformTool;
		using Pointer = Image2DTransformToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTransformTool);

		static String ToolTypeId();
		static String ImageInputId();
		static String TransformInputId();
		static String ImageOutputId();

	public:
		~Image2DTransformTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(Image2DTransformTool);

	protected:
		Image2DTransformTool();
	};

	class RIGELREGISTRATION_API Image2DTransformToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DTransformToolFactory;
		using Pointer = Image2DTransformToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTransformToolFactory);

		/// **Basic 수준이다.** 요구를 두지 않는 것이 판단이지 방치가 아니다.
		///
		/// 이 Tool 은 이미 구한 변환을 적용하기만 한다 — 정합으로 그 변환을 *구하는* 쪽이
		/// RIL_INSP 이고(Image2DRegistrationToolFactory), 적용은 기본 영상처리에 가깝다.
		/// 모든 제품이 Basic 을 포함하므로 "Basic 요구" 와 "요구 없음" 은 같은 뜻이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DTransformToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DTransformToolFactory();
	};

	RIGELREGISTRATION_API PipelineToolGroupPtr createImage2DRegistrationToolGroup();
}

rgRegisterSerializableClass(rg::Image2DTransformTool, rg::PipelineTool, 0);
