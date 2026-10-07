#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgDSnrnAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(Image2DDSnrnTool);
	rgPointerDeclaration(Image2DDSnrnToolFactory);

	/**
	 * @brief 두 장의 2D 영상에서 dSNRn 을 계산하는 Tool 이다.
	 *
	 * 입력 terminal 은 `firstImage`(측정), `secondImage`(반복), `srb`(선택 파라미터 override),
	 * `offsetImage`(선택) 이다. `offsetImage` 를 연결하면 그 ROI 평균을 offset 평균으로 빼서
	 * dSNRn 을 계산하고(E2597 정의), 연결하지 않으면 offset 평균을 0 으로 둔다. offset 영상은
	 * 측정 영상과 같은 픽셀 형식이어야 한다.
	 */
	class RIGELANALYSIS_API Image2DDSnrnTool : public ImagePair2DAnalysisToolBase
	{
	public:
		using Self = Image2DDSnrnTool;
		using Pointer = Image2DDSnrnToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDSnrnTool);

	public:
		~Image2DDSnrnTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;
		void setSrb(float srb);
		float getSrb() const;

		/**
		 * @brief 마지막 실행의 dSNR 분석 결과를 반환한다.
		 * @return dSNR 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		DSnrnAnalysisResultPtr getDSnrnResult() const;

		rgPipelineToolDefaultSerialization(Image2DDSnrnTool);

	protected:
		Image2DDSnrnTool();
	};

	class RIGELANALYSIS_API Image2DDSnrnToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DDSnrnToolFactory;
		using Pointer = Image2DDSnrnToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDSnrnToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DDSnrnToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DDSnrnToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DDSnrnTool, rg::PipelineTool, 0);
