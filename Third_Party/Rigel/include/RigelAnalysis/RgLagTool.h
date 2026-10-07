#pragma once

#include "RigelPipeline/RgPipelineApi.h"
#include "RigelAnalysis/RigelAnalysis.h"
#include "RigelCore/RgImageRegion.hpp"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace rg
{
	namespace laginternal
	{
		class LagAnalyzer;
		struct LagResultBuilder;
	}

	/** @brief Lag 측정 경로 선택 정책이다. @ingroup AnalEnum */
	enum class LagPolicy : int
	{
		/** @brief 전환 프레임 기반 측정만 허용한다. */ StrictAstmTransition = 0,
		/** @brief 전환 프레임을 우선하고 불가능하면 시간 기반 측정을 사용한다. */ PreferAstmWithTimedFallback = 1,
		/** @brief 조사 종료 뒤 첫 완전한 Off 프레임으로 측정한다. */ TimedPostExposure = 2
	};

	/** @brief 실제로 선택된 Lag 측정 방법이다. @ingroup AnalEnum */
	enum class LagMethod : int
	{
		/** @brief 전환 패턴에서 선택한 ROI와 다음 프레임을 사용했다. */ Transition = 0,
		/** @brief 지정 ROI와 조사 종료 뒤 첫 Off 프레임을 사용했다. */ Timed = 1,
		/** @brief 입력은 처리했지만 측정 가능한 경로가 없었다. */ Unavailable = 2
	};

	/** @brief X-ray OFF 시각을 0으로 한 shutdown 프레임의 signed 적분 구간이다. @ingroup AnalClass */
	struct LagFrameTiming final
	{
		/** @brief X-ray OFF 기준 signed 적분 시작 시각(ms)이다. */ double integrationStartMsFromXrayOff = 0.0;
		/** @brief X-ray OFF 기준 signed 적분 종료 시각(ms)이다. */ double integrationEndMsFromXrayOff = 0.0;
	};

	/**
	 * @brief Lag shutdown sequence의 계산 전용 적분 시간 정보이다.
	 * @details shutdown 항목 순서는 shutdownSequence provider의 item ordinal과 일치해야 한다.
	 * 검출기 및 X-ray 촬영 조건은 이 값에 포함하지 않는다.
	 * @ingroup AnalClass
	 */
	struct LagSequenceTiming final
	{
		/** @brief shutdownSequence provider 항목과 같은 순서의 적분 정보이다. */ std::vector<LagFrameTiming> shutdown;
	};

	/** @brief 조사 종료 후 한 시점의 Lag 곡선 표본이다. @ingroup AnalClass */
	struct LagCurvePoint final
	{
		/** @brief X-ray 조사 종료부터 완전 비노출 프레임 적분 중간까지의 시간(ms)이다. */ double elapsedMs = 0.0;
		/** @brief 해당 프레임의 offset 보정 Lag 비율(%)이다. */ double lagPercent = 0.0;
	};

	rgPointerDeclaration(LagAnalysisResult);
	rgPointerDeclaration(LagTool);
	rgPointerDeclaration(LagToolFactory);

	/**
	 * @brief Lag Tool 실행 결과를 읽기 전용으로 제공한다.
	 * @details hasMeasurement()가 false이면 ROI, 측정 프레임과 수치 getter는 std::logic_error를
	 * 던진다. hasTransition()이 false이면 전환 프레임 수치 getter가 std::logic_error를 던진다.
	 * @ingroup AnalClass
	 */
	class RIGELANALYSIS_API LagAnalysisResult final : public Object
	{
	public:
		/** @brief 현재 클래스 타입이다. */ using Self = LagAnalysisResult;
		/** @brief 공유 포인터 타입이다. */ using Pointer = LagAnalysisResultPtr;
		/** @brief 새 결과 객체를 생성한다. */ rgNewMacro(Self);
		/** @brief 런타임 클래스 이름을 제공한다. */ rgClassNameMacro(LagAnalysisResult);
		/** @brief 결과 객체를 해제한다. */ ~LagAnalysisResult() override;

		/** @return 실행에 적용한 측정 정책. */ LagPolicy getPolicy() const noexcept;
		/** @return 선택된 측정 방법. */ LagMethod getMethod() const noexcept;
		/** @return 측정 불가 사유 코드. 측정 가능하면 빈 문자열. */ const std::string& getReason() const noexcept;
		/** @return 우선 전환 경로가 실패한 사유 코드. 해당하지 않으면 빈 문자열. */ const std::string& getStandardAttemptReason() const noexcept;
		/** @return Lag 수치를 읽을 수 있으면 true. */ bool hasMeasurement() const noexcept;
		/** @return 전환 프레임 수치를 읽을 수 있으면 true. */ bool hasTransition() const noexcept;
		/** @return 측정 ROI. @throws std::logic_error 측정할 수 없을 때. */ const RgImageRegion2u& getRoi() const;
		/** @return 측정에 사용한 shutdownSequence ordinal. @throws std::logic_error 측정할 수 없을 때. */ std::uint32_t getPostOrdinal() const;
		/** @return 전환 프레임 ordinal. @throws std::logic_error 전환 방법이 아닐 때. */ std::uint32_t getTransitionOrdinal() const;
		/** @return ROI의 offset 평균. @throws std::logic_error 측정할 수 없을 때. */ double getOffsetMean() const;
		/** @return ROI의 reference 평균. @throws std::logic_error 측정할 수 없을 때. */ double getReferenceMean() const;
		/** @return ROI의 측정 프레임 평균. @throws std::logic_error 측정할 수 없을 때. */ double getPostMean() const;
		/** @return offset 보정 Lag 비율(%). @throws std::logic_error 측정할 수 없을 때. */ double getLagPercent() const;
		/** @return X-ray OFF부터 측정 프레임 적분 중간까지의 시간(ms). @throws std::logic_error 측정할 수 없을 때. */ double getMeasurementTimeMs() const;
		/** @return 전환 프레임 ROI 평균. @throws std::logic_error 전환 방법이 아닐 때. */ double getTransitionMean() const;
		/** @return 전환 프레임과 reference의 평균 비율. @throws std::logic_error 전환 방법이 아닐 때. */ double getTransitionRatio() const;
		/** @return 전환 비율과 목표 0.85의 절대 차이. @throws std::logic_error 전환 방법이 아닐 때. */ double getTransitionResidual() const;
		/** @return 완전 비노출 shutdown 프레임만 포함한 midpoint 시간-Lag 곡선. @throws std::logic_error 측정할 수 없을 때. */ const std::vector<LagCurvePoint>& getCurve() const;

	private:
		/** @brief 결과 저장 구현이다. */ struct Impl;
		/** @brief ABI와 결과 저장을 분리하는 구현 객체이다. */ std::unique_ptr<Impl> impl_;
		/** @brief 분석기만 생성할 수 있는 빈 결과를 만든다. */ LagAnalysisResult();
		/** @brief 내부 분석기가 결과를 채우도록 허용한다. */ friend class laginternal::LagAnalyzer;
		/** @brief 내부 결과 작성기가 결과를 채우도록 허용한다. */ friend struct laginternal::LagResultBuilder;
	};

	/**
	 * @brief 완전한 X-ray 종료 영상 sequence에서 검출기 Lag를 측정하는 Pipeline Tool이다.
	 * @details offset에는 uint16 Image2D 한 장, referenceFrames에는 한 장 이상의 uint16
	 * Image2DProvider, shutdownSequence에는 두 장 이상의 uint16 Image2DProvider를 연결한다.
	 * setSequenceTiming()의 shutdown ordinal은 shutdownSequence item ordinal과 일치해야 한다.
	 * 실행 성공 뒤 getLagResult()로 측정 방법, Lag 비율과 측정 시간을 읽는다.
	 * @code{.cpp}
	 * #include "RigelAnalysis/RgAnalysisToolRegistry.h"
	 * #include "RigelAnalysis/RgLagTool.h"
	 * #include "RigelPipeline/RgPipelineImageDataObject.h"
	 * #include "RigelPipeline/RgPipelineImageProvider.h"
	 * #include "RigelPipeline/RgPipelineImageProviderDataObject.h"
	 * #include "RigelPipeline/RgPipelineToolRegistry.h"
	 *
	 * auto registry = rg::PipelineToolRegistry::New();
	 * rg::RegisterBuiltInAnalysisTools(registry);
	 * auto tool = std::dynamic_pointer_cast<rg::LagTool>(
	 *     registry->getFactory("rigel.pipeline.image2dLag")->create());
	 *
	 * rg::PipelineImage2DDataObjectPtr offset;
	 * std::vector<rg::PipelineImage2DDataObjectPtr> referenceFrames;
	 * std::vector<rg::PipelineImage2DDataObjectPtr> shutdownFrames;
	 * // offset과 각 벡터는 획득 시스템이 만든 uint16 Image2D data object로 채운다.
	 * tool->setInputTerminalData("offset", offset);
	 * tool->setInputTerminalData("referenceFrames",
	 *     rg::PipelineImage2DProviderDataObject::New(
	 *         rg::PipelineImage2DProvider::NewMemory(referenceFrames)));
	 * tool->setInputTerminalData("shutdownSequence",
	 *     rg::PipelineImage2DProviderDataObject::New(
	 *         rg::PipelineImage2DProvider::NewMemory(shutdownFrames)));
	 *
	 * rg::LagSequenceTiming timing;
	 * rg::LagFrameTiming transition;
	 * transition.integrationStartMsFromXrayOff = -5.0;
	 * transition.integrationEndMsFromXrayOff = 5.0;
	 * rg::LagFrameTiming firstFullOff;
	 * firstFullOff.integrationStartMsFromXrayOff = 5.0;
	 * firstFullOff.integrationEndMsFromXrayOff = 15.0;
	 * timing.shutdown = { transition, firstFullOff };
	 * tool->setSequenceTiming(timing);
	 * tool->setPolicy(rg::LagPolicy::TimedPostExposure);
	 * tool->setFallbackRoi(rgImageRegion2u(0, 0, 50, 10));
	 *
	 * rg::Win32Event stopEvent;
	 * auto run = tool->run(stopEvent);
	 * auto result = tool->getLagResult();
	 * if (run && result && run->getStatus() == rg::PipelineRunStatus::Succeeded &&
	 *     result->hasMeasurement()) {
	 *     const double lagPercent = result->getLagPercent();
	 *     const double elapsedMs = result->getMeasurementTimeMs();
	 * }
	 * @endcode
	 * @ingroup AnalClass
	 */
	class RIGELANALYSIS_API LagTool final : public PipelineTool
	{
	public:
		/** @brief 현재 클래스 타입이다. */ using Self = LagTool;
		/** @brief 공유 포인터 타입이다. */ using Pointer = LagToolPtr;
		/** @brief 기본 정책과 terminal 계약으로 Tool을 생성한다. */ rgNewMacro(Self);
		/** @brief 런타임 클래스 이름을 제공한다. */ rgClassNameMacro(LagTool);
		/** @brief Tool을 해제한다. */ ~LagTool() override;
		/** @brief 현재 영상과 sequence timing으로 Lag 분석을 실행한다. @param stopEvent 취소 event. @return 실행 상태와 result 출력. */ PipelineRunResultPtr run(Win32Event& stopEvent) override;
		/** @return 현재 parameter와 terminal 상태를 복사한 새 Tool. */ PipelineToolPtr copy() const override;
		/** @brief shutdown 적분 시간을 값으로 복사해 필수 입력에 설정한다. @param timing X-ray OFF 기준 적분 구간. */ void setSequenceTiming(const LagSequenceTiming& timing);
		/** @brief 설정된 shutdown 적분 시간을 복사한다. @param timing 결과를 받을 객체. @return timing이 설정되어 있으면 true. */ bool getSequenceTiming(LagSequenceTiming& timing) const;
		/** @brief 설정된 sequence timing 입력을 제거한다. */ void clearSequenceTiming();
		/** @brief 측정 경로 선택 정책을 설정한다. @param policy 적용할 정책. */ void setPolicy(LagPolicy policy);
		/** @return 현재 측정 경로 선택 정책. @throws std::invalid_argument 저장된 값이 공개 정책 범위 밖일 때. */ LagPolicy getPolicy() const;
		/** @brief 시간 기반 측정 ROI를 설정하고 활성화한다. @param roi 영상 안의 정수 ROI. */ void setFallbackRoi(const RgImageRegion2u& roi);
		/** @brief 활성화된 시간 기반 ROI를 복사하며 비활성 상태이면 빈 ROI를 반환한다. @param roi 결과를 받을 객체. @return ROI가 활성화되어 있으면 true. */ bool getFallbackRoi(RgImageRegion2u& roi) const;
		/** @brief 시간 기반 ROI를 비활성화하고 좌표를 0으로 정규화한다. */ void clearFallbackRoi();
		/** @return 마지막 성공 실행의 typed Lag 결과. 실행 전, 실패 또는 취소 뒤에는 null. */ LagAnalysisResultPtr getLagResult() const;

		/** @brief Pipeline Tool의 직렬화 계약을 제공한다. */ rgPipelineToolDefaultSerialization(LagTool);

	protected:
		/** @brief 기본 parameter와 네 입력 terminal을 구성한다. */ LagTool();
	};

	/** @brief registry에서 `rigel.pipeline.image2dLag` Tool을 생성하는 factory이다. @ingroup AnalClass */
	class RIGELANALYSIS_API LagToolFactory final : public PipelineToolFactory
	{
	public:
		/** @brief 현재 클래스 타입이다. */ using Self = LagToolFactory;
		/** @brief 공유 포인터 타입이다. */ using Pointer = LagToolFactoryPtr;
		/** @brief factory를 생성한다. */ rgNewMacro(Self);
		/** @brief 런타임 클래스 이름을 제공한다. */ rgClassNameMacro(LagToolFactory);
		/** @brief 필요한 제품 feature 집합을 반환한다. */ rgToolRequiresFeatures();
		/** @brief factory를 해제한다. */ ~LagToolFactory() override;
		/** @return 안정된 Lag Tool type ID. */ String getToolTypeId() const override;
		/** @return 새 LagTool. */ PipelineToolPtr create() const override;

	protected:
		/** @brief factory를 생성한다. */ LagToolFactory();
	};
}
