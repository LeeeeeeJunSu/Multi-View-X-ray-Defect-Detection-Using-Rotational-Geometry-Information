#pragma once

/**
 * @file RgQaExecutionBridge.h
 * @brief 고객 소유 PipelineJob 실행 전후를 Session attempt에 결합해 검증한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaRecipeRunSession.h"

#include <memory>
#include <string>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class PipelineJob;
	class QaResultProcessor;
	class QaExecutionBridgeInspection;

	/**
	 * @brief `run()` 반환부터 Processor commit까지 live 객체 무변경에 대한 호출자 증언이다.
	 * @details Pipeline이 추적하지 않는 typed result public field 변경도 호출자 책임에 포함한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaCallerExecutionAttestation final
	{
	public:
		/** @param callerExecutionId 실행별 strict identity. @param unchanged 동일 Job/input/result/output과 typed field가 무변경이면 true. @return ID와 true 증언을 검증한 결과. */
		static QaCreateResult<QaCallerExecutionAttestation> create(std::string callerExecutionId, bool unchanged);
		/** @return 호출자 실행 ID. */ const std::string& callerExecutionId() const noexcept;
		/** @return 무변경 증언. */ bool unchanged() const noexcept;
	private:
		QaCallerExecutionAttestation(std::string callerExecutionId, bool unchanged);
		std::string callerExecutionId_;
		bool unchanged_;
	};

	/**
	 * @brief prepare와 complete 사이에서만 유효한 single-use 실행 token이다.
	 * @details 이동 후 원본과 complete 시 소비된 값은 다시 사용할 수 없다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobExecutionToken final
	{
	public:
		QaJobExecutionToken(const QaJobExecutionToken&) = delete; ///< 복사 금지.
		QaJobExecutionToken& operator=(const QaJobExecutionToken&) = delete; ///< 복사 대입 금지.
		QaJobExecutionToken(QaJobExecutionToken&&) noexcept; ///< 이동 생성.
		QaJobExecutionToken& operator=(QaJobExecutionToken&&) noexcept; ///< 이동 대입.
		~QaJobExecutionToken(); ///< outstanding token을 실행 없이 파괴하면 retire한다.
	private:
		friend class QaJobExecutionBridge;
		struct Impl;
		explicit QaJobExecutionToken(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};

	/**
	 * @brief complete 검증을 통과해 Processor가 한 번 소비할 transient live execution이다.
	 * @details live pointer는 이 값 안에서만 유지하며 proof/receipt accessor만 공개한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaVerifiedJobExecution final
	{
	public:
		QaVerifiedJobExecution(const QaVerifiedJobExecution&) = delete; ///< 복사 금지.
		QaVerifiedJobExecution& operator=(const QaVerifiedJobExecution&) = delete; ///< 복사 대입 금지.
		QaVerifiedJobExecution(QaVerifiedJobExecution&&) noexcept; ///< 이동 생성.
		QaVerifiedJobExecution& operator=(QaVerifiedJobExecution&&) noexcept; ///< 이동 대입.
		~QaVerifiedJobExecution(); ///< transient live owner를 해제한다.
		/** @return sealed receipt. */ const QaValidatedJobExecutionReceipt& receipt() const;
		/** @return pointer-free execution proof. */ const QaJobExecutionProof& proof() const;
	private:
		friend class QaJobExecutionBridge;
		friend class QaResultProcessor;
		friend class QaExecutionBridgeInspection;
		struct Impl;
		explicit QaVerifiedJobExecution(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};

	/**
	 * @brief Session-bound PipelineJob 실행 검증기이다.
	 * @details Job input을 설정하거나 Job을 실행하지 않는다. Bridge는 run ID와 snapshot만 깊게 복사해
	 * Session 주소를 보존하지 않으며 prepare마다 현재 Session 참조를 다시 받는다.
	 * prepare의 stable diagnostic 우선순위는 `bridge.session-invalid`, `bridge.attempt-missing`,
	 * `bridge.attempt-state-invalid`, `bridge.input-incomplete`, `bridge.null-job`, `bridge.job-outstanding`,
	 * `bridge.snapshot-mismatch`, `bridge.graph-mismatch`, `bridge.target-mismatch`,
	 * `bridge.input-terminal-mismatch`, `bridge.provider-selector-invalid`, `bridge.role-input-type-invalid`,
	 * `bridge.audit-configuration-invalid` 순이다. prepare는 role terminal의 ID, ordinal, primary/accepted type,
	 * required/connectable descriptor를 감사하고 provider selector가 binding index 또는 optional 음수 sentinel과
	 * 일치하는지 먼저 검증한다. 이어 Acquisition이면서 DirectTerminal인 role의 현재 payload가 존재하면
	 * descriptor type을 terminal의 primary/accepted type과 대조한다. 해당 payload가 없으면 prepare는 실패시키지
	 * 않으며, AuditOnly와 Sequence/Provider selector payload에는 이 type 검사를 적용하지 않는다. AuditOnly Float
	 * 설정은 마지막에 live leaf parameter에서 캡처하며 없거나 타입이 다르면 `bridge.audit-configuration-invalid`이다.
	 * complete의 우선순위는 `bridge.token-invalid`, `bridge.token-wrong-owner`, `bridge.token-retired`,
	 * `bridge.job-identity-mismatch`, `bridge.result-identity-mismatch`, `bridge.graph-mismatch`,
	 * `bridge.child-count-mismatch`, `bridge.null-child-result`, `bridge.child-result-identity-mismatch`,
	 * `bridge.target-mismatch`, `bridge.status-layout-invalid`, selector read/type 실패의
	 * `bridge.provider-selector-invalid`, prepare snapshot 차이의 `bridge.provider-selector-mutated`,
	 * captured binding 재검증 실패의 두 번째 `bridge.provider-selector-invalid`,
	 * `bridge.direct-terminal-invalid`, `bridge.sequence-item-invalid`,
	 * `bridge.output-terminal-mismatch`, `bridge.output-missing`, `bridge.output-type-mismatch`,
	 * `bridge.output-wrapper-mismatch`, `bridge.input-terminal-mismatch`, `bridge.attestation-invalid` 순이다.
	 * complete는 direct terminal payload presence와 binding presence가 일치하는지, sequence terminal의
	 * provider item 수·index coverage가 binding과 일치하는지 검증한 뒤 post-run payload presence/type과 live identity를
	 * transient handle에 캡처한다. selector snapshot만 role ID, parameter ID, int 값의 pointer-free 값이며,
	 * prepare 이후 값을 바꿨다가 원복한 이력은 검출하지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobExecutionBridge final
	{
	public:
		QaJobExecutionBridge(const QaJobExecutionBridge&) = delete; ///< 복사 금지.
		QaJobExecutionBridge& operator=(const QaJobExecutionBridge&) = delete; ///< 복사 대입 금지.
		QaJobExecutionBridge(QaJobExecutionBridge&&) noexcept; ///< 이동 생성.
		QaJobExecutionBridge& operator=(QaJobExecutionBridge&&) noexcept; ///< 이동 대입.
		~QaJobExecutionBridge(); ///< outstanding token owner state를 해제한다.
		/** @param session Open Session. @return run ID와 snapshot을 깊게 복사한 Bridge. finalized이면 `bridge.session-finalized` 실패. */ static QaCreateResult<QaJobExecutionBridge> create(QaRecipeRunSession& session);
		/** @param session create 때와 같은 run ID/snapshot의 현재 Session. @param attemptId complete Executing attempt. @param job 고객이 실행할 live Job. @return terminal descriptor, provider selector, present acquisition-direct payload type, AuditOnly Float 설정 순으로 감사한 single-use token 또는 stable diagnostic. acquisition-direct payload가 없으면 prepare 자체는 실패하지 않는다. */ QaCreateResult<QaJobExecutionToken> prepare(QaRecipeRunSession& session, const std::string& attemptId, const std::shared_ptr<PipelineJob>& job);
		/** @param token prepare token. @param job 실행한 같은 Job. @param attestation caller 무변경 증언. @return 검증된 transient execution. token은 성공/실패 모두 소비된다. */ QaCreateResult<QaVerifiedJobExecution> complete(QaJobExecutionToken&& token, const std::shared_ptr<PipelineJob>& job, const QaCallerExecutionAttestation& attestation);
	private:
		friend class QaRun;
		QaCreateResult<QaJobExecutionToken> prepareTarget(QaRecipeRunSession& session,
			const std::string& attemptId, const std::shared_ptr<PipelineJob>& job,
			const QaRecipeExecutionJobSnapshot& snapshot, const QaInputBindingSet& inputBindings);
		struct Impl;
		explicit QaJobExecutionBridge(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
