#pragma once

/**
 * @file RgQaRecipeExecutionDefinition.h
 * @brief Recipe 실행 대상을 값으로 지목하고 live 구조를 독립 snapshot으로 캡처한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaCapabilityCatalog.h"

#include <cstdint>
#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class PipelineRecipe;
	class PipelineToolRegistry;

	/**
	 * @brief Definition factory가 받는 ordered Tool fingerprint 항목이다.
	 * @ingroup QaClass
	 */
	struct QaToolFingerprintEntrySpec final
	{
		std::uint64_t toolNodeId = 0; ///< 0이 아닌 stable Pipeline ToolNodeId.
		std::string toolTypeId; ///< exact Tool type drift assertion.
	};

	/**
	 * @brief Definition factory가 받는 semantic role endpoint 항목이다.
	 * @ingroup QaClass
	 */
	struct QaRoleEndpointSpec final
	{
		std::string roleId; ///< capability의 stable role ID.
		std::uint64_t targetToolNodeId = 0; ///< Phase 0에서는 observation target과 같아야 한다.
		std::string terminalId; ///< target input terminal ID.
		QaInputSelectorKind selectorKind = QaInputSelectorKind::DirectTerminal; ///< 직접 terminal, provider parameter 또는 sequence item.
		std::string parameterId; ///< provider parameter selector이면 leaf Int parameter ID, DirectTerminal/SequenceItem이면 빈 문자열.
	};

	/** @brief 한 Job 안의 측정 target 정의 입력이다. @ingroup QaClass */
	struct QaSelectedToolExecutionSpec final
	{
		std::uint64_t observationTargetNodeId = 0; ///< target NodeId.
		std::vector<QaRoleEndpointSpec> roleEndpoints; ///< target capability role endpoint.
	};

	/**
	 * @brief 선택 Job 하나의 Definition 입력이다.
	 * @ingroup QaClass
	 */
	struct QaSelectedJobExecutionSpec final
	{
		std::uint32_t jobIndex = 0; ///< Recipe의 zero-based Job index.
		std::vector<QaToolFingerprintEntrySpec> toolFingerprint; ///< 전체 top-level Tool의 ordered fingerprint.
		std::uint64_t observationTargetNodeId = 0; ///< measurement capability를 소유한 target node.
		std::vector<QaRoleEndpointSpec> roleEndpoints; ///< capability role ordinal과 같은 exact endpoint 목록.
		std::vector<QaSelectedToolExecutionSpec> targets; ///< 복수 target. 비어 있으면 기존 단일 필드를 사용한다.
	};

	/**
	 * @brief RecipeExecutionDefinition factory 입력이다.
	 * @ingroup QaClass
	 */
	struct QaRecipeExecutionDefinitionSpec final
	{
		const QaRecipeContentIdentity* recipeIdentity = nullptr; ///< 호출 중만 읽는 expected package content identity.
		std::uint32_t expectedRecipeJobCount = 0; ///< Recipe 전체 Job 개수 assertion.
		std::vector<QaSelectedJobExecutionSpec> selectedJobs; ///< 비어 있지 않은 선택 Job 목록.
	};

	/**
	 * @brief 검증된 ordered Tool fingerprint 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaToolFingerprintEntry final
	{
	public:
		/** @return 0이 아닌 ToolNodeId. */ std::uint64_t toolNodeId() const noexcept;
		/** @return exact Tool type ID. */ const std::string& toolTypeId() const noexcept;
	private:
		friend class QaRecipeExecutionDefinition;
		QaToolFingerprintEntry(std::uint64_t toolNodeId, std::string toolTypeId);
		std::uint64_t toolNodeId_;
		std::string toolTypeId_;
	};

	/**
	 * @brief 검증된 semantic role endpoint 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRoleEndpoint final
	{
	public:
		/** @return stable role ID. */ const std::string& roleId() const noexcept;
		/** @return target ToolNodeId. */ std::uint64_t targetToolNodeId() const noexcept;
		/** @return target terminal ID. */ const std::string& terminalId() const noexcept;
		/** @return selector kind. */ QaInputSelectorKind selectorKind() const noexcept;
		/** @return provider parameter 존재 여부. DirectTerminal/SequenceItem이면 false. */ bool hasParameterId() const noexcept;
		/** @return provider parameter ID. DirectTerminal/SequenceItem이면 빈 문자열. */ const std::string& parameterId() const noexcept;
	private:
		friend class QaRecipeExecutionDefinition;
		QaRoleEndpoint(std::string roleId, std::uint64_t targetToolNodeId, std::string terminalId,
			QaInputSelectorKind selectorKind, std::string parameterId);
		std::string roleId_;
		std::uint64_t targetToolNodeId_;
		std::string terminalId_;
		QaInputSelectorKind selectorKind_;
		std::string parameterId_;
	};

	/**
	 * @brief 선택 Job 하나의 immutable 실행 정의이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaSelectedJobExecutionDefinition final
	{
	public:
		/** @return Recipe Job index. */ std::uint32_t jobIndex() const noexcept;
		/** @return ordered full top-level fingerprint. */ const std::vector<QaToolFingerprintEntry>& toolFingerprint() const noexcept;
		/** @return 단일 observation target node. @throws std::logic_error target이 둘 이상이면 발생한다. */ std::uint64_t observationTargetNodeId() const;
		/** @return 단일 target의 capability ordinal 순 endpoint. @throws std::logic_error target이 둘 이상이면 발생한다. */ const std::vector<QaRoleEndpoint>& roleEndpoints() const;
		/** @return 단일 target measurement capability의 deep copy. @throws std::logic_error target이 둘 이상이면 발생한다. */ const QaCapability& capability() const;
		/** @return Job 순서의 target 정의. */ const std::vector<class QaSelectedToolExecutionDefinition>& targets() const noexcept;
	private:
		friend class QaRecipeExecutionDefinition;
		friend class QaRecipeExecutionSnapshot;
		QaSelectedJobExecutionDefinition(std::uint32_t jobIndex,
			std::vector<QaToolFingerprintEntry> fingerprint, std::uint64_t targetNodeId,
			std::vector<QaRoleEndpoint> endpoints, QaCapability capability,
			std::vector<class QaSelectedToolExecutionDefinition> targets);
		std::uint32_t jobIndex_;
		std::vector<QaToolFingerprintEntry> fingerprint_;
		std::uint64_t targetNodeId_;
		std::vector<QaRoleEndpoint> endpoints_;
		QaCapability capability_;
		std::vector<class QaSelectedToolExecutionDefinition> targets_;
	};

	/** @brief Job 내부 하나의 측정 target 정의이다. @ingroup QaClass */
	class RIGELQA_API QaSelectedToolExecutionDefinition final
	{
	public:
		/** @return target NodeId. */ std::uint64_t observationTargetNodeId() const noexcept;
		/** @return target role endpoint. */ const std::vector<QaRoleEndpoint>& roleEndpoints() const noexcept;
		/** @return target capability. */ const QaCapability& capability() const noexcept;
	private:
		friend class QaRecipeExecutionDefinition;
		friend class QaRecipeExecutionSnapshot;
		QaSelectedToolExecutionDefinition(std::uint64_t nodeId, std::vector<QaRoleEndpoint> endpoints,
			QaCapability capability);
		std::uint64_t nodeId_;
		std::vector<QaRoleEndpoint> endpoints_;
		QaCapability capability_;
	};

	/**
	 * @brief Recipe identity와 실행 대상 structural assertion을 보존하는 immutable 값이다.
	 * @ingroup QaClass
	 * @details 실패 precedence는 `definition.empty-jobs`, `definition.recipe-job-count-invalid`,
	 * `definition.job-index-invalid`, `definition.duplicate-job`,
	 * `definition.invalid-tool-node`, `definition.duplicate-tool-node`, `definition.tool-type-invalid`,
	 * `definition.observation-target-missing`, `definition.capability-missing`,
	 * `definition.role-set-mismatch`, `definition.endpoint-target-mismatch`, `definition.endpoint-invalid` 순이다.
	 * Catalog와 입력 포인터를 보존하지 않으며 성공 값은 독립적으로 복사할 수 있다.
	 * @code{.cpp}
	 * QaSelectedJobExecutionSpec job;
	 * job.jobIndex = 0;
	 * job.toolFingerprint.push_back({nodeId, "rigel.pipeline.image2dSnr"});
	 * job.observationTargetNodeId = nodeId;
	 * job.roleEndpoints.push_back({"snr.image", nodeId, "image",
	 *     QaInputSelectorKind::DirectTerminal, ""});
	 * QaRecipeExecutionDefinitionSpec spec;
	 * spec.recipeIdentity = &identity;
	 * spec.expectedRecipeJobCount = 1;
	 * spec.selectedJobs.push_back(job);
	 * auto definition = QaRecipeExecutionDefinition::create(catalog, spec);
	 * @endcode
	 */
	class RIGELQA_API QaRecipeExecutionDefinition final
	{
	public:
		/** @param catalog 감사 완료 catalog. @param spec identity, Job count, 선택 Job과 endpoint assertion. @return 첫 `definition.*` 실패 또는 deep-copy 정의. */
		static QaCreateResult<QaRecipeExecutionDefinition> create(const QaCapabilityCatalog& catalog,
			const QaRecipeExecutionDefinitionSpec& spec);
		/** @return expected recipe content identity. */ const QaRecipeContentIdentity& recipeIdentity() const noexcept;
		/** @return expected Recipe 전체 Job 개수. */ std::uint32_t expectedRecipeJobCount() const noexcept;
		/** @return 입력 순서를 보존한 선택 Job 정의. */ const std::vector<QaSelectedJobExecutionDefinition>& selectedJobs() const noexcept;
	private:
		QaRecipeExecutionDefinition(QaRecipeContentIdentity identity, std::uint32_t jobCount,
			std::vector<QaSelectedJobExecutionDefinition> selectedJobs);
		QaRecipeContentIdentity identity_;
		std::uint32_t jobCount_;
		std::vector<QaSelectedJobExecutionDefinition> selectedJobs_;
	};

	/**
	 * @brief snapshot이 선택한 result output descriptor 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaResultTerminalSnapshot final
	{
	public:
		/** @return output ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return terminal ID. */ const std::string& id() const noexcept;
		/** @return primary data type. */ const std::string& primaryDataType() const noexcept;
		/** @return accepted data type 순서. */ const std::vector<std::string>& acceptedDataTypes() const noexcept;
		/** @return required flag. */ bool required() const noexcept;
		/** @return connectable flag. */ bool connectable() const noexcept;
	private:
		friend class QaRecipeExecutionSnapshot;
		QaResultTerminalSnapshot(std::uint32_t ordinal, std::string id, std::string primaryDataType,
			std::vector<std::string> acceptedDataTypes, bool required, bool connectable);
		std::uint32_t ordinal_;
		std::string id_;
		std::string primaryDataType_;
		std::vector<std::string> acceptedDataTypes_;
		bool required_;
		bool connectable_;
	};

	/**
	 * @brief capability role에 결합된 audited input terminal descriptor이다.
	 * @details role 순서와 terminal ordinal, ID, primary/accepted data type, required/connectable을
	 * execution snapshot에 깊게 복사한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaInputTerminalSnapshot final
	{
	public:
		/** @return capability role ID. */ const std::string& roleId() const noexcept;
		/** @return live input terminal ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return terminal ID. */ const std::string& id() const noexcept;
		/** @return primary data type. */ const std::string& primaryDataType() const noexcept;
		/** @return accepted data types in exact order. */ const std::vector<std::string>& acceptedDataTypes() const noexcept;
		/** @return required flag. */ bool required() const noexcept;
		/** @return connectable flag. */ bool connectable() const noexcept;
	private:
		friend class QaRecipeExecutionSnapshot;
		QaInputTerminalSnapshot(std::string roleId, std::uint32_t ordinal, std::string id,
			std::string primaryDataType, std::vector<std::string> acceptedDataTypes,
			bool required, bool connectable);
		std::string roleId_;
		std::uint32_t ordinal_;
		std::string id_;
		std::string primaryDataType_;
		std::vector<std::string> acceptedDataTypes_;
		bool required_;
		bool connectable_;
	};

	/**
	 * @brief 선택 Job 하나의 실행 snapshot 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRecipeExecutionTargetSnapshot final
	{
	public:
		/** @return canonical target identity. */ const QaToolTargetIdentity& targetIdentity() const noexcept;
		/** @return target capability. */ const QaCapability& capability() const noexcept;
		/** @return verified role endpoints. */ const std::vector<QaRoleEndpoint>& roleEndpoints() const noexcept;
		/** @return result terminal. */ const QaResultTerminalSnapshot& resultTerminal() const noexcept;
		/** @return input terminal descriptors. */ const std::vector<QaInputTerminalSnapshot>& inputTerminals() const noexcept;
		/** @return 준비 시점 Tool 이름. */ const std::string& preparedToolName() const noexcept;
		/** @return availability. */ bool available() const noexcept;
	private:
		friend class QaRecipeExecutionSnapshot;
		friend class QaRun;
		friend class QaRecipeExecutionJobSnapshot;
		QaRecipeExecutionTargetSnapshot(QaToolTargetIdentity targetIdentity, QaCapability capability,
			std::vector<QaRoleEndpoint> endpoints, QaResultTerminalSnapshot resultTerminal,
			std::vector<QaInputTerminalSnapshot> inputTerminals, std::string preparedToolName, bool available);
		QaToolTargetIdentity targetIdentity_;
		QaCapability capability_;
		std::vector<QaRoleEndpoint> endpoints_;
		QaResultTerminalSnapshot resultTerminal_;
		std::vector<QaInputTerminalSnapshot> inputTerminals_;
		std::string preparedToolName_;
		bool available_;
	};

	class RIGELQA_API QaRecipeExecutionJobSnapshot final
	{
	public:
		/** @return Recipe Job index. */ std::uint32_t jobIndex() const noexcept;
		/** @return ordered top-level fingerprint deep copy. */ const std::vector<QaToolFingerprintEntry>& toolFingerprint() const noexcept;
		/** @return 단일 target capability deep copy. @throws std::logic_error target이 둘 이상이면 발생한다. */ const QaCapability& capability() const;
		/** @return 단일 Recipe content, Job index, target node와 Tool type의 canonical identity. @throws std::logic_error target이 둘 이상이면 발생한다. */
		const QaToolTargetIdentity& targetIdentity() const;
		/** @return 단일 target의 verified role endpoints. @throws std::logic_error target이 둘 이상이면 발생한다. */ const std::vector<QaRoleEndpoint>& roleEndpoints() const;
		/** @return 단일 target의 exact result terminal. @throws std::logic_error target이 둘 이상이면 발생한다. */ const QaResultTerminalSnapshot& resultTerminal() const;
		/** @return 단일 target의 audited input terminal descriptors. @throws std::logic_error target이 둘 이상이면 발생한다. */ const std::vector<QaInputTerminalSnapshot>& inputTerminals() const;
		/** @return 단일 target의 캡처 시점 가용성. @throws std::logic_error target이 둘 이상이면 발생한다. */ bool available() const;
		/** @return Job 순서의 측정 target snapshot. */ const std::vector<QaRecipeExecutionTargetSnapshot>& targets() const noexcept;
	private:
		friend class QaRecipeExecutionSnapshot;
		friend class QaRun;
		QaRecipeExecutionJobSnapshot(std::uint32_t jobIndex, std::vector<QaToolFingerprintEntry> fingerprint,
			std::vector<QaRecipeExecutionTargetSnapshot> targets);
		QaRecipeExecutionJobSnapshot(const QaSelectedJobExecutionDefinition& definition,
			QaToolTargetIdentity targetIdentity, QaCapability capability,
			QaResultTerminalSnapshot resultTerminal, std::vector<QaInputTerminalSnapshot> inputTerminals, bool available);
		std::uint32_t jobIndex_;
		std::vector<QaToolFingerprintEntry> fingerprint_;
		QaToolTargetIdentity targetIdentity_;
		QaCapability capability_;
		std::vector<QaRoleEndpoint> endpoints_;
		QaResultTerminalSnapshot resultTerminal_;
		std::vector<QaInputTerminalSnapshot> inputTerminals_;
		bool available_;
		std::vector<QaRecipeExecutionTargetSnapshot> targets_;
	};

	/**
	 * @brief live Recipe와 Registry를 짧게 검증한 뒤 독립적으로 소유하는 실행 snapshot이다.
	 * @ingroup QaClass
	 * @details actualRecipeIdentity는 호출자가 package bytes에서 계산해 전달하는 provenance assertion이다.
	 * create 호출 동안 Recipe/Registry가 살아 있고 변경되지 않아야 하며 concurrent mutation에는 안전하지 않다.
	 * 성공 후에는 모든 Pipeline owner를 해제해도 snapshot 값이 유지된다.
	 * 실패 precedence는 `snapshot.null-recipe`, `snapshot.null-registry`,
	 * `snapshot.identity-mismatch`, `snapshot.catalog-drift`,
	 * `snapshot.recipe-job-count-overflow`, `snapshot.job-count-mismatch`,
	 * `snapshot.job-index-missing`, `snapshot.null-job`,
	 * `snapshot.tool-count-mismatch`, `snapshot.null-tool`, `snapshot.invalid-tool-node`,
	 * `snapshot.duplicate-tool-node`, `snapshot.unsupported-nesting`,
	 * `snapshot.tool-node-mismatch`, `snapshot.tool-order-mismatch`,
	 * `snapshot.tool-type-mismatch`, `snapshot.role-set-mismatch`,
	 * `snapshot.role-endpoint-mismatch`, `snapshot.result-output-ambiguous`,
	 * `snapshot.result-output-mismatch`, `snapshot.availability-drift`,
	 * `snapshot.tool-unavailable` 순이다. `PipelineToolGroup` 내부 target은 Phase 0에서
	 * `snapshot.unsupported-nesting`으로 거부하며, 위 순서에서 duplicate node 뒤에 판정한다.
	 */
	class RIGELQA_API QaRecipeExecutionSnapshot final
	{
	public:
		/** @param definition expected 구조. @param actualRecipeIdentity 호출자가 검증한 실제 package identity. @param recipe 호출 동안만 읽는 live Recipe. @param registry 호출 동안만 읽는 live Registry. @return 승인된 `snapshot.*` precedence의 첫 실패 또는 deep-copy snapshot. */
		static QaCreateResult<QaRecipeExecutionSnapshot> create(const QaRecipeExecutionDefinition& definition,
			const QaRecipeContentIdentity& actualRecipeIdentity, const PipelineRecipe* recipe,
			const PipelineToolRegistry* registry);
		/** @return 실제로 검증한 recipe content identity. */ const QaRecipeContentIdentity& recipeIdentity() const noexcept;
		/** @return definition 순서를 보존한 Job snapshot. */ const std::vector<QaRecipeExecutionJobSnapshot>& jobs() const noexcept;
	private:
		friend class QaRun;
		QaRecipeExecutionSnapshot(QaRecipeContentIdentity identity,
			std::vector<QaRecipeExecutionJobSnapshot> jobs);
		QaRecipeContentIdentity identity_;
		std::vector<QaRecipeExecutionJobSnapshot> jobs_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
