#pragma once

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelImageProcessing/RgImageBinning.h"

namespace rg
{
	rgPointerDeclaration(Image2DBinningTool);
	rgPointerDeclaration(Image2DBinningToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DBinningTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBinningTool;
		using Pointer = Image2DBinningToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBinningTool);

	public:
		~Image2DBinningTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		bool estimateOutputShape() override;
		float estimateProgressWeight() const override;

		void setBinSize(BinningSize value);
		BinningSize getBinSize() const;
		void setAverage(bool value);
		bool getAverage() const;

		rgPipelineToolDefaultSerialization(Image2DBinningTool);

	protected:
		Image2DBinningTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DBinningToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBinningToolFactory;
		using Pointer = Image2DBinningToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBinningToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DBinningToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBinningToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBinningTool, rg::PipelineTool, 0);
