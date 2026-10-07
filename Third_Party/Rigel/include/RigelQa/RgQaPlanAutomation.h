#pragma once

/** @file RgQaPlanAutomation.h @brief QA Plan 승인, 자동 실행, 판정 결과 저장과 복구를 제공한다. @ingroup Qa */

#include "RgQaBaseline.h"
#include "RgQaRecipeRunner.h"
#include "RgQaRuleEvaluationService.h"

#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable : 4251)
#endif

namespace rg
{
	class QaPlanAutomationAccess;
	/** @brief RuleSet 안에서 순서를 고정한 사용자 조건이다. @ingroup QaClass */
	struct QaRuleSetCondition final
	{
		std::string conditionId; ///< RuleSet 안에서 고유한 안정 조건 ID이다.
		QaRuleDefinition rule;   ///< 판정 설정 전체를 복사 소유한다.
	};

	/** @brief 여러 metric의 절대값·변화율 조건을 순서대로 묶는 불변 사용자 Rule이다. @details 빈 조건과 중복 condition ID를 거절하며 입력 조건을 깊게 복사한다. @ingroup QaClass */
	class RIGELQA_API QaRuleSet final
	{
	public:
		/** @param ruleSetId lowercase UUIDv4. @param revision 1 이상의 revision. @param name 비어 있지 않은 표시 이름. @param conditions 고유 condition ID를 가진 비어 있지 않은 조건 목록. @return 검증된 RuleSet 또는 첫 입력 진단. */
		static QaCreateResult<QaRuleSet> create(std::string ruleSetId, std::uint32_t revision,
			std::string name, std::vector<QaRuleSetCondition> conditions);
		/** @return logical RuleSet UUID. */ const std::string& ruleSetId() const noexcept;
		/** @return 1 이상의 revision. */ std::uint32_t revision() const noexcept;
		/** @return 사용자 표시 이름. */ const std::string& name() const noexcept;
		/** @return 등록 순서를 보존한 비어 있지 않은 조건. */ const std::vector<QaRuleSetCondition>& conditions() const noexcept;
	private:
		friend class QaRuleSetCodec;
		QaRuleSet(std::string id, std::uint32_t revision, std::string name, std::vector<QaRuleSetCondition> conditions);
		std::string id_, name_; std::uint32_t revision_; std::vector<QaRuleSetCondition> conditions_;
	};

	/** @brief QaRuleSet canonical JSON codec이다. @ingroup QaClass */
	class RIGELQA_API QaRuleSetCodec final
	{
	public:
		/** @return versioned canonical JSON. */ static QaCreateResult<std::string> encode(const QaRuleSet& value);
		/** @return strict schema와 모든 Rule digest를 검증한 RuleSet. */ static QaCreateResult<QaRuleSet> decode(const std::string& json);
		/** @return semantic payload SHA-256. */ static QaCreateResult<std::string> digest(const QaRuleSet& value);
	};

	/** @brief Plan 승인 입력이다. @details Recipe와 정확한 RuleSet, 선택 Baseline snapshot을 호출 중 읽고 승인본이 깊게 복사한다. @ingroup QaClass */
	struct QaPlanApprovalSpec final
	{
		std::string planId; ///< logical Plan UUID이다.
		std::uint32_t revision = 0; ///< 1 이상의 revision이다.
		std::string name; ///< 사용자 표시 이름이다.
		const QaRecipeContentIdentity* recipeIdentity = nullptr; ///< 고정할 Recipe identity이며 null을 허용하지 않는다.
		const QaRuleSet* ruleSet = nullptr; ///< 고정할 RuleSet이며 null을 허용하지 않는다.
		const QaBaseline* baseline = nullptr; ///< 절대값 전용 Plan이면 null일 수 있다.
	};

