#pragma once

/** @file RgQaRuleEvaluator.h @brief QA Rule evaluator 확장 인터페이스와 immutable registry를 정의한다. @ingroup Qa */

#include "RgQaRuleDefinition.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace rg
{
	/** @brief evaluator input slot의 값 요구 수준이다. @details typed 보존, 숫자형 보존, exact Float64 변환을 단계별로 선언해 서비스가 callback 전에 강제한다. @ingroup QaEnum */
	enum class QaRuleValueRequirement : std::uint32_t
	{
		ValidTyped, ///< Bool/Text를 포함한 원래 Valid typed 값을 요구한다.
		Numeric,    ///< 정밀도 변환 없이 원래 numeric typed 값을 요구한다.
		SafeFloat64 ///< 정밀 손실 없이 Float64로 변환 가능한 numeric 값을 요구한다.
	};

	/** @brief evaluator가 선언하는 입력과 history 요구이다. @details slot 이름은 Rule binding과 일대일 대응하며 같은 요구가 current와 complete history row에 적용된다. @ingroup QaClass */
	struct QaRuleInputRequirement final
	{
		std::string slot; ///< Rule binding과 대응할 고유 slot이다.
		QaRuleValueRequirement valueRequirement = QaRuleValueRequirement::ValidTyped; ///< 요구 값 수준이다.
	};

	/** @brief evaluator 실행 전 서비스가 검증할 전체 요구이다. @details Baseline 필요 여부와 half-open lookback, complete history 최소·최대 행 수를 callback 밖에서 고정 검증한다. @ingroup QaClass */
	struct QaRuleRequirements final
	{
		std::vector<QaRuleInputRequirement> inputs; ///< 고유 named current/history 열이다.
		bool requiresBaseline = false;             ///< 승인 Baseline 항목 필요 여부이다.
		std::int64_t historyLookbackMs = 0;        ///< 0 또는 양수 half-open lookback 기간이다.
		std::size_t minimumHistoryRows = 0;        ///< 필요한 complete history row 최솟값이다.
		std::size_t maximumHistoryRows = 0;        ///< 0이면 무제한, 아니면 최신 row 제한이다.
	};

	/** @brief 서비스가 소유하는 한 typed input 값과 source provenance이다. @details 원래 QaMetricValue와 Run·attempt 근거를 보존하며 exact 변환 가능한 경우에만 SafeFloat64 view를 제공한다. @ingroup QaClass */
	class RIGELQA_API QaRuleInputValue final
	{
	  public:
		/** @return named slot. */ const std::string& slot() const noexcept;
		/** @return 원래 typed metric 값. */ const QaMetricValue& value() const noexcept;
		/** @return SafeFloat64 view가 있으면 true. */ bool hasSafeFloat64Value() const noexcept;
		/** @return 안전한 Float64 값. @throws std::logic_error 없으면 발생한다. */ double safeFloat64Value() const;
		/** @return 원본 Run UUID. */ const std::string& runId() const noexcept;
		/** @return 원본 Run digest. */ const std::string& runDigest() const noexcept;
		/** @return 원본 attempt UUID. */ const std::string& attemptId() const noexcept;
		/** @return 원본 Run 시작 시각. */ std::int64_t runStartedAtUtcMs() const noexcept;

	  private:
		friend class QaRuleEvaluationService;
		friend class QaRuleEvaluationServiceAccess;
		friend class QaRuleEvaluationResultCodec;
		QaRuleInputValue(std::string slot, QaMetricValue value, bool hasSafe, double safe,
			std::string runId, std::string digest, std::string attemptId, std::int64_t started);
		std::string slot_, runId_, runDigest_, attemptId_;
		QaMetricValue value_;
		bool hasSafe_;
		double safe_;
		std::int64_t started_;
	};

	/** @brief 같은 Run에서 모든 slot이 완성된 chronological history 행이다. @details 서로 다른 Run을 시간 근접성으로 합치지 않으며 서비스가 `(startedAt, runId)` 순서로 전달한다. @ingroup QaClass */
	class RIGELQA_API QaRuleHistoryRow final
	{
	  public:
		/** @return 원본 Run UUID. */ const std::string& runId() const noexcept;
		/** @return 원본 Run 시작 시각. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return slot 순서의 원래 typed 값들. */ const std::vector<QaRuleInputValue>& values() const noexcept;
	  private:
		friend class QaRuleEvaluationService;
		friend class QaRuleEvaluationServiceAccess;
		friend class QaRuleEvaluationResultCodec;
		QaRuleHistoryRow(std::string runId, std::int64_t started, std::vector<QaRuleInputValue> values);
		std::string runId_;
		std::int64_t started_;
		std::vector<QaRuleInputValue> values_;
	};

	/** @brief evaluator에 전달되는 완전 소유 read-only context이다. @details Rule snapshot, current, complete history와 선택 Baseline item을 callback 수명 동안 독립 소유한다. evaluator는 이를 수정하거나 provenance를 작성하지 않는다. @ingroup QaClass */
	class RIGELQA_API QaRuleEvaluationContext final
	{
	  public:
		/** @return 평가 Rule snapshot. */ const QaRuleDefinition& rule() const noexcept;
		/** @return slot 순서의 현재 Run 입력. */ const std::vector<QaRuleInputValue>& currentValues() const noexcept;
		/** @return chronological complete history 행. */ const std::vector<QaRuleHistoryRow>& historyRows() const noexcept;
		/** @return Baseline 항목이 있으면 true. */ bool hasBaselineItem() const noexcept;
		/** @return 승인 Baseline 항목. @throws std::logic_error 없으면 발생한다. */ const QaBaselineItem& baselineItem() const;
		/** @return Baseline 승인 시각이며 없으면 0. */ std::int64_t baselineApprovedAtUtcMs() const noexcept;
	  private:
		friend class QaRuleEvaluationService;
		QaRuleEvaluationContext(QaRuleDefinition rule, std::vector<QaRuleInputValue> current,
			std::vector<QaRuleHistoryRow> history, const QaBaselineItem* item, std::int64_t approvedAt);
		QaRuleDefinition rule_;
		std::vector<QaRuleInputValue> current_;
		std::vector<QaRuleHistoryRow> history_;
		std::unique_ptr<QaBaselineItem> baselineItem_;
		std::int64_t baselineApprovedAt_;
	};

	/** @brief Rule별 독립 평가 상태이다. @details 자료 부족은 NotEvaluated, 설정·확장 계약 위반은 Error로 구분하며 여러 Rule을 종합 상태로 합치지 않는다. @ingroup QaEnum */
	enum class QaRuleEvaluationStatus : std::uint32_t
	{
		Pass,         ///< 모든 적용 경계 안이다.
		Warning,      ///< Warning 경계에 도달했다.
		Fail,         ///< Fail 경계에 도달했다.
		NotEvaluated, ///< 유효 설정이지만 자료가 부족하거나 비교할 수 없다.
		Error         ///< 설정, evaluator 또는 반환 계약 오류이다.
	};

	/** @brief plugin이 반환하는 제한된 algorithm evidence 값이다. @details 서비스가 고유 stable key와 유한 숫자를 검증한 뒤 trusted 결과에 복사한다. @ingroup QaClass */
	struct QaRuleEvidenceValue final
	{
		std::string key; ///< 고유 stable evidence key이다.
		double value = 0.0; ///< 유한한 evidence 숫자이다.
	};

	/** @brief evaluator가 계산하는 provenance 비신뢰 decision이다. @details callback은 판정과 algorithm evidence만 반환하며 서비스가 source, Rule, Baseline provenance를 별도로 봉인한다. @ingroup QaClass */
	struct QaRuleDecision final
	{
		QaRuleEvaluationStatus status = QaRuleEvaluationStatus::Error; ///< evaluator 판정이다.
		std::string reasonCode; ///< stable algorithm reason이다.
		std::uint32_t evidenceVersion = 0; ///< 1 이상의 algorithm evidence schema 버전이다.
		std::vector<QaRuleEvidenceValue> evidence; ///< 고유 key의 유한 evidence 값이다.
	};

	/** @brief 외부 확장이 구현할 const 재진입 가능 evaluator 인터페이스이다. @details 구현은 identity와 요구를 안정적으로 반환하고 const evaluate에서 공유 mutable 상태 없이 decision만 계산해야 한다. 예외와 실패는 서비스가 Rule 단위 Error로 격리한다. @ingroup QaClass */
	class RIGELQA_API IQaRuleEvaluator
	{
	  public:
		/** @brief evaluator resource를 정리한다. */ virtual ~IQaRuleEvaluator() = default;
		/** @return 비어 있지 않은 stable evaluator identity. */ virtual std::string evaluatorId() const = 0;
		/** @return 1 이상의 구현 계약 버전. */ virtual std::uint32_t implementationVersion() const noexcept = 0;
		/** @param rule 구조적으로 유효한 Rule. @return 설정을 수락하면 성공 true, 거부하면 성공 false, 검증 자체가 실패하면 진단. false일 때 requirements와 evaluate는 호출하지 않는다. */
		virtual QaCreateResult<bool> validateConfiguration(const QaRuleDefinition& rule) const = 0;
		/** @param rule 검증할 Rule. @return 서비스가 강제할 input/history 요구. */
		virtual QaCreateResult<QaRuleRequirements> inputRequirements(const QaRuleDefinition& rule) const = 0;
		/** @param context 서비스가 검증·소유하는 입력. @return algorithm decision 또는 evaluator 진단. */
		virtual QaCreateResult<QaRuleDecision> evaluate(const QaRuleEvaluationContext& context) const = 0;
	};

	/** @brief shared evaluator를 고정 등록한 immutable registry이다. @details create 시 identity/version을 복사하고 null·빈 identity·중복을 거부한다. 생성 뒤 등록 표는 바뀌지 않아 평가 중 lookup이 결정적이다. @ingroup QaClass */
	class RIGELQA_API QaRuleEvaluatorRegistry final
	{
	  public:
		/** @param evaluators null과 중복 identity/version이 없는 evaluator 목록. @return immutable registry. */
		static QaCreateResult<QaRuleEvaluatorRegistry> create(std::vector<std::shared_ptr<const IQaRuleEvaluator>> evaluators);
		/** @return 정확 identity/version evaluator 또는 nullptr. */
		std::shared_ptr<const IQaRuleEvaluator> find(const std::string& id, std::uint32_t version) const noexcept;
	  private:
		QaRuleEvaluatorRegistry(std::vector<std::shared_ptr<const IQaRuleEvaluator>> evaluators,
			std::vector<std::string> ids, std::vector<std::uint32_t> versions);
		std::vector<std::shared_ptr<const IQaRuleEvaluator>> evaluators_;
		std::vector<std::string> ids_;
		std::vector<std::uint32_t> versions_;
	};

	/** @return AbsoluteLimit, BaselinePercentDelta, BaselineAbsoluteDelta v1을 등록한 registry 또는 진단. @ingroup QaFunction */
	RIGELQA_API QaCreateResult<QaRuleEvaluatorRegistry> createQaBuiltInRuleEvaluatorRegistry();
}
