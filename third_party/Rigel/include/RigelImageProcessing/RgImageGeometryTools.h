#pragma once
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageFlipRotate.h"

namespace rg
{
	rgPointerDeclaration(Image2DRigidTransformTool);
	rgPointerDeclaration(Image2DFlipAndRotateTool);
	rgPointerDeclaration(Image2DTypeCastTool);
	rgPointerDeclaration(Image2DCropTool);
	rgPointerDeclaration(Image2DRigidTransformToolFactory);
	rgPointerDeclaration(Image2DFlipAndRotateToolFactory);
	rgPointerDeclaration(Image2DTypeCastToolFactory);
	rgPointerDeclaration(Image2DCropToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DRigidTransformTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DRigidTransformTool;
		using Pointer = Image2DRigidTransformToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRigidTransformTool);

	public:
		~Image2DRigidTransformTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setTranslationX(float value);
		float getTranslationX() const;
		void setTranslationY(float value);
		float getTranslationY() const;
		void setRotation(float value);
		float getRotation() const;
		void setScale(float value);
		float getScale() const;

		rgPipelineToolDefaultSerialization(Image2DRigidTransformTool);

	protected:
		Image2DRigidTransformTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DFlipAndRotateTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DFlipAndRotateTool;
		using Pointer = Image2DFlipAndRotateToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFlipAndRotateTool);

	public:
		~Image2DFlipAndRotateTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOrientation(FlipRotateConstants value);
		FlipRotateConstants getOrientation() const;

		rgPipelineToolDefaultSerialization(Image2DFlipAndRotateTool);

	protected:
		Image2DFlipAndRotateTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DTypeCastTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DTypeCastTool;
		using Pointer = Image2DTypeCastToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTypeCastTool);

	public:
		~Image2DTypeCastTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOutputFormat(ImageFormat value);
		ImageFormat getOutputFormat() const;

		rgPipelineToolDefaultSerialization(Image2DTypeCastTool);

	protected:
		Image2DTypeCastTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DCropTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DCropTool;
		using Pointer = Image2DCropToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCropTool);

	public:
		~Image2DCropTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setX(int value);
		int getX() const;
		void setY(int value);
		int getY() const;
		void setWidth(int value);
		int getWidth() const;
		void setHeight(int value);
		int getHeight() const;

		rgPipelineToolDefaultSerialization(Image2DCropTool);

	protected:
		Image2DCropTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DRigidTransformToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DRigidTransformToolFactory;
		using Pointer = Image2DRigidTransformToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRigidTransformToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DRigidTransformToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DRigidTransformToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DFlipAndRotateToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFlipAndRotateToolFactory;
		using Pointer = Image2DFlipAndRotateToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFlipAndRotateToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DFlipAndRotateToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DFlipAndRotateToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DTypeCastToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DTypeCastToolFactory;
		using Pointer = Image2DTypeCastToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTypeCastToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DTypeCastToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DTypeCastToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DCropToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DCropToolFactory;
		using Pointer = Image2DCropToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCropToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DCropToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DCropToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DRigidTransformTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DFlipAndRotateTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DTypeCastTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DCropTool, rg::PipelineTool, 0);