	/** @brief 승인 당시 Recipe·RuleSet·Baseline을 digest까지 고정한 불변 QA Plan revision이다. @ingroup QaClass */
	class RIGELQA_API QaPlanRevision final
	{
	public:
		/** @param other 깊게 복사할 승인 Plan. */ QaPlanRevision(const QaPlanRevision& other);
		/** @param other 깊게 복사할 승인 Plan. @return 현재 Plan. */ QaPlanRevision& operator=(const QaPlanRevision& other);
		QaPlanRevision(QaPlanRevision&&) noexcept = default; ///< 이동 생성한다.
		QaPlanRevision& operator=(QaPlanRevision&&) noexcept = default; ///< 이동 대입한다.
		/** @return logical Plan UUID. */ const std::string& planId() const noexcept;
		/** @return 1 이상의 revision. */ std::uint32_t revision() const noexcept;
		/** @return 사용자 표시 이름. */ const std::string& name() const noexcept;
		/** @return 고정 Recipe identity. */ const QaRecipeContentIdentity& recipeIdentity() const noexcept;
		/** @return 고정 RuleSet snapshot. */ const QaRuleSet& ruleSet() const noexcept;
		/** @return RuleSet canonical digest. */ const std::string& ruleSetDigest() const noexcept;
		/** @return Baseline snapshot이 있으면 true. */ bool hasBaseline() const noexcept;
		/** @return 고정 Baseline. @throws std::logic_error 없으면 발생한다. */ const QaBaseline& baseline() const;
		/** @return Baseline canonical digest 또는 빈 문자열. */ const std::string& baselineDigest() const noexcept;
	private:
		friend class QaPlanApprovalService; friend class QaPlanRevisionCodec;
		QaPlanRevision(std::string id, std::uint32_t revision, std::string name,
			QaRecipeContentIdentity recipe, QaRuleSet rules, std::string ruleDigest,
			std::unique_ptr<QaBaseline> baseline, std::string baselineDigest);
		std::string id_, name_, ruleDigest_, baselineDigest_; std::uint32_t revision_;
		QaRecipeContentIdentity recipe_; QaRuleSet rules_; std::unique_ptr<QaBaseline> baseline_;
	};

	/** @brief QaPlanRevision canonical JSON codec이다. @ingroup QaClass */
	class RIGELQA_API QaPlanRevisionCodec final
	{
	public:
		/** @return versioned canonical JSON. */ static QaCreateResult<std::string> encode(const QaPlanRevision& value);
		/** @return strict schema와 참조 digest를 검증한 Plan. */ static QaCreateResult<QaPlanRevision> decode(const std::string& json);
		/** @return semantic payload SHA-256. */ static QaCreateResult<std::string> digest(const QaPlanRevision& value);
	};

	/** @brief Plan 승인 시 source Run, Recipe, Baseline binding과 evaluator 설정을 검증한다. @details Baseline을 사용하면 모든 source Run의 완료 상태, Recipe identity와 canonical digest를 현재 저장소에서 다시 확인한다. @ingroup QaClass */
	class RIGELQA_API QaPlanApprovalService final
	{
	public:
		/** @return 모든 고정 참조가 현재 정본과 일치하는 Plan revision 또는 첫 진단. */
		static QaCreateResult<QaPlanRevision> approve(const QaPlanApprovalSpec& spec,
			const QaRunRecordRepository& runs, const QaRuleEvaluatorRegistry& evaluators);
	};

	/** @brief Plan 조건 전체의 종합 판정이다. @ingroup QaEnum */
	enum class QaAggregateStatus : std::uint32_t { Pass, ///< 모든 조건이 통과했다.
		Warning, ///< 실패 없이 하나 이상의 경고가 있다.
		Fail, ///< 하나 이상의 실패가 있으며 다른 미평가 조건보다 우선한다.
		Incomplete ///< 실패 없이 Error 또는 NotEvaluated 조건이 있다.
	};
	/** @brief 모든 조건 평가 여부이다. @ingroup QaEnum */
	enum class QaAggregateCoverage : std::uint32_t { Complete, ///< 모든 조건이 Pass, Warning 또는 Fail이다.
		Partial ///< 하나 이상의 조건이 Error 또는 NotEvaluated이다.
	};

	/** @brief 한 조건의 고정 결과이다. @ingroup QaClass */
	struct QaConditionEvaluation final
	{
		std::string conditionId; ///< RuleSet condition ID이다.
		QaRuleEvaluationResult result; ///< trusted Rule 결과이다.
	};

