#pragma once

/** @file RgQaRuleEvaluationService.h @brief finalized Run을 Rule별로 독립 평가하고 trusted envelope를 만든다. @ingroup Qa */

#include "RgQaRuleEvaluator.h"

namespace rg
{
	/** @brief history 준비 과정의 포함·제외·truncation 감사 항목이다. @details 제공된 후보를 complete row로 만들기 전의 필터와 최신 maxRows 절단 이유를 Run별로 보존한다. @ingroup QaClass */
	struct QaRuleHistoryAudit final
	{
		std::string runId;      ///< history 후보 Run UUID이다.
		std::string reasonCode; ///< 포함, 제외 또는 truncation 안정 사유이다.
	};

	/** @brief 서비스가 봉인한 Rule별 trusted 결과 envelope이다. @details Rule snapshot과 digest, 실제 current/history typed samples, evaluator evidence와 Baseline 승인 근거를 깊게 소유한다. 원본 객체나 Registry가 파괴된 뒤에도 codec roundtrip으로 판정 근거를 읽을 수 있다. @ingroup QaClass */
	class RIGELQA_API QaRuleEvaluationResult final
	{
	  public:
		/** @return settings, full-key bindings와 policy를 포함해 깊게 보존한 Rule snapshot. */
		const QaRuleDefinition& rule() const noexcept;
		/** @return logical Rule UUID. */ const std::string& ruleId() const noexcept;
		/** @return Rule revision. */ std::uint32_t ruleRevision() const noexcept;
		/** @return Rule canonical digest. */ const std::string& ruleDigest() const noexcept;
		/** @return evaluator identity. */ const std::string& evaluatorId() const noexcept;
		/** @return evaluator version. */ std::uint32_t evaluatorVersion() const noexcept;
		/** @return 독립 평가 상태. */ QaRuleEvaluationStatus status() const noexcept;
		/** @return 안정 판정/오류 사유. */ const std::string& reasonCode() const noexcept;
		/** @return algorithm evidence version. */ std::uint32_t evidenceVersion() const noexcept;
		/** @return 검증된 유한 algorithm evidence. */ const std::vector<QaRuleEvidenceValue>& evidence() const noexcept;
		/** @return 현재 Run UUID. */ const std::string& currentRunId() const noexcept;
		/** @return 현재 Run canonical digest. */ const std::string& currentRunDigest() const noexcept;
		/** @return 실제 사용한 현재 typed input. */ const std::vector<QaRuleInputValue>& currentValues() const noexcept;
		/** @return 실제 사용한 history complete rows. */ const std::vector<QaRuleHistoryRow>& historyRows() const noexcept;
		/** @return history 포함·제외·truncation 감사. */ const std::vector<QaRuleHistoryAudit>& historyAudit() const noexcept;
		/** @return Baseline provenance가 있으면 true. */ bool hasBaseline() const noexcept;
		/** @return bound Baseline UUID 또는 빈 문자열. */ const std::string& baselineId() const noexcept;
		/** @return bound Baseline digest 또는 빈 문자열. */ const std::string& baselineDigest() const noexcept;
		/** @return bound item ID 또는 빈 문자열. */ const std::string& baselineItemId() const noexcept;
		/** @return Baseline 승인 시각 또는 0. */ std::int64_t baselineApprovedAtUtcMs() const noexcept;

	  private:
		friend class QaRuleEvaluationService;
		friend class QaRuleEvaluationResultCodec;
		friend class QaRuleEvaluationServiceAccess;
		struct Data;
		explicit QaRuleEvaluationResult(std::shared_ptr<const Data> data);
		std::shared_ptr<const Data> data_;
	};

	/** @brief trusted Rule 결과 canonical JSON codec이다. @details 서비스가 만든 provenance와 Rule snapshot 관계, enum, typed 값과 유한 evidence를 재검증하고 semantic SHA-256을 확인한다. @ingroup QaClass */
	class RIGELQA_API QaRuleEvaluationResultCodec final
	{
	  public:
		/** @return versioned canonical JSON 또는 진단. */ static QaCreateResult<std::string> encode(const QaRuleEvaluationResult& result);
		/** @return strict schema와 digest를 검증한 owned 결과. */ static QaCreateResult<QaRuleEvaluationResult> decode(const std::string& json);
		/** @return semantic result payload SHA-256. */ static QaCreateResult<std::string> digest(const QaRuleEvaluationResult& result);
	};

	/**
	 * @brief current/history/Baseline을 검증해 evaluator를 격리 호출하는 서비스이다.
	 * @details full-key current를 준비하고 history 충돌 gate 뒤 complete row를 시간순으로 선택한다. callback 반환은 검증한 뒤 Rule별 trusted 결과로 봉인한다.
	 * @code
	 * auto registry = rg::createQaBuiltInRuleEvaluatorRegistry();
	 * auto result = rg::QaRuleEvaluationService::evaluate(current, rule,
	 *     registry.value(), boundBaseline, historySnapshot);
	 * @endcode
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRuleEvaluationService final
	{
	  public:
		/**
		 * @param current 아직 저장하지 않아도 되는 finalized RunRecord.
		 * @param rule 평가할 immutable Rule.
		 * @param registry evaluator snapshot registry.
		 * @param baseline 명시 binding된 승인 Baseline 또는 nullptr.
		 * @param history 저장소에서 얻은 과거 Run snapshot 전체.
		 * @return 항상 Rule 단위 결과를 소유하는 성공 값이며, 서비스 자체 입력을 읽을 수 없을 때만 실패한다.
		 */
		static QaCreateResult<QaRuleEvaluationResult> evaluate(const QaRunRecord& current,
			const QaRuleDefinition& rule, const QaRuleEvaluatorRegistry& registry,
			const QaBaseline* baseline, const std::vector<QaRunRecord>& history);
	};
}
