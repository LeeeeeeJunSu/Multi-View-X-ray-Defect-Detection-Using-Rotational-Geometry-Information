#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelAnalysis/RgImageRandomWalker.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DRandomWalkerTool);
	rgPointerDeclaration(Image2DRandomWalkerToolFactory);

	class RIGELANALYSIS_API Image2DRandomWalkerTool : public PipelineTool
	{
	public:
		using Self = Image2DRandomWalkerTool;
		using Pointer = Image2DRandomWalkerToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRandomWalkerTool);

	public:
		~Image2DRandomWalkerTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setBeta(float beta);
		float getBeta() const;
		void setCgTolerance(float tolerance);
		float getCgTolerance() const;
		void setCgMaxIterations(int count);
		int getCgMaxIterations() const;

		/**
		 * @brief 대화형(runtime)으로 생성한 marker 영상 데이터를 주입한다.
		 *
		 * marker 는 두 경로로 전달할 수 있고 우선순위는 다음과 같다:
		 * 1. marker 입력 터미널의 외부 데이터(연결 또는 setInputTerminalData) — 있으면 항상 우선.
		 * 2. 이 함수로 주입한 marker — 터미널 데이터가 없을 때만 사용.
		 *
		 * 주입 marker 는 runtime 데이터라 직렬화되지 않으며 copy() 로 복제된 Tool 에는
		 * 전파되지 않는다.
		 * @param data 주입할 marker 영상 데이터. nullptr 이면 제거와 같다.
		 */
		void setMarkerImageData(PipelineImage2DDataObjectPtr data);

		/**
		 * @brief 주입된 marker 영상 데이터를 반환한다.
		 * @return 주입 marker 데이터. 없으면 nullptr 이다.
		 */
		PipelineImage2DDataObjectPtr getMarkerImageData() const;

		/**
		 * @brief 주입된 marker 영상 데이터를 제거한다.
		 */
		void clearMarkerImageData();

		RgImage2bPtr getLabelImage() const;
		BlobMap2Ptr getBlobMap() const;
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DRandomWalkerTool);

	protected:
		Image2DRandomWalkerTool();

	private:
		PipelineImage2DDataObjectPtr m_injectedMarkerData;
		RgImage2bPtr m_cachedMarker;
		RgImage2bPtr m_labelImage;
		RgImage2uPtr m_uintLabelImage;
		BlobMap2Ptr m_blobMap;
	};

	class RIGELANALYSIS_API Image2DRandomWalkerToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DRandomWalkerToolFactory;
		using Pointer = Image2DRandomWalkerToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRandomWalkerToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DRandomWalkerToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DRandomWalkerToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DRandomWalkerTool, rg::PipelineTool, 0);
