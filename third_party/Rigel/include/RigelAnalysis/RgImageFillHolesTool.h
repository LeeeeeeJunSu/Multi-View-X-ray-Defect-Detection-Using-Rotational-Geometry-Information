#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DFillHolesTool);
	rgPointerDeclaration(Image2DFillHolesToolFactory);

	class RIGELANALYSIS_API Image2DFillHolesTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DFillHolesTool;
		using Pointer = Image2DFillHolesToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFillHolesTool);

	public:
		~Image2DFillHolesTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setThreshold(float value);
		float getThreshold() const;
		void setFillValue(float value);
		float getFillValue() const;
		void setConnectivity(PixelConnectivityType value);
		PixelConnectivityType getConnectivity() const;

		rgPipelineToolDefaultSerialization(Image2DFillHolesTool);

	protected:
		Image2DFillHolesTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		RgImage2uPtr m_cachedScratchImage;
	};

	class RIGELANALYSIS_API Image2DFillHolesToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFillHolesToolFactory;
		using Pointer = Image2DFillHolesToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFillHolesToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DFillHolesToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DFillHolesToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DFillHolesTool, rg::PipelineTool, 0);
