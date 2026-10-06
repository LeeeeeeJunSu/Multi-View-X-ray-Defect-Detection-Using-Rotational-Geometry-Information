#pragma once

#include "RigelImageProcessing/RgImageHoughLine.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DHoughLineTool);
	rgPointerDeclaration(Image2DHoughLineToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DHoughLineTool : public PipelineTool
	{
	public:
		using Self = Image2DHoughLineTool;
		using Pointer = Image2DHoughLineToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHoughLineTool);

	public:
		~Image2DHoughLineTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAngleResolutionDegree(float degree);
		float getAngleResolutionDegree() const;

		void setMaxLines(int maxLines);
		int getMaxLines() const;

		void setCannyThreshold(float threshold);
		float getCannyThreshold() const;

		void setMinLength(float length);
		float getMinLength() const;

		void setMaxGap(float gap);
		float getMaxGap() const;

		void setSuppressionRadius(int radius);
		int getSuppressionRadius() const;

		void setCorridor(float corridor);
		float getCorridor() const;

		rgPipelineToolDefaultSerialization(Image2DHoughLineTool);

	protected:
		Image2DHoughLineTool();

	private:
		HoughScratchBuffer::Pointer m_scratchBuffer;
	};

	class RIGELIMAGEPROCESSING_API Image2DHoughLineToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DHoughLineToolFactory;
		using Pointer = Image2DHoughLineToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHoughLineToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DHoughLineToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DHoughLineToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DHoughLineTool, rg::PipelineTool, 0);
