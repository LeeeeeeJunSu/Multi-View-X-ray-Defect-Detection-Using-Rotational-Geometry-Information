#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DAIETool);
	rgPointerDeclaration(Image2DCLAHETool);
	rgPointerDeclaration(Image2DContrastStretchTool);
	rgPointerDeclaration(Image2DEqualizeTool);
	rgPointerDeclaration(Image2DHistogramMatchingTool);
	rgPointerDeclaration(Image2DAIEToolFactory);
	rgPointerDeclaration(Image2DCLAHEToolFactory);
	rgPointerDeclaration(Image2DContrastStretchToolFactory);
	rgPointerDeclaration(Image2DEqualizeToolFactory);
	rgPointerDeclaration(Image2DHistogramMatchingToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DAIETool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DAIETool;
		using Pointer = Image2DAIEToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAIETool);

	public:
		~Image2DAIETool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setContrast(float value);
		float getContrast() const;
		void setEdgeEnhancing(float value);
		float getEdgeEnhancing() const;
		void setEdgeThickness(float value);
		float getEdgeThickness() const;

		rgPipelineToolDefaultSerialization(Image2DAIETool);

	protected:
		Image2DAIETool();

	private:
		BufferedImage2Ptr m_cachedFloatInputImage;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DCLAHETool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DCLAHETool;
		using Pointer = Image2DCLAHEToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCLAHETool);

	public:
		~Image2DCLAHETool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setClipLimit(float value);
		float getClipLimit() const;
		void setTileSize(int value);
		int getTileSize() const;
		void setAutoRange(bool value);
		bool getAutoRange() const;

		rgPipelineToolDefaultSerialization(Image2DCLAHETool);

	protected:
		Image2DCLAHETool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DContrastStretchTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DContrastStretchTool;
		using Pointer = Image2DContrastStretchToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DContrastStretchTool);

	public:
		~Image2DContrastStretchTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setLowPercentile(float value);
		float getLowPercentile() const;
		void setHighPercentile(float value);
		float getHighPercentile() const;

		rgPipelineToolDefaultSerialization(Image2DContrastStretchTool);

	protected:
		Image2DContrastStretchTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DEqualizeTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DEqualizeTool;
		using Pointer = Image2DEqualizeToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEqualizeTool);

	public:
		~Image2DEqualizeTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(Image2DEqualizeTool);

	protected:
		Image2DEqualizeTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DHistogramMatchingTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DHistogramMatchingTool;
		using Pointer = Image2DHistogramMatchingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHistogramMatchingTool);

	public:
		~Image2DHistogramMatchingTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setReferenceImageFile(const String& fileName);
		const String& getReferenceImageFile() const;
		void setNumBins(int value);
		int getNumBins() const;

		rgPipelineToolDefaultSerialization(Image2DHistogramMatchingTool);

	protected:
		Image2DHistogramMatchingTool();

	private:
		String m_cachedReferenceImageFile;
		BufferedImage2Ptr m_cachedLoadedReferenceImage;
		BufferedImage2Ptr m_cachedPreparedReferenceImage;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DAIEToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DAIEToolFactory;
		using Pointer = Image2DAIEToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAIEToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DAIEToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DAIEToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DCLAHEToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DCLAHEToolFactory;
		using Pointer = Image2DCLAHEToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DCLAHEToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DCLAHEToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DCLAHEToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DContrastStretchToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DContrastStretchToolFactory;
		using Pointer = Image2DContrastStretchToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DContrastStretchToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DContrastStretchToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DContrastStretchToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DEqualizeToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DEqualizeToolFactory;
		using Pointer = Image2DEqualizeToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEqualizeToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DEqualizeToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DEqualizeToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DHistogramMatchingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DHistogramMatchingToolFactory;
		using Pointer = Image2DHistogramMatchingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DHistogramMatchingToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DHistogramMatchingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DHistogramMatchingToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DAIETool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DCLAHETool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DContrastStretchTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DEqualizeTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DHistogramMatchingTool, rg::PipelineTool, 0);
