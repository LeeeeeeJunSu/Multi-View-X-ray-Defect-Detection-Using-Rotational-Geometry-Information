#pragma once

/** @file RgQaMonitorQuery.h @brief 전체 QA 검사 행과 저장 판정의 순수 조회 모델이다. @ingroup Qa */
#include "RgQaRunQuery.h"
#include "RgQaPlanAutomation.h"

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4251)
#endif

namespace rg
{
	/** @brief 저장 판정과 평가 context 선택 상태이다. @ingroup QaEnum */
	enum class QaMonitorStatus : std::uint32_t
	{
		Pass, ///< 모든 조건이 통과했다.
		Warning, ///< 실패·미완료 없이 경고가 있다.
		Fail, ///< 실패 조건이 있다.
		Incomplete, ///< 실패 없이 미평가·오류 조건이 있다.
		NoEvaluation, ///< 선택 context의 평가 또는 셀 연결이 없다.
		Ambiguous, ///< 정상 평가 context가 복수다.
		Conflict ///< 동일 context의 payload 또는 참조가 충돌한다.
	};
	/** @brief 전체 정의와 선택적인 측정 출처를 소유하는 열 식별자이다.
	 * @details source가 미지정이면 모든 출처의 후보를 보존한다. 표시 이름은 식별자에 포함하지 않는다. @ingroup QaClass */
	struct RIGELQA_API QaMonitorColumnKey final
	{
		QaMetricDefinition definition; ///< 단위·type·방향·비교 버전을 포함한 전체 정의이다.
		bool hasSourceSelector = false; ///< exact source를 요구하면 true이다.
		QaObservationSourceSelector sourceSelector; ///< package·Job·ToolNodeId를 소유한다.
		/** @param other 비교할 열. @return 전체 정의와 source의 canonical 사전식 순서. */
		bool operator<(const QaMonitorColumnKey& other) const noexcept;
	};
	/** @brief 판정 context 선택이다. @details 빈 planId와 revision 0은 전체이며, 그 외에는 정확한 UUID/revision만 허용한다. @ingroup QaClass */
	struct QaMonitorPlanContext final
	{
		std::string planId; ///< exact Plan UUID 또는 전체 선택의 빈 문자열이다.
		std::uint32_t revision = 0; ///< exact revision 또는 전체 선택의 0이다.
	};
	/** @brief 0열을 포함하는 Monitor 조회 입력을 검증해 소유한다.
	 * @details Run 필터 뒤 열을 확정하고, context를 선택한 뒤 저장 종합 판정으로 행만 거른다. @ingroup QaClass */
	class RIGELQA_API QaMonitorQuerySpec final
	{
	public:
		/** @param filters 시작 시각·장비·구성·절차·상태 필터.
		 * @param discoverColumns true이면 선택 Run 전체에서 열을 발견하며 columns는 비어 있어야 한다.
		 * @param columns false 모드의 명시 순서이며 빈 목록도 허용한다.
		 * @param context 전체 또는 정확한 판정 Plan context. Run 소속 필터가 아니다.
		 * @param statuses 최종 행 상태 필터이며 빈 목록이면 모두 유지한다.
		 * @return 독립 소유 명세 또는 입력 오류 진단. */
		static QaCreateResult<QaMonitorQuerySpec> create(QaRunQueryFilterSpec filters = {},
			bool discoverColumns = true, std::vector<QaMonitorColumnKey> columns = {},
			QaMonitorPlanContext context = {}, std::vector<QaMonitorStatus> statuses = {});
		/** @return 검증된 Run 필터. */ const QaRunQueryFilterSpec& filters() const noexcept;
		/** @return 전체 열 발견 모드 여부. */ bool discoversColumns() const noexcept;
		/** @return 명시 순서의 열. */ const std::vector<QaMonitorColumnKey>& columns() const noexcept;
		/** @return 판정 context 선택. */ const QaMonitorPlanContext& context() const noexcept;
		/** @return 중복 제거한 최종 행 판정 목록. */ const std::vector<QaMonitorStatus>& statuses() const noexcept;
	private:
		QaRunQueryFilterSpec filters_;
		bool discoverColumns_ = true;
		std::vector<QaMonitorColumnKey> columns_;
		QaMonitorPlanContext context_;
		std::vector<QaMonitorStatus> statuses_;
	};
	/** @brief typed 값과 비교 축을 독립 보존하는 소유 후보이다.
	 * @details key는 불변 복사본을 공유 소유하며 입력이나 저장소 포인터를 보유하지 않는다. @ingroup QaClass */
	struct RIGELQA_API QaMonitorPoint final
	{
		/** @param source 복사할 전체 point. @param key 선택 비교 key를 복사한다. @param reason 비교 불가 사유. */
		QaMonitorPoint(QaComparableSeriesPoint source, const QaComparableSeriesKey* key, std::string reason = {});
		QaComparableSeriesPoint point; ///< 원래 typed 값과 Run/attempt/target/acquisition provenance이다.
		std::shared_ptr<const QaComparableSeriesKey> comparableKey; ///< 비교 가능할 때만 있는 불변 소유 key이다.
		std::string notComparableReasonCode; ///< 비교 불가 사유이며 값 validity와 독립이다.
		/** @return 비교 key 존재 여부. */ bool isComparable() const noexcept;
	};
	/** @brief 필터로 숨기지 않는 context/연결 진단이다.
	 * @details identity와 안정 코드만 소유하며 UI 문자열이나 저장소 경로는 넣지 않는다. @ingroup QaClass */
	struct QaMonitorDiagnostic final
	{
		std::string runId; ///< 해당 Run이며 Plan 자체 진단은 빈 문자열이다.
		std::string planId; ///< 해당 Plan이며 Run 자체 진단은 빈 문자열이다.
		std::uint32_t revision = 0; ///< 해당 Plan revision이다.
		std::string conditionId; ///< 해당 조건이며 context 진단은 빈 문자열이다.
		std::string reasonCode; ///< 안정적인 오류·연결 사유 코드이다.
	};
	/** @brief 저장 조건과 셀의 연결 결과이다.
	 * @details 조건 원본은 행 context의 evaluations에 남고 참조는 identity로 보존하므로 복사·이동에 안전하다. @ingroup QaClass */
	struct QaMonitorConditionLink final
	{
		std::string planId; ///< 조건을 소유하는 Plan이다.
		std::uint32_t revision = 0; ///< 정확한 Plan revision이다.
		std::string conditionId; ///< Plan 내 조건 identity이다.
		QaRuleEvaluationStatus status = QaRuleEvaluationStatus::NotEvaluated; ///< 저장된 원래 조건 상태이다.
		std::string reasonCode; ///< linked, multi-input, missing-current 등 연결 결과 코드이다.
		std::size_t candidateCount = 0; ///< 저장 policy와 binding에 맞는 후보 수이다.
		std::vector<std::size_t> columnIndices; ///< 연결된 표시 열 index이며 숨긴 열이면 비어 있다.
	};
	/** @brief 한 검사·열의 모든 값과 판정 연결이다.
	 * @details 후보가 복수이면 임의 대표값을 만들지 않는다. validity는 각 observation에, 비교 상태는 각 point에 있다. @ingroup QaClass */
	struct QaMonitorCell final
	{
		QaRunQueryMetricPresence presence = QaRunQueryMetricPresence::NoAcceptedMetricKey; ///< 값 부재·정의 불일치·정확 존재 축이다.
		std::vector<QaMonitorPoint> candidates; ///< 정확 정의와 source에 맞는 모든 후보이다.
		std::vector<QaMonitorPoint> mismatches; ///< key/source가 같지만 정의가 다른 모든 후보이다.
		std::vector<QaMonitorConditionLink> conditions; ///< 선택 context에서 유일 연결된 모든 단일 입력 조건이다.
		QaMonitorStatus status = QaMonitorStatus::NoEvaluation; ///< 연결 조건의 Fail·Incomplete·Warning·Pass 우선 종합이다.
		QaAggregateCoverage coverage = QaAggregateCoverage::Partial; ///< 연결 조건이 있고 전부 평가 완료일 때 Complete이다.
	};
	/** @brief 한 Run의 정확한 Plan context와 원래 snapshot들이다.
	 * @details 충돌한 사본도 서로 다른 digest별로 보존한다. 자동 최신 선택이나 재평가는 하지 않는다. @ingroup QaClass */
	struct QaMonitorEvaluationContext final
	{
		std::string planId; ///< Plan UUID이다.
		std::uint32_t revision = 0; ///< 정확한 revision이다.
		QaMonitorStatus status = QaMonitorStatus::NoEvaluation; ///< 참조 검증을 포함한 context 상태이다.
		std::vector<QaEvaluationRecord> evaluations; ///< canonical digest별 고유 평가 사본이다.
		std::vector<QaPlanRevision> plans; ///< canonical digest별 고유 승인 Plan 사본이다.
		std::vector<QaMonitorConditionLink> conditionLinks; ///< 다중 입력·연결 불가까지 포함한 조건별 연결 상세이다.
	};
	/** @brief 전체 Run 하나에 대응하는 소유 행이다.
	 * @details cells는 결과 columns와 같은 순서다. contexts는 선택하지 않은 context도 포함한다. @ingroup QaClass */
	struct QaMonitorRow final
	{
		QaRunRecord record; ///< 값 없는 실패·취소 검사도 보존하는 전체 snapshot이다.
		std::vector<QaMonitorCell> cells; ///< 열 순서의 셀이다.
		std::vector<QaMonitorEvaluationContext> contexts; ///< Plan ID/revision 순서의 모든 평가 context이다.
		QaMonitorStatus status = QaMonitorStatus::NoEvaluation; ///< 선택 context의 저장 종합 판정이다.
		QaAggregateCoverage coverage = QaAggregateCoverage::Partial; ///< 단일 정상 context의 저장 coverage이며 그 외에는 Partial이다.
	};
	/** @brief 행 선택 단계별 독립 집계이다.
	 * @details runs.selectedRunCount는 판정 필터 전 분모이고 returnedRunCount와 statusFilteredRunCount의 합이다. @ingroup QaClass */
	struct QaMonitorQueryCounts final
	{
		QaRunQueryCounts runs; ///< 원본 사본·충돌·Run 필터의 기존 집계이다.
		std::size_t statusFilteredRunCount = 0; ///< 마지막 판정 필터에서 제외된 행 수이다.
		std::size_t returnedRunCount = 0; ///< 최종 반환 행 수이다.
	};
	/** @brief Run·평가·승인 Plan snapshot만으로 구성하는 순수 Monitor 결과이다.
	 * @details 입력 소멸 후에도 유효하며 I/O, evaluator 호출, 현재 RuleSet 재평가가 없다.
	 * @code{.cpp}
	 * auto spec = rg::QaMonitorQuerySpec::create().takeValue();
	 * auto table = rg::QaMonitorQueryResult::create(records, evaluations, plans, spec, policy).takeValue();
	 * for (const auto& row : table.rows()) { const auto& run = row.record; }
	 * @endcode
	 * @ingroup QaClass */
	class RIGELQA_API QaMonitorQueryResult final
	{
	public:
		/** @param records 전체 Run 입력. @param evaluations 저장 평가 입력. @param plans 승인 Plan snapshot 입력.
		 * @param spec 검증된 명세. @param policy 표시 값의 비교 정책이며 저장 판정 정책과 독립이다.
		 * @return 시작 시각 내림차순·Run ID 오름차순 행과 canonical 열 또는 처리 실패 진단. */
		static QaCreateResult<QaMonitorQueryResult> create(const std::vector<QaRunRecord>& records,
			const std::vector<QaEvaluationRecord>& evaluations, const std::vector<QaPlanRevision>& plans,
			const QaMonitorQuerySpec& spec, const QaComparableSeriesPolicy& policy);
		/** @return 결과가 소유하는 전체 행. */ const std::vector<QaMonitorRow>& rows() const noexcept;
		/** @return 판정 필터 전 확정된 전체 열 또는 명시 순서 열. */ const std::vector<QaMonitorColumnKey>& columns() const noexcept;
		/** @return 필터와 무관하게 보존하는 전체 입력 진단. */ const std::vector<QaMonitorDiagnostic>& diagnostics() const noexcept;
		/** @return 단계별 행 집계. */ const QaMonitorQueryCounts& counts() const noexcept;
	private:
		std::vector<QaMonitorRow> rows_;
		std::vector<QaMonitorColumnKey> columns_;
		std::vector<QaMonitorDiagnostic> diagnostics_;
		QaMonitorQueryCounts counts_;
	};
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif
