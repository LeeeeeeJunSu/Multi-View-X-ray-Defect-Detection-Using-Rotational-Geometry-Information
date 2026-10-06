#pragma once
#include "RigelPipeline/RgPipelineImageSegmentationToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DThresholdSegmentationTool);
	rgPointerDeclaration(Image2DThresholdSegmentationToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DThresholdSegmentationTool : public Image2DSegmentationToolBase
	{
	public:
		using Self = Image2DThresholdSegmentationTool;
		using Pointer = Image2DThresholdSegmentationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DThresholdSegmentationTool);

	public:
		~Image2DThresholdSegmentationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAutoThreshold(bool value);
		bool getAutoThreshold() const;

		void setThreshold(float threshold);
		float getThreshold() const;

		void setBrightBackground(bool value);
		bool getBrightBackground() const;

		rgPipelineToolDefaultSerialization(Image2DThresholdSegmentationTool);

	protected:
		Image2DThresholdSegmentationTool();

	private:
		RgImage2bPtr m_cachedSegmentationImage;
		RgImage2bPtr m_cachedRegionMaskImage;
		RgMaskImage2Ptr m_cachedRegionMask;
	};

	class RIGELIMAGEPROCESSING_API Image2DThresholdSegmentationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DThresholdSegmentationToolFactory;
		using Pointer = Image2DThresholdSegmentationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DThresholdSegmentationToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DThresholdSegmentationToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DThresholdSegmentationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DThresholdSegmentationTool, rg::PipelineTool, 0);
