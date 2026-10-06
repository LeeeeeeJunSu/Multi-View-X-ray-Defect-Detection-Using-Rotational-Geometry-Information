#pragma once

#include "RigelImageProcessing/RgImageHoughCircle.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DHoughCircleTool);
	rgPointerDeclaration(Image2DHoughCircleToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DHoughCircleTool : public PipelineTool
	{
	public:
		using Self = Image2DHoughCircleTool;
		using Pointer = Image2DHoughCircleToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHoughCircleTool);

	public:
		~Image2DHoughCircleTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMinRadius(int radius);
		int getMinRadius() const;

		void setMaxRadius(int radius);
		int getMaxRadius() const;

		void setMaxCircles(int maxCircles);
		int getMaxCircles() const;

		void setCannyThreshold(float threshold);
		float getCannyThreshold() const;

		void setSuppressionDiskPercentage(float percentage);
		float getSuppressionDiskPercentage() const;

		void setSensitivity(float sensitivity);
		float getSensitivity() const;

		void setPolarity(Polarity polarity);
		Polarity getPolarity() const;

		rgPipelineToolDefaultSerialization(Image2DHoughCircleTool);

	protected:
		Image2DHoughCircleTool();
	};

	class RIGELIMAGEPROCESSING_API Image2DHoughCircleToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DHoughCircleToolFactory;
		using Pointer = Image2DHoughCircleToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHoughCircleToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DHoughCircleToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DHoughCircleToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DHoughCircleTool, rg::PipelineTool, 0);
