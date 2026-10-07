#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgFFCAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(FfcTool);
	rgPointerDeclaration(FfcToolFactory);

	/**
	 * @brief 명시적 Flat 영상 terminal로 FFC 품질을 분석하는 Pipeline Tool이다.
	 * @details reference는 필수이고 low/high는 선택 입력이다. 별도 linearityImages sequence의 각
	 * metadata가 보유한 양의 오름차순 노출 좌표(%)만 선형성 분석에 사용한다.
	 * @ingroup AnalClass
	 */
	class RIGELANALYSIS_API FfcTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = FfcTool;
		using Pointer = FfcToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FfcTool);

		/** @brief Tool을 해제한다. */
		~FfcTool() override;

		/** @param stopEvent 실행 취소 event. @return 성공 시 typed FFC result 출력을 가진 실행 결과. */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		/** @return 파라미터와 ROI를 복사한 새 Tool. */
		PipelineToolPtr copy() const override;
		/** @param region 영상 좌표계의 분석 ROI. */
		void setAnalysisRegion(const RgBox2f& region);
		/** @param region 현재 분석 ROI를 받는다. @return ROI가 있으면 true. */
		bool getAnalysisRegion(RgBox2f& region) const;

		/**
		 * @brief 마지막 실행의 FFC 분석 결과를 반환한다.
		 * @return FFC 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		FfcAnalysisResultPtr getFfcResult() const;

		rgPipelineToolDefaultSerialization(FfcTool);

	protected:
		/** @brief 명시적 Flat 입력과 result 출력을 구성한다. */
		FfcTool();
	};

	/** @brief registry에서 FfcTool을 생성하는 factory이다. @ingroup AnalClass */
	class RIGELANALYSIS_API FfcToolFactory : public PipelineToolFactory
	{
	public:
		using Self = FfcToolFactory;
		using Pointer = FfcToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(FfcToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		/** @brief factory를 해제한다. */
		~FfcToolFactory() override;
		/** @return `rigel.pipeline.image2dFfc` stable Tool type ID. */
		String getToolTypeId() const override;
		/** @return 새 FfcTool. */
		PipelineToolPtr create() const override;

	protected:
		/** @brief factory를 초기화한다. */
		FfcToolFactory();
	};
}

rgRegisterSerializableClass(rg::FfcTool, rg::PipelineTool, 0);
