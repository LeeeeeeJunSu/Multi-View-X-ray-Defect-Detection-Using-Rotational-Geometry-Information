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

		///-------------------------------------------------------------------------------------------------
		/// @brief	실행할 때마다 입력 영상에서 상관 잡음 프로파일을 추정해 쓸지 여부.
		///
		///			거짓(기본값)이면 @c sigma 만 쓰는 종전 동작이다. 참이면 실행 시
		///			rgEstimateBM3DNoiseProfile() 로 프로파일을 추정해 적용한다.
		///			추정에는 영상 안에 평탄한 영역(64x64 블록 8개 이상)이 필요하며, 서지 않으면
		///			@c sigma 로 되돌리고 실행 결과 메시지에 경고를 남긴다.
		void setAutoNoiseProfile(bool value);
		bool getAutoNoiseProfile() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	추정한 프로파일의 세기 배율(0.25 ~ 4). @c autoNoiseProfile 이 참일 때만 쓰인다.
		///
		///			1 보다 크면 더 세게 지운다. 추정이 과소/과대일 때 여기 한 곳에서 조절한다.
		void setNoiseScale(float value);
		float getNoiseScale() const;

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