	/** @brief Run·Plan별 조건 결과와 재계산된 종합 판정을 보존한다. @ingroup QaClass */
	class RIGELQA_API QaEvaluationRecord final
	{
	public:
		/** @return RuleSet과 정확히 같은 순서·개수의 조건 결과를 검증하고 aggregate를 계산한 결과. */
		static QaCreateResult<QaEvaluationRecord> create(const QaRunRecord& run, const QaPlanRevision& plan,
			std::int64_t createdAtUtcMs, std::vector<QaConditionEvaluation> conditions, std::string admissionDigest = {});
		/** @return Run UUID. */ const std::string& runId() const noexcept;
		/** @return Run canonical digest. */ const std::string& runDigest() const noexcept;
		/** @return Plan UUID. */ const std::string& planId() const noexcept;
		/** @return Plan revision. */ std::uint32_t planRevision() const noexcept;
		/** @return Plan canonical digest. */ const std::string& planDigest() const noexcept;
		/** @return 원본 Run 시작 UTC Unix milliseconds. */ std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return 결과 생성 UTC Unix milliseconds. */ std::int64_t createdAtUtcMs() const noexcept;
		/** @return 이 결과를 만든 admission semantic digest 또는 독립 생성이면 빈 문자열. */ const std::string& admissionDigest() const noexcept;
		/** @return RuleSet 순서의 조건 결과. */ const std::vector<QaConditionEvaluation>& conditions() const noexcept;
		/** @return Fail 우선 종합 판정. */ QaAggregateStatus status() const noexcept;
		/** @return Complete 또는 Partial. */ QaAggregateCoverage coverage() const noexcept;
		/** @return Pass 조건 수. */ std::size_t passCount() const noexcept;
		/** @return Warning 조건 수. */ std::size_t warningCount() const noexcept;
		/** @return Fail 조건 수. */ std::size_t failCount() const noexcept;
		/** @return Error/NotEvaluated 조건 수. */ std::size_t incompleteCount() const noexcept;
	private:
		friend class QaEvaluationRecordCodec; friend class QaEvaluationRecordCodecAccess; friend class QaMonitoringRepository;
		QaEvaluationRecord(std::string runId, std::string runDigest, std::string planId,
			std::uint32_t revision, std::string planDigest, std::int64_t runStarted, std::int64_t created,
			std::vector<QaConditionEvaluation> conditions, std::vector<std::string> expectedIds,
			std::vector<std::string> expectedRuleIds, std::vector<std::uint32_t> expectedRuleRevisions,
			std::vector<std::string> expectedRuleDigests, std::string admissionDigest);
		void recompute() noexcept;
		std::string runId_, runDigest_, planId_, planDigest_, admissionDigest_; std::uint32_t revision_; std::int64_t runStarted_, created_;
		std::vector<QaConditionEvaluation> conditions_; QaAggregateStatus status_; QaAggregateCoverage coverage_;
		std::vector<std::string> expectedIds_, expectedRuleIds_, expectedRuleDigests_; std::vector<std::uint32_t> expectedRuleRevisions_;
		std::size_t pass_, warning_, fail_, incomplete_;
	};

	/** @brief 종합 결과 codec이다. @details 조건 순서·중복·누락과 counts/status/coverage를 decode 때 재계산한다. @ingroup QaClass */
	class RIGELQA_API QaEvaluationRecordCodec final
	{
	public:
		/** @return versioned canonical JSON. */ static QaCreateResult<std::string> encode(const QaEvaluationRecord& value);
		/** @return 참조와 집계를 엄격히 검증한 결과. */ static QaCreateResult<QaEvaluationRecord> decode(const std::string& json);
		/** @return semantic payload SHA-256. */ static QaCreateResult<std::string> digest(const QaEvaluationRecord& value);
	};

	/** @brief append 결과이다. @ingroup QaEnum */
	enum class QaMonitoringAppendStatus : std::uint32_t { Inserted, ///< 새 revision을 기록했다.
		AlreadyPresent, ///< 같은 logical key와 같은 payload가 이미 있다.
		Conflict ///< 같은 logical key에 다른 payload가 있다.
	};

