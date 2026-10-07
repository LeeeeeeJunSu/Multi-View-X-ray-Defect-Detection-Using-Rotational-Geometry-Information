#pragma once

/**
 * @file RgQaCapabilityCatalog.h
 * @brief Pipeline QA 도구 구조를 값 전용 capability 계약으로 고정한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaValues.h"

#include <string>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class PipelineToolRegistry;

	/**
	 * @brief 측정 결과 추출 준비 수준이다.
	 * @ingroup QaEnum
	 */
	enum class QaCapabilityReadiness : std::uint32_t
	{
		ContractOnly, ///< 실행 구조만 고정되고 Observation adapter는 아직 없다.
		ObservationReady ///< metric 정의와 Observation adapter 계약이 준비되었다.
	};

	/**
	 * @brief 공개 보고서 adapter 제공 상태이다.
	 * @ingroup QaEnum
	 */
	enum class QaCapabilityReportability : std::uint32_t
	{
		Available, ///< 공개 보고서 adapter가 있다.
		Missing ///< 공개 보고서 adapter가 아직 없다.
	};

	/**
	 * @brief 한 measurement Tool의 immutable QA capability 값이다.
	 * @ingroup QaClass
	 * @details Registry/Factory/Prototype 포인터를 보존하지 않으며 role과 metric을 깊게 복사한다.
	 */
	class RIGELQA_API QaCapability final
	{
	public:
		/** @return Pipeline Tool type ID의 strict UTF-8 복사본. */ const std::string& toolTypeId() const noexcept;
		/** @return Tool 기본 이름의 strict UTF-8 복사본. */ const std::string& name() const noexcept;
		/** @return Tool category의 strict UTF-8 복사본. */ const std::string& category() const noexcept;
		/** @return 결과 추출 준비 수준. */ QaCapabilityReadiness readiness() const noexcept;
		/** @return 보고서 adapter 상태. */ QaCapabilityReportability reportability() const noexcept;
		/** @return ordinal 순 semantic input role. */ const std::vector<QaInputRoleDefinition>& roles() const noexcept;
		/** @return ordered metric 정의. ContractOnly이면 비어 있다. */ const std::vector<QaMetricDefinition>& metrics() const noexcept;
		/** @return Factory와 Prototype이 일치해 보고한 현재 라이선스 가용성. */ bool available() const noexcept;
	private:
		friend class QaCapabilityCatalog;
		friend class QaCapabilityCatalogInspection;
		QaCapability(std::string toolTypeId, std::string name, std::string category,
			QaCapabilityReadiness readiness, QaCapabilityReportability reportability,
			std::vector<QaInputRoleDefinition> roles, std::vector<QaMetricDefinition> metrics,
			bool available);
		std::string toolTypeId_;
		std::string name_;
		std::string category_;
		QaCapabilityReadiness readiness_;
		QaCapabilityReportability reportability_;
		std::vector<QaInputRoleDefinition> roles_;
		std::vector<QaMetricDefinition> metrics_;
		bool available_;
	};

	/**
	 * @brief 실제 Analysis registry를 고정 QA overlay와 대조한 value-only catalog이다.
	 * @ingroup QaClass
	 * @details create 호출 동안 registry가 살아 있고 변경되지 않아야 하며 concurrent mutation에는 안전하지 않다.
	 * 반환값은 registry, factory, prototype 또는 Tool pointer를 보존하지 않는다. 실패 순서는
	 * `catalog.null-registry`, `catalog.factory-missing`, `catalog.null-prototype`,
	 * `catalog.factory-id-mismatch`, `catalog.overlay-invalid`이다.
	 * Registry 열거 순서와 무관하게 10개 measurement와 4개 auxiliary Tool을 고정 순서로 감사한다.
	 */
	class RIGELQA_API QaCapabilityCatalog final
	{
	public:
		/**
		 * @param registry 호출 동안만 읽는 Pipeline registry. nullptr이면 실패한다.
		 * @return 10개 measurement capability와 4개 auxiliary audit 결과 또는 안정 진단.
		 */
		static QaCreateResult<QaCapabilityCatalog> create(const PipelineToolRegistry* registry);
		/** @return MTF, NPS, SNR, gCNR, DQE, dSNR, SRb, FFC, BPC, Lag 고정 순서 capability. */
		const std::vector<QaCapability>& capabilities() const noexcept;
		/** @return compatibility 감사에 포함된 MTF/NPS source/sink type ID 고정 순서. */
		const std::vector<std::string>& auditedAuxiliaryToolTypeIds() const noexcept;
		/** @param toolTypeId exact UTF-8 Tool type ID. @return capability가 있으면 포인터, 없으면 nullptr. 포인터 수명은 catalog와 같다. */
		const QaCapability* findByToolTypeId(const std::string& toolTypeId) const noexcept;
	private:
		friend class QaCapabilityCatalogInspection;
		friend class QaRecipeExecutionSnapshot;
		QaCapabilityCatalog(std::vector<QaCapability> capabilities,
			std::vector<std::string> auxiliaryToolTypeIds,
			std::vector<bool> factoryAvailability,
			std::vector<bool> prototypeAvailability,
			bool availabilityConsistent);
		bool availabilityConsistent() const noexcept;
		bool availabilityCapture(const std::string& toolTypeId,
			bool& factoryAvailable, bool& prototypeAvailable) const noexcept;
		std::vector<QaCapability> capabilities_;
		std::vector<std::string> auxiliaryToolTypeIds_;
		std::vector<bool> factoryAvailability_;
		std::vector<bool> prototypeAvailability_;
		bool availabilityConsistent_;
	};
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
