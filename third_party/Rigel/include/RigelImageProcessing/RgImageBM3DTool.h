#pragma once
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageBM3D.h"

namespace rg
{
	rgPointerDeclaration(Image2DBM3DTool);
	rgPointerDeclaration(Image2DBM3DToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DBM3DTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBM3DTool;
		using Pointer = Image2DBM3DToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBM3DTool);

	public:
		~Image2DBM3DTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;

		void setTwoStep(bool value);
		bool getTwoStep() const;

		rgPipelineToolDefaultSerialization(Image2DBM3DTool);

	protected:
		Image2DBM3DTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DBM3DToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBM3DToolFactory;
		using Pointer = Image2DBM3DToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBM3DToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DBM3DToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBM3DToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBM3DTool, rg::PipelineTool, 0);