	/** @brief RuleSet·Plan·접수 작업·종합 결과를 한 전용 root에 보존하는 저장소이다. @details open부터 소멸까지 lock을 소유하며 기존 Run/Baseline root와 별도여야 한다. @ingroup QaClass */
	class RIGELQA_API QaMonitoringRepository final
	{
	public:
		/** @brief 복사를 금지한다. */
		QaMonitoringRepository(const QaMonitoringRepository&) = delete;
		/** @brief 복사 대입을 금지한다. */
		QaMonitoringRepository& operator=(const QaMonitoringRepository&) = delete;
		/** @brief 저장소 lock 소유권을 이동한다. @param other 이동할 저장소. */
		QaMonitoringRepository(QaMonitoringRepository&& other) noexcept;
		/** @brief 기존 lock을 해제하고 저장소 소유권을 이동한다. @param other 이동할 저장소. @return 현재 저장소. */
		QaMonitoringRepository& operator=(QaMonitoringRepository&& other) noexcept;
		/** @brief 저장소 lock을 해제한다. */
		~QaMonitoringRepository();
		/** @param rootUtf8 생성하거나 열 전용 root의 UTF-8 경로. @return 실제 경로를 잠그고 replay한 저장소 또는 경로/lock 진단. */
		static QaCreateResult<QaMonitoringRepository> open(std::string rootUtf8);
		/** @param value 저장할 불변 revision. @return RuleSet append 상태 또는 쓰기 진단. 기존 borrowed pointer는 무효화될 수 있다. */ QaCreateResult<QaMonitoringAppendStatus> append(const QaRuleSet& value);
		/** @param value 먼저 정확한 RuleSet을 등록한 Plan revision. @return Plan append 상태 또는 참조/쓰기 진단. 기존 borrowed pointer는 무효화될 수 있다. */ QaCreateResult<QaMonitoringAppendStatus> append(const QaPlanRevision& value);
		/** @return ID/revision 일치 RuleSet borrowed pointer. 없으면 nullptr이며 다음 비-const 저장소 호출 전까지만 유효하다. */ const QaRuleSet* findRuleSet(const std::string& id, std::uint32_t revision) const noexcept;
		/** @return ID/revision 일치 Plan borrowed pointer. 없으면 nullptr이며 다음 비-const 저장소 호출 전까지만 유효하다. */ const QaPlanRevision* findPlan(const std::string& id, std::uint32_t revision) const noexcept;
		/** @return `(id,revision)` 정렬 RuleSet snapshot. */ const std::vector<QaRuleSet>& ruleSets() const noexcept;
		/** @return `(id,revision)` 정렬 Plan snapshot. */ const std::vector<QaPlanRevision>& plans() const noexcept;
		/** @return Run/Plan logical key 결과 상세 또는 nullptr. 포인터는 다음 비-const 저장소 호출 전까지만 유효하다. */ const QaEvaluationRecord* findResult(const std::string& runId, const std::string& planId, std::uint32_t revision) const noexcept;
		/** @param runId 조회할 Run UUID. @return 지정 Run의 `(planId,revision)` 정렬 결과 deep copy. */ std::vector<QaEvaluationRecord> resultsForRun(const std::string& runId) const;
		/** @param planId 조회할 Plan UUID. @param revision 1 이상의 정확한 revision. @return 지정 Plan의 `(startedAt,runId,planId,revision)` 정렬 결과 deep copy. */ std::vector<QaEvaluationRecord> resultsForPlan(const std::string& planId, std::uint32_t revision) const;
		/** @param fromInclusiveUtcMs 1 이상의 포함 시작 시각. @param toExclusiveUtcMs 시작보다 큰 제외 끝 시각. @param runs 결과 Run을 보유한 저장소. @return Run startedAt half-open 기간의 정렬 결과 또는 범위 진단. */ QaCreateResult<std::vector<QaEvaluationRecord>> resultsStartedInRange(std::int64_t fromInclusiveUtcMs, std::int64_t toExclusiveUtcMs, const QaRunRecordRepository& runs) const;
		/** @return 미완료 durable work ID 목록. */ std::vector<std::string> pendingWorkIds() const;
	private:
		friend class QaPlanRunSession; friend class QaPlanRunService; friend class QaMonitoringRepositoryInspection; friend class QaPlanAutomationAccess;
		struct Impl; explicit QaMonitoringRepository(std::unique_ptr<Impl> impl); std::unique_ptr<Impl> impl_;
	};

