#pragma once

#include "RgImageProcessingScratchBuffer.h"

#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DGradientMagnitudeTool);
	rgPointerDeclaration(Image3DGradientMagnitudeTool);
	rgPointerDeclaration(Image2DSobelTool);
	rgPointerDeclaration(Image3DSobelTool);
	rgPointerDeclaration(Image2DCannyTool);
	rgPointerDeclaration(Image2DLaplacianOfGaussianTool);
	rgPointerDeclaration(Image3DLaplacianOfGaussianTool);
	rgPointerDeclaration(Image2DDifferenceOfGaussianTool);
	rgPointerDeclaration(Image3DDifferenceOfGaussianTool);

	rgPointerDeclaration(Image2DGradientMagnitudeToolFactory);
	rgPointerDeclaration(Image3DGradientMagnitudeToolFactory);
	rgPointerDeclaration(Image2DSobelToolFactory);
	rgPointerDeclaration(Image3DSobelToolFactory);
	rgPointerDeclaration(Image2DCannyToolFactory);
	rgPointerDeclaration(Image2DLaplacianOfGaussianToolFactory);
	rgPointerDeclaration(Image3DLaplacianOfGaussianToolFactory);
	rgPointerDeclaration(Image2DDifferenceOfGaussianToolFactory);
	rgPointerDeclaration(Image3DDifferenceOfGaussianToolFactory);

	class RIGELIMAGEPROCESSING_API Image2DGradientMagnitudeTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DGradientMagnitudeTool;
		using Pointer = Image2DGradientMagnitudeToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Image2DGradientMagnitudeTool);

	public:
		~Image2DGradientMagnitudeTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(Image2DGradientMagnitudeTool);

	protected:
		Image2DGradientMagnitudeTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DGradientMagnitudeTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DGradientMagnitudeTool;
		using Pointer = Image3DGradientMagnitudeToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Image3DGradientMagnitudeTool);

	public:
		~Image3DGradientMagnitudeTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(Image3DGradientMagnitudeTool);

	protected:
		Image3DGradientMagnitudeTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DSobelTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DSobelTool;
		using Pointer = Image2DSobelToolPtr;
		enum Direction
		{
			DirectionX = 0,
			DirectionY = 1
		};
		rgNewMacro(Self);
		rgClassNameMacro(Image2DSobelTool);

	public:
		~Image2DSobelTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setKernelRadius(int value);
		int getKernelRadius() const;
		void setDirection(Direction value);
		Direction getDirection() const;
		void setDerivativeOrder(int value);
		int getDerivativeOrder() const;
		void setNormalize(bool value);
		bool getNormalize() const;

		rgPipelineToolDefaultSerialization(Image2DSobelTool);

	protected:
		Image2DSobelTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image3DSobelTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DSobelTool;
		using Pointer = Image3DSobelToolPtr;
		enum Direction
		{
			DirectionX = 0,
			DirectionY = 1,
			DirectionZ = 2
		};
		rgNewMacro(Self);
		rgClassNameMacro(Image3DSobelTool);

	public:
		~Image3DSobelTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setKernelRadius(int value);
		int getKernelRadius() const;
		void setDirection(Direction value);
		Direction getDirection() const;
		void setDerivativeOrder(int value);
		int getDerivativeOrder() const;
		void setNormalize(bool value);
		bool getNormalize() const;

		rgPipelineToolDefaultSerialization(Image3DSobelTool);

	protected:
		Image3DSobelTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DCannyTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DCannyTool;
		using Pointer = Image2DCannyToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Image2DCannyTool);

	public:
		~Image2DCannyTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;
		void setHighThreshold(float value);
		float getHighThreshold() const;
		void setLowThreshold(float value);
		float getLowThreshold() const;
		void setSuppressionRadius(int value);
		int getSuppressionRadius() const;

		rgPipelineToolDefaultSerialization(Image2DCannyTool);

	protected:
		Image2DCannyTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 3> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image2DLaplacianOfGaussianTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DLaplacianOfGaussianTool;
		using Pointer = Image2DLaplacianOfGaussianToolPtr;
		enum BlobPolarity
		{
			BrightBlob = 0,
			DarkBlob = 1
		};
		rgNewMacro(Self);
		rgClassNameMacro(Image2DLaplacianOfGaussianTool);

	public:
		~Image2DLaplacianOfGaussianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;
		void setBlobPolarity(BlobPolarity value);
		BlobPolarity getBlobPolarity() const;

		rgPipelineToolDefaultSerialization(Image2DLaplacianOfGaussianTool);

	protected:
		Image2DLaplacianOfGaussianTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 2> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image3DLaplacianOfGaussianTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DLaplacianOfGaussianTool;
		using Pointer = Image3DLaplacianOfGaussianToolPtr;
		enum BlobPolarity
		{
			BrightBlob = 0,
			DarkBlob = 1
		};
		rgNewMacro(Self);
		rgClassNameMacro(Image3DLaplacianOfGaussianTool);

	public:
		~Image3DLaplacianOfGaussianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma(float value);
		float getSigma() const;
		void setBlobPolarity(BlobPolarity value);
		BlobPolarity getBlobPolarity() const;

		rgPipelineToolDefaultSerialization(Image3DLaplacianOfGaussianTool);

	protected:
		Image3DLaplacianOfGaussianTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
		ScratchBufferN<float, 3, 2> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image2DDifferenceOfGaussianTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DDifferenceOfGaussianTool;
		using Pointer = Image2DDifferenceOfGaussianToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Image2DDifferenceOfGaussianTool);

	public:
		~Image2DDifferenceOfGaussianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma1(float value);
		float getSigma1() const;
		void setSigma2(float value);
		float getSigma2() const;

		rgPipelineToolDefaultSerialization(Image2DDifferenceOfGaussianTool);

	protected:
		Image2DDifferenceOfGaussianTool();

	private:
		BufferedImage2Ptr m_cachedOutputImage;
		ScratchBufferN<float, 2, 2> m_scratch;
	};

	class RIGELIMAGEPROCESSING_API Image3DDifferenceOfGaussianTool : public Image3DProcessingToolBase
	{
	public:
		using Self = Image3DDifferenceOfGaussianTool;
		using Pointer = Image3DDifferenceOfGaussianToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Image3DDifferenceOfGaussianTool);

	public:
		~Image3DDifferenceOfGaussianTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setSigma1(float value);
		float getSigma1() const;
		void setSigma2(float value);
		float getSigma2() const;

		rgPipelineToolDefaultSerialization(Image3DDifferenceOfGaussianTool);

	protected:
		Image3DDifferenceOfGaussianTool();

	private:
		BufferedImage3Ptr m_cachedOutputImage;
		ScratchBufferN<float, 3, 2> m_scratch;
	};

