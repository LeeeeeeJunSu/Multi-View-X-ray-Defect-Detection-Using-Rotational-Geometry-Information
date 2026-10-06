#pragma once
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageMorphology.h"

namespace rg
{
	rgPointerDeclaration(Image2DMorphologyTool);
	rgPointerDeclaration(Image3DMorphologyTool);
	rgPointerDeclaration(Image2DMorphologyToolFactory);
	rgPointerDeclaration(Image3DMorphologyToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DMorphologyTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DMorphologyTool;
		using Pointer = Image2DMorphologyToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DMorphologyTool);

	public:
		~Image2DMorphologyTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOperation(RgMorphologyOperationConstant value);
		RgMorphologyOperationConstant getOperation() const;
		void setKernelSize(int value);
		int getKernelSize() const;
		void setIteration(int value);
		int getIteration() const;

		rgPipelineToolDefaultSerialization(Image2DMorphologyTool);

	protected:
		Image2DMorphologyTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DMorphologyTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DMorphologyTool;
		using Pointer = Image3DMorphologyToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DMorphologyTool);

	public:
		~Image3DMorphologyTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOperation(RgMorphologyOperationConstant value);
		RgMorphologyOperationConstant getOperation() const;
		void setKernelSize(int value);
		int getKernelSize() const;
		void setIteration(int value);
		int getIteration() const;

		rgPipelineToolDefaultSerialization(Image3DMorphologyTool);

	protected:
		Image3DMorphologyTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DMorphologyToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DMorphologyToolFactory;
		using Pointer = Image2DMorphologyToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DMorphologyToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DMorphologyToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DMorphologyToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image3DMorphologyToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DMorphologyToolFactory;
		using Pointer = Image3DMorphologyToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DMorphologyToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image3DMorphologyToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image3DMorphologyToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DMorphologyTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DMorphologyTool, rg::PipelineTool, 0);
