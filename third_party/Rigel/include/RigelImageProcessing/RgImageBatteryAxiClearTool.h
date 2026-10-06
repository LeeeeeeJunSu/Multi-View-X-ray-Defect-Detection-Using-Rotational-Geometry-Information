#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DBatteryAxiClearTool);
	rgPointerDeclaration(Image2DBatteryAxiClearToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DBatteryAxiClearTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBatteryAxiClearTool;
		using Pointer = Image2DBatteryAxiClearToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBatteryAxiClearTool);

	public:
		~Image2DBatteryAxiClearTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setDenoiseStrength(float value);
		float getDenoiseStrength() const;

		void setSmoothingRange(float value);
		float getSmoothingRange() const;

		void setCenter(const RgPoint2f& center);
		RgPoint2f getCenter() const;

		rgPipelineToolDefaultSerialization(Image2DBatteryAxiClearTool);

	protected:
		Image2DBatteryAxiClearTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DBatteryAxiClearToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBatteryAxiClearToolFactory;
		using Pointer = Image2DBatteryAxiClearToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBatteryAxiClearToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DBatteryAxiClearToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBatteryAxiClearToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBatteryAxiClearTool, rg::PipelineTool, 0);