// LICENSE_DECL 로 Factory 마다 라이선스 선언을 따로 받는다. 9종이 지금은 모두 요구가
// 없지만, 한 값으로 고정해 두면 나중에 한 종만 게이트가 생겨도 전부 같이 끌려간다.
#define RG_DECLARE_EDGE_FACTORY(ClassName, LICENSE_DECL) \
	class RIGELIMAGEPROCESSING_API ClassName : public PipelineToolFactory \
	{ \
	public: \
		using Self = ClassName; \
		using Pointer = ClassName##Ptr; \
		rgNewMacro(Self); \
		rgClassNameMacro(ClassName); \
	public: \
		~ClassName() override; \
		String getToolTypeId() const override; \
		PipelineToolPtr create() const override; \
		LICENSE_DECL \
	protected: \
		ClassName(); \
	}

	RG_DECLARE_EDGE_FACTORY(Image2DGradientMagnitudeToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image3DGradientMagnitudeToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image2DSobelToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image3DSobelToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image2DCannyToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image2DLaplacianOfGaussianToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image3DLaplacianOfGaussianToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image2DDifferenceOfGaussianToolFactory, rgToolNoFeature());
	RG_DECLARE_EDGE_FACTORY(Image3DDifferenceOfGaussianToolFactory, rgToolNoFeature());

#undef RG_DECLARE_EDGE_FACTORY
}

rgRegisterSerializableClass(rg::Image2DGradientMagnitudeTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DGradientMagnitudeTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DSobelTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DSobelTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DCannyTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DLaplacianOfGaussianTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DLaplacianOfGaussianTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DDifferenceOfGaussianTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DDifferenceOfGaussianTool, rg::PipelineTool, 0);