	class QaPlanRunService;
	/** @brief Run·Baseline·Monitoring 저장소를 고정 순서로 여는 수명 bundle이다. @details 실제 경로 중복·중첩을 open 전에 거절하고 중간 실패 시 이미 얻은 lock을 rollback한다. @ingroup QaClass */
	class RIGELQA_API QaMonitoringRepositories final
	{
	public:
		/** @brief 복사를 금지한다. */ QaMonitoringRepositories(const QaMonitoringRepositories&) = delete;
		/** @brief 복사 대입을 금지한다. */ QaMonitoringRepositories& operator=(const QaMonitoringRepositories&) = delete;
		/** @brief 세 저장소와 lock 소유권을 이동한다. */ QaMonitoringRepositories(QaMonitoringRepositories&&) noexcept;
		/** @brief 기존 저장소를 닫고 세 저장소 소유권을 이동한다. @return 현재 bundle. */ QaMonitoringRepositories& operator=(QaMonitoringRepositories&&) noexcept;
		/** @brief monitoring, baseline, run의 역순으로 저장소 lock을 해제한다. */ ~QaMonitoringRepositories();
		/** @param runRootUtf8 Run root. @param baselineRootUtf8 Baseline root. @param monitoringRootUtf8 Monitoring root. 세 실제 경로는 서로 다르고 중첩되지 않아야 한다. @return run, baseline, monitoring 순서로 nonblocking open한 bundle 또는 경로/저장소 진단. */
		static QaCreateResult<QaMonitoringRepositories> open(std::string runRootUtf8, std::string baselineRootUtf8, std::string monitoringRootUtf8);
		/** @return 소유 Run 저장소. */ QaRunRecordRepository& runs() noexcept;
		/** @return 소유 Baseline 저장소. */ QaBaselineRepository& baselines() noexcept;
		/** @return 소유 Monitoring 저장소. */ QaMonitoringRepository& monitoring() noexcept;
	private:
		struct Impl; explicit QaMonitoringRepositories(std::unique_ptr<Impl> impl); std::unique_ptr<Impl> impl_;
	};

	/** @brief 하나의 Plan Run과 고정 admission envelope를 소유한다. @details finish 성공은 한 번만 수행하며 접수 전 실패도 같은 snapshot/time으로 retryCompletion할 수 있다. @ingroup QaClass */
	class RIGELQA_API QaPlanRunSession final
	{
	public:
		/** @brief 실행 세션 복사를 금지한다. */ QaPlanRunSession(const QaPlanRunSession&) = delete;
		/** @brief 실행 세션 복사 대입을 금지한다. */ QaPlanRunSession& operator=(const QaPlanRunSession&) = delete;
		/** @brief 활성 실행과 frozen admission 소유권을 이동한다. 이동된 객체의 호출은 session-invalid 진단을 반환한다. */ QaPlanRunSession(QaPlanRunSession&&) noexcept;
		/** @brief 활성 실행 소유권을 이동한다. @return 현재 세션. */ QaPlanRunSession& operator=(QaPlanRunSession&&) noexcept;
		/** @brief 미완료 세션이면 서비스의 활성 세션 점유를 해제한다. 저장소는 세션보다 오래 살아야 한다. */ ~QaPlanRunSession();
		/** @return retained Pipeline Job. */ QaCreateResult<std::shared_ptr<PipelineJob>> job(std::uint32_t jobIndex) const;
		/** @return 기존 QaRun::execute 결과. */ QaCreateResult<QaJobAttempt> execute(std::uint32_t jobIndex, const std::vector<QaRunInput>& inputs);
		/** @return 기존 QaRun::recordOutcome 결과. */ QaCreateResult<QaJobAttempt> recordOutcome(std::uint32_t jobIndex, const std::vector<QaRunInput>& inputs, QaAttemptState state, const std::vector<QaDiagnosticSpec>& diagnostics);
		/** @return 저장·평가·aggregate commit이 끝난 결과. 재호출은 같은 작업 처리를 재시도한다. */ QaCreateResult<QaEvaluationRecord> finishAndProcess();
		/** @return 접수 전/후 실패를 같은 frozen envelope로 재시도한 결과. */ QaCreateResult<QaEvaluationRecord> retryCompletion();
	private:
		friend class QaPlanRunService; struct Impl; explicit QaPlanRunSession(std::unique_ptr<Impl> impl); std::unique_ptr<Impl> impl_;
	};

