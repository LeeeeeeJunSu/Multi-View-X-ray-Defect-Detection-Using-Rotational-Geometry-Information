#pragma once

/**
 * @file RgQaRunQuery.h
 * @brief 이종 QA RunRecord에서 metric별 결과와 공동 numeric 행을 조회한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaComparableSeries.h"
#include "RgQaValues.h"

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
	/**
	 * @brief Run 시작 시각, context identity, 상태에 적용할 선택 필터 입력이다.
	 * @details hasStartedAtUtcRange가 false이면 시각 필드는 무시한다. 빈 identity와 빈 statuses는 해당 축을 제한하지 않는다.
	 * @ingroup QaClass
	 */
	struct QaRunQueryFilterSpec final
	{
		bool hasStartedAtUtcRange = false; ///< Run 시작 시각 범위를 적용할지 나타낸다.
		std::int64_t fromInclusiveUtcMs = 0; ///< 포함할 최소 Run 시작 UTC Unix milliseconds이다.
		std::int64_t toExclusiveUtcMs = 0; ///< 제외할 최대 Run 시작 UTC Unix milliseconds이다.
		std::string equipmentIdentity; ///< 정확히 일치시킬 장비 identity이며 빈 문자열이면 제한하지 않는다.
		std::string measurementConfigurationIdentity; ///< 정확히 일치시킬 측정 구성 identity이며 빈 문자열이면 제한하지 않는다.
		std::string procedureIdentity; ///< 정확히 일치시킬 절차 identity이며 빈 문자열이면 제한하지 않는다.
		std::vector<QaRunStatus> statuses; ///< 허용할 Run 상태 목록이며 빈 목록이면 모두 허용한다.
	};

	/** @brief metric 정의와 선택적인 exact source를 묶는 조회 입력이다. @details source 포인터는 create 호출 동안만 필요하고 결과는 깊게 복사한다. @ingroup QaClass */
	struct QaRunQueryMetricRequest final
	{
		QaMetricDefinition definition; ///< 조회할 exact metric 정의이다.
		const QaObservationSourceSelector* source = nullptr; ///< null이면 legacy source 미지정 조회이다.
	};

	/**
	 * @brief 검증되고 정규화된 metric 조회 명세이다.
	 * @details selector 순서는 결과 열 순서를 결정한다. 모든 입력을 값으로 소유하므로 호출자 입력 수명과 독립적이다.
	 * @ingroup QaClass
	 * @code{.cpp}
	 * auto spec = rg::QaRunQuerySpec::create({mtfDefinition, npsDefinition}, {}, true);
	 * auto result = rg::QaRunQueryResult::create(records, spec.value(), policy);
	 * @endcode
	 */
	class RIGELQA_API QaRunQuerySpec final
	{
	  public:
		/**
		 * @param requestedDefinitions key가 고유한 전체 metric 정의 목록.
		 * @param filters 선택적으로 적용할 Run 필터.
		 * @param includeJointNumericRows 두 개 이상 numeric selector의 공동 행을 만들지 여부.
		 * @return 검증 후 status를 enum 순서로 중복 제거한 소유 명세 또는 `qa.query.*` 진단.
		 */
		static QaCreateResult<QaRunQuerySpec> create(std::vector<QaMetricDefinition> requestedDefinitions,
		                                               QaRunQueryFilterSpec filters = {},
		                                               bool includeJointNumericRows = false);
		/** @return 같은 metric의 서로 다른 source를 허용하는 target-scoped 조회 명세 또는 진단. */
		static QaCreateResult<QaRunQuerySpec> createForSources(std::vector<QaRunQueryMetricRequest> requests,
			QaRunQueryFilterSpec filters = {}, bool includeJointNumericRows = false);
		/** @return 이 객체 수명 동안 유효한 요청 순서의 metric 정의. */
		const std::vector<QaMetricDefinition>& requestedDefinitions() const noexcept;
		/** @return 이 객체 수명 동안 유효한 정규화된 Run 필터. */
		const QaRunQueryFilterSpec& filters() const noexcept;
		/** @return 공동 numeric 행을 요청했으면 true. */
		bool includesJointNumericRows() const noexcept;
		/** @return 요청 index에 source selector가 있으면 true. */ bool hasSourceSelector(std::size_t index) const noexcept;
		/** @return 요청 index의 source selector. @throws std::logic_error 없거나 범위를 벗어나면 발생한다. */
		const QaObservationSourceSelector& sourceSelector(std::size_t index) const;

	  private:
		QaRunQuerySpec(std::vector<QaMetricDefinition> requestedDefinitions,
			std::vector<QaObservationSourceSelector> sourceSelectors, std::vector<bool> hasSources,
			QaRunQueryFilterSpec filters, bool includeJointNumericRows);
		std::vector<QaMetricDefinition> requestedDefinitions_;
		std::vector<QaObservationSourceSelector> sourceSelectors_;
		std::vector<bool> hasSources_;
		QaRunQueryFilterSpec filters_;
		bool includeJointNumericRows_;
	};

	/** @brief 정확 일치 metric point의 값 축 분류이다. @ingroup QaEnum */
	enum class QaRunQueryValueDisposition : std::uint32_t
	{
		ValidNumeric, ///< Valid Float64, UInt64 또는 Int64 값이다.
		ValidNonnumeric, ///< Valid Bool 또는 Text 값이다.
		NonValid ///< NotMeasured, Invalid 또는 NotSupported 값이다.
	};

	/** @brief 선택 Run에서 요청 metric이 존재하는 방식이다. @ingroup QaEnum */
	enum class QaRunQueryMetricPresence : std::uint32_t
	{
		NoAcceptedMetricKey, ///< accepted ObservationSet에 같은 key가 없다.
		DefinitionMismatchOnly, ///< 같은 key는 있지만 전체 정의 일치가 없다.
		ExactDefinitionPresent ///< 전체 정의가 같은 Observation이 하나 이상 있다.
	};

	/** @brief 공동 numeric 행을 만들지 못한 metric별 사유이다. @ingroup QaEnum */
	enum class QaRunQueryJointBlockReason : std::uint32_t
	{
		NoAcceptedMetricKey, ///< accepted ObservationSet에 같은 key가 없다.
		DefinitionMismatchOnly, ///< 같은 key는 있지만 전체 정의 일치가 없다.
		NoUsablePoint, ///< 정확 일치 point는 있으나 comparable valid numeric point가 없다.
		MultipleUsablePoints ///< usable point가 둘 이상이어서 단일 셀을 정할 수 없다.
	};

	/**
	 * @brief projection point와 비교 축 판정을 함께 소유하는 상세 값이다.
	 * @details 원본 Observation validity와 reason, Run/attempt/target/input/context provenance를 깊게 보존한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryPointDetail final
	{
	  public:
		/** @param other 깊게 복사할 상세 값. */ QaRunQueryPointDetail(const QaRunQueryPointDetail& other);
		/** @param other 깊게 복사할 상세 값. @return 현재 객체. */ QaRunQueryPointDetail& operator=(const QaRunQueryPointDetail& other);
		/** @param other 이동할 상세 값. */ QaRunQueryPointDetail(QaRunQueryPointDetail&& other) noexcept = default;
		/** @param other 이동할 상세 값. @return 현재 객체. */ QaRunQueryPointDetail& operator=(QaRunQueryPointDetail&& other) noexcept = default;
		/** @return 이 객체 수명 동안 유효한 전체 provenance point. */ const QaComparableSeriesPoint& point() const noexcept;
		/** @return comparable series key를 가졌으면 true. */ bool isComparable() const noexcept;
		/** @return 이 객체 수명 동안 유효한 full comparable key. @throws std::logic_error 비교 불가능하면 발생한다. */
		const QaComparableSeriesKey& seriesKey() const;
		/** @return comparable이면 빈 문자열, 아니면 기존 projection의 안정 사유 코드. */
		const std::string& notComparableReasonCode() const noexcept;
		/** @return Observation validity와 typed payload를 독립적으로 분류한 값 축. */
		QaRunQueryValueDisposition valueDisposition() const noexcept;

	  private:
		friend class QaRunQueryResult;
		QaRunQueryPointDetail(QaComparableSeriesPoint point, const QaComparableSeriesKey* key,
		                      std::string notComparableReasonCode);
		QaComparableSeriesPoint point_;
		std::unique_ptr<QaComparableSeriesKey> seriesKey_;
		std::string notComparableReasonCode_;
		QaRunQueryValueDisposition valueDisposition_;
	};

	/**
	 * @brief 요청 정의와 실제 다른 정의의 source point를 함께 소유한다.
	 * @details 요청 정의와 실제 Observation 정의를 분리해 보존하며 source의 비교 key 또는 비교 불가 사유와 provenance 수명은 이 객체에 귀속된다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryDefinitionMismatch final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 요청 metric 정의. */ const QaMetricDefinition& requestedDefinition() const noexcept;
		/** @return 이 객체 수명 동안 유효한 실제 metric point 상세. */ const QaRunQueryPointDetail& source() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryDefinitionMismatch(QaMetricDefinition requestedDefinition, QaRunQueryPointDetail source);
		QaMetricDefinition requestedDefinition_;
		QaRunQueryPointDetail source_;
	};

	/**
	 * @brief 선택 Run 하나의 요청 metric 존재 상태이다.
	 * @details 전체 Run 분모를 유지하도록 metric point가 없어도 생성되며 결과 객체가 Run ID와 시작 시각을 값으로 소유한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryMetricRunState final
	{
	  public:
		/** @return 선택 Run의 lowercase UUIDv4. */ const std::string& runId() const noexcept;
		/** @return 선택 Run 시작 UTC Unix milliseconds. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return 상호 배타적인 metric 존재 상태. */ QaRunQueryMetricPresence state() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryMetricRunState(std::string runId, std::int64_t runStartedAtUtcMs, QaRunQueryMetricPresence state);
		std::string runId_;
		std::int64_t runStartedAtUtcMs_;
		QaRunQueryMetricPresence state_;
	};

	/**
	 * @brief query가 소유하는 한 full comparable key의 exact point 목록이다.
	 * @details 기존 projection의 key와 point를 깊게 복사하고 projection 순서를 유지해 입력과 projection 소멸 뒤에도 안전하다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryExactSeries final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 full comparable key. */ const QaComparableSeriesKey& key() const noexcept;
		/** @return 기존 projection 순서를 유지한 exact comparable point 목록. */
		const std::vector<QaComparableSeriesPoint>& points() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryExactSeries(QaComparableSeriesKey key, std::vector<QaComparableSeriesPoint> points);
		QaComparableSeriesKey key_;
		std::vector<QaComparableSeriesPoint> points_;
	};

	/**
	 * @brief 한 요청 metric의 Run 분모와 point 축별 집계이다.
	 * @details Run 존재 상태 합은 selectedRunCount이고, 비교 축과 값 축 합은 각각 exactPointCount이다.
	 * @ingroup QaClass
	 */
	struct QaRunQueryMetricCounts final
	{
		std::size_t selectedRunCount = 0; ///< 선택 Run 분모이다.
		std::size_t noAcceptedMetricKeyRunCount = 0; ///< 같은 accepted key가 없는 Run 수이다.
		std::size_t definitionMismatchOnlyRunCount = 0; ///< mismatch만 있는 Run 수이다.
		std::size_t exactDefinitionPresentRunCount = 0; ///< exact 정의가 하나 이상인 Run 수이다.
		std::size_t mismatchPointCount = 0; ///< 실제 정의 불일치 point 수이다.
		std::size_t mismatchRunCount = 0; ///< 실제 정의 불일치가 있는 Run 수이다.
		std::size_t exactPointCount = 0; ///< exact 정의 point 수이다.
		std::size_t comparablePointCount = 0; ///< exact 중 comparable point 수이다.
		std::size_t notComparablePointCount = 0; ///< exact 중 not-comparable point 수이다.
		std::size_t validNumericPointCount = 0; ///< exact 중 valid numeric point 수이다.
		std::size_t validNonnumericPointCount = 0; ///< exact 중 valid Bool/Text point 수이다.
		std::size_t nonValidPointCount = 0; ///< exact 중 non-valid point 수이다.
	};

	/**
	 * @brief 한 selector의 series, 제외 상세, Run 상태와 집계를 값으로 소유한다.
	 * @details exact comparable series, exact not-comparable point, mismatch, 모든 선택 Run 상태를 함께 보존하며 각 accessor 참조는 이 객체 수명 동안 유효하다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryMetricResult final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 요청 metric 전체 정의. */ const QaMetricDefinition& requestedDefinition() const noexcept;
		/** @return full key 순서의 exact comparable series. */ const std::vector<QaRunQueryExactSeries>& exactSeries() const noexcept;
		/** @return 기존 projection 순서의 exact not-comparable point. */
		const std::vector<QaRunQueryPointDetail>& exactNotComparablePoints() const noexcept;
		/** @return 선택 Run 순서의 상호 배타적인 metric 존재 상태. */
		const std::vector<QaRunQueryMetricRunState>& runStates() const noexcept;
		/** @return 실제 metric 정의 canonical 동률 순서를 적용한 mismatch 상세. */
		const std::vector<QaRunQueryDefinitionMismatch>& mismatchEntries() const noexcept;
		/** @return Run 분모와 독립적인 point 축 집계. */ const QaRunQueryMetricCounts& counts() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryMetricResult(QaMetricDefinition requestedDefinition,
		                       std::vector<QaRunQueryExactSeries> exactSeries,
		                       std::vector<QaRunQueryPointDetail> exactNotComparablePoints,
		                       std::vector<QaRunQueryMetricRunState> runStates,
		                       std::vector<QaRunQueryDefinitionMismatch> mismatchEntries,
		                       QaRunQueryMetricCounts counts);
		QaMetricDefinition requestedDefinition_;
		std::vector<QaRunQueryExactSeries> exactSeries_;
		std::vector<QaRunQueryPointDetail> exactNotComparablePoints_;
		std::vector<QaRunQueryMetricRunState> runStates_;
		std::vector<QaRunQueryDefinitionMismatch> mismatchEntries_;
		QaRunQueryMetricCounts counts_;
	};

	/**
	 * @brief 공동 partition에서 한 metric이 사용하는 full comparable key이다.
	 * @details selector 위치의 요청 정의와 그 셀을 만든 실제 full key를 한 값으로 묶어 partition tuple의 의미를 보존한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointMetricKey final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 요청 metric 정의. */ const QaMetricDefinition& requestedDefinition() const noexcept;
		/** @return 이 객체 수명 동안 유효한 해당 metric full comparable key. */ const QaComparableSeriesKey& seriesKey() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointMetricKey(QaMetricDefinition requestedDefinition, QaComparableSeriesKey seriesKey);
		QaMetricDefinition requestedDefinition_;
		QaComparableSeriesKey seriesKey_;
	};

	/**
	 * @brief 공동 행의 typed numeric 셀과 provenance이다.
	 * @details usable point 전체를 소유해 정수를 double로 변환하지 않으며 요청 정의와 실제 source를 함께 추적할 수 있다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointCell final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 요청 metric 정의. */ const QaMetricDefinition& requestedDefinition() const noexcept;
		/** @return usable point 상세이며 typed 값은 source().point().numericValue()로 읽는다. */
		const QaRunQueryPointDetail& source() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointCell(QaMetricDefinition requestedDefinition, QaRunQueryPointDetail source);
		QaMetricDefinition requestedDefinition_;
		QaRunQueryPointDetail source_;
	};

	/**
	 * @brief 같은 Run의 모든 요청 metric usable point를 묶은 공동 numeric 행이다.
	 * @details selector 순서의 셀과 Run 정렬 정보를 값으로 소유하며 각 metric에 usable point가 정확히 하나일 때만 생성된다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointRow final
	{
	  public:
		/** @return 행의 원본 lowercase Run UUIDv4. */ const std::string& runId() const noexcept;
		/** @return 원본 Run 시작 UTC Unix milliseconds. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return selector 순서의 typed numeric 셀. */ const std::vector<QaRunQueryJointCell>& cells() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointRow(std::string runId, std::int64_t runStartedAtUtcMs, std::vector<QaRunQueryJointCell> cells);
		std::string runId_;
		std::int64_t runStartedAtUtcMs_;
		std::vector<QaRunQueryJointCell> cells_;
	};

	/**
	 * @brief selector 순서의 full key tuple이 같은 공동 행 partition이다.
	 * @details 모든 metric key가 같은 Run만 묶으며 metricKeys와 rows의 참조 수명은 partition 객체 수명까지다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointPartition final
	{
	  public:
		/** @return selector 순서의 요청 정의와 full comparable key tuple. */
		const std::vector<QaRunQueryJointMetricKey>& metricKeys() const noexcept;
		/** @return Run 시작 시각과 runId 순서의 공동 행. */ const std::vector<QaRunQueryJointRow>& rows() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointPartition(std::vector<QaRunQueryJointMetricKey> metricKeys, std::vector<QaRunQueryJointRow> rows);
		std::vector<QaRunQueryJointMetricKey> metricKeys_;
		std::vector<QaRunQueryJointRow> rows_;
	};

	/**
	 * @brief 공동 행을 막은 한 metric의 전체 후보와 mismatch 상세이다.
	 * @details 상호 배타적인 사유와 해당 Run의 모든 exact 후보 및 mismatch를 소유해 제외 판정을 재검사할 수 있다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointMetricBlocker final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 요청 metric 정의. */ const QaMetricDefinition& requestedDefinition() const noexcept;
		/** @return 해당 Run에서 상호 배타적으로 판정한 차단 사유. */ QaRunQueryJointBlockReason reason() const noexcept;
		/** @return usable point를 포함한 해당 Run의 모든 exact 후보. */
		const std::vector<QaRunQueryPointDetail>& exactCandidates() const noexcept;
		/** @return 해당 Run의 모든 실제 정의 불일치 상세. */
		const std::vector<QaRunQueryDefinitionMismatch>& mismatchEntries() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointMetricBlocker(QaMetricDefinition requestedDefinition, QaRunQueryJointBlockReason reason,
		                             std::vector<QaRunQueryPointDetail> exactCandidates,
		                             std::vector<QaRunQueryDefinitionMismatch> mismatchEntries);
		QaMetricDefinition requestedDefinition_;
		QaRunQueryJointBlockReason reason_;
		std::vector<QaRunQueryPointDetail> exactCandidates_;
		std::vector<QaRunQueryDefinitionMismatch> mismatchEntries_;
	};

	/**
	 * @brief 공동 행을 만들지 못한 선택 Run과 모든 차단 metric이다.
	 * @details selector 순서 중 차단된 metric을 빠짐없이 소유하며 Run 시작 시각과 ID 순서로 결과에 배치된다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryJointExcludedRun final
	{
	  public:
		/** @return 제외된 lowercase Run UUIDv4. */ const std::string& runId() const noexcept;
		/** @return 제외된 Run 시작 UTC Unix milliseconds. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return selector 순서 중 차단된 모든 metric. */ const std::vector<QaRunQueryJointMetricBlocker>& blockers() const noexcept;
	  private:
		friend class QaRunQueryResult;
		QaRunQueryJointExcludedRun(std::string runId, std::int64_t runStartedAtUtcMs,
		                               std::vector<QaRunQueryJointMetricBlocker> blockers);
		std::string runId_;
		std::int64_t runStartedAtUtcMs_;
		std::vector<QaRunQueryJointMetricBlocker> blockers_;
	};

	/**
	 * @brief 입력, duplicate, 충돌, Run 필터 단계의 query 집계이다.
	 * @details `N = D + (U - C) + X`이며 `U = C + F + S`이다.
	 * @ingroup QaClass
	 */
	struct QaRunQueryCounts final
	{
		std::size_t inputRecordCount = 0; ///< N: 제공된 전체 record 수이다.
		std::size_t uniqueRunIdCount = 0; ///< U: 고유 Run ID 수이다.
		std::size_t duplicateRecordCount = 0; ///< D: 동일 `(runId,digest)` 사본의 초과 수이다.
		std::size_t conflictRunCount = 0; ///< C: 둘 이상 digest를 가진 Run ID 수이다.
		std::size_t conflictVariantCount = 0; ///< X: 충돌 ID에 속한 서로 다른 `(runId,digest)` 수이다.
		std::size_t filteredRunCount = 0; ///< F: 비충돌 고유 Run 중 필터로 제외한 수이다.
		std::size_t selectedRunCount = 0; ///< S: 최종 선택한 전체 Run 수이다.
	};

	/**
	 * @brief RunRecord snapshot을 metric별 결과와 선택적 공동 numeric 데이터셋으로 투영한 소유 결과이다.
	 * @details 전체 입력에 기존 comparable projection을 먼저 적용하고 충돌 제외 뒤 Run 필터를 적용한다. 결과는 입력과 저장소 수명에 의존하지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunQueryResult final
	{
	  public:
		/**
		 * @param records 저장소 전체 또는 기간 query에서 얻은 RunRecord snapshot.
		 * @param spec 검증된 query 명세.
		 * @param comparablePolicy 기존 comparable projection에 적용할 검증된 정책.
		 * @return 결정적 순서의 완전 소유 query 결과 또는 projection 진단.
		 */
		static QaCreateResult<QaRunQueryResult> create(const std::vector<QaRunRecord>& records,
		                                                const QaRunQuerySpec& spec,
		                                                const QaComparableSeriesPolicy& comparablePolicy);
		/** @return 충돌 처리와 Run 필터를 통과한 전체 RunRecord deep copy. */
		const std::vector<QaRunRecord>& selectedRecords() const noexcept;
		/** @return selector 순서의 metric별 결과. */ const std::vector<QaRunQueryMetricResult>& metricResults() const noexcept;
		/** @return full key tuple 사전식 순서의 공동 numeric partition. 개별 조회이면 비어 있다. */
		const std::vector<QaRunQueryJointPartition>& jointPartitions() const noexcept;
		/** @return 공동 행을 만들지 못한 선택 Run과 모든 blocker. 개별 조회이면 비어 있다. */
		const std::vector<QaRunQueryJointExcludedRun>& jointExcludedRuns() const noexcept;
		/** @return 입력 전체에서 충돌 digest로 제외한 Run과 기존 projection reason code. */
		const std::vector<QaRejectedRun>& rejectedRuns() const noexcept;
		/** @return 입력과 필터 단계 집계. */ const QaRunQueryCounts& counts() const noexcept;

	  private:
		QaRunQueryResult(std::vector<QaRunRecord> selectedRecords,
		                 std::vector<QaRunQueryMetricResult> metricResults,
		                 std::vector<QaRunQueryJointPartition> jointPartitions,
		                 std::vector<QaRunQueryJointExcludedRun> jointExcludedRuns,
		                 std::vector<QaRejectedRun> rejectedRuns, QaRunQueryCounts counts);
		std::vector<QaRunRecord> selectedRecords_;
		std::vector<QaRunQueryMetricResult> metricResults_;
		std::vector<QaRunQueryJointPartition> jointPartitions_;
		std::vector<QaRunQueryJointExcludedRun> jointExcludedRuns_;
		std::vector<QaRejectedRun> rejectedRuns_;
		QaRunQueryCounts counts_;
	};
} // namespace rg

#ifdef _MSC_VER
#pragma warning(pop)
#endif
