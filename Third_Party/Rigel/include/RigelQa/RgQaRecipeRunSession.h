#pragma once

/**
 * @file RgQaRecipeRunSession.h
 * @brief QA Recipe 실행의 partial binding, retry, receipt와 Observation 이력을 관리한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaRecipeExecutionDefinition.h"

#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class QaJobExecutionBridge;
	class QaResultProcessor;
	class QaRecipeRunSessionInspection;

	/**
	 * @brief Recipe run session의 seal 상태이다.
	 * @ingroup QaEnum
	 */
	enum class QaRecipeRunSessionState : std::uint32_t
	{
		Open, ///< mutation과 finalize가 가능한 상태.
		Finalized ///< 성공한 finalize 뒤 영구 봉인된 상태.
	};

	/**
	 * @brief graph/result 검증 경계를 통과한 Job 실행 receipt 값이다.
	 * @details public 생성자가 없으며 #752 QaJobExecutionBridge 또는 비배포 inspection seam만 생성한다.
	 * AttemptId는 Session이 결합하므로 receipt에 포함하지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaValidatedJobExecutionReceipt final
	{
	public:
		QaValidatedJobExecutionReceipt(const QaValidatedJobExecutionReceipt& other); ///< @param other 깊은 복사 원본.
		QaValidatedJobExecutionReceipt& operator=(const QaValidatedJobExecutionReceipt& other); ///< @param other 깊은 복사 원본. @return 현재 값.
		QaValidatedJobExecutionReceipt(QaValidatedJobExecutionReceipt&&) noexcept = default; ///< 이동 생성.
		QaValidatedJobExecutionReceipt& operator=(QaValidatedJobExecutionReceipt&&) noexcept = default; ///< 이동 대입.
		/** @return receipt가 지목하는 canonical Job key. */ const QaJobKey& jobKey() const noexcept;
		/** @return exact Tool target identity. */ const QaToolTargetIdentity& target() const noexcept;
		/** @return Succeeded, Cached, Failed 또는 Canceled terminal 상태. */ QaAttemptState state() const noexcept;
		/** @return 실행 검증 중 보존한 전체 diagnostic 값. */ const std::vector<QaDiagnostic>& diagnostics() const noexcept;
		/** @return Bridge proof 존재 여부. */ bool hasExecutionProof() const noexcept;
		/** @return Bridge proof. @throws std::logic_error legacy receipt이면 발생한다. */ const QaJobExecutionProof& executionProof() const;
	private:
		friend class QaRun;
		friend class QaJobExecutionBridge;
		friend class QaResultProcessor;
		friend class QaRecipeRunSession;
		friend class QaRecipeRunSessionInspection;
		friend class QaExecutionBridgeInspection;
		QaValidatedJobExecutionReceipt(QaJobKey jobKey, QaToolTargetIdentity target,
			QaAttemptState state, std::vector<QaDiagnostic> diagnostics,
			std::unique_ptr<QaJobExecutionProof> executionProof = nullptr);
		QaJobKey jobKey_;
		QaToolTargetIdentity target_;
		QaAttemptState state_;
		std::vector<QaDiagnostic> diagnostics_;
		std::unique_ptr<QaJobExecutionProof> executionProof_;
	};

	/**
	 * @brief Session이 소유하는 pointer-free Job attempt snapshot이다.
	 * @details terminal attempt는 변경되지 않으며 partial binding과 acquisition provenance도 보존한다.
	 * Created, Collecting, Failed, Canceled는 partial input을 가질 수 있지만 Executing, Succeeded,
	 * Cached와 Observation은 complete input만 허용한다. 반환 accessor의 참조 수명은 이 값까지이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobAttempt final
	{
	public:
		QaJobAttempt(const QaJobAttempt& other); ///< @param other 깊은 복사 원본.
		QaJobAttempt& operator=(const QaJobAttempt& other); ///< @param other 복사 원본. @return 현재 값.
		QaJobAttempt(QaJobAttempt&& other) noexcept = default; ///< @param other 이동 원본.
		QaJobAttempt& operator=(QaJobAttempt&& other) noexcept = default; ///< @param other 이동 원본. @return 현재 값.
		/** @return 소속 Job key. */ const QaJobKey& jobKey() const noexcept;
		/** @return lowercase UUIDv4 AttemptId. */ const std::string& attemptId() const noexcept;
		/** @return 7-state attempt 상태. */ QaAttemptState state() const noexcept;
		/** @return Session 값 계약에서 validated Succeeded/Cached로 선택되었으면 true. Runner의 status-only Cached 실행은 false이다. */ bool accepted() const noexcept;
		/** @return 단일 Tool target snapshot. @throws std::logic_error multi-target attempt이면 발생한다. */ const QaToolTargetIdentity& target() const;
		/** @return 단일 target의 complete 또는 허용된 partial input snapshot. @throws std::logic_error multi-target attempt이면 발생한다. */ const QaInputBindingSet& inputBindings() const;
		/** @return validated/unvalidated outcome diagnostics. */ const std::vector<QaDiagnostic>& diagnostics() const noexcept;
		/** @return 단일 target Observation 부착 여부. @throws std::logic_error multi-target attempt이면 발생한다. */ bool hasObservationSet() const;
		/** @return 단일 target Observation. @throws std::logic_error multi-target이거나 없으면 발생한다. */ const QaObservationSet& observationSet() const;
		/** @return 단일 target execution proof 존재 여부. @throws std::logic_error multi-target attempt이면 발생한다. */ bool hasExecutionProof() const;
		/** @return 단일 target execution proof. @throws std::logic_error multi-target이거나 없으면 발생한다. */ const QaJobExecutionProof& executionProof() const;
		/** @return target별 측정 기록. active attempt는 비어 있을 수 있다. */ const std::vector<QaMeasurementRecord>& measurements() const noexcept;
	private:
		friend class QaRecipeRunSession;
		friend class QaRecipeRunSessionInspection;
		QaJobAttempt(QaJobKey jobKey, std::string attemptId, QaToolTargetIdentity target,
			QaInputBindingSet inputBindings);
		QaJobKey jobKey_;
		std::string attemptId_;
		QaAttemptState state_;
		bool accepted_;
		QaToolTargetIdentity target_;
		QaInputBindingSet inputBindings_;
		std::vector<QaDiagnostic> diagnostics_;
		std::unique_ptr<QaObservationSet> observationSet_;
		std::unique_ptr<QaJobExecutionProof> executionProof_;
		std::vector<QaMeasurementRecord> measurements_;
	};

	/**
	 * @brief execution snapshot과 RunRecord 사이의 move-only QA run 상태기계이다.
	 * @details live Pipeline 객체를 보존하거나 실행하지 않는다. 모든 mutator는 `session.finalized`를
	 * 먼저 판정하며 실패 시 상태를 전혀 변경하지 않는다. selected Job은 snapshot 순서로 canonicalize한다.
	 * 첫 binding은 Created에서 Collecting으로 전이한다. complete Created 또는 Collecting만 Executing이
	 * 될 수 있다. Succeeded는 complete Executing, Cached는 complete Created/Collecting에서만 가능하고,
	 * Failed/Canceled는 모든 active 상태에서 가능하다. Session의 validated Succeeded/Cached만 accepted로
	 * 만들 수 있으며 Runner는 fresh payload가 없는 status-only Cached 실행을 unaccepted로 기록한다.
	 * RunRecord의 호환 `jobId`는 `recipe-job-<unsigned decimal jobIndex>`이며 durable identity는 QaJobKey이다.
	 * begin 성공값은 snapshot, target, capability, acquisition을 깊게 복사하므로 모든 원본 owner 해제 뒤에도
	 * 유효하다. 실패 결과와 모든 mutator 실패는 Session 상태를 보존한다.
	 * @code{.cpp}
	 * QaCreateResult<QaRunRecord> captureIncompleteRun(
	 *     const QaRecipeExecutionSnapshot& snapshot,
	 *     const QaAcquisitionEntry& acquisition)
	 * {
	 *     const QaJobKey key = snapshot.jobs().front().targetIdentity().jobTarget().key();
	 *     auto opened = QaRecipeRunSession::begin(snapshot, {key}, {acquisition}, "qa-run-1");
	 *     if (opened.isFailure())
	 *         return QaCreateResult<QaRunRecord>::failure(opened.diagnostic());
	 *     auto session = std::move(opened).takeValue();
	 *     auto attemptId = createQaUuidV4();
	 *     if (attemptId.isFailure())
	 *         return QaCreateResult<QaRunRecord>::failure(attemptId.diagnostic());
	 *     auto created = session.createAttempt(key, std::move(attemptId).takeValue());
	 *     if (created.isFailure())
	 *         return QaCreateResult<QaRunRecord>::failure(created.diagnostic());
	 *     return session.finalize();
	 * }
	 * @endcode
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRecipeRunSession final
	{
	public:
		QaRecipeRunSession(const QaRecipeRunSession&) = delete; ///< 복사를 금지한다.
		QaRecipeRunSession& operator=(const QaRecipeRunSession&) = delete; ///< 복사 대입을 금지한다.
		QaRecipeRunSession(QaRecipeRunSession&& other) noexcept; ///< @param other 이동할 Session.
		QaRecipeRunSession& operator=(QaRecipeRunSession&& other) noexcept; ///< @param other 이동할 Session. @return 현재 Session.
		~QaRecipeRunSession(); ///< 내부 pointer-free 상태를 해제한다.

		/**
		 * @param snapshot 검증된 실행 snapshot.
		 * @param selectedJobKeys 비어 있지 않은 선택 key.
		 * @param acquisitions run-scoped acquisition snapshot.
		 * @param externalRunId 비어 있거나 strict identity인 opaque ID.
		 * @return Open Session 또는 `session.external-id-invalid`, `session.acquisition-duplicate`,
		 * `session.selected-empty`, `session.selected-recipe-mismatch`, `session.selected-duplicate`,
		 * `session.selected-unknown`, UUID factory 진단 순의 첫 실패.
		 * @details 성공한 Session은 이 호출 시점의 시스템 UTC Unix milliseconds를 Run 시작 시각으로 보존한다.
		 */
		static QaCreateResult<QaRecipeRunSession> begin(const QaRecipeExecutionSnapshot& snapshot,
			const std::vector<QaJobKey>& selectedJobKeys,
			std::vector<QaAcquisitionEntry> acquisitions, std::string externalRunId);
		/**
		 * @param snapshot 검증된 실행 snapshot.
		 * @param selectedJobKeys 비어 있지 않은 선택 key.
		 * @param acquisitions Run 범위에서 깊게 복사해 소유할 acquisition snapshot.
		 * @param externalRunId 비어 있거나 strict identity인 opaque 외부 ID.
		 * @param context RunRecord까지 깊게 복사해 보존할 비교 context.
		 * @return context를 소유하는 Open Session 또는 기본 overload와 동일한 첫 검증 실패.
		 * @details 성공한 Session은 이 호출 시점의 시스템 UTC Unix milliseconds를 Run 시작 시각으로 보존한다.
		 */
		static QaCreateResult<QaRecipeRunSession> begin(const QaRecipeExecutionSnapshot& snapshot,
			const std::vector<QaJobKey>& selectedJobKeys,
			std::vector<QaAcquisitionEntry> acquisitions, std::string externalRunId,
			const QaRunContext& context);
		/** @return Open 또는 Finalized 상태. */ QaRecipeRunSessionState state() const noexcept;
		/** @return 생성된 run UUID. */ const std::string& runId() const noexcept;
		/** @return external run ID 존재 여부. */ bool hasExternalRunId() const noexcept;
		/** @return external run ID 또는 빈 문자열. */ const std::string& externalRunId() const noexcept;
		/** @return 원본 execution snapshot deep copy. */ const QaRecipeExecutionSnapshot& executionSnapshot() const noexcept;
		/** @return snapshot 순서로 canonicalize한 selected Job keys. */ const std::vector<QaJobKey>& selectedJobKeys() const noexcept;
		/** @return run-scoped acquisition deep copies. */ const std::vector<QaAcquisitionEntry>& acquisitions() const noexcept;
		/** @return 생성 순서의 retry attempt history. */ const std::vector<QaJobAttempt>& attempts() const noexcept;

		/** @param jobKey selected Job key. @param attemptId run 전체에서 고유한 lowercase UUIDv4. @return `session.finalized`, `session.job-unknown`, `session.attempt-id-invalid`, `session.attempt-id-duplicate`, `session.job-already-accepted`, `session.attempt-active` 순의 첫 실패 또는 성공. */
		QaCreateResult<bool> createAttempt(const QaJobKey& jobKey, std::string attemptId);
		/** @param attemptId 대상 attempt. @param jobKey caller가 주장하는 소속 Job. @param binding 추가할 binding. @return `session.finalized`, `session.attempt-missing`, `session.job-mismatch`, `session.attempt-state-invalid`, `qa.binding.role-missing`, `qa.binding.acquisition-missing`, `qa.binding.duplicate`, 나머지 `qa.binding.*` 순의 첫 실패 또는 성공. @details partial은 최소 cardinality와 ordinal gap만 미완성으로 보존하고 bounded ordinal, provider locator, elapsed와 현재 binding의 시간 역순은 즉시 거부한다. */
		QaCreateResult<bool> recordInputBinding(const std::string& attemptId, const QaJobKey& jobKey,
			const QaInputBindingRecordSpec& binding);
		/** @param attemptId complete binding을 가진 Created/Collecting attempt. @return `session.finalized`, `session.attempt-missing`, `session.attempt-state-invalid`, complete validator의 `qa.binding.*` 순 결과. */
		QaCreateResult<bool> markExecuting(const std::string& attemptId);
		/** @param attemptId active attempt. @param receipt sealed execution receipt. @return `session.finalized`, `session.attempt-missing`, `session.receipt-job-mismatch`, `session.receipt-target-mismatch`, `session.receipt-state-invalid`, `session.attempt-state-invalid`, `session.job-already-accepted` 순 결과. */
		QaCreateResult<bool> recordValidatedReceipt(const std::string& attemptId,
			const QaValidatedJobExecutionReceipt& receipt);
		/** @param attemptId active attempt. @param state terminal outcome. @param diagnostics 하나 이상인 유효 diagnostic. @return `session.finalized`, `session.attempt-missing`, `session.receipt-state-invalid`, `session.attempt-state-invalid`, `session.receipt-diagnostic-required`, `qa.run.diagnostic-code-invalid`, `qa.run.diagnostic-message-invalid` 순 결과. */
		QaCreateResult<bool> recordUnvalidatedOutcome(const std::string& attemptId, QaAttemptState state,
			const std::vector<QaDiagnosticSpec>& diagnostics);
		/** @param attemptId accepted attempt. @param observationSet exact target/input/metric set snapshot. @return `session.finalized`, `session.attempt-missing`, `session.observation-not-accepted`, `session.observation-duplicate`, `session.observation-not-supported`, `session.observation-attempt-mismatch`, target/input mismatch, metric unknown/duplicate/drift/missing 순 결과. */
		QaCreateResult<bool> recordObservationSet(const std::string& attemptId,
			const QaObservationSet& observationSet);
		/** @return `session.finalized`, partial/value validator의 첫 실패 또는 독립 QaRunRecord. @details 성공 시 호출 시점의 시스템 UTC Unix milliseconds를 완료 시각으로 기록한다. 시스템 시계가 시작 시각보다 뒤로 이동했으면 완료 시각을 시작 시각으로 clamp한다. 성공할 때만 Session을 Finalized로 봉인하며 실패 시 Open 상태와 전체 이력을 보존한다. */
		QaCreateResult<QaRunRecord> finalize();
	private:
		friend class QaRecipeRunSessionInspection;
		friend class QaRun;
		friend class QaJobExecutionBridge;
		friend class QaResultProcessor;
		QaCreateResult<bool> recordProcessedExecution(const std::string& attemptId,
			const QaValidatedJobExecutionReceipt& receipt, const QaObservationSet* observationSet);
		QaCreateResult<bool> recordMeasurements(const std::string& attemptId,
			const std::vector<QaMeasurementRecordSpec>& measurements);
		QaCreateResult<QaRunRecord> finalizeAtUtcMs(std::int64_t finalizedAtUtcMs);
		struct Impl;
		explicit QaRecipeRunSession(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