	/** @brief 준비된 RecipeRunner를 이동 소유하고 Plan 실행을 직렬화하는 서비스이다.
	 * @details 저장소는 서비스와 여기서 만든 세션보다 오래 살아야 한다. 동시 호출과 evaluator callback 재진입은 `qa.monitoring.reentrant`로 거절한다.
	 * @code{.cpp}
	 * auto stores = rg::QaMonitoringRepositories::open(runRoot, baselineRoot, monitoringRoot).takeValue();
	 * auto service = rg::QaPlanRunService::create(std::move(runner), stores.runs(), stores.baselines(),
	 *     stores.monitoring(), std::move(evaluators)).takeValue();
	 * auto session = service.beginPlanRun(planId, 1, jobs, acquisitions).takeValue();
	 * auto result = session.finishAndProcess().takeValue();
	 * @endcode
	 * @ingroup QaClass */
	class RIGELQA_API QaPlanRunService final
	{
	public:
		/** @brief 서비스 복사를 금지한다. */ QaPlanRunService(const QaPlanRunService&) = delete;
		/** @brief 서비스 복사 대입을 금지한다. */ QaPlanRunService& operator=(const QaPlanRunService&) = delete;
		/** @brief 실행 상태 소유권을 이동한다. 기존 세션은 계속 같은 상태를 공유한다. */ QaPlanRunService(QaPlanRunService&&) noexcept;
		/** @brief 실행 상태 소유권을 이동한다. @return 현재 서비스. */ QaPlanRunService& operator=(QaPlanRunService&&) noexcept;
		/** @brief 서비스 handle을 정리한다. 이미 만든 세션은 공유 상태를 유지한다. */ ~QaPlanRunService();
		/** @param runner 승인 Plan과 Recipe identity가 같은 준비된 runner. @param runs 서비스와 세션보다 오래 사는 Run 저장소. @param baselines 서비스와 세션보다 오래 사는 Baseline 저장소. @param monitoring 서비스와 세션보다 오래 사는 Monitoring 저장소. @param evaluators 승인된 Rule의 정확한 evaluator registry. @return 저장소 root 관계를 검증하고 runner를 소유한 서비스. */ static QaCreateResult<QaPlanRunService> create(QaRecipeRunner runner,
			QaRunRecordRepository& runs, QaBaselineRepository& baselines, QaMonitoringRepository& monitoring,
			QaRuleEvaluatorRegistry evaluators);
		/** @param planId 등록된 Plan UUID. @param revision 1 이상의 정확한 revision. @param selectedJobIndices 실행할 고유 Job index. @param acquisitions 실행 입력 촬영 목록. @param externalRunId 선택 opaque 외부 ID. @param context 선택 비교 context이며 호출 중에만 읽고 세션이 복사한다. @return 정확한 Plan revision snapshot으로 시작한 세션. */
		QaCreateResult<QaPlanRunSession> beginPlanRun(const std::string& planId, std::uint32_t revision,
			std::vector<std::uint32_t> selectedJobIndices, std::vector<QaAcquisitionEntry> acquisitions,
			std::string externalRunId = {}, const QaRunContext* context = nullptr);
		/** @return durable pending work를 재개해 완료한 결과 목록. */ QaCreateResult<std::vector<QaEvaluationRecord>> recoverPending();
		/** @return 지정 durable work를 재개한 결과. */ QaCreateResult<QaEvaluationRecord> retry(const std::string& workId);
	private:
		friend class QaPlanRunSession; friend class QaPlanAutomationAccess;
		struct Impl; explicit QaPlanRunService(std::shared_ptr<Impl> impl); std::shared_ptr<Impl> impl_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
