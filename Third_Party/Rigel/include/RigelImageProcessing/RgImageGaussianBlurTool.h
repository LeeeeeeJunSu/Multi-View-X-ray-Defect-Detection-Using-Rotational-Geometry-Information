#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DGaussianBlurTool);
	rgPointerDeclaration(Image3DGaussianBlurTool);
	rgPointerDeclaration(Image2DGaussianBlurToolFactory);
	rgPointerDeclaration(Image3DGaussianBlurToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DGaussianBlurTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DGaussianBlurTool;
		using Pointer = Image2DGaussianBlurToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGaussianBlurTool);

	public:
		~Image2DGaussianBlurTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float sigma);
		float getSigma() const;

		void setKernelSize(uint kernelSize);
		uint getKernelSize() const;

		rgPipelineToolDefaultSerialization(Image2DGaussianBlurTool);

	protected:
		Image2DGaussianBlurTool();

	private:
		BufferedImage2Ptr m_cachedProcessingInputImage;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DGaussianBlurToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DGaussianBlurToolFactory;
		using Pointer = Image2DGaussianBlurToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGaussianBlurToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DGaussianBlurToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DGaussianBlurToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image3DGaussianBlurTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DGaussianBlurTool;
		using Pointer = Image3DGaussianBlurToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DGaussianBlurTool);

	public:
		~Image3DGaussianBlurTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float sigma);
		float getSigma() const;

		void setKernelSize(uint kernelSize);
		uint getKernelSize() const;

		rgPipelineToolDefaultSerialization(Image3DGaussianBlurTool);

	protected:
		Image3DGaussianBlurTool();

	private:
		BufferedImage3Ptr m_cachedProcessingInputImage;
		BufferedImage3Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DGaussianBlurToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DGaussianBlurToolFactory;
		using Pointer = Image3DGaussianBlurToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DGaussianBlurToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image3DGaussianBlurToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image3DGaussianBlurToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DGaussianBlurTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DGaussianBlurTool, rg::PipelineTool, 0);
