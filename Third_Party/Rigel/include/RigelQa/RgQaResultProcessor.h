#pragma once

/**
 * @file RgQaResultProcessor.h
 * @brief 검증된 실행 결과를 pointer-free Observation과 receipt로 원자 commit한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaExecutionBridge.h"

#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class PipelineDataObject;
	class PipelineRunResult;

	/** @brief adapter extraction 결과 상태이다. @ingroup QaEnum */
	enum class QaObservationExtractionStatus : std::uint32_t { Succeeded, ///< Observation 생성.
		NotAvailable, ///< 정상적으로 값이 없음.
		Failed ///< 구조 또는 값 계약 실패.
	};

	/**
	 * @brief adapter 호출 동안만 유효한 read-only execution extraction context이다.
	 * @details 반환하는 Pipeline pointer는 `QaObservationAdapter::extract()` 호출이 끝날 때까지만
	 * 읽을 수 있으며 저장하거나 직렬화하면 안 된다. Analysis 구체 타입은 외부 adapter의 cpp에서만
	 * dynamic cast한다. receipt, binding, capability, snapshot 참조도 같은 호출 수명이며 adapter는 필요한
	 * 값을 반환할 `QaObservationSet`에 깊게 복사해야 한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaObservationExtractionContext final
	{
	public:
		QaObservationExtractionContext(const QaObservationExtractionContext&) = delete; ///< 복사 금지.
		QaObservationExtractionContext& operator=(const QaObservationExtractionContext&) = delete; ///< 복사 대입 금지.
		QaObservationExtractionContext(QaObservationExtractionContext&&) noexcept; ///< 호출 frame 내부 이동.
		QaObservationExtractionContext& operator=(QaObservationExtractionContext&&) noexcept; ///< 호출 frame 내부 이동 대입.
		~QaObservationExtractionContext(); ///< transient view 해제.
		/** @return sealed receipt와 proof. */ const QaValidatedJobExecutionReceipt& receipt() const;
		/** @return attempt input/acquisition snapshot. */ const QaInputBindingSet& inputBindings() const;
		/** @return target capability snapshot. */ const QaCapability& capability() const;
		/** @return exact execution Job snapshot. */ const QaRecipeExecutionJobSnapshot& jobSnapshot() const;
		/** @return verified target child result의 non-owning const view. 호출 수명 밖으로 보존하지 않는다. */ const PipelineRunResult* targetResult() const noexcept;
		/** @return verified result output의 non-owning const view 또는 null. 호출 수명 밖으로 보존하지 않는다. */ const PipelineDataObject* output() const noexcept;
		/** @param roleIndex capability role ordinal. @return verified post-run role payload의 non-owning const view 또는 null. @throws std::out_of_range 범위 밖 ordinal. */ const PipelineDataObject* roleInput(std::size_t roleIndex) const;
		/** @return role payload 개수. */ std::size_t roleInputCount() const noexcept;
		/** @param roleIndex capability role ordinal. @return prepare에서 캡처한 audit-only Float 구성값이 있으면 true. @throws std::out_of_range roleIndex가 role 범위를 벗어나면 발생한다. */ bool hasAuditConfiguredFloat(std::size_t roleIndex) const;
		/** @param roleIndex capability role ordinal. @return prepare에서 캡처한 audit-only Float 구성값. @throws std::out_of_range roleIndex가 role 범위를 벗어나면 발생한다. @throws std::logic_error 값이 없으면 발생한다. */ float auditConfiguredFloat(std::size_t roleIndex) const;
		/** @param roleId Runner가 같은 attempt의 선택 생산자 edge로 검증한 role ID. @return 직접 의존성 검증 여부. */ bool hasVerifiedDependencyRole(const std::string& roleId) const noexcept;
		/** @param roleId 검증된 직접 의존 role ID. @return 생산자 measurement 입력 snapshot. @throws std::logic_error role이 없으면 발생한다. */ const QaInputBindingSet& verifiedDependencyInputBindings(const std::string& roleId) const;
	private:
		friend class QaResultProcessor;
		struct Impl;
		explicit QaObservationExtractionContext(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};

	/** @brief invariant-bearing adapter extraction 값이다. @ingroup QaClass */
	class RIGELQA_API QaObservationExtractionResult final
	{
	public:
		QaObservationExtractionResult(const QaObservationExtractionResult& other); ///< 깊은 복사.
		QaObservationExtractionResult& operator=(const QaObservationExtractionResult& other); ///< 깊은 복사 대입.
		QaObservationExtractionResult(QaObservationExtractionResult&&) noexcept = default; ///< 이동.
		QaObservationExtractionResult& operator=(QaObservationExtractionResult&&) noexcept = default; ///< 이동 대입.
		/** @param observation 성공 Observation. @return Succeeded 결과. */ static QaCreateResult<QaObservationExtractionResult> succeeded(const QaObservationSet& observation);
		/** @param diagnostic NotAvailable diagnostic. @return NotAvailable 결과. */ static QaCreateResult<QaObservationExtractionResult> notAvailable(const QaDiagnostic& diagnostic);
		/** @param diagnostic Failed diagnostic. @return Failed 결과. */ static QaCreateResult<QaObservationExtractionResult> failed(const QaDiagnostic& diagnostic);
		/** @return 상태. */ QaObservationExtractionStatus status() const noexcept;
		/** @return Observation 존재 여부. */ bool hasObservationSet() const noexcept;
		/** @return Observation. @throws std::logic_error 성공이 아니면 발생한다. */ const QaObservationSet& observationSet() const;
		/** @return diagnostic 존재 여부. */ bool hasDiagnostic() const noexcept;
		/** @return diagnostic. @throws std::logic_error 성공이면 발생한다. */ const QaDiagnostic& diagnostic() const;
	private:
		QaObservationExtractionResult(QaObservationExtractionStatus status,
			std::unique_ptr<QaObservationSet> observation, std::unique_ptr<QaDiagnostic> diagnostic);
		QaObservationExtractionStatus status_;
		std::unique_ptr<QaObservationSet> observation_;
		std::unique_ptr<QaDiagnostic> diagnostic_;
	};

	/**
	 * @brief ToolType별 Observation extractor 확장점이다.
	 * @details Registry는 등록 시 `toolTypeId()` 값을 복사하므로 이후 adapter가 반환 문자열을 바꿔도
	 * lookup identity는 바뀌지 않는다. extract context와 그 live pointer는 호출 동안만 읽는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaObservationAdapter
	{
	public:
		virtual ~QaObservationAdapter(); ///< adapter 파괴.
		/** @return nonempty ToolTypeId. */ virtual const std::string& toolTypeId() const noexcept = 0;
	private:
		friend class QaResultProcessor;
		virtual QaObservationExtractionResult extract(const QaObservationExtractionContext& context) const = 0;
	};

	/** @brief adapter registry의 깊은 복사 lookup 값이다. @details 공개 create 확장점은 외부 adapter를 그대로 지원하고, default built-in 구성은 내부 factory가 소유한다. @ingroup QaClass */
	class RIGELQA_API QaObservationAdapterRegistry final
	{
	public:
		/** @param adapters 등록 순서 adapter. @return null, empty ID, duplicate 순 검증 결과. */ static QaCreateResult<QaObservationAdapterRegistry> create(const std::vector<std::shared_ptr<QaObservationAdapter>>& adapters);
		/** @return 내부에서 구성한 SNR, FFC, BPC, MTF, NPS, DQE, gCNR, dSNR, SRb, Lag built-in adapter registry. */ static QaCreateResult<QaObservationAdapterRegistry> createDefault();
		/** @param toolTypeId 조회 ID. @return 등록 여부. */ bool contains(const std::string& toolTypeId) const noexcept;
	private:
		friend class QaResultProcessor;
		QaObservationAdapterRegistry(std::vector<std::string> toolTypeIds, std::vector<std::shared_ptr<QaObservationAdapter>> adapters);
		const QaObservationAdapter* find(const std::string& toolTypeId) const noexcept;
		std::vector<std::string> toolTypeIds_;
		std::vector<std::shared_ptr<QaObservationAdapter>> adapters_;
	};

	/**
	 * @brief verified execution을 Session에 원자 commit하는 processor이다.
	 * @details record의 structural diagnostic 우선순위는 `processor.execution-invalid`,
	 * `processor.execution-drift`, `processor.result-identity-drift`, `processor.graph-drift`,
	 * `processor.child-count-drift`, `processor.null-child-result`, `processor.target-result-drift`,
	 * `processor.status-layout-drift`, `processor.status-drift`, `processor.output-terminal-drift`,
	 * `processor.output-identity-drift`, `processor.input-count-drift`,
	 * `processor.input-terminal-drift`, `processor.input-identity-drift` 순이다.
	 * built-in SNR adapter의 우선순위는 `adapter.target-mismatch`, `adapter.output-unverified`,
	 * `adapter.wrapper-mismatch`, `adapter.result-missing`, `adapter.snr-binding-count`,
	 * `adapter.binding-acquisition-invalid`, `adapter.metric-contract-drift`, `adapter.roi-invalid`,
	 * `adapter.input-type-mismatch` 순이다. built-in FFC adapter의 구조 진단 우선순위는
	 * `adapter.target-mismatch`, `adapter.output-unverified`, `adapter.wrapper-mismatch`,
	 * `adapter.result-missing`, `adapter.ffc-binding-count`, `adapter.binding-acquisition-invalid`,
	 * `adapter.metric-contract-drift`, `adapter.input-type-mismatch` 순이다. FFC non-uniformity의
	 * max-deviation, fail-ratio, fail-pixel-count는 독립 판정하고 passed만 max, ratio, count 순서의
	 * 첫 invalid reason을 공유한다. 다른 FFC metric도 고정된 validity/reason 우선순위를 적용하며
	 * set-level evidence는 실제 binding된 reference/low/high role ordinal과 각 linearity sequence item을
	 * 보존하고 ROI는 주장하지 않는다.
	 * built-in BPC adapter의 구조 진단 우선순위는 `adapter.target-mismatch`,
	 * `adapter.output-unverified`, `adapter.wrapper-mismatch`, `adapter.result-missing`,
	 * `adapter.bpc-binding-count`, `adapter.binding-acquisition-invalid`,
	 * `adapter.metric-contract-drift`, `adapter.input-type-mismatch` 순이다. BPC는 unique 불량 화소 수를
	 * 영상 면적으로 나눈 ratio와 분류·공간 count를 기록하고 non-uniform/noisy는 NotSupported로,
	 * lag binding이 없으면 lagging만 NotMeasured로 기록한다. evidence는 실제 binding된
	 * reference/offset/lag-classification role ordinal만 보존하고 ROI는 주장하지 않는다.
	 * MTF와 NPS adapter는 target/output/wrapper/result, 단일 binding/acquisition, metric 계약,
	 * effective ROI, typed result 구조, Image2D 입력 순서로 검증한다. MTF는 다섯 정적 metric,
	 * NPS는 선택된 normalization의 세 metric과 선택되지 않은 normalization의 세 NotMeasured metric만
	 * 기록하며 곡선 배열은 Observation에 복사하지 않는다. evidence ROI는 analyzer가 기록한 실제
	 * clipping 완료 ROI와 정확히 같다.
	 * adapter 또는 Session validator 실패 시 Session은 변경되지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaResultProcessor final
	{
	public:
		/** @param registry immutable adapter registry. @return registry를 깊게 복사한 processor. */ static QaCreateResult<QaResultProcessor> create(const QaObservationAdapterRegistry& registry);
		/** @param session 현재 Open Session. @param execution 한 번 소비할 verified execution. @return receipt/proof/diagnostic/Observation atomic commit 결과. execution은 성공/실패 모두 소비된다. */ QaCreateResult<bool> record(QaRecipeRunSession& session, QaVerifiedJobExecution&& execution);
		/** @param session 현재 Open Session. @param execution 한 번 소비할 verified execution. @param verifiedDependencies Runner가 live edge와 같은 attempt 생산자 provenance를 검증한 직접 의존 증거. @return atomic commit 결과. */ QaCreateResult<bool> record(QaRecipeRunSession& session, QaVerifiedJobExecution&& execution, const std::vector<QaDependencyExecutionProof>& verifiedDependencies);
		/** @param session 기록을 마칠 Session. @return pointer-free QaRunRecord 또는 Session validator diagnostic. 성공값은 Session과 모든 Pipeline owner 해제 뒤에도 독립 유효하다. */ QaCreateResult<QaRunRecord> finalize(QaRecipeRunSession& session);
	private:
		explicit QaResultProcessor(QaObservationAdapterRegistry registry);
		QaObservationAdapterRegistry registry_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
