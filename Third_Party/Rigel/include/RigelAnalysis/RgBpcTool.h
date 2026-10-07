#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgBpcAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(BpcTool);
	rgPointerDeclaration(BpcToolFactory);

	/**
	 * @brief detector calibration 영상에서 불량 화소를 분석하는 Pipeline Tool이다.
	 * @details reference는 필수 terminal이며 offset과 lagClassification 영상은 선택 terminal이다. 실행 성공 후 typed
	 * `BpcAnalysisResult`를 result terminal에 게시하며 export 경로가 있으면 BadPixelMap도 저장한다.
	 * @ingroup AnalClass
	 */
	class RIGELANALYSIS_API BpcTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = BpcTool;
		using Pointer = BpcToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(BpcTool);

		/** @brief Tool을 해제한다. */ ~BpcTool() override;

		/** @brief 현재 image terminal과 parameter로 BPC 분석을 실행한다. @param stopEvent 취소 event. @return 실행 결과. */ PipelineRunResultPtr run(Win32Event& stopEvent) override;
		/** @return 설정을 복사한 Tool. */ PipelineToolPtr copy() const override;
		/** @param ratio 과응답 판정 비율. */ void setOverRespondingRatio(float ratio);
		/** @return 과응답 판정 비율. */ float getOverRespondingRatio() const;
		/** @param ratio 저응답 판정 비율. */ void setUnderRespondingRatio(float ratio);
		/** @return 저응답 판정 비율. */ float getUnderRespondingRatio() const;
		/** @param ratio dead pixel 판정 비율. */ void setDeadPixelRatio(float ratio);
		/** @return dead pixel 판정 비율. */ float getDeadPixelRatio() const;
		/** @param ratio lagging 판정 비율. */ void setLaggingRatio(float ratio);
		/** @return lagging 판정 비율. */ float getLaggingRatio() const;
		/** @param length bad line으로 분류할 최소 연속 길이. */ void setMinBadLineLength(int length);
		/** @return bad line 최소 길이. */ int getMinBadLineLength() const;

		/** @brief BadPixelMap export 경로를 설정한다. @param fileName `.bpm` 경로. 빈 값이면 export하지 않는다. */
		void setBadPixelMapExportFile(const String& fileName);
		/** @return BadPixelMap export 경로 또는 빈 문자열. */
		const String& getBadPixelMapExportFile() const;

		/**
		 * @brief 마지막 실행의 Bad Pixel 분석 결과를 반환한다.
		 * @return Bad Pixel 분석 결과. 분석 전 또는 분석 자체가 실패했으면 null이다. 분석 후 export만
		 * 실패한 경우에는 typed 결과가 유지된다.
		 */
		BpcAnalysisResultPtr getBpcResult() const;

		rgPipelineToolDefaultSerialization(BpcTool);

	protected:
		/** @brief 기본 parameter와 terminal 계약으로 Tool을 생성한다. */ BpcTool();
	};

	/** @brief `rigel.pipeline.image2dBpc` Tool을 생성하는 factory이다. @ingroup AnalClass */
	class RIGELANALYSIS_API BpcToolFactory : public PipelineToolFactory
	{
	public:
		using Self = BpcToolFactory;
		using Pointer = BpcToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(BpcToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		/** @brief factory를 해제한다. */ ~BpcToolFactory() override;
		/** @return 안정된 BPC ToolTypeId. */ String getToolTypeId() const override;
		/** @return 새 BpcTool. */ PipelineToolPtr create() const override;

	protected:
		/** @brief factory를 생성한다. */ BpcToolFactory();
	};
}

rgRegisterSerializableClass(rg::BpcTool, rg::PipelineTool, 0);
