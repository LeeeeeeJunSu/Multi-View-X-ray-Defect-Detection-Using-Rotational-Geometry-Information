#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DFlatFieldCorrectionTool);
	rgPointerDeclaration(Image2DBadPixelCorrectionTool);
	rgPointerDeclaration(Image2DFlatFieldCorrectionToolFactory);
	rgPointerDeclaration(Image2DBadPixelCorrectionToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DFlatFieldCorrectionTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DFlatFieldCorrectionTool;
		using Pointer = Image2DFlatFieldCorrectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFlatFieldCorrectionTool);

	public:
		~Image2DFlatFieldCorrectionTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOffsetImageFile(const String& fileName);
		const String& getOffsetImageFile() const;
		void setGainImageFile(const String& fileName);
		const String& getGainImageFile() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Drops the cached offset/gain images so that the next run reloads them from disk.
		///
		/// The tool caches the loaded correction images by file path and does not detect file
		/// modifications automatically. Call this method after the correction files have been
		/// re-acquired and overwritten. Do not call it while the pipeline is running.

		void reloadCorrectionFiles();

		rgPipelineToolDefaultSerialization(Image2DFlatFieldCorrectionTool);

	protected:
		Image2DFlatFieldCorrectionTool();

	private:
		void resetCorrectionCaches();

	private:
		String m_cachedOffsetImageFile;
		String m_cachedGainImageFile;
		ImageFormat m_cachedInputFormat;
		RgSize2u m_cachedInputSize;
		RgMemType m_cachedMemType;
		int m_cachedDeviceID;
		BufferedImage2Ptr m_cachedPreparedOffsetImage;
		BufferedImage2Ptr m_cachedPreparedGainImage;
		float m_cachedOffsetMean;
		float m_cachedGainMean;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DBadPixelCorrectionTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBadPixelCorrectionTool;
		using Pointer = Image2DBadPixelCorrectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBadPixelCorrectionTool);

	public:
		~Image2DBadPixelCorrectionTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setBadPixelMapFile(const String& fileName);
		const String& getBadPixelMapFile() const;
		void setMaxDefectClusterSize(int value);
		int getMaxDefectClusterSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Drops the cached bad pixel map so that the next run reloads it from disk.
		///
		/// The tool caches the loaded bad pixel map by file path and does not detect file
		/// modifications automatically. Call this method after the bad pixel map file has been
		/// re-generated and overwritten. Do not call it while the pipeline is running.

		void reloadCorrectionFiles();

		rgPipelineToolDefaultSerialization(Image2DBadPixelCorrectionTool);

	protected:
		Image2DBadPixelCorrectionTool();

	private:
		void resetCorrectionCaches();

	private:
		String m_cachedBadPixelMapFile;
		RgMemType m_cachedMemType;
		int m_cachedDeviceID;
		int m_cachedMaxDefectClusterSize;
		BufferedImage2Ptr m_cachedPreparedMapImage;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DFlatFieldCorrectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFlatFieldCorrectionToolFactory;
		using Pointer = Image2DFlatFieldCorrectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFlatFieldCorrectionToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DFlatFieldCorrectionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DFlatFieldCorrectionToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DBadPixelCorrectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBadPixelCorrectionToolFactory;
		using Pointer = Image2DBadPixelCorrectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBadPixelCorrectionToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DBadPixelCorrectionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBadPixelCorrectionToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DFlatFieldCorrectionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DBadPixelCorrectionTool, rg::PipelineTool, 0);
