#pragma once

/** @file RgQaRuleDefinition.h @brief 확장 가능한 QA Rule 설정과 canonical codec을 정의한다. @ingroup Qa */

#include "RgQaApi.h"
#include "RgQaBaselineRepository.h"

#include <cstdint>
#include <string>
#include <vector>

namespace rg
{
	/** @brief Rule의 명시적 판정 방향이다. @details metric 방향에서 추론하지 않고 settings snapshot에 고정해 경계 의미를 재현한다. @ingroup QaEnum */
	enum class QaRuleLimitDirection : std::uint32_t
	{
		Upper, ///< 값 증가를 나쁜 방향으로 본다.
		Lower, ///< 값 감소를 나쁜 방향으로 본다.
		Both   ///< 양쪽 편차를 독립 판정해 더 심한 상태를 사용한다.
	};

	/** @brief Rule 입력 slot과 full comparable key의 고정 binding이다. @details evaluator slot을 metric 이름만이 아닌 모든 비교 축이 포함된 exact key에 연결한다. @ingroup QaClass */
	struct QaRuleInputBinding final
	{
		std::string slot;             ///< evaluator가 선언한 고유 stable slot 이름이다.
		QaComparableSeriesKey key;    ///< metric 정의와 모든 비교 축을 포함하는 exact key이다.
		bool hasSourceSelector = false; ///< exact source를 고정하면 true이다.
		QaObservationSourceSelector sourceSelector; ///< current/history에 요구할 source이다.
	};

	/** @brief 선택 Baseline 항목을 digest까지 고정하는 binding이다. @details 실행 시 최신 Baseline을 자동 선택하지 않도록 승인 snapshot, item과 full key를 함께 고정한다. @ingroup QaClass */
	struct QaRuleBaselineBinding final
	{
		std::string baselineId;     ///< 승인 Baseline UUID이다.
		std::string baselineDigest; ///< Baseline canonical digest이다.
		std::string itemId;         ///< 승인된 full-key 항목 ID이다.
		QaComparableSeriesKey key;  ///< 항목과 정확히 일치해야 하는 full key이다.
		bool hasSourceSelector = false; ///< Baseline item source를 고정하면 true이다.
		QaObservationSourceSelector sourceSelector; ///< Baseline과 current에 공통으로 요구할 source이다.
	};

	/** @brief Rule 생성을 위한 공개 값 입력이다. @details create가 문자열·버전·canonical settings와 고유 named binding을 검증하고 baselineBinding은 호출 중 깊게 복사한다. @ingroup QaClass */
	struct QaRuleDefinitionSpec final
	{
		/** @param fixedPolicy Rule과 함께 고정해 소유할 comparable policy. */
		explicit QaRuleDefinitionSpec(QaComparableSeriesPolicy fixedPolicy) : policy(std::move(fixedPolicy)) {}
		std::string ruleId;                    ///< logical Rule UUID이다.
		std::uint32_t revision = 0;             ///< 1 이상의 Rule revision이다.
		std::string evaluatorId;               ///< 등록 evaluator identity이다.
		std::uint32_t evaluatorVersion = 0;     ///< evaluator 구현 계약 버전이다.
		std::uint32_t settingsSchemaVersion = 0;///< opaque 설정 schema 버전이다.
		std::string settingsJson;              ///< 중복 key가 없는 canonical UTF-8 JSON이다.
		QaComparableSeriesPolicy policy;           ///< 고정 비교 정책이다.
		std::vector<QaRuleInputBinding> bindings; ///< 고유 named input binding이다.
		const QaRuleBaselineBinding* baselineBinding = nullptr; ///< 선택적인 승인 Baseline binding이며 생성 시 복사된다.
	};

	/** @brief evaluator가 없어도 decode 가능한 불변 Rule 설정이다. @details 설정과 policy, full-key bindings, 선택 Baseline 참조를 깊게 소유한다. Registry 설치 여부는 구조 decode와 분리되고 실제 evaluator 설정 검증은 평가 때 수행된다. @ingroup QaClass */
	class RIGELQA_API QaRuleDefinition final
	{
	  public:
		/** @param other 깊게 복사할 Rule. */ QaRuleDefinition(const QaRuleDefinition& other);
		/** @param other 깊게 복사할 Rule. @return 현재 Rule. */ QaRuleDefinition& operator=(const QaRuleDefinition& other);
		/** @param other 이동할 Rule. */ QaRuleDefinition(QaRuleDefinition&& other) noexcept = default;
		/** @param other 이동할 Rule. @return 현재 Rule. */ QaRuleDefinition& operator=(QaRuleDefinition&& other) noexcept = default;
		/** @param spec 전체 Rule 값 입력. @return 구조와 canonical JSON을 검증한 Rule 또는 진단. */
		static QaCreateResult<QaRuleDefinition> create(const QaRuleDefinitionSpec& spec);
		/** @return 인자별 편의 생성 결과. */
		static QaCreateResult<QaRuleDefinition> create(std::string ruleId, std::uint32_t revision,
			std::string evaluatorId, std::uint32_t evaluatorVersion, std::uint32_t settingsSchemaVersion,
			std::string settingsJson, const QaComparableSeriesPolicy& policy,
			std::vector<QaRuleInputBinding> bindings, const QaRuleBaselineBinding* baselineBinding = nullptr);
		/** @return logical Rule UUID. */ const std::string& ruleId() const noexcept;
		/** @return Rule revision. */ std::uint32_t revision() const noexcept;
		/** @return evaluator identity. */ const std::string& evaluatorId() const noexcept;
		/** @return evaluator implementation version. */ std::uint32_t evaluatorVersion() const noexcept;
		/** @return settings schema version. */ std::uint32_t settingsSchemaVersion() const noexcept;
		/** @return canonical JSON settings. */ const std::string& settingsJson() const noexcept;
		/** @return 고정 comparable policy. */ const QaComparableSeriesPolicy& policy() const noexcept;
		/** @return slot 오름차순의 full-key bindings. */ const std::vector<QaRuleInputBinding>& bindings() const noexcept;
		/** @return Baseline binding이 있으면 true. */ bool hasBaselineBinding() const noexcept;
		/** @return 복사 소유한 Baseline binding. @throws std::logic_error 없으면 발생한다. */
		const QaRuleBaselineBinding& baselineBinding() const;

