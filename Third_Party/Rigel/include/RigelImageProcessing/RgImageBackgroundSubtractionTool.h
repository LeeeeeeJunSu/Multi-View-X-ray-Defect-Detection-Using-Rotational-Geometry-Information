#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageBackgroundSubtraction.h"

namespace rg
{
	rgPointerDeclaration(Image2DBackgroundSubtractionTool);
	rgPointerDeclaration(Image2DBackgroundSubtractionToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DBackgroundSubtractionTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBackgroundSubtractionTool;
		using Pointer = Image2DBackgroundSubtractionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBackgroundSubtractionTool);

	public:
		~Image2DBackgroundSubtractionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMethod(BackgroundSubtractionMethod value);
		BackgroundSubtractionMethod getMethod() const;
		void setRadius(int value);
		int getRadius() const;
		void setLightBackground(bool value);
		bool getLightBackground() const;

		rgPipelineToolDefaultSerialization(Image2DBackgroundSubtractionTool);

	protected:
		Image2DBackgroundSubtractionTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 2> m_scratchBuffer;
	};

	class RIGELIMAGEPROCESSING_API Image2DBackgroundSubtractionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBackgroundSubtractionToolFactory;
		using Pointer = Image2DBackgroundSubtractionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBackgroundSubtractionToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DBackgroundSubtractionToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBackgroundSubtractionToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBackgroundSubtractionTool, rg::PipelineTool, 0);
