#pragma once
#include "RgImageAdaptiveThreshold.h"
#include "RigelPipeline/RgPipelineImageSegmentationToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DAdaptiveThresholdSegmentationTool);
	rgPointerDeclaration(Image2DAdaptiveThresholdSegmentationToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DAdaptiveThresholdSegmentationTool : public Image2DSegmentationToolBase
	{
	public:
		using Self = Image2DAdaptiveThresholdSegmentationTool;
		using Pointer = Image2DAdaptiveThresholdSegmentationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAdaptiveThresholdSegmentationTool);

	public:
		~Image2DAdaptiveThresholdSegmentationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMethod(AdaptiveThresholdMethod method);
		AdaptiveThresholdMethod getMethod() const;

		void setWindowSize(int windowSize);
		int getWindowSize() const;

		void setRatio(float ratio);
		float getRatio() const;

		void setK(float k);
		float getK() const;

		void setDynamicRange(float dynamicRange);
		float getDynamicRange() const;

		void setBrightBackground(bool value);
		bool getBrightBackground() const;

		rgPipelineToolDefaultSerialization(Image2DAdaptiveThresholdSegmentationTool);

	protected:
		Image2DAdaptiveThresholdSegmentationTool();

	private:
		BufferedImage2Ptr m_cachedAdaptiveImage;
		RgImage2bPtr m_cachedSegmentationImage;
		RgImage2bPtr m_cachedRegionMaskImage;
		RgMaskImage2Ptr m_cachedRegionMask;
	};

	class RIGELIMAGEPROCESSING_API Image2DAdaptiveThresholdSegmentationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DAdaptiveThresholdSegmentationToolFactory;
		using Pointer = Image2DAdaptiveThresholdSegmentationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAdaptiveThresholdSegmentationToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DAdaptiveThresholdSegmentationToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DAdaptiveThresholdSegmentationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DAdaptiveThresholdSegmentationTool, rg::PipelineTool, 0);
