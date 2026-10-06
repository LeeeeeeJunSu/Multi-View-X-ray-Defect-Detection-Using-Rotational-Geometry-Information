#pragma once

#include "RgImageProcessingScratchBuffer.h"

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	template <uint Dim>
	struct TVScratchBuffer;

	rgPointerDeclaration(Image2DAnisotropicDiffusionTool);
	rgPointerDeclaration(Image2DBilateralTool);
	rgPointerDeclaration(Image2DGuidedFilterTool);
	rgPointerDeclaration(Image2DMedianTool);
	rgPointerDeclaration(Image3DMedianTool);
	rgPointerDeclaration(Image2DTVDenoisingTool);
	rgPointerDeclaration(Image2DAnisotropicDiffusionToolFactory);
	rgPointerDeclaration(Image2DBilateralToolFactory);
	rgPointerDeclaration(Image2DGuidedFilterToolFactory);
	rgPointerDeclaration(Image2DMedianToolFactory);
	rgPointerDeclaration(Image3DMedianToolFactory);
	rgPointerDeclaration(Image2DTVDenoisingToolFactory);

	enum class GuidedFilterStrength
	{
		Percent30 = 30,
		Percent50 = 50,
		Percent70 = 70,
		Percent100 = 100
	};

	class RIGELIMAGEPROCESSING_API Image2DAnisotropicDiffusionTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DAnisotropicDiffusionTool;
		using Pointer = Image2DAnisotropicDiffusionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAnisotropicDiffusionTool);

	public:
		~Image2DAnisotropicDiffusionTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setIteration(int value);
		int getIteration() const;
		void setConductance(float value);
		float getConductance() const;

		rgPipelineToolDefaultSerialization(Image2DAnisotropicDiffusionTool);

	protected:
		Image2DAnisotropicDiffusionTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 2> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image2DBilateralTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DBilateralTool;
		using Pointer = Image2DBilateralToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBilateralTool);

	public:
		~Image2DBilateralTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSpatialSigma(float value);
		float getSpatialSigma() const;
		void setRangeSigma(float value);
		float getRangeSigma() const;

		rgPipelineToolDefaultSerialization(Image2DBilateralTool);

	protected:
		Image2DBilateralTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		BufferedImage2Ptr m_cachedScratchImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DGuidedFilterTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DGuidedFilterTool;
		using Pointer = Image2DGuidedFilterToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGuidedFilterTool);

	public:
		~Image2DGuidedFilterTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setRadius(int value);
		int getRadius() const;
		void setEpsilon(float value);
		float getEpsilon() const;
		void setFilterStrength(GuidedFilterStrength value);
		GuidedFilterStrength getFilterStrengthMode() const;
		void setFilterStrength(float value);
		float getFilterStrength() const;

		rgPipelineToolDefaultSerialization(Image2DGuidedFilterTool);

	protected:
		Image2DGuidedFilterTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DTVDenoisingTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DTVDenoisingTool;
		using Pointer = Image2DTVDenoisingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTVDenoisingTool);

	public:
		~Image2DTVDenoisingTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setIterations(int value);
		int getIterations() const;
		void setLambda(float value);
		float getLambda() const;
		void setFilterStrength(float value);
		float getFilterStrength() const;

		rgPipelineToolDefaultSerialization(Image2DTVDenoisingTool);

	protected:
		Image2DTVDenoisingTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		std::unique_ptr<TVScratchBuffer<2>> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image2DMedianTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DMedianTool;
		using Pointer = Image2DMedianToolPtr;

		enum MedianSize
		{
			Size3x3 = 3,
			Size5x5 = 5,
			Size7x7 = 7
		};

		rgNewMacro(Self);
		rgClassNameMacro(Image2DMedianTool);

	public:
		~Image2DMedianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSize(MedianSize value);
		MedianSize getSize() const;

		rgPipelineToolDefaultSerialization(Image2DMedianTool);

	protected:
		Image2DMedianTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DMedianTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DMedianTool;
		using Pointer = Image3DMedianToolPtr;

		enum MedianSize
		{
			Size3x3x3 = 3,
			Size5x5x5 = 5,
			Size7x7x7 = 7
		};

		rgNewMacro(Self);
		rgClassNameMacro(Image3DMedianTool);

	public:
		~Image3DMedianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSize(MedianSize value);
		MedianSize getSize() const;

		rgPipelineToolDefaultSerialization(Image3DMedianTool);

	protected:
		Image3DMedianTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DAnisotropicDiffusionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DAnisotropicDiffusionToolFactory;
		using Pointer = Image2DAnisotropicDiffusionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DAnisotropicDiffusionToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DAnisotropicDiffusionToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DAnisotropicDiffusionToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DBilateralToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBilateralToolFactory;
		using Pointer = Image2DBilateralToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBilateralToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DBilateralToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBilateralToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DTVDenoisingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DTVDenoisingToolFactory;
		using Pointer = Image2DTVDenoisingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTVDenoisingToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DTVDenoisingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DTVDenoisingToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DGuidedFilterToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DGuidedFilterToolFactory;
		using Pointer = Image2DGuidedFilterToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGuidedFilterToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DGuidedFilterToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DGuidedFilterToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image2DMedianToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DMedianToolFactory;
		using Pointer = Image2DMedianToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DMedianToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DMedianToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DMedianToolFactory();
	};

	class RIGELIMAGEPROCESSING_API Image3DMedianToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DMedianToolFactory;
		using Pointer = Image3DMedianToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DMedianToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image3DMedianToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image3DMedianToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DAnisotropicDiffusionTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DBilateralTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DGuidedFilterTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DTVDenoisingTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DMedianTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DMedianTool, rg::PipelineTool, 0);
