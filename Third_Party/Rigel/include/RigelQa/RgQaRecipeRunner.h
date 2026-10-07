#pragma once

/**
 * @file RgQaRecipeRunner.h
 * @brief QA Recipe 준비와 동기 실행을 고객용 네 단계 Facade로 제공한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaResultProcessor.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class PipelineJob;
	class PipelineRecipe;
	class PipelineToolRegistry;
	class QaRecipeRunnerInspection;
	class QaRun;

	/**
	 * @brief 준비할 Recipe Job과 observation target 선택 방식을 나타낸다.
	 * @details 자동 선택은 availability와 무관한 top-level ObservationReady 후보가 정확히 하나일
	 * 때만 가능하다. 복수 후보가 있는 Job은 target node ID를 명시해야 한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaPreparedJob final
	{
	public:
		/** @param jobIndex Recipe의 zero-based Job index. @return 유일한 top-level ObservationReady Tool을 자동 선택하는 값. */
		static QaPreparedJob autoTarget(std::uint32_t jobIndex) noexcept;
		/** @param jobIndex Recipe의 zero-based Job index. @param targetToolNodeId 명시할 nonzero ToolNodeId. @return 명시 target 값. */
		static QaPreparedJob target(std::uint32_t jobIndex, std::uint64_t targetToolNodeId) noexcept;
		/** @param jobIndex Recipe Job index. @param targetToolName 현재 정규화 이름. @return 이름 하나를 준비하는 값. */
		static QaPreparedJob target(std::uint32_t jobIndex, std::string targetToolName);
		/** @param jobIndex Recipe Job index. @param targetToolNames Job 순서로 canonicalize할 현재 이름 목록. @return 복수 target 준비 값. */
		static QaPreparedJob targets(std::uint32_t jobIndex, std::vector<std::string> targetToolNames);
		/** @return Recipe Job index. */ std::uint32_t jobIndex() const noexcept;
		/** @return 자동 target 선택이면 true. */ bool usesAutoTarget() const noexcept;
		/** @return 명시 target node ID. 자동 선택이면 0. */ std::uint64_t targetToolNodeId() const noexcept;
		/** @return 이름 기반 target 목록. */ const std::vector<std::string>& targetToolNames() const noexcept;
	private:
		QaPreparedJob(std::uint32_t jobIndex, bool automatic, std::uint64_t targetToolNodeId,
			std::vector<std::string> targetToolNames) noexcept;
		std::uint32_t jobIndex_;
		bool automatic_;
		std::uint64_t targetToolNodeId_;
		std::vector<std::string> targetToolNames_;
	};

	/**
	 * @brief boolean flag 없이 한 execution input binding을 만드는 값이다.
	 * @details role ordinal과 acquisition ID를 공통으로 보존하고, factory 이름에 따라 provider/sequence
	 * item index와 elapsed milliseconds의 존재 여부를 명시한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunInput final
	{
	public:
		/** @param roleId capability의 안정 role ID. @param ordinal role 내부 zero-based ordinal.
		 * @param acquisitionId run acquisition UUID. @return direct-terminal binding. */
		static QaRunInput direct(std::string roleId,
			std::uint32_t ordinal, std::string acquisitionId);
		/** @param roleId capability의 안정 role ID. @param ordinal role 내부 zero-based ordinal.
		 * @param acquisitionId run acquisition UUID. @param providerItemIndex provider의 zero-based item index.
		 * @return provider item binding. */
		static QaRunInput providerItem(std::string roleId,
			std::uint32_t ordinal, std::string acquisitionId, std::uint32_t providerItemIndex);
		/** @param roleId capability의 sequence role ID. @param ordinal role 내부 zero-based ordinal.
		 * @param acquisitionId run acquisition UUID. @param sequenceItemIndex sequence의 zero-based item index.
		 * @return sequence item binding. */
		static QaRunInput sequenceItem(std::string roleId,
			std::uint32_t ordinal, std::string acquisitionId, std::uint32_t sequenceItemIndex);
		/** @param roleId capability의 안정 role ID. @param ordinal role 내부 zero-based ordinal.
		 * @param acquisitionId run acquisition UUID. @param elapsedMs 기준 촬영으로부터의 경과 시간(ms).
		 * @return elapsed-time direct binding. */
		static QaRunInput timed(std::string roleId,
			std::uint32_t ordinal, std::string acquisitionId, double elapsedMs);
		/** @param roleId capability의 안정 role ID. @param ordinal role 내부 zero-based ordinal.
		 * @param acquisitionId run acquisition UUID. @param providerItemIndex provider의 zero-based item index.
		 * @param elapsedMs 기준 촬영으로부터의 경과 시간(ms). @return elapsed-time provider item binding. */
		static QaRunInput timedProviderItem(std::string roleId,
			std::uint32_t ordinal, std::string acquisitionId, std::uint32_t providerItemIndex, double elapsedMs);
		/** @return role ID. */ const std::string& roleId() const noexcept;
		/** @return role 내부 ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return acquisition UUID. */ const std::string& acquisitionId() const noexcept;
		/** @return provider/sequence 공통 item index 감사값 존재 여부. */ bool hasProviderItemIndex() const noexcept;
		/** @return provider/sequence 공통 item index 감사값 또는 0. */ std::uint32_t providerItemIndex() const noexcept;
		/** @return elapsed milliseconds 존재 여부. */ bool hasElapsedMs() const noexcept;
		/** @return elapsed milliseconds 또는 0. */ double elapsedMs() const noexcept;
	private:
		QaRunInput(std::string roleId, std::uint32_t ordinal, std::string acquisitionId,
			bool hasProviderItemIndex, std::uint32_t providerItemIndex,
			bool hasElapsedMs, double elapsedMs);
		std::string roleId_;
		std::uint32_t ordinal_;
		std::string acquisitionId_;
		bool hasProviderItemIndex_;
		std::uint32_t providerItemIndex_;
		bool hasElapsedMs_;
		double elapsedMs_;
	};

	/**
	 * @brief 이름을 한 번 해석해 NodeId에 고정한 target 전용 실행 입력이다.
	 * @details 이 값 생성 뒤 rename 또는 이름 재사용이 발생해도 target은 바뀌지 않는다.
	 * 입력과 source를 깊게 소유하지만 생성한 `QaRun`의 scope ID에 묶이므로 다른 Run의 execute에 전달하면 거부된다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaTargetRunInputs final
	{
	public:
		/** @return Recipe Job index. */ std::uint32_t jobIndex() const noexcept;
		/** @return 준비된 nonzero ToolNodeId. */ std::uint64_t targetToolNodeId() const noexcept;
		/** @return 깊게 복사한 role 입력. */ const std::vector<QaRunInput>& inputs() const noexcept;
		/** @return 이름 해석 시 고정한 package/Job/NodeId source selector. 참조 수명은 이 값까지이다. */
		const QaObservationSourceSelector& sourceSelector() const noexcept;
		/** @param sha256 target 계산 protocol canonical digest. @return 이 target에 고정한 protocol entry 또는 digest 진단. */
		QaCreateResult<QaCalculationProtocolEntry> calculationProtocol(std::string sha256) const;
	private:
		friend class QaRun;
		QaTargetRunInputs(std::uint32_t jobIndex, std::uint64_t targetToolNodeId,
			std::vector<QaRunInput> inputs, std::string ownerScopeId,
			QaObservationSourceSelector sourceSelector);
		std::uint32_t jobIndex_;
		std::uint64_t targetToolNodeId_;
		std::vector<QaRunInput> inputs_;
		std::string ownerScopeId_;
		QaObservationSourceSelector sourceSelector_;
	};

	/** @brief 고객용 Run lifecycle이다. @ingroup QaEnum */
	enum class QaRunLifecycle : std::uint32_t
	{
		Open, ///< 실행, 결과 기록과 finish가 가능하다.
		Finished, ///< finish 성공 뒤 봉인되었다.
		Poisoned ///< attempt 복구 실패로 더 이상 사용할 수 없다.
	};

	/**
	 * @brief package 단위로 준비해 여러 Run에서 재사용하는 QA Recipe 실행기이다.
	 * @details selected exact PipelineJob shared owner와 pointer-free snapshot, adapter registry 값을 보존한다.
	 * registry의 ID/vector 값은 복사하고 adapter 객체는 `std::shared_ptr`로 공동 소유한다.
	 * 같은 Runner는 mutex로 한 active Run만 허용한다. 서로 다른 Runner의 같은 live Job 병렬 실행은
	 * 지원하지 않는다.
	 * @code{.cpp}
	 * auto prepared = rg::QaRecipeRunner::prepare(expectedIdentity, actualIdentity,
	 *     recipe.get(), registry.get(), { rg::QaPreparedJob::autoTarget(0) });
	 * auto runner = std::move(prepared).takeValue();
	 * auto opened = runner.beginRun({ 0 }, { acquisition }, "qa-run-1");
	 * auto run = std::move(opened).takeValue();
	 * auto attempt = run.execute(0, {
	 *     rg::QaRunInput::direct("snr.image", 0, acquisition.acquisitionId()) });
	 * auto record = run.finish();
	 * @endcode
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRecipeRunner final
	{
	public:
		QaRecipeRunner(const QaRecipeRunner&) = delete; ///< 복사 금지.
		QaRecipeRunner& operator=(const QaRecipeRunner&) = delete; ///< 복사 대입 금지.
		/** @param other lease state와 retained owner를 넘길 Runner. 이동 후 other는 사용할 수 없다. */
		QaRecipeRunner(QaRecipeRunner&& other) noexcept;
		/** @param other lease state와 retained owner를 넘길 Runner. 기존 Runner state를 해제한 뒤 이전한다.
		 * @return 이동 대입된 현재 Runner. 이동 후 other는 사용할 수 없다. */
		QaRecipeRunner& operator=(QaRecipeRunner&& other) noexcept;
		~QaRecipeRunner(); ///< retained Job과 lease owner를 해제한다.
		/**
		 * @param expectedIdentity 배포 계약이 제공한 expected package identity.
		 * @param actualIdentity loader가 제공한 actual package identity.
		 * @param recipe 호출 중 읽고 selected exact Job owner만 보존할 Recipe.
		 * @param toolRegistry 호출 중 감사할 Tool registry.
		 * @param preparedJobs 준비할 Job과 target 선택 목록.
		 * @return built-in ObservationReady adapter를 사용하는 Runner 또는 첫 진단.
		 */
		static QaCreateResult<QaRecipeRunner> prepare(const QaRecipeContentIdentity& expectedIdentity,
			const QaRecipeContentIdentity& actualIdentity, const PipelineRecipe* recipe,
			const PipelineToolRegistry* toolRegistry, const std::vector<QaPreparedJob>& preparedJobs);
		/**
		 * @param expectedIdentity 배포 계약이 제공한 expected package identity.
		 * @param actualIdentity loader가 제공한 actual package identity.
		 * @param recipe 호출 중 읽고 selected exact Job owner만 보존할 Recipe.
		 * @param toolRegistry 호출 중 감사할 Tool registry.
		 * @param preparedJobs 준비할 Job과 target 선택 목록.
		 * @param adapterRegistry ID/vector registry 값을 복사하고 adapter 객체는 shared_ptr로 공동 소유할 registry.
		 * @return 사용자 registry를 사용하는 Runner 또는 첫 진단.
		 */
		static QaCreateResult<QaRecipeRunner> prepare(const QaRecipeContentIdentity& expectedIdentity,
			const QaRecipeContentIdentity& actualIdentity, const PipelineRecipe* recipe,
			const PipelineToolRegistry* toolRegistry, const std::vector<QaPreparedJob>& preparedJobs,
			const QaObservationAdapterRegistry& adapterRegistry);
		/** @return 준비 시점의 pointer-free execution snapshot. */
		const QaRecipeExecutionSnapshot& executionSnapshot() const noexcept;
		/**
		 * @param jobIndex prepared Job.
		 * @param toolName strict UTF-8인 현재 Pipeline 이름. trim/case 정규화로 조회한다.
		 * @return 이름을 한 번 해석해 깊게 소유한 package/Job/NodeId source.
		 * @details 호출 때 Job의 모든 top-level Tool 현재 이름을 다시 감사한다. 이름 중복, 준비 뒤 graph drift,
		 * 준비되지 않은 target은 거부한다. source는 같은 metric/protocol/acquisition 물리 키와 독립인 식별 축이다.
		 */
		QaCreateResult<QaObservationSourceSelector> sourceForTool(std::uint32_t jobIndex,
			std::string toolName) const;
		/**
		 * @param jobIndex prepared Job.
		 * @param toolName strict UTF-8인 현재 Pipeline 이름. trim/case 정규화로 조회한다.
		 * @param sha256 64자리 lowercase SHA-256 계산 protocol digest.
		 * @return 준비된 target NodeId에 고정한 context entry.
		 * @details source factory와 같은 현재 이름/graph 감사를 수행한다. 반환값은 beginRun의 QaRunContext에
		 * 넣을 수 있도록 Runner와 독립적으로 값을 소유한다.
		 */
		QaCreateResult<QaCalculationProtocolEntry> protocolForTool(std::uint32_t jobIndex,
			std::string toolName, std::string sha256) const;
		/**
		 * @param selectedJobIndices 이번 Run에 포함할 prepared Job index.
		 * @param acquisitions run-scoped acquisition snapshots.
		 * @param externalRunId 비어 있거나 strict identity인 외부 Run ID.
		 * @return active-run lease를 소유하는 Open Run 또는 `runner.run-active` 등 첫 진단.
		 * @details 성공한 Run은 이 호출 시점의 시스템 UTC Unix milliseconds를 시작 시각으로 보존한다.
		 */
		QaCreateResult<QaRun> beginRun(const std::vector<std::uint32_t>& selectedJobIndices,
			std::vector<QaAcquisitionEntry> acquisitions, std::string externalRunId);
		/**
		 * @param selectedJobIndices 이번 Run에 포함할 prepared Job index.
		 * @param acquisitions Run 범위에서 깊게 복사해 소유할 acquisition snapshot.
		 * @param externalRunId 비어 있거나 strict identity인 외부 Run ID.
		 * @param context RunRecord까지 깊게 복사해 전파할 비교 context.
		 * @return context를 소유하고 active-run lease를 유지하는 Open Run 또는 기본 overload와 동일한 첫 진단.
		 * @details 성공한 Run은 이 호출 시점의 시스템 UTC Unix milliseconds를 시작 시각으로 보존한다.
		 */
		QaCreateResult<QaRun> beginRun(const std::vector<std::uint32_t>& selectedJobIndices,
			std::vector<QaAcquisitionEntry> acquisitions, std::string externalRunId,
			const QaRunContext& context);
	private:
		friend class QaRun;
		struct Impl;
		explicit QaRecipeRunner(std::unique_ptr<Impl> impl);
		QaCreateResult<QaRun> beginRunImpl(const std::vector<std::uint32_t>& selectedJobIndices,
			std::vector<QaAcquisitionEntry> acquisitions, std::string externalRunId,
			const QaRunContext* context);
		std::unique_ptr<Impl> impl_;
	};

	/**
	 * @brief 한 QA Run의 exact Job 실행과 pointer-free 이력을 관리하는 move-only Facade이다.
	 * @details execute는 attempt/caller ID 생성, binding, Bridge prepare, PipelineJob::run 정확히 한 번,
	 * attestation, Bridge complete와 Processor commit을 동기적으로 수행한다. `PipelineJob::run()`
	 * 반환부터 내부 Bridge/Processor/adapter commit 완료까지 Job, Tool, input,
	 * result와 typed field를 계약 밖에서 변경하지 않는 것은 호출자 책임이다. Lag target은 shutdown
	 * acquisition timing을 X-ray OFF 기준 signed ms로 변환해 실행 중에만 exact LagTool에 설정하며,
	 * 결과 기록 뒤 실행 전 timing 상태로 복원한다. 복원 실패는 Run을 Poisoned로 전환한다.
	 * finish 성공 뒤에는 retained Job 접근과 모든 mutation을 거부한다. attempt 복구 실패 뒤에는
	 * Poisoned가 되어 `run.recovery-failed`만 반환하며 destructor가 Runner lease를 해제한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRun final
	{
	public:
		QaRun(const QaRun&) = delete; ///< 복사 금지.
		QaRun& operator=(const QaRun&) = delete; ///< 복사 대입 금지.
		/** @param other active lease와 run-scoped state를 넘길 Run. 이동 후 other는 사용할 수 없다. */
		QaRun(QaRun&& other) noexcept;
		/** @param other active lease와 run-scoped state를 넘길 Run. 현재 Run이 lease를 소유하면 먼저
		 * 정확히 한 번 해제한 뒤 other의 lease를 이전한다. @return 이동 대입된 현재 Run. */
		QaRun& operator=(QaRun&& other) noexcept;
		~QaRun(); ///< Open/Poisoned Run의 active lease를 정확히 한 번 해제한다.
		/** @return Open, Finished 또는 Poisoned. */ QaRunLifecycle lifecycle() const noexcept;
		/** @return 현재 pointer-free attempt history. */ const std::vector<QaJobAttempt>& attempts() const noexcept;
		/** @param jobIndex 이번 Run에 선택한 Recipe Job index. @return Open 상태의 exact retained Job handle. */
		QaCreateResult<std::shared_ptr<PipelineJob>> job(std::uint32_t jobIndex) const;
		/** @param jobIndex 선택 Job. @param toolName 호출 시점의 현재 정규화 Tool 이름. @param inputs target role 입력. @return 이름을 준비된 NodeId와 이 Run의 owner scope에 한 번 고정한 불변 입력. @details 호출 때 Job의 모든 현재 이름과 graph를 다시 감사하며 다른 Run에 전달하면 거부한다. */
		QaCreateResult<QaTargetRunInputs> inputsForTool(std::uint32_t jobIndex,
			std::string toolName, const std::vector<QaRunInput>& inputs) const;
		/** @param jobIndex 단일 target으로 준비한 선택 Job. @param inputs complete named bindings. @return root Job 성공과 adapter 완료까지 검증한 terminal pointer-free attempt snapshot 또는 attempt 전 검증/Poisoned 진단. @details 현재 target 이름을 다시 해석한 scoped 경로로 실행한다. Lag timing 적용·복원 실패는 각각 `run.lag-timing-apply-failed`, `run.lag-timing-restore-failed`로 보고한다. */
		QaCreateResult<QaJobAttempt> execute(std::uint32_t jobIndex,
			const std::vector<QaRunInput>& inputs);
		/** @param jobIndex 선택 Job. @param targetInputs 이 Run에서 준비된 모든 target의 입력. @return Job을 정확히 한 번 실행한 target별 측정 attempt. @details 입력 순서와 관계없이 준비된 Job target 순서로 기록한다. target 하나라도 Cached이면 해당 attempt 전체를 새 Observation으로 채택하지 않는다. 호출자는 `job()`으로 받은 Job의 `invalidateRunCache()`를 호출한 뒤 전체 Job을 다시 실행해야 한다. */
		QaCreateResult<QaJobAttempt> execute(std::uint32_t jobIndex,
			const std::vector<QaTargetRunInputs>& targetInputs);
		/**
		 * @param jobIndex 선택 Job.
		 * @param inputs complete named bindings.
		 * @param terminalState Failed 또는 Canceled.
		 * @param diagnostics 하나 이상인 안정 진단.
		 * @return Job 실행 없이 기록한 pointer-free attempt snapshot 또는 attempt 전 검증 진단.
		 */
		QaCreateResult<QaJobAttempt> recordOutcome(std::uint32_t jobIndex,
			const std::vector<QaRunInput>& inputs, QaAttemptState terminalState,
			const std::vector<QaDiagnosticSpec>& diagnostics);
		/** @return pointer-free RunRecord. @details 성공 시 호출 시점의 시스템 UTC Unix milliseconds를 완료 시각으로 기록하며, 시스템 시계가 시작 시각보다 뒤로 이동했으면 완료 시각을 시작 시각으로 clamp한다. 성공 뒤 lease를 해제하며 재호출은 `run.finished`이다. 실패하면 Open 상태를 보존한다. */
		QaCreateResult<QaRunRecord> finish();
	private:
		friend class QaRecipeRunner;
		friend class QaRecipeRunnerInspection;
		struct Impl;
		explicit QaRun(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
