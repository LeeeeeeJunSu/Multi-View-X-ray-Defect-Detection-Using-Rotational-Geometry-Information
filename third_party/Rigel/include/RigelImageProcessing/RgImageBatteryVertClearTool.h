#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DBatteryVertClearTool);
	rgPointerDeclaration(Image2DBatteryVertClearToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DBatteryVertClearTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBatteryVertClearTool;
		using Pointer = Image2DBatteryVertClearToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBatteryVertClearTool);

	public:
		~Image2DBatteryVertClearTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setDenoiseStrength(float value);
		float getDenoiseStrength() const;

		void setSmoothingRange(float value);
		float getSmoothingRange() const;

		void setAttenuationImage(bool value);
		bool getAttenuationImage() const;

		rgPipelineToolDefaultSerialization(Image2DBatteryVertClearTool);

	protected:
		Image2DBatteryVertClearTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DBatteryVertClearToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBatteryVertClearToolFactory;
		using Pointer = Image2DBatteryVertClearToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBatteryVertClearToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DBatteryVertClearToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBatteryVertClearToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBatteryVertClearTool, rg::PipelineTool, 0);
