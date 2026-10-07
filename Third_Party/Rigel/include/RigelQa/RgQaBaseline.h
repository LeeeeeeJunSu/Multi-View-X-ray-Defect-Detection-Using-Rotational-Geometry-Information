#pragma once

/**
 * @file RgQaBaseline.h
 * @brief 완료 Run 집합에서 승인 가능한 불변 QA 기준선을 구성한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaComparableSeries.h"
#include "RgQaRunRecordRepository.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4251)
#endif

namespace rg
{
	class QaBaselineRepository;
	/** @brief Baseline metric과 optional exact source 요청이다. @details source는 preview 호출 동안만 참조한다. @ingroup QaClass */
	struct QaBaselineMetricRequest final
	{
		QaMetricDefinition definition; ///< 요청 metric 정의이다.
		const QaObservationSourceSelector* source = nullptr; ///< null이면 legacy source 미지정이다.
	};

	/** @brief 기준선 후보에서 선택 Run을 분류한 결과이다. @details metric별 후보 판정 순서를 보존해 승인 감사와 codec 재검증에 사용한다. @ingroup QaEnum */
	enum class QaBaselineRunDisposition : std::uint32_t
	{
		Included,        ///< 하나 이상의 준비된 항목에 표본으로 포함됐다.
		ReadyNotApproved,///< 준비됐지만 이번 승인 항목 목록에는 포함되지 않았다.
		Missing,         ///< 요청 ID에 대응하는 Run이 없다.
		NotCompleted,    ///< Run 상태가 Completed가 아니다.
		MetricMissing,   ///< 요청 metric 중 사용할 수 있는 값이 없다.
		Ambiguous,       ///< 같은 full key의 유효 후보가 둘 이상이다.
		NotComparable,   ///< 비교 정책 또는 필수 context를 만족하지 않는다.
		UnsafeNumeric,   ///< Float64 통계로 정밀하게 변환할 수 없다.
		Conflict         ///< 같은 Run ID의 서로 다른 payload가 발견됐다.
	};

	/** @brief 선택 Run 하나에 대한 기준선 감사 항목이다. @details 같은 Run에서 metric마다 결과가 다를 수 있으므로 metric key와 가능한 full-key item ID를 함께 기록한다. @ingroup QaClass */
	struct QaBaselineRunAudit final
	{
		std::string runId;                         ///< 감사 대상 lowercase UUIDv4이다.
		std::string metricKey;                     ///< metric별 감사이면 요청 metric key, Run 전체 감사이면 빈 문자열이다.
		std::string itemId;                        ///< full-key 후보가 식별됐으면 항목 ID, 아니면 빈 문자열이다.
		QaBaselineRunDisposition disposition{};    ///< 결정된 포함 또는 제외 분류이다.
		std::string reasonCode;                    ///< 분류를 설명하는 안정 사유 코드이다.
		bool hasSourceSelector = false;             ///< exact source 요청 감사이면 true이다.
		QaObservationSourceSelector sourceSelector; ///< 요청한 source 또는 미지정 기본값이다.
	};

	/**
	 * @brief 통계에 사용한 원래 typed 표본과 provenance이다.
	 * @details Run과 attempt identity, canonical digest, 세 시각과 typed 값을 깊게 소유한다. SafeFloat64 값은 통계 재현용이며 원래 값의 대체 표현이 아니다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaBaselineSourceSample final
	{
	  public:
		/** @return 원본 Run UUID. */ const std::string& runId() const noexcept;
		/** @return 원본 Run canonical digest. */ const std::string& runDigest() const noexcept;
		/** @return 원본 attempt UUID. */ const std::string& attemptId() const noexcept;
		/** @return exact source selector. */ const QaObservationSourceSelector& sourceSelector() const noexcept;
		/** @return 원본 Run 시작 시각. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return 원본 Run 완료 시각. */ std::int64_t runFinalizedAtUtcMs() const noexcept;
		/** @return 원본 Observation 대표 촬영 시각. */ std::int64_t observationEffectiveAtUtcMs() const noexcept;
		/** @return 정밀도를 보존한 원래 typed 값. */ const QaMetricValue& value() const noexcept;
		/** @return 통계 계산에 사용한 안전한 Float64 값. */ double safeFloat64Value() const noexcept;

	  private:
		friend class QaBaselineBuilder;
		friend class QaBaselineCodecAccess;
		QaBaselineSourceSample(std::string runId, std::string runDigest, std::string attemptId,
			QaObservationSourceSelector sourceSelector,
			std::int64_t started, std::int64_t finalized, std::int64_t effective,
			QaMetricValue value, double safeValue);
		std::string runId_, runDigest_, attemptId_;
		QaObservationSourceSelector sourceSelector_;
		std::int64_t started_, finalized_, effective_;
		QaMetricValue value_;
		double safeValue_;
	};

	/**
	 * @brief 한 full comparable key의 기준선 후보 통계이다.
	 * @details 결정적 순서의 source 표본과 Welford 평균·표본 표준편차를 소유한다. 최소 표본 수를 충족하지 않은 후보도 preview에서 제외 근거를 유지한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaBaselineItem final
	{
	  public:
		/** @return full comparable key에서 계산한 안정 항목 digest. */ const std::string& itemId() const noexcept;
		/** @return metric과 모든 비교 축을 포함한 key. */ const QaComparableSeriesKey& key() const noexcept;
		/** @return source selector가 지정됐으면 true. */ bool hasSourceSelector() const noexcept;
		/** @return item의 exact source. @throws std::logic_error 미지정이면 발생한다. */ const QaObservationSourceSelector& sourceSelector() const;
		/** @return 결정적 순서의 원래 typed 표본. */ const std::vector<QaBaselineSourceSample>& samples() const noexcept;
		/** @return minimum sample count를 만족하고 통계가 유효하면 true. */ bool isReady() const noexcept;
		/** @return 준비되지 않은 이유이며 준비됐으면 빈 문자열. */ const std::string& reasonCode() const noexcept;
		/** @return 표본 산술 평균. @throws std::logic_error 준비되지 않았으면 발생한다. */ double mean() const;
		/** @return sample standard deviation이 있으면 true. */ bool hasSampleStandardDeviation() const noexcept;
		/** @return n-1 sample standard deviation. @throws std::logic_error 값이 없으면 발생한다. */
		double sampleStandardDeviation() const;

	  private:
		friend class QaBaselineBuilder;
		friend class QaBaselineApprovalService;
		friend class QaBaselineCodecAccess;
		QaBaselineItem(std::string itemId, QaComparableSeriesKey key,
			QaObservationSourceSelector sourceSelector, bool hasSourceSelector,
			std::vector<QaBaselineSourceSample> samples, bool ready, std::string reason,
			double mean, bool hasStandardDeviation, double standardDeviation);
		std::string itemId_, reasonCode_;
		QaComparableSeriesKey key_;
		QaObservationSourceSelector sourceSelector_;
		bool hasSourceSelector_;
		std::vector<QaBaselineSourceSample> samples_;
		bool ready_, hasStandardDeviation_;
		double mean_, standardDeviation_;
	};

	/**
	 * @brief 사용자 승인 전 전체 선택·제외 근거를 소유하는 불변 기준선 미리보기이다.
	 * @details Builder 입력 수명과 독립적이며 승인 서비스가 정본 Run을 재검증할 자료를 보존한다. 승인 전에는 저장소에 기록되지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaBaselinePreview final
	{
	  public:
		/** @return 입력 수명과 독립적인 요청 Run ID 목록. */ const std::vector<std::string>& selectedRunIds() const noexcept;
		/** @return 선택 Run별 포함·제외 감사 결과. */ const std::vector<QaBaselineRunAudit>& audit() const noexcept;
		/** @return full key 순서의 기준선 후보 항목. */ const std::vector<QaBaselineItem>& items() const noexcept;
		/** @return preview가 값으로 소유한 비교 정책. */ const QaComparableSeriesPolicy& policy() const noexcept;
		/** @return 준비 상태의 최소 표본 수. */ std::size_t minimumSampleCount() const noexcept;
		/** @return 통계 알고리즘의 고정 버전. */ std::uint32_t statisticsVersion() const noexcept;
		/** @return 표본 정렬 규칙의 고정 버전. */ std::uint32_t orderingVersion() const noexcept;

	  private:
		friend class QaBaselineBuilder;
		friend class QaBaselineApprovalService;
		QaBaselinePreview(std::vector<std::string> ids, std::vector<QaBaselineRunAudit> audit,
			std::vector<QaBaselineItem> items, QaComparableSeriesPolicy policy, std::size_t minimum);
		std::vector<std::string> selectedRunIds_;
		std::vector<QaBaselineRunAudit> audit_;
		std::vector<QaBaselineItem> items_;
		QaComparableSeriesPolicy policy_;
		std::size_t minimum_;
	};

	/** @brief 승인 시 기록할 사용자 의도와 lineage 입력이다. @details 승인 identity와 시각은 자동 정상 판정이 아니라 사용자가 선택한 정상집합의 책임 근거로 저장된다. replacesId는 계산에 사용하지 않는 참고 관계이다. @ingroup QaClass */
	struct QaBaselineApprovalSpec final
	{
		std::string baselineId;       ///< 새 Baseline lowercase UUIDv4이다.
		std::string name;             ///< 사용자에게 표시할 비어 있지 않은 UTF-8 이름이다.
		std::string approvedBy;       ///< 승인자 identity이다.
		std::int64_t approvedAtUtcMs = 0; ///< 양수 승인 UTC Unix milliseconds이다.
		std::string reason;           ///< 사용자가 정상집합으로 판단한 UTF-8 사유이다.
		std::string replacesId;       ///< 선택적인 이전 Baseline UUID lineage이다.
	};

	/**
	 * @brief 승인된 full-key 항목과 감사 정보를 자동 갱신 없이 보존하는 불변 Baseline이다.
	 * @details 승인 뒤 source Run이 바뀌거나 사라져도 당시 typed 표본, 통계, 정책과 감사 결과를 자체 소유한다. 새 정상집합은 기존 객체를 수정하지 않고 새 Baseline으로 승인한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaBaseline final
	{
	  public:
		/** @return Baseline UUID. */ const std::string& baselineId() const noexcept;
		/** @return 표시 이름. */ const std::string& name() const noexcept;
		/** @return 승인자 identity. */ const std::string& approvedBy() const noexcept;
		/** @return 승인 UTC Unix milliseconds. */ std::int64_t approvedAtUtcMs() const noexcept;
		/** @return 승인 사유. */ const std::string& reason() const noexcept;
		/** @return 이전 Baseline lineage가 있으면 true. */ bool hasReplacesId() const noexcept;
		/** @return 이전 Baseline UUID 또는 빈 문자열. */ const std::string& replacesId() const noexcept;
		/** @return 승인 당시 선택 Run ID. */ const std::vector<std::string>& selectedRunIds() const noexcept;
		/** @return 승인 당시 전체 감사 결과. */ const std::vector<QaBaselineRunAudit>& audit() const noexcept;
		/** @return 승인한 준비 완료 항목. */ const std::vector<QaBaselineItem>& items() const noexcept;
		/** @return 승인 당시 비교 정책. */ const QaComparableSeriesPolicy& policy() const noexcept;
		/** @return 승인 당시 최소 표본 수. */ std::size_t minimumSampleCount() const noexcept;
		/** @return itemId로 찾은 항목 또는 nullptr. */ const QaBaselineItem* findItem(const std::string& itemId) const noexcept;

	  private:
		friend class QaBaselineApprovalService;
		friend class QaBaselineCodecAccess;
		friend class QaBaselineRepositoryInspection;
		QaBaseline(QaBaselineApprovalSpec spec, std::vector<std::string> ids,
			std::vector<QaBaselineRunAudit> audit, std::vector<QaBaselineItem> items,
			QaComparableSeriesPolicy policy, std::size_t minimum);
		QaBaselineApprovalSpec spec_;
		std::vector<std::string> selectedRunIds_;
		std::vector<QaBaselineRunAudit> audit_;
		std::vector<QaBaselineItem> items_;
		QaComparableSeriesPolicy policy_;
		std::size_t minimum_;
	};

	/** @brief RunRecord에서 통계 후보를 만드는 순수 서비스이다. @details 중복·충돌 gate 뒤 metric별 full-key 후보를 독립 집계하며 모호성을 SafeFloat64 변환보다 먼저 판정한다. @ingroup QaClass */
	class RIGELQA_API QaBaselineBuilder final
	{
	  public:
		/**
		 * @param records committed Run snapshot 전체.
		 * @param selectedRunIds 사용자가 명시적으로 선택한 고유 Run UUID 목록.
		 * @param metrics 서로 다른 key의 요청 metric 정의.
		 * @param policy full comparable key 생성에 적용할 정책.
		 * @param minimumSampleCount 준비 상태에 필요한 1 이상의 표본 수.
		 * @return 전체 감사를 포함하는 불변 preview 또는 입력 진단.
		 */
		static QaCreateResult<QaBaselinePreview> preview(const std::vector<QaRunRecord>& records,
			std::vector<std::string> selectedRunIds, std::vector<QaMetricDefinition> metrics,
			const QaComparableSeriesPolicy& policy, std::size_t minimumSampleCount = 2);
		/** @return 같은 metric의 서로 다른 source를 독립 항목으로 만드는 preview 또는 진단. */
		static QaCreateResult<QaBaselinePreview> previewForSources(const std::vector<QaRunRecord>& records,
			std::vector<std::string> selectedRunIds, std::vector<QaBaselineMetricRequest> metrics,
			const QaComparableSeriesPolicy& policy, std::size_t minimumSampleCount = 2);
	};

	/**
	 * @brief preview를 정본 Run과 재대조하고 별도 저장소에 원자 승인하는 서비스이다.
	 * @details 선택한 Ready 항목의 모든 source가 계속 Completed이고 digest가 같을 때만 하나의 immutable Baseline을 append한다.
	 * @code
	 * auto preview = rg::QaBaselineBuilder::preview(runs, selectedIds, metrics, policy, 2);
	 * auto approved = rg::QaBaselineApprovalService::approve(preview.value(), readyItemIds,
	 *     approvalSpec, runRepository, baselineRepository);
	 * @endcode
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaBaselineApprovalService final
	{
	  public:
		/**
		 * @param preview 승인할 불변 preview.
		 * @param readyItemIds 승인할 비어 있지 않은 고유 Ready 항목 ID.
		 * @param spec 승인 metadata와 선택 lineage.
		 * @param runRepository source 존재·상태·digest를 재확인할 정본 저장소.
		 * @param baselineRepository 승인 Baseline 전용 저장소.
		 * @return 원자 저장된 Baseline snapshot 또는 첫 진단.
		 */
		static QaCreateResult<QaBaseline> approve(const QaBaselinePreview& preview,
			std::vector<std::string> readyItemIds, QaBaselineApprovalSpec spec,
			const QaRunRecordRepository& runRepository, QaBaselineRepository& baselineRepository);
	};
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
