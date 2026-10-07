#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(NADEInternalBuffer);
	rgPointerDeclaration(ImageNADETool);
	rgPointerDeclaration(ImageNADEExTool);
	rgPointerDeclaration(ImageNADEExFullTool);
	rgPointerDeclaration(ImageNADEToolFactory);
	rgPointerDeclaration(ImageNADEExToolFactory);
	rgPointerDeclaration(ImageNADEExFullToolFactory);

	class RIGELIMAGEPROCESSING_API ImageNADETool : public Image2DProcessingToolBase
	{
	public:
		using Self = ImageNADETool;
		using Pointer = ImageNADEToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(ImageNADETool);

	public:
		~ImageNADETool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(ImageNADETool);

	protected:
		ImageNADETool();

	private:
		BufferedImage2Ptr m_cachedFloatInputImage;
		BufferedImage2Ptr m_cachedOutputImage;
		NADEInternalBufferPtr m_scratch;
	};

	class RIGELIMAGEPROCESSING_API ImageNADEExTool : public Image2DProcessingToolBase
	{
	public:
		using Self = ImageNADEExTool;
		using Pointer = ImageNADEExToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(ImageNADEExTool);

	public:
		~ImageNADEExTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(ImageNADEExTool);

	protected:
		ImageNADEExTool();

	private:
		BufferedImage2Ptr m_cachedFloatInputImage;
		BufferedImage2Ptr m_cachedOutputImage;
		NADEInternalBufferPtr m_scratch;
	};

	class RIGELIMAGEPROCESSING_API ImageNADEExFullTool : public Image2DProcessingToolBase
	{
	public:
		using Self = ImageNADEExFullTool;
		using Pointer = ImageNADEExFullToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(ImageNADEExFullTool);

	public:
		~ImageNADEExFullTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(ImageNADEExFullTool);

	protected:
		ImageNADEExFullTool();

	private:
		BufferedImage2Ptr m_cachedFloatInputImage;
		BufferedImage2Ptr m_cachedOutputImage;
		NADEInternalBufferPtr m_scratch;
	};

// LICENSE_DECL 로 Factory 마다 라이선스 선언을 따로 받는다. 지금은 3종이 모두 RIL_XIQ 지만
// 게이트 위치가 갈리므로(Musica / MusicaEx) 한 값으로 묶지 않는다. 값은 .cpp 에 있다.
#define RG_DECLARE_IMAGEPROCESSING_NADE_FACTORY(ClassName, LICENSE_DECL) \
	class RIGELIMAGEPROCESSING_API ClassName##Factory : public PipelineToolFactory \
	{ \
	public: \
		using Self = ClassName##Factory; \
		using Pointer = ClassName##Factory##Ptr; \
		rgNewMacro(Self); \
		rgClassNameMacro(ClassName##Factory); \
	public: \
		~ClassName##Factory() override; \
		String getToolTypeId() const override; \
		PipelineToolPtr create() const override; \
		LICENSE_DECL \
	protected: \
		ClassName##Factory(); \
	};

	RG_DECLARE_IMAGEPROCESSING_NADE_FACTORY(ImageNADETool, rgToolRequiresFeatures());
	RG_DECLARE_IMAGEPROCESSING_NADE_FACTORY(ImageNADEExTool, rgToolRequiresFeatures());
	RG_DECLARE_IMAGEPROCESSING_NADE_FACTORY(ImageNADEExFullTool, rgToolRequiresFeatures());

#undef RG_DECLARE_IMAGEPROCESSING_NADE_FACTORY
}

rgRegisterSerializableClass(rg::ImageNADETool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ImageNADEExTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::ImageNADEExFullTool, rg::PipelineTool, 0);
