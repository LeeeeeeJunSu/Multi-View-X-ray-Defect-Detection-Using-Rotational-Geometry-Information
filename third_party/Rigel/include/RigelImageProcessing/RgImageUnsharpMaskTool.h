#pragma once

#include "RgImageProcessingScratchBuffer.h"

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DUnsharpMaskTool);
	rgPointerDeclaration(Image3DUnsharpMaskTool);
	rgPointerDeclaration(Image2DUnsharpMaskToolFactory);
	rgPointerDeclaration(Image3DUnsharpMaskToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DUnsharpMaskTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DUnsharpMaskTool;
		using Pointer = Image2DUnsharpMaskToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DUnsharpMaskTool);

	public:
		~Image2DUnsharpMaskTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;
		void setAmount(float value);
		float getAmount() const;
		void setThreshold(float value);
		float getThreshold() const;

		rgPipelineToolDefaultSerialization(Image2DUnsharpMaskTool);

	protected:
		Image2DUnsharpMaskTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 4> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image3DUnsharpMaskTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DUnsharpMaskTool;
		using Pointer = Image3DUnsharpMaskToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DUnsharpMaskTool);

	public:
		~Image3DUnsharpMaskTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;
		void setAmount(float value);
		float getAmount() const;
		void setThreshold(float value);
		float getThreshold() const;

		rgPipelineToolDefaultSerialization(Image3DUnsharpMaskTool);

	protected:
		Image3DUnsharpMaskTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
		ScratchBufferN<float, 3, 4> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image2DUnsharpMaskToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DUnsharpMaskToolFactory;
		using Pointer = Image2DUnsharpMaskToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DUnsharpMaskToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DUnsharpMaskToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DUnsharpMaskToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image3DUnsharpMaskToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DUnsharpMaskToolFactory;
		using Pointer = Image3DUnsharpMaskToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DUnsharpMaskToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image3DUnsharpMaskToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image3DUnsharpMaskToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DUnsharpMaskTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DUnsharpMaskTool, rg::PipelineTool, 0);