	  private:
		friend class QaRuleCodecAccess;
		QaRuleDefinition(QaRuleDefinitionSpec spec, std::unique_ptr<QaRuleBaselineBinding> baseline);
		QaRuleDefinitionSpec spec_;
		std::unique_ptr<QaRuleBaselineBinding> baseline_;
	};

	/** @brief Rule canonical JSON codec이다. @details 중복 JSON key와 schema·identity·typed numeric 형식을 검증하고 evaluator 미설치 상태에서도 opaque settings를 보존한다. @ingroup QaClass */
	class RIGELQA_API QaRuleDefinitionCodec final
	{
	  public:
		/** @param rule 직렬화할 Rule. @return versioned canonical JSON. */ static QaCreateResult<std::string> encode(const QaRuleDefinition& rule);
		/** @param json strict UTF-8 JSON. @return evaluator 존재와 무관한 Rule. */ static QaCreateResult<QaRuleDefinition> decode(const std::string& json);
		/** @param rule digest 대상. @return semantic payload SHA-256. */ static QaCreateResult<std::string> digest(const QaRuleDefinition& rule);
	};

	/** @brief 검증된 built-in 설정의 canonical JSON 소유 값이다. @details typed helper 결과 또는 외부 evaluator의 canonical settings를 JSON 라이브러리 타입 노출 없이 전달한다. @ingroup QaClass */
	class RIGELQA_API QaRuleSettings final
	{
	  public:
		/** @param json evaluator-specific canonical JSON. 일반 호출자는 typed helper 사용을 권장한다. */
		explicit QaRuleSettings(std::string json);
		/** @return evaluator에 전달할 canonical JSON. */ const std::string& canonicalJson() const noexcept;
	  private:
		friend class QaAbsoluteLimitSettings;
		friend class QaBaselinePercentDeltaSettings;
		friend class QaBaselineAbsoluteDeltaSettings;
		std::string json_;
	};

	/** @brief AbsoluteLimit 설정 helper이다. @details 유한하고 엄격히 정렬된 inclusive Warning·Fail 경계를 canonical settings로 만든다. @ingroup QaClass */
	class RIGELQA_API QaAbsoluteLimitSettings final
	{
	  public:
		/** @param warningUpper inclusive Warning 경계. @param failUpper inclusive Fail 경계. @return Upper 설정. */
		static QaCreateResult<QaRuleSettings> upper(double warningUpper, double failUpper);
		/** @param failLower inclusive Fail 경계. @param warningLower inclusive Warning 경계. @return Lower 설정. */
		static QaCreateResult<QaRuleSettings> lower(double failLower, double warningLower);
		/** @return 양쪽 경계가 엄격히 증가하는 Both 설정. */
		static QaCreateResult<QaRuleSettings> both(double failLower, double warningLower,
			double warningUpper, double failUpper);
	};

	/** @brief BaselinePercentDelta 설정 helper이다. @details 승인 Baseline 평균 대비 백분율 판정에 사용할 유한하고 엄격히 정렬된 경계를 만든다. @ingroup QaClass */
	class RIGELQA_API QaBaselinePercentDeltaSettings final
	{
	  public:
		/** @return Baseline mean 대비 백분율 Upper 설정. */ static QaCreateResult<QaRuleSettings> upper(double warningUpper, double failUpper);
		/** @return Baseline mean 대비 백분율 Lower 설정. */ static QaCreateResult<QaRuleSettings> lower(double failLower, double warningLower);
		/** @return Baseline mean 대비 백분율 Both 설정. */ static QaCreateResult<QaRuleSettings> both(double failLower,
			double warningLower, double warningUpper, double failUpper);
	};

	/** @brief BaselineAbsoluteDelta 설정 helper이다. @details 승인 Baseline 평균 대비 편차를 metric canonical unit 그대로 판정하는 유한하고 엄격히 정렬된 경계를 만든다. ASTM E2737 6.1.6의 기준 대비 편차 정의를 따른다. 나눗셈이 없어 Baseline 평균이 0이어도 판정한다. @ingroup QaClass */
	class RIGELQA_API QaBaselineAbsoluteDeltaSettings final
	{
	  public:
		/** @return Baseline mean 대비 측정 단위 Upper 설정. */ static QaCreateResult<QaRuleSettings> upper(double warningUpper, double failUpper);
		/** @return Baseline mean 대비 측정 단위 Lower 설정. */ static QaCreateResult<QaRuleSettings> lower(double failLower, double warningLower);
		/** @return Baseline mean 대비 측정 단위 Both 설정. */ static QaCreateResult<QaRuleSettings> both(double failLower,
			double warningLower, double warningUpper, double failUpper);
	};
}
