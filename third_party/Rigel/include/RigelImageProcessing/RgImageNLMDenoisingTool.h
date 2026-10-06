#pragma once
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageNLMDenoising.h"

namespace rg
{
	rgPointerDeclaration(Image2DNLMDenoisingTool);
	rgPointerDeclaration(Image3DNLMDenoisingTool);
	rgPointerDeclaration(Image2DNLMDenoisingToolFactory);
	rgPointerDeclaration(Image3DNLMDenoisingToolFactory);

	enum class NLMFilterStrength
	{
		Percent30 = 30,
		Percent50 = 50,
		Percent80 = 80,
		Percent100 = 100
	};

	class RIGELIMAGEPROCESSING_API Image2DNLMDenoisingTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DNLMDenoisingTool;
		using Pointer = Image2DNLMDenoisingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DNLMDenoisingTool);

	public:
		~Image2DNLMDenoisingTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setNoise(float value);
		float getNoise() const;

		void setFilterStrength(NLMFilterStrength value);
		NLMFilterStrength getFilterStrengthMode() const;
		void setFilterStrength(float value);
		float getFilterStrength() const;

		void setWindowSize(NLMWindowSize value);
		NLMWindowSize getWindowSize() const;

		rgPipelineToolDefaultSerialization(Image2DNLMDenoisingTool);

	protected:
		Image2DNLMDenoisingTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		BufferedImage2Ptr m_cachedScratchImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DNLMDenoisingTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DNLMDenoisingTool;
		using Pointer = Image3DNLMDenoisingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DNLMDenoisingTool);

	public:
		~Image3DNLMDenoisingTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setNoise(float value);
		float getNoise() const;

		void setFilterStrength(NLMFilterStrength value);
		NLMFilterStrength getFilterStrengthMode() const;
		void setFilterStrength(float value);
		float getFilterStrength() const;

		void setWindowSize(NLMWindowSize value);
		NLMWindowSize getWindowSize() const;

		rgPipelineToolDefaultSerialization(Image3DNLMDenoisingTool);

	protected:
		Image3DNLMDenoisingTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
		BufferedImage3Ptr m_cachedScratchImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DNLMDenoisingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DNLMDenoisingToolFactory;
		using Pointer = Image2DNLMDenoisingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DNLMDenoisingToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DNLMDenoisingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DNLMDenoisingToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image3DNLMDenoisingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DNLMDenoisingToolFactory;
		using Pointer = Image3DNLMDenoisingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DNLMDenoisingToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image3DNLMDenoisingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image3DNLMDenoisingToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DNLMDenoisingTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DNLMDenoisingTool, rg::PipelineTool, 0);
