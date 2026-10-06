#pragma once

#include "RigelImageProcessing/RgImageFFT2D.h"
#include "RigelPipeline/RgPipelineImageProcessingToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DFFTFilterTool);
	rgPointerDeclaration(Image2DFFTFilterToolFactory);

	/// @ingroup Pipeline
	/// @brief FFT 주파수 영역 필터 종류.
	enum class Image2DFFTFilterType
	{
		ButterworthLowpass = 0,
		ButterworthHighpass = 1,
		GaussianLowpass = 2,
		GaussianHighpass = 3
	};

	/// @ingroup Pipeline
	/// @brief 2D 영상을 FFT 로 변환해 주파수 영역에서 저역/고역 필터를 적용하고 다시 공간 영역으로 되돌린다.
	///        입력 영상의 화소 형식(uchar/short/ushort/float)을 그대로 유지한다.
	class RIGELIMAGEPROCESSING_API Image2DFFTFilterTool : public Image2DProcessingToolBase
	{
	public:
		using Self = Image2DFFTFilterTool;
		using Pointer = Image2DFFTFilterToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFFTFilterTool);

	public:
		~Image2DFFTFilterTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setFilterType(Image2DFFTFilterType type);
		Image2DFFTFilterType getFilterType() const;
		void setCutoff(float cutoff);
		float getCutoff() const;
		void setOrder(int order);
		int getOrder() const;

		rgPipelineToolDefaultSerialization(Image2DFFTFilterTool);

	protected:
		Image2DFFTFilterTool();

	private:
		void resetFrequencyCaches();

	private:
		Image2DFFTFilterType m_cachedFilterType;
		float m_cachedCutoff;
		int m_cachedOrder;
		RgSize2u m_cachedSize;
		RgMemType m_cachedMemType;
		int m_cachedDeviceID;
		RgImage2fPtr m_cachedFilterImage;
		RgImage2cPtr m_cachedFreqImage;
		FFTPlanPtr m_cachedPlan;
		BufferedImage2Ptr m_cachedOutputImage;
	};

	class RIGELIMAGEPROCESSING_API Image2DFFTFilterToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFFTFilterToolFactory;
		using Pointer = Image2DFFTFilterToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFFTFilterToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DFFTFilterToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DFFTFilterToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DFFTFilterTool, rg::PipelineTool, 0);
