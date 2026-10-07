#pragma once

/**
 * @file RgQaValues.h
 * @brief UI와 live Pipeline 객체에 의존하지 않는 QA 값 계약을 선언한다.
 * @ingroup Qa
 * @details 모든 factory는 입력 필드 선언 순서로 검증해 첫 실패를 안정 진단으로 반환한다.
 * 성공 값은 입력 포인터를 보존하지 않고 필요한 값을 깊은 복사한다.
 * @code
 * auto idResult = rg::createQaUuidV4();
 * if (idResult.isFailure()) return;
 * rg::QaAcquisitionSpec input;
 * input.acquisitionId = std::move(idResult).takeValue();
 * input.externalSourceId = "detector-run-1";
 * input.capturedAtUtcMs = rg::qaUtcNowMilliseconds();
 * input.exposureState = rg::QaExposureState::Off;
 * input.detectorIdentity = "Detector-A";
 * input.binningX = 1;
 * input.binningY = 1;
 * auto acquisition = rg::QaAcquisitionEntry::create(input);
 * if (acquisition.isSuccess()) { const auto snapshot = std::move(acquisition).takeValue(); }
 * @endcode
 */

#include "RgQaApi.h"

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifdef _MSC_VER
# pragma warning(push)
# pragma warning(disable: 4251)
#endif

namespace rg
{
	class QaRunRecordCodecInternal;
	class QaObservationSourceSelectorCodecAccess;
	class QaExecutionBridgeInspection;
	class QaDiagnosticFactory;

	/**
	 * @brief QA 계약 검증 실패를 나타내는 안정 진단 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaDiagnostic final
	{
	public:
		/** @return 소문자 점 구분 형식의 안정 진단 코드. */ const std::string& code() const noexcept;
		/** @return NUL 없는 strict UTF-8 진단 설명. */ const std::string& message() const noexcept;
	private:
		friend class QaDiagnosticFactory;
		QaDiagnostic(std::string code, std::string message);
		std::string code_;
		std::string message_;
	};

	/**
	 * @brief transient factory 성공 값 또는 실패 진단을 운반하는 C++14 move-only 결과이다.
	 * @ingroup QaClass
	 * @details takeValue()는 rvalue에서만 호출한다. 호출 후 consumed 상태가 되며 값/진단 접근과 재호출은 실패한다.
	 * @tparam T 성공 시 운반할 값 형식.
	 */
	template <typename T>
	class QaCreateResult final
	{
	public:
		/** @brief 결과를 이동 생성하며 원본은 consumed 상태가 된다. @param other 이동할 결과. */ QaCreateResult(QaCreateResult&& other) noexcept = default;
		/** @brief 결과를 이동 대입한다. @param other 이동할 결과. @return 현재 결과. */ QaCreateResult& operator=(QaCreateResult&& other) noexcept = default;
		/** @brief 복사를 금지한다. @param other 복사할 수 없는 결과. */ QaCreateResult(const QaCreateResult& other) = delete;
		/** @brief 복사 대입을 금지한다. @param other 복사할 수 없는 결과. @return 반환하지 않는다. */ QaCreateResult& operator=(const QaCreateResult& other) = delete;
		/** @return 아직 소비하지 않은 성공 값을 가지면 true. */ bool isSuccess() const noexcept { return static_cast<bool>(value_); }
		/** @return 실패 진단을 가지면 true. */ bool isFailure() const noexcept { return static_cast<bool>(diagnostic_); }
		/** @return 이동됐거나 성공 값이 take되어 비어 있으면 true. */ bool isConsumed() const noexcept { return !value_ && !diagnostic_; }
		/** @return 성공 값의 읽기 전용 참조. @throws std::logic_error 성공 상태가 아니면 발생한다. */
		const T& value() const { if (!value_) throw std::logic_error("QA result has no available value"); return *value_; }
		/** @return 이동된 성공 값. @throws std::logic_error 성공 상태가 아니거나 이미 소비됐으면 발생한다. @details 값 소유권을 먼저 분리하므로 T의 이동 생성자가 예외를 던져도 결과는 consumed 상태이며 재접근할 수 없다. */
		T takeValue() && { if (!value_) throw std::logic_error("QA result has no available value"); std::unique_ptr<T> owned = std::move(value_); T taken(std::move(*owned)); return taken; }
		/** @brief lvalue 소비를 금지하여 명시적 std::move를 요구한다. @return 반환하지 않는다. */ T takeValue() & = delete;
		/** @return 실패 진단. @throws std::logic_error 실패 상태가 아니면 발생한다. */
		const QaDiagnostic& diagnostic() const { if (!diagnostic_) throw std::logic_error("QA result has no diagnostic"); return *diagnostic_; }
		/** @param value 검증된 성공 값. @return 성공 결과. */ static QaCreateResult success(T value) { return QaCreateResult(std::unique_ptr<T>(new T(std::move(value))), nullptr); }
		/** @param diagnostic 안정 실패 진단. @return 실패 결과. */ static QaCreateResult failure(QaDiagnostic diagnostic) { return QaCreateResult(nullptr, std::unique_ptr<QaDiagnostic>(new QaDiagnostic(std::move(diagnostic)))); }
	private:
		QaCreateResult(std::unique_ptr<T> value, std::unique_ptr<QaDiagnostic> diagnostic) : value_(std::move(value)), diagnostic_(std::move(diagnostic)) {}
		std::unique_ptr<T> value_;
		std::unique_ptr<QaDiagnostic> diagnostic_;
	};

	/**
	 * @brief strict UTF-8로 검증하고 exact byte와 대소문자를 보존하는 opaque identity이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaIdentity final
	{
	public:
		/** @param value 1..1024 byte identity. @return 검증 결과. @details NUL, control, whitespace-only, invalid UTF-8을 거부한다. */ static QaCreateResult<QaIdentity> create(std::string value);
		/** @return 원래 byte와 대소문자를 보존한 identity. */ const std::string& value() const noexcept;
		/** @param other 비교 대상. @return exact byte가 같으면 true. */ bool operator==(const QaIdentity& other) const noexcept;
		/** @param other 비교 대상. @return exact byte가 다르면 true. */ bool operator!=(const QaIdentity& other) const noexcept;
	private:
		explicit QaIdentity(std::string value);
		std::string value_;
	};

	/**
	 * @brief 알고리즘과 lowercase digest만 보존하는 content hash 값이다.
	 * @details 공개 factory는 `sha-256`과 64자리 lowercase 16진 digest의 canonical 저장 형식만 검증하며 해시 계산 seam은 공개하지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaContentHash final
	{
	public:
		/** @param algorithm 반드시 `sha-256`. @param digest 64자리 소문자 16진수. @return 검증 결과. */ static QaCreateResult<QaContentHash> create(std::string algorithm, std::string digest);
		/** @return 항상 `sha-256`. */ const std::string& algorithm() const noexcept;
		/** @return 64자리 lowercase digest. */ const std::string& digest() const noexcept;
		/** @param other 비교 대상. @return 알고리즘과 digest가 같으면 true. */ bool operator==(const QaContentHash& other) const noexcept;
	private:
		QaContentHash(std::string algorithm, std::string digest);
		std::string algorithm_;
		std::string digest_;
	};

	/**
	 * @brief Recipe content manifest 한 항목이다.
	 * @ingroup QaClass
	 */
	struct QaRecipeManifestEntry final
	{
		/** @brief package root 기준 strict UTF-8 상대 경로. */ std::string path;
		/** @brief NUL과 비UTF-8을 포함할 수 있는 exact content bytes. */ std::vector<std::uint8_t> content;
	};

	/**
	 * @brief canonical recipe content SHA-256 identity이다.
	 * @details 내부 canonical stream은 ASCII magic `RIGEL-QA-RECIPE-CONTENT-V1`, uint64LE 항목 수, 각 항목의 uint64LE 경로 길이/UTF-8 경로 bytes/uint64LE content 길이/exact bytes 순서이며 경로는 UTF-8 byte 순으로 정렬한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRecipeContentIdentity final
	{
	public:
		/** @param entries 하나 이상인 recipe manifest. content는 NUL과 비UTF-8 bytes를 허용한다. @return 안전한 상대 경로 canonicalization과 BCrypt SHA-256 결과 또는 선언 순서상 첫 실패 진단. @details 경로는 strict UTF-8/NUL-free이며 separator 정규화 뒤 empty, dot, dotdot, absolute, drive, UNC, exact duplicate, Windows ordinal ignore-case 충돌을 거부한다. BCrypt 입력은 ULONG 크기 chunk로 나누어 4GiB truncation을 피한다. */ static QaCreateResult<QaRecipeContentIdentity> create(const std::vector<QaRecipeManifestEntry>& entries);
		/** @return `sha-256`. */ const std::string& algorithm() const noexcept;
		/** @return canonical stream의 lowercase digest. */ const std::string& digest() const noexcept;
		/** @param other 비교 대상. @return identity가 같으면 true. */ bool operator==(const QaRecipeContentIdentity& other) const noexcept;
		/** @param other 비교 대상. @return identity가 다르면 true. */ bool operator!=(const QaRecipeContentIdentity& other) const noexcept;
	private:
		friend class QaPlanRevisionCodecAccess;
		friend class QaRunRecordCodecInternal;
		friend class QaObservationSourceSelectorCodecAccess;
		QaRecipeContentIdentity(std::string algorithm, std::string digest);
		std::string algorithm_;
		std::string digest_;
	};

	/** @brief Observation 생산 source를 package, Job, ToolNodeId로 고정하는 값이다. @details live 이름을 포함하지 않아 rename과 무관하다. @ingroup QaClass */
	class RIGELQA_API QaObservationSourceSelector final
	{
	public:
		QaObservationSourceSelector() noexcept; ///< source 미지정 기본값이다.
		/** @return 검증된 source selector 또는 identity/NodeId 진단. */
		static QaCreateResult<QaObservationSourceSelector> create(
			const QaRecipeContentIdentity& recipeIdentity, std::uint32_t jobIndex,
			std::uint64_t targetToolNodeId);
		/** @return source가 지정됐으면 true. */ bool isSpecified() const noexcept;
		/** @return package identity algorithm. */ const std::string& recipeAlgorithm() const noexcept;
		/** @return package content digest. */ const std::string& recipeDigest() const noexcept;
		/** @return Recipe Job index. */ std::uint32_t jobIndex() const noexcept;
		/** @return Job 범위의 nonzero ToolNodeId. */ std::uint64_t targetToolNodeId() const noexcept;
		bool operator==(const QaObservationSourceSelector& other) const noexcept; ///< exact source 비교.
		bool operator!=(const QaObservationSourceSelector& other) const noexcept; ///< exact source 불일치.
		bool operator<(const QaObservationSourceSelector& other) const noexcept; ///< canonical 정렬.
	  private:
		friend class QaObservationSourceSelectorCodecAccess;
		QaObservationSourceSelector(std::string algorithm, std::string digest,
			std::uint32_t jobIndex, std::uint64_t targetToolNodeId);
		std::string algorithm_, digest_;
		std::uint32_t jobIndex_ = 0;
		std::uint64_t targetToolNodeId_ = 0;
	};

	/**
	 * @brief Recipe 내부 job의 고정폭 index identity이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobKey final
	{
	public:
		/** @param recipeIdentity recipe content identity. @param jobIndex zero-based uint32 index. @return job key. */ static QaCreateResult<QaJobKey> create(const QaRecipeContentIdentity& recipeIdentity, std::uint32_t jobIndex);
		/** @return recipe identity. */ const QaRecipeContentIdentity& recipeIdentity() const noexcept;
		/** @return zero-based job index. */ std::uint32_t jobIndex() const noexcept;
		/** @param other 비교 대상. @return recipe와 index가 같으면 true. */ bool operator==(const QaJobKey& other) const noexcept;
	private:
		QaJobKey(QaRecipeContentIdentity recipeIdentity, std::uint32_t jobIndex);
		QaRecipeContentIdentity recipeIdentity_;
		std::uint32_t jobIndex_;
	};

	/**
	 * @brief Recipe content identity와 Job index로 구성한 job target identity이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobTargetIdentity final
	{
	public:
		/** @param key 안정 job key. @return 검증 결과. */ static QaCreateResult<QaJobTargetIdentity> create(const QaJobKey& key);
		/** @return 안정 job key. */ const QaJobKey& key() const noexcept;
		/** @param other 비교 대상. @return key가 같으면 true. */ bool operator==(const QaJobTargetIdentity& other) const noexcept;
	private:
		explicit QaJobTargetIdentity(QaJobKey key);
		QaJobKey key_;
	};

	/**
	 * @brief 고정폭 ToolNodeId와 ToolType drift assertion을 포함한 target identity이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaToolTargetIdentity final
	{
	public:
		/** @param jobTarget 소속 job. @param toolNodeId 0이 아닌 uint64 node id. @param toolTypeId tool type identity. @return 검증 결과. */ static QaCreateResult<QaToolTargetIdentity> create(const QaJobTargetIdentity& jobTarget, std::uint64_t toolNodeId, std::string toolTypeId);
		/** @return 소속 job target. */ const QaJobTargetIdentity& jobTarget() const noexcept;
		/** @return 0이 아닌 node id. */ std::uint64_t toolNodeId() const noexcept;
		/** @return exact tool type identity. */ const QaIdentity& toolTypeId() const noexcept;
		/** @param other 비교 대상. @return 모든 target 축이 같으면 true. */ bool operator==(const QaToolTargetIdentity& other) const noexcept;
	private:
		QaToolTargetIdentity(QaJobTargetIdentity jobTarget, std::uint64_t toolNodeId, QaIdentity toolTypeId);
		QaJobTargetIdentity jobTarget_;
		std::uint64_t toolNodeId_;
		QaIdentity toolTypeId_;
	};

	/**
	 * @brief 빔 노출 상태이다.
	 * @ingroup QaEnum
	 */
	enum class QaExposureState : std::uint32_t {
		Off, ///< 빔을 조사하지 않았다.
		Exposed, ///< 빔을 조사했다.
		Unknown ///< 조사 상태를 알 수 없다.
	};
	/**
	 * @brief 촬영 수치 provenance이다.
	 * @ingroup QaEnum
	 */
	enum class QaValueProvenance : std::uint32_t {
		Unspecified, ///< 값이 없을 때의 기본 상태.
		Requested, ///< 요청 설정값.
		Measured ///< 측정값.
	};
	/**
	 * @brief required acquisition field 검사 seam이다.
	 * @ingroup QaEnum
	 */
	enum class QaAcquisitionField : std::uint32_t {
		AcquisitionId, ///< acquisition UUID.
		ExternalSourceId, ///< 외부 source identity.
		CapturedAtUtcMs, ///< UTC capture time.
		ExposureState, ///< exposure state.
		DetectorIdentity, ///< detector identity.
		Binning, ///< 양축 binning.
		KVp, ///< kVp.
		MAs, ///< mAs.
		MA, ///< mA.
		ExposureDurationMs, ///< exposure duration ms.
		DetectorIntegrationTimeMs, ///< detector integration time ms.
		ContentHash, ///< content hash.
		ModeIdentity, ///< mode identity.
		GeometryIdentity, ///< geometry identity.
		CalibrationIdentity, ///< calibration identity.
		EnvironmentIdentity, ///< environment identity.
		DetectorResolution, ///< detector pixel resolution.
		Timing ///< 적분 구간과 X-ray OFF 절대 시각.
	};

	/**
	 * @brief 존재 여부와 provenance를 포함한 양수 실수 입력이다.
	 * @details present=false의 canonical 상태는 value=0 및 provenance=Unspecified이며 factory는 NaN, 임의 값, provenance 잔재를 거부한다.
	 * @ingroup QaClass
	 */
	struct QaQuantityInput final
	{
		/** @brief 값 존재 여부. false이면 value=0, provenance=Unspecified여야 한다. */ bool present = false;
		/** @brief 각 필드 문서의 단위를 따르는 finite positive 값. */ double value = 0.0;
		/** @brief present일 때 Requested 또는 Measured. */ QaValueProvenance provenance = QaValueProvenance::Unspecified;
	};

	/**
	 * @brief 한 acquisition의 적분 구간과 X-ray OFF 절대 시각 입력이다.
	 * @details present=false이면 모든 UTC ms가 0이고 provenance는 Unspecified여야 한다.
	 * present=true이면 모든 UTC ms가 양수이고 적분 시작이 종료보다 앞서며 provenance는
	 * Requested 또는 Measured여야 한다.
	 * @ingroup QaClass
	 */
	struct QaAcquisitionTimingInput final
	{
		/** @brief timing 존재 여부. */ bool present = false;
		/** @brief 적분 시작 UTC Unix milliseconds. */ std::int64_t integrationStartUtcMs = 0;
		/** @brief 적분 종료 UTC Unix milliseconds. */ std::int64_t integrationEndUtcMs = 0;
		/** @brief X-ray OFF UTC Unix milliseconds. */ std::int64_t xrayOffAtUtcMs = 0;
		/** @brief present일 때 Requested 또는 Measured인 시각 provenance. */ QaValueProvenance provenance = QaValueProvenance::Unspecified;
	};

	/**
	 * @brief acquisition factory 입력이다.
	 * @ingroup QaClass
	 */
	struct QaAcquisitionSpec final
	{
		std::string acquisitionId; ///< lowercase UUIDv4.
		std::string externalSourceId; ///< 외부 source opaque identity.
		std::int64_t capturedAtUtcMs = 0; ///< UTC Unix milliseconds, 0보다 커야 한다.
		QaExposureState exposureState = QaExposureState::Unknown; ///< 노출 상태.
		std::string detectorIdentity; ///< detector opaque identity.
		std::uint32_t binningX = 0; ///< X binning, 1 이상.
		std::uint32_t binningY = 0; ///< Y binning, 1 이상.
		QaQuantityInput kVp; ///< 관전압 kVp.
		QaQuantityInput mAs; ///< 관전류시간곱 mAs.
		QaQuantityInput mA; ///< 관전류 mA.
		QaQuantityInput exposureDurationMs; ///< 노출 지속 시간 ms.
		QaQuantityInput detectorIntegrationTimeMs; ///< 별도 검출기 적분 시간 ms.
		bool hasContentHash = false; ///< content hash 존재 여부.
		std::string contentHashAlgorithm; ///< `sha-256` 또는 비어 있음.
		std::string contentHashDigest; ///< lowercase digest 또는 비어 있음.
		std::string modeIdentity; ///< 선택 mode identity.
		std::string geometryIdentity; ///< 선택 geometry identity.
		std::string calibrationIdentity; ///< 선택 calibration identity.
		std::string environmentIdentity; ///< 선택 environment identity.
		bool hasDetectorResolution = false; ///< detector resolution 존재 여부.
		std::uint32_t detectorWidth = 0; ///< binning 후 width pixel.
		std::uint32_t detectorHeight = 0; ///< binning 후 height pixel.
		QaAcquisitionTimingInput timing; ///< 선택적 적분 구간과 X-ray OFF 절대 시각.
	};

	/**
	 * @brief 검증된 촬영 provenance snapshot이다.
	 * @details Exposed는 kVp와 정확히 하나의 완전 표현, 즉 mAs 또는 mA+exposureDurationMs를 요구한다. Off/Unknown도 beam 값이 하나라도 있으면 같은 규칙을 적용한다. detector resolution은 binning 후 pixel 수이며 factory가 hasDetectorResolution=true, 양축 1..UINT32_MAX 조건을 검증한다. 선택 timing은 적분 시작·종료와 X-ray OFF의 양수 UTC ms 및 Requested/Measured provenance를 한 값으로 검증한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaAcquisitionEntry final
	{
	public:
		QaAcquisitionEntry(const QaAcquisitionEntry& other); ///< @param other 깊은 복사 원본.
		QaAcquisitionEntry& operator=(const QaAcquisitionEntry& other); ///< @param other 복사 원본. @return 현재 값.
		QaAcquisitionEntry(QaAcquisitionEntry&& other) noexcept = default; ///< @param other 이동할 원본.
		QaAcquisitionEntry& operator=(QaAcquisitionEntry&& other) noexcept = default; ///< @param other 이동할 원본. @return 현재 값.
		/** @param spec 입력 snapshot. @return ID, enum, absent quantity canonical 상태, 노출 XOR 조합, provenance, 단위·detector resolution·timing 범위를 선언 순서로 검증한 결과. */ static QaCreateResult<QaAcquisitionEntry> create(const QaAcquisitionSpec& spec);
		/** @param field 확인할 field. @return 존재하면 true이며 enum domain 밖이면 false. */ bool hasField(QaAcquisitionField field) const noexcept;
		/** @return acquisition UUID. */ const std::string& acquisitionId() const noexcept;
		/** @return 외부 source identity. */ const QaIdentity& externalSourceId() const noexcept;
		/** @return UTC Unix milliseconds. */ std::int64_t capturedAtUtcMs() const noexcept;
		/** @return 노출 상태. */ QaExposureState exposureState() const noexcept;
		/** @return detector identity. */ const QaIdentity& detectorIdentity() const noexcept;
		/** @return X binning. */ std::uint32_t binningX() const noexcept;
		/** @return Y binning. */ std::uint32_t binningY() const noexcept;
		/** @return content hash 존재 여부. */ bool hasContentHash() const noexcept;
		/** @return content hash. @throws std::logic_error 없으면 발생한다. */ const QaContentHash& contentHash() const;
		/** @return detector resolution 존재 여부. */ bool hasDetectorResolution() const noexcept;
		/** @return width pixel. */ std::uint32_t detectorWidth() const noexcept;
		/** @return height pixel. */ std::uint32_t detectorHeight() const noexcept;
		/** @return 검증된 원본 입력 snapshot. */ const QaAcquisitionSpec& spec() const noexcept;
	private:
		QaAcquisitionEntry(QaAcquisitionSpec spec, QaIdentity externalSourceId, QaIdentity detectorIdentity, std::unique_ptr<QaContentHash> hash);
		QaAcquisitionSpec spec_;
		QaIdentity externalSourceId_;
		QaIdentity detectorIdentity_;
		std::unique_ptr<QaContentHash> contentHash_;
	};

	/**
	 * @brief input 선택 방식이다.
	 * @ingroup QaEnum
	 */
	enum class QaInputSelectorKind : std::uint32_t {
		DirectTerminal, ///< terminal 직접 사용.
		ProviderItemIndexParameter, ///< parameter가 고른 provider item 사용.
		SequenceItem ///< sequence terminal의 runtime item index 사용.
	};
	/**
	 * @brief input role이 acquisition provenance를 생성하는지 구분한다.
	 * @ingroup QaEnum
	 */
	enum class QaInputRoleBindingKind : std::uint32_t {
		Acquisition, ///< QaRunInput과 acquisition binding/evidence를 갖는 기본 role.
		AuditOnly ///< terminal payload와 실행 proof만 감사하며 acquisition binding을 만들지 않는 role.
	};
	/**
	 * @brief role ordinal 시간 정렬 기준이다.
	 * @ingroup QaEnum
	 */
	enum class QaTimeOrdering : std::uint32_t {
		None, ///< 시간 정렬 없음.
		CapturedAtUtc, ///< 촬영 UTC 시각 순.
		Elapsed ///< 0 이상 elapsed milliseconds 순.
	};

	/**
	 * @brief 정적 input role definition 입력이다.
	 * @details `bindingKind` 추가로 구조체의 이진 레이아웃이 변경되었으므로 기존 바이너리 소비자는 다시 빌드해야 한다.
	 * 기존 positional aggregate initializer와의 소스 호환을 위해 `bindingKind`는 마지막 필드에 유지한다.
	 * @ingroup QaClass
	 */
	struct QaInputRoleDefinitionSpec final
	{
		std::string roleId; ///< `^[a-z][a-z0-9-]*(\.[a-z][a-z0-9-]*)*$` stable role code.
		std::uint32_t ordinal = 0; ///< zero-based contiguous role ordinal.
		std::uint32_t minItems = 0; ///< 최소 항목 수.
		std::uint32_t maxItems = 0; ///< 최대 항목 수; UINT32_MAX는 unbounded.
		QaInputSelectorKind selectorKind = QaInputSelectorKind::DirectTerminal; ///< selector domain.
		std::string terminalId; ///< stable terminal definition identity.
		std::string parameterId; ///< provider parameter selector 전용 identity. DirectTerminal/SequenceItem이면 빈 문자열.
		QaTimeOrdering timeOrdering = QaTimeOrdering::None; ///< 시간 정렬 방식.
		QaInputRoleBindingKind bindingKind = QaInputRoleBindingKind::Acquisition; ///< acquisition 또는 audit-only binding 의미. 기본은 Acquisition.
	};

	/**
	 * @brief 실행과 무관한 input role definition 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaInputRoleDefinition final
	{
	public:
		QaInputRoleDefinition(const QaInputRoleDefinition& other); ///< @param other 깊은 복사 원본.
		QaInputRoleDefinition& operator=(const QaInputRoleDefinition& other); ///< @param other 복사 원본. @return 현재 값.
		QaInputRoleDefinition(QaInputRoleDefinition&& other) noexcept = default; ///< @param other 이동할 원본.
		QaInputRoleDefinition& operator=(QaInputRoleDefinition&& other) noexcept = default; ///< @param other 이동할 원본. @return 현재 값.
		/** @param spec role 입력. @return enum, cardinality, selector 검증 결과. */ static QaCreateResult<QaInputRoleDefinition> create(const QaInputRoleDefinitionSpec& spec);
		/** @return role code. */ const std::string& roleId() const noexcept;
		/** @return role ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return 최소 항목 수. */ std::uint32_t minItems() const noexcept;
		/** @return 최대 항목 수. */ std::uint32_t maxItems() const noexcept;
		/** @return maxItems가 UINT32_MAX이면 true. */ bool isUnbounded() const noexcept;
		/** @return selector kind. */ QaInputSelectorKind selectorKind() const noexcept;
		/** @return acquisition 또는 audit-only binding kind. */ QaInputRoleBindingKind bindingKind() const noexcept;
		/** @return terminal identity. */ const QaIdentity& terminalId() const noexcept;
		/** @return provider parameter identity 존재 여부. DirectTerminal/SequenceItem이면 false. */ bool hasParameterId() const noexcept;
		/** @return provider parameter identity. @throws std::logic_error DirectTerminal/SequenceItem처럼 없으면 발생한다. */ const QaIdentity& parameterId() const;
		/** @return 시간 정렬 방식. */ QaTimeOrdering timeOrdering() const noexcept;
	private:
		QaInputRoleDefinition(QaInputRoleDefinitionSpec spec, QaIdentity terminalId, std::unique_ptr<QaIdentity> parameterId);
		QaInputRoleDefinitionSpec spec_;
		QaIdentity terminalId_;
		std::unique_ptr<QaIdentity> parameterId_;
	};

	/**
	 * @brief 실행별 input binding 입력이다.
	 * @ingroup QaClass
	 */
	struct QaInputBindingRecordSpec final
	{
		std::string roleId; ///< 정의된 role code.
		std::uint32_t ordinal = 0; ///< role 내부 zero-based ordinal.
		std::string acquisitionId; ///< 참조 acquisition UUID.
		bool hasProviderItemIndex = false; ///< provider/sequence item index 감사값 존재 여부.
		std::uint32_t providerItemIndex = 0; ///< provider/sequence 공통 item index 감사값. identity/comparability에서 제외되며 hasProviderItemIndex=false이면 반드시 0.
		bool hasElapsedMs = false; ///< elapsed 값 존재 여부.
		double elapsedMs = 0.0; ///< 0 이상 elapsed milliseconds.
	};

	/**
	 * @brief 검증된 실행별 input binding 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaInputBindingRecord final
	{
	public:
		/** @return role code. */ const std::string& roleId() const noexcept;
		/** @return role 내부 ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return acquisition UUID. */ const std::string& acquisitionId() const noexcept;
		/** @return provider/sequence item index 감사값 존재 여부. */ bool hasProviderItemIndex() const noexcept;
		/** @return uint32 provider/sequence 공통 item index 감사값. */ std::uint32_t providerItemIndex() const noexcept;
		/** @return elapsed 존재 여부. */ bool hasElapsedMs() const noexcept;
		/** @return elapsed milliseconds. */ double elapsedMs() const noexcept;
	private:
		friend class QaInputBindingSet;
		explicit QaInputBindingRecord(QaInputBindingRecordSpec spec);
		QaInputBindingRecordSpec spec_;
	};

	/**
	 * @brief role, acquisition, runtime binding을 독립 복사 소유하는 snapshot이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaInputBindingSet final
	{
	public:
		/** @param roles zero-based contiguous definitions. @param acquisitions 촬영 snapshots. @param bindings runtime bindings. @return reference와 locator 검증 뒤 role별 cardinality, zero-based ordinal gap, 시간 순서로 판정한 결과. 성공값은 항상 complete이다. */ static QaCreateResult<QaInputBindingSet> create(std::vector<QaInputRoleDefinition> roles, std::vector<QaAcquisitionEntry> acquisitions, const std::vector<QaInputBindingRecordSpec>& bindings);
		/** @return role definitions. */ const std::vector<QaInputRoleDefinition>& roles() const noexcept;
		/** @return acquisitions. */ const std::vector<QaAcquisitionEntry>& acquisitions() const noexcept;
		/** @return runtime bindings. */ const std::vector<QaInputBindingRecord>& bindings() const noexcept;
		/** @return 모든 role의 최소 cardinality와 zero-based contiguous ordinal을 만족하면 true. */ bool isComplete() const noexcept;
	private:
		friend class QaRecipeRunSession;
		friend class QaRecipeRunSessionInspection;
		friend class QaExecutionBridgeInspection;
		static QaCreateResult<QaInputBindingSet> createPartial(std::vector<QaInputRoleDefinition> roles,
			std::vector<QaAcquisitionEntry> acquisitions,
			const std::vector<QaInputBindingRecordSpec>& bindings);
		static QaCreateResult<QaInputBindingSet> createValidated(std::vector<QaInputRoleDefinition> roles,
			std::vector<QaAcquisitionEntry> acquisitions,
			const std::vector<QaInputBindingRecordSpec>& bindings, bool allowPartial);
		QaInputBindingSet(std::vector<QaInputRoleDefinition> roles, std::vector<QaAcquisitionEntry> acquisitions,
			std::vector<QaInputBindingRecord> bindings, bool complete);
		std::vector<QaInputRoleDefinition> roles_;
		std::vector<QaAcquisitionEntry> acquisitions_;
		std::vector<QaInputBindingRecord> bindings_;
		bool complete_;
	};

	/**
	 * @brief metric payload 형식이다.
	 * @ingroup QaEnum
	 */
	enum class QaMetricValueType : std::uint32_t { Float64, ///< finite double.
		UInt64, ///< uint64.
		Int64, ///< int64.
		Bool, ///< bool.
		Text ///< strict UTF-8 text.
	};
	/**
	 * @brief metric 비교 방향이다.
	 * @ingroup QaEnum
	 */
	enum class QaMetricDirection : std::uint32_t { HigherIsBetter, ///< 큰 값 우선.
		LowerIsBetter, ///< 작은 값 우선.
		Informational ///< 방향 없음.
	};
	/**
	 * @brief observation 유효성이다.
	 * @ingroup QaEnum
	 */
	enum class QaObservationValidity : std::uint32_t { Valid, ///< canonical value가 있다.
		NotMeasured, ///< 측정하지 않았다.
		Invalid, ///< 측정값이 유효하지 않다.
		NotSupported ///< 지원하지 않는다.
	};

	/**
	 * @brief 값 없이 catalog에 보존할 metric definition 입력이다.
	 * @ingroup QaClass
	 */
	struct QaMetricDefinitionSpec final
	{
		std::string key; ///< 정확히 `^(image|dda)(\.[a-z][a-z0-9-]*){2,}$`인 metric key.
		std::uint32_t comparabilityVersion = 0; ///< 1 이상 version.
		std::string canonicalUnit; ///< strict UTF-8 canonical unit.
		QaMetricValueType type = QaMetricValueType::Float64; ///< payload discriminator.
		QaMetricDirection direction = QaMetricDirection::Informational; ///< 비교 방향.
	};

	/**
	 * @brief catalog가 값 없이 소유할 수 있는 metric definition이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaMetricDefinition final
	{
	public:
		/** @param spec definition 입력. @return exact metric key grammar, version, unit, enum domain을 순서대로 검증한 결과. */ static QaCreateResult<QaMetricDefinition> create(const QaMetricDefinitionSpec& spec);
		/** @return metric key. */ const std::string& key() const noexcept;
		/** @return comparability version. */ std::uint32_t comparabilityVersion() const noexcept;
		/** @return canonical unit. */ const std::string& canonicalUnit() const noexcept;
		/** @return payload type. */ QaMetricValueType type() const noexcept;
		/** @return 비교 방향. */ QaMetricDirection direction() const noexcept;
	private:
		explicit QaMetricDefinition(QaMetricDefinitionSpec spec);
		QaMetricDefinitionSpec spec_;
	};

	/**
	 * @brief discriminator에 해당하는 payload 하나만 보존하는 canonical metric value이다.
	 * @details 잘못된 type getter는 std::logic_error를 발생시킨다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaMetricValue final
	{
	public:
		QaMetricValue(const QaMetricValue& other); ///< @param other 깊은 복사 원본.
		QaMetricValue& operator=(const QaMetricValue& other); ///< @param other 복사 원본. @return 현재 값.
		QaMetricValue(QaMetricValue&& other) noexcept; ///< @param other 이동할 원본.
		QaMetricValue& operator=(QaMetricValue&& other) noexcept; ///< @param other 이동할 원본. @return 현재 값.
		~QaMetricValue(); ///< 내부 canonical payload를 해제한다.
		/** @param value finite double. @return 검증 결과. */ static QaCreateResult<QaMetricValue> createFloat64(double value);
		/** @param value uint64 payload. @return canonical 값. */ static QaCreateResult<QaMetricValue> createUInt64(std::uint64_t value);
		/** @param value int64 payload. @return canonical 값. */ static QaCreateResult<QaMetricValue> createInt64(std::int64_t value);
		/** @param value bool payload. @return canonical 값. */ static QaCreateResult<QaMetricValue> createBool(bool value);
		/** @param value NUL 없는 strict UTF-8 text. @return 검증 결과. */ static QaCreateResult<QaMetricValue> createText(std::string value);
		/** @return payload discriminator. */ QaMetricValueType type() const noexcept;
		/** @return Float64 값. @throws std::logic_error type이 다르면 발생한다. */ double float64Value() const;
		/** @return UInt64 값. @throws std::logic_error type이 다르면 발생한다. */ std::uint64_t uint64Value() const;
		/** @return Int64 값. @throws std::logic_error type이 다르면 발생한다. */ std::int64_t int64Value() const;
		/** @return Bool 값. @throws std::logic_error type이 다르면 발생한다. */ bool boolValue() const;
		/** @return Text 값의 독립 복사. @throws std::logic_error type이 다르면 발생한다. */ std::string textValue() const;
	private:
		struct Impl;
		explicit QaMetricValue(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};

	/**
	 * @brief definition, validity, optional canonical value를 결합하는 observation 입력이다.
	 * @ingroup QaClass
	 */
	struct QaObservationSpec final
	{
		const QaMetricDefinition* definition = nullptr; ///< factory 호출 동안만 필요한 definition.
		QaObservationValidity validity = QaObservationValidity::NotMeasured; ///< validity domain.
		const QaMetricValue* value = nullptr; ///< Valid일 때만 필요한 matching payload.
		std::string reasonCode; ///< non-Valid일 때 필요한 `^[a-z][a-z0-9-]*(\.[a-z][a-z0-9-]*)*$` code.
	};

	/**
	 * @brief definition과 optional canonical value를 깊은 복사 소유하는 observation이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaObservation final
	{
	public:
		QaObservation(const QaObservation& other); ///< @param other 깊은 복사 원본.
		QaObservation& operator=(const QaObservation& other); ///< @param other 복사 원본. @return 현재 값.
		QaObservation(QaObservation&& other) noexcept = default; ///< @param other 이동할 원본.
		QaObservation& operator=(QaObservation&& other) noexcept = default; ///< @param other 이동할 원본. @return 현재 값.
		/** @param spec observation 입력. @return enum, type/value, validity/reason 검증 결과. */ static QaCreateResult<QaObservation> create(const QaObservationSpec& spec);
		/** @return definition. */ const QaMetricDefinition& definition() const noexcept;
		/** @return validity. */ QaObservationValidity validity() const noexcept;
		/** @return canonical value 존재 여부. */ bool hasValue() const noexcept;
		/** @return canonical value. @throws std::logic_error non-Valid이면 발생한다. */ const QaMetricValue& value() const;
		/** @return non-Valid reason code 또는 빈 문자열. */ const std::string& reasonCode() const noexcept;
	private:
		QaObservation(QaMetricDefinition definition, QaObservationValidity validity, std::unique_ptr<QaMetricValue> value, std::string reasonCode);
		QaMetricDefinition definition_;
		QaObservationValidity validity_;
		std::unique_ptr<QaMetricValue> value_;
		std::string reasonCode_;
	};

	/**
	 * @brief top-left 원점의 `[x,x+w) x [y,y+h)` half-open pixel ROI이다.
	 * @details width와 height는 0보다 커야 한다. QaObservationSet::create가 uint32 overflow 없이 x+width, y+height를 계산하고 참조 acquisition의 binning 후 detector resolution bounds 안인지 검증한다.
	 * @ingroup QaClass
	 */
	struct QaRoi final { std::uint32_t x = 0; ///< left pixel, 포함.
		std::uint32_t y = 0; ///< top pixel, 포함.
		std::uint32_t width = 0; ///< width pixel, 1 이상.
		std::uint32_t height = 0; ///< height pixel, 1 이상.
	};

	/**
	 * @brief binding을 통해 acquisition을 참조하는 evidence 입력이다.
	 * @ingroup QaClass
	 */
	struct QaEvidenceReferenceSpec final
	{
		std::string evidenceId; ///< `^[a-z][a-z0-9-]*(\.[a-z][a-z0-9-]*)*$` stable evidence code.
		std::string roleId; ///< binding role code.
		std::uint32_t ordinal = 0; ///< role binding ordinal.
		bool hasRoi = false; ///< ROI 존재 여부.
		QaRoi roi; ///< top-left half-open ROI.
	};

	/**
	 * @brief 검증된 evidence reference이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaEvidenceReference final
	{
	public:
		/** @return evidence code. */ const std::string& evidenceId() const noexcept;
		/** @return role code. */ const std::string& roleId() const noexcept;
		/** @return role ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return ROI 존재 여부. */ bool hasRoi() const noexcept;
		/** @return top-left half-open ROI. */ const QaRoi& roi() const noexcept;
	private:
		friend class QaObservationSet;
		explicit QaEvidenceReference(QaEvidenceReferenceSpec spec);
		QaEvidenceReferenceSpec spec_;
	};

	/**
	 * @brief Run 사이 비교에 사용하는 연속 환경 조건의 한 시점 값이다.
	 * @details factory가 key 순서로 정규화해 QaRunContext 수명 동안 불변 snapshot으로 보존한다.
	 * @ingroup QaClass
	 */
	struct QaRunEnvironmentCondition final
	{
		std::string key; ///< 조건을 식별하는 비어 있지 않은 안정 코드이다.
		std::string canonicalUnit; ///< value에 적용되며 비교 정책과 정확히 일치해야 하는 canonical 단위이다.
		double value = 0.0; ///< canonicalUnit 단위의 유한한 연속 조건 값이다.
	};

	/**
	 * @brief 선택 Job별 계산 protocol identity 입력이다.
	 * @details recipe의 jobIndex와 해당 계산 protocol의 semantic digest를 Run 수명 동안 고정한다.
	 * @ingroup QaClass
	 */
	struct QaCalculationProtocolEntry final
	{
		std::uint32_t jobIndex = 0; ///< recipe 안에서 계산 대상을 식별하는 0 기반 Job index이다.
		std::string sha256; ///< 계산 protocol canonical payload의 64자리 lowercase SHA-256 digest이다.
		std::uint64_t targetToolNodeId = 0; ///< 0이면 legacy Job protocol, nonzero면 target 전용 protocol이다.
	};

	/**
	 * @brief Run 생성 시 고정하는 공통 비교 context이다.
	 * @details 조건은 key 순서, 계산 protocol은 jobIndex 순서로 정규화한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunContext final
	{
	public:
		/**
		 * @param equipmentIdentity 비교 대상 장비를 식별하는 필수 identity.
		 * @param firmwareIdentity 장비 firmware 구성을 식별하는 필수 identity.
		 * @param correctionIdentity 적용한 보정 구성을 식별하는 필수 identity.
		 * @param measurementConfigurationIdentity 측정 구성을 식별하는 필수 identity.
		 * @param procedureIdentity 측정 절차를 식별하는 필수 identity.
		 * @param conditions key가 고유하고 값이 유한해야 하는 연속 환경 조건 snapshot.
		 * @param calculationProtocols jobIndex가 고유한 선택 Job별 calculation protocol digest.
		 * @return 입력을 검증하고 key와 jobIndex 순서로 정규화한 context 또는 첫 진단.
		 */
		static QaCreateResult<QaRunContext> create(std::string equipmentIdentity,
			std::string firmwareIdentity, std::string correctionIdentity,
			std::string measurementConfigurationIdentity, std::string procedureIdentity,
			std::vector<QaRunEnvironmentCondition> conditions,
			std::vector<QaCalculationProtocolEntry> calculationProtocols);
		/** @return 이 객체 수명 동안 유효한 장비 identity 참조. */ const QaIdentity& equipmentIdentity() const noexcept;
		/** @return 이 객체 수명 동안 유효한 firmware identity 참조. */ const QaIdentity& firmwareIdentity() const noexcept;
		/** @return 이 객체 수명 동안 유효한 correction identity 참조. */ const QaIdentity& correctionIdentity() const noexcept;
		/** @return 이 객체 수명 동안 유효한 측정 configuration identity 참조. */ const QaIdentity& measurementConfigurationIdentity() const noexcept;
		/** @return 이 객체 수명 동안 유효한 절차 identity 참조. */ const QaIdentity& procedureIdentity() const noexcept;
		/** @return 이 객체 수명 동안 유효하며 key 오름차순으로 정렬된 연속 환경 조건. */ const std::vector<QaRunEnvironmentCondition>& conditions() const noexcept;
		/** @return 이 객체 수명 동안 유효하며 jobIndex 오름차순으로 정렬된 계산 protocol identity. */ const std::vector<QaCalculationProtocolEntry>& calculationProtocols() const noexcept;
	private:
		QaRunContext(QaIdentity equipmentIdentity, QaIdentity firmwareIdentity,
			QaIdentity correctionIdentity, QaIdentity measurementConfigurationIdentity,
			QaIdentity procedureIdentity, std::vector<QaRunEnvironmentCondition> conditions,
			std::vector<QaCalculationProtocolEntry> calculationProtocols);
		QaIdentity equipmentIdentity_;
		QaIdentity firmwareIdentity_;
		QaIdentity correctionIdentity_;
		QaIdentity measurementConfigurationIdentity_;
		QaIdentity procedureIdentity_;
		std::vector<QaRunEnvironmentCondition> conditions_;
		std::vector<QaCalculationProtocolEntry> calculationProtocols_;
	};

	/**
	 * @brief attempt target, bindings/acquisitions, observations/evidence를 깊은 복사 소유하는 snapshot이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaObservationSet final
	{
	public:
		/** @param attemptId lowercase UUIDv4. @param effectiveAtUtcMs 관측 대표 UTC Unix milliseconds. @param target tool target. @param inputBindings input snapshot. @param observations metric observations. @param evidence evidence 입력. @return 중복, reference, ROI width/height>0, uint32 overflow-safe end 좌표, 참조 acquisition의 detector resolution bounds를 순서대로 검증한 결과. @details ROI 좌표는 `[x,x+w) x [y,y+h)`이며 factory가 bounds 검증을 소유한다. */ static QaCreateResult<QaObservationSet> create(std::string attemptId, std::int64_t effectiveAtUtcMs, const QaToolTargetIdentity& target, const QaInputBindingSet& inputBindings, std::vector<QaObservation> observations, const std::vector<QaEvidenceReferenceSpec>& evidence);
		/** @return attempt UUID. */ const std::string& attemptId() const noexcept;
		/** @return 관측 대표 UTC Unix milliseconds. */ std::int64_t effectiveAtUtcMs() const noexcept;
		/** @return target snapshot. */ const QaToolTargetIdentity& target() const noexcept;
		/** @return input/acquisition snapshot. */ const QaInputBindingSet& inputBindings() const noexcept;
		/** @return metric observations. */ const std::vector<QaObservation>& observations() const noexcept;
		/** @return evidence references. */ const std::vector<QaEvidenceReference>& evidence() const noexcept;
	private:
		QaObservationSet(std::string attemptId, std::int64_t effectiveAtUtcMs, QaToolTargetIdentity target, QaInputBindingSet inputBindings, std::vector<QaObservation> observations, std::vector<QaEvidenceReference> evidence);
		std::string attemptId_;
		std::int64_t effectiveAtUtcMs_;
		QaToolTargetIdentity target_;
		QaInputBindingSet inputBindings_;
		std::vector<QaObservation> observations_;
		std::vector<QaEvidenceReference> evidence_;
	};

	/**
	 * @brief attempt 상태의 전체 domain이다.
	 * @ingroup QaEnum
	 */
	enum class QaAttemptState : std::uint32_t { Created, ///< 생성됨.
		Collecting, ///< 입력 수집 중.
		Executing, ///< 실행 중.
		Succeeded, ///< 성공.
		Cached, ///< cache 적중.
		Failed, ///< 실패.
		Canceled ///< 취소.
	};
	/**
	 * @brief selected job 전체에서 계산하는 run 상태이다.
	 * @ingroup QaEnum
	 */
	enum class QaRunStatus : std::uint32_t { Completed, ///< 모두 accepted.
		Canceled, ///< unresolved 취소 존재.
		Failed, ///< unresolved 실패 존재.
		Incomplete ///< 아직 비terminal 또는 이력 없음.
	};

	/**
	 * @brief Pipeline live pointer 없이 보존하는 실행 상태 domain이다.
	 * @ingroup QaEnum
	 */
	enum class QaExecutionStatus : std::uint32_t
	{
		NotRun, ///< 실행 전.
		Skipped, ///< 선행 실패 뒤 건너뜀.
		Cached, ///< 캐시 상태만 확인됨.
		Blocked, ///< 입력 등으로 실행 불가.
		Succeeded, ///< 실행 성공.
		Failed, ///< 실행 실패.
		Canceled ///< 실행 취소.
	};

	/**
	 * @brief 검증 시점 terminal payload의 pointer-free descriptor proof이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaTerminalExecutionProof final
	{
	public:
		/** @return role input이면 role ID, result output이면 빈 문자열. */ const std::string& roleId() const noexcept;
		/** @return terminal ID. */ const std::string& terminalId() const noexcept;
		/** @return terminal ordinal. */ std::uint32_t ordinal() const noexcept;
		/** @return snapshot이 요구한 canonical data type. */ const std::string& expectedDataType() const noexcept;
		/** @return snapshot accepted data types의 exact order. */ const std::vector<std::string>& acceptedDataTypes() const noexcept;
		/** @return snapshot required flag. */ bool required() const noexcept;
		/** @return snapshot connectable flag. */ bool connectable() const noexcept;
		/** @return live terminal에서 확인한 actual data type. */ const std::string& actualDataType() const noexcept;
		/** @return payload가 존재했으면 true. */ bool present() const noexcept;
	private:
		friend class QaJobExecutionBridge;
		friend class QaExecutionBridgeInspection;
		friend class QaRunRecordCodecInternal;
		QaTerminalExecutionProof(std::string roleId, std::string terminalId, std::uint32_t ordinal,
			std::string expectedDataType, std::vector<std::string> acceptedDataTypes,
			bool required, bool connectable, std::string actualDataType, bool present);
		std::string roleId_;
		std::string terminalId_;
		std::uint32_t ordinal_;
		std::string expectedDataType_;
		std::vector<std::string> acceptedDataTypes_;
		bool required_;
		bool connectable_;
		std::string actualDataType_;
		bool present_;
	};

	/**
	 * @brief 한 Job 실행의 귀속과 검증 결과를 보존하는 pointer-free proof이다.
	 * @details live Job, Tool, result 또는 output pointer를 소유하지 않는다. callerExecutionId는
	 * 호출자가 `run()` 반환부터 processor commit까지 동일 객체와 public result field를 변경하지
	 * 않았다고 증언한 실행 ID이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaJobExecutionProof final
	{
	public:
		/** @return proof lowercase UUIDv4. */ const std::string& proofId() const noexcept;
		/** @return 소속 run lowercase UUIDv4. */ const std::string& runId() const noexcept;
		/** @return 소속 attempt lowercase UUIDv4. */ const std::string& attemptId() const noexcept;
		/** @return 호출자 실행 identity. */ const std::string& callerExecutionId() const noexcept;
		/** @return caller attestation contract version. 현재 값은 1이다. */ std::uint32_t callerAttestationContractVersion() const noexcept;
		/** @return caller가 무변경을 증언했으면 true. */ bool callerAttestedUnchanged() const noexcept;
		/** @return Job root 상태. */ QaExecutionStatus rootStatus() const noexcept;
		/** @return observation target 상태. */ QaExecutionStatus targetStatus() const noexcept;
		/** @return target top-level ordinal. */ std::uint32_t targetOrdinal() const noexcept;
		/** @return target ToolNodeId. */ std::uint64_t targetToolNodeId() const noexcept;
		/** @return target ToolTypeId. */ const std::string& targetToolTypeId() const noexcept;
		/** @return result output proof. */ const QaTerminalExecutionProof& output() const noexcept;
		/** @return 첫 role input proof. @throws std::logic_error role이 없으면 발생한다. */ const QaTerminalExecutionProof& roleInput() const;
		/** @return capability role 순서의 input proof. */ const std::vector<QaTerminalExecutionProof>& roleInputs() const noexcept;
	private:
		friend class QaJobExecutionBridge;
		friend class QaExecutionBridgeInspection;
		friend class QaRunRecordCodecInternal;
		QaJobExecutionProof(std::string proofId, std::string runId, std::string attemptId,
			std::string callerExecutionId, std::uint32_t callerAttestationContractVersion, bool callerAttestedUnchanged,
			QaExecutionStatus rootStatus, QaExecutionStatus targetStatus,
			std::uint32_t targetOrdinal, std::uint64_t targetToolNodeId,
			std::string targetToolTypeId, QaTerminalExecutionProof output,
			std::vector<QaTerminalExecutionProof> roleInputs);
		std::string proofId_;
		std::string runId_;
		std::string attemptId_;
		std::string callerExecutionId_;
		std::uint32_t callerAttestationContractVersion_;
		bool callerAttestedUnchanged_;
		QaExecutionStatus rootStatus_;
		QaExecutionStatus targetStatus_;
		std::uint32_t targetOrdinal_;
		std::uint64_t targetToolNodeId_;
		std::string targetToolTypeId_;
		QaTerminalExecutionProof output_;
		std::vector<QaTerminalExecutionProof> roleInputs_;
	};

	/**
	 * @brief selected job 입력이다.
	 * @ingroup QaClass
	 */
	struct QaSelectedJobSpec final { std::string jobId; ///< run 내부 stable job identity.
		const QaJobTargetIdentity* target = nullptr; ///< factory 호출 동안만 유효한 target.
		std::vector<std::uint64_t> targetToolNodeIds; ///< schema v2에서 준비된 target NodeId 집합. 비우면 legacy/low-level 입력이다.
	};

	/**
	 * @brief RunRecord가 복사 소유하는 selected job 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaSelectedJob final
	{
	public:
		/** @return job identity. */ const std::string& jobId() const noexcept;
		/** @return job target snapshot. */ const QaJobTargetIdentity& target() const noexcept;
		/** @return 준비 시 확정된 target NodeId 집합. legacy v1이면 비어 있다. */ const std::vector<std::uint64_t>& targetToolNodeIds() const noexcept;
	private:
		friend class QaRunRecord;
		QaSelectedJob(std::string jobId, QaJobTargetIdentity target, std::vector<std::uint64_t> targetToolNodeIds);
		std::string jobId_;
		QaJobTargetIdentity target_;
		std::vector<std::uint64_t> targetToolNodeIds_;
	};

	/**
	 * @brief receipt diagnostic factory 입력이다.
	 * @ingroup QaClass
	 */
	struct QaDiagnosticSpec final { std::string code; ///< 정확히 `^[a-z][a-z0-9-]*(\.[a-z][a-z0-9-]*)*$`인 stable code.
		std::string message; ///< NUL 없는 strict UTF-8 설명.
	};

	/**
	 * @brief attempt history factory 입력이다.
	 * @ingroup QaClass
	 */
	struct QaMeasurementRecordSpec;
	struct QaAttemptRecordSpec final
	{
		std::string attemptId; ///< lowercase UUIDv4.
		std::string jobId; ///< selected job identity.
		QaAttemptState state = QaAttemptState::Created; ///< 7-state domain.
		bool accepted = false; ///< 값 factory에서 검증한 Succeeded/Cached 선택 여부. Runner의 Cached 실행은 false이다.
		const QaToolTargetIdentity* target = nullptr; ///< 깊은 복사할 attempt target.
		const QaInputBindingSet* inputBindings = nullptr; ///< observation 유무와 무관한 provenance snapshot.
		std::vector<QaDiagnosticSpec> receiptDiagnostics; ///< 전체 code/message 진단.
		const QaObservationSet* observationSet = nullptr; ///< accepted attempt의 선택 observation snapshot.
		const QaJobExecutionProof* executionProof = nullptr; ///< optional Bridge execution proof. legacy direct factory는 null을 허용한다.
		const std::vector<QaMeasurementRecordSpec>* measurements = nullptr; ///< schema v2 target별 측정. null이면 기존 단일 target 필드를 사용한다.
	};

	/**
	 * @brief 같은 attempt에서 선택된 생산자 output과 소비자 input의 직접 연결 증거이다.
	 * @details live pointer를 보존하지 않고 생산자 execution proof와 양쪽 terminal identity,
	 * 실제 payload type을 기록한다. `QaRunRecord` 생성 시 같은 attempt의 생산자 proof와 다시 대조한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaDependencyExecutionProof final
	{
	public:
		/** @param roleId 소비자 capability role ID. @param producerTarget 생산자 target snapshot.
		 * @param producerExecutionProofId 같은 attempt 생산자의 proof UUID.
		 * @param producerOutputTerminalId 실제 연결된 생산자 output terminal ID.
		 * @param consumerInputTerminalId 실제 연결된 소비자 input terminal ID.
		 * @param payloadDataType 양 terminal에서 확인한 실제 data type.
		 * @param producerInputBindings 같은 attempt 생산자 measurement의 acquisition provenance snapshot.
		 * @return 문자열과 identity를 검증한 pointer-free 증거. */
		static QaCreateResult<QaDependencyExecutionProof> create(std::string roleId,
			const QaToolTargetIdentity& producerTarget, std::string producerExecutionProofId,
			std::string producerOutputTerminalId, std::string consumerInputTerminalId,
			std::string payloadDataType, const QaInputBindingSet& producerInputBindings);
		/** @return 소비자 role ID. */ const std::string& roleId() const noexcept;
		/** @return 생산자 target snapshot. */ const QaToolTargetIdentity& producerTarget() const noexcept;
		/** @return 같은 attempt 생산자 execution proof UUID. */ const std::string& producerExecutionProofId() const noexcept;
		/** @return 생산자 output terminal ID. */ const std::string& producerOutputTerminalId() const noexcept;
		/** @return 소비자 input terminal ID. */ const std::string& consumerInputTerminalId() const noexcept;
		/** @return 검증 시점 실제 payload data type. */ const std::string& payloadDataType() const noexcept;
		/** @return 같은 attempt 생산자 measurement의 입력 provenance snapshot. */ const QaInputBindingSet& producerInputBindings() const noexcept;
	private:
		QaDependencyExecutionProof(std::string roleId, QaToolTargetIdentity producerTarget,
			std::string producerExecutionProofId, std::string producerOutputTerminalId,
			std::string consumerInputTerminalId, std::string payloadDataType,
			QaInputBindingSet producerInputBindings);
		std::string roleId_;
		QaToolTargetIdentity producerTarget_;
		std::string producerExecutionProofId_;
		std::string producerOutputTerminalId_;
		std::string consumerInputTerminalId_;
		std::string payloadDataType_;
		QaInputBindingSet producerInputBindings_;
	};

	/** @brief 한 Job attempt 안의 target별 측정 입력이다. @ingroup QaClass */
	struct QaMeasurementRecordSpec final
	{
		std::string executionToolName; ///< 실행 시점의 정규화된 Tool 이름 snapshot.
		QaAttemptState state = QaAttemptState::Created; ///< target 실행 상태.
		const QaToolTargetIdentity* target = nullptr; ///< target identity.
		const QaInputBindingSet* inputBindings = nullptr; ///< target 전용 입력 snapshot.
		std::vector<QaDiagnosticSpec> diagnostics; ///< target 전용 진단.
		const QaObservationSet* observationSet = nullptr; ///< optional observation.
		const QaJobExecutionProof* executionProof = nullptr; ///< optional execution proof.
		std::vector<QaDependencyExecutionProof> dependencyProofs; ///< 같은 attempt의 검증된 직접 생산자 연결.
	};

	/**
	 * @brief 한 Job 실행 안에서 이름으로 선택된 하나의 측정 기록이다.
	 * @details 이름은 실행 시점 snapshot이며 identity는 NodeId/type이다. 입력, proof와 observation을 깊게 복사한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaMeasurementRecord final
	{
	public:
		QaMeasurementRecord(const QaMeasurementRecord& other); ///< @param other 깊은 복사 원본.
		QaMeasurementRecord& operator=(const QaMeasurementRecord& other); ///< @return 깊은 복사된 현재 값.
		QaMeasurementRecord(QaMeasurementRecord&&) noexcept = default; ///< 이동 생성.
		QaMeasurementRecord& operator=(QaMeasurementRecord&&) noexcept = default; ///< 이동 대입.
		/** @return 실행 시점 Tool 이름. legacy v1이면 빈 문자열. */ const std::string& executionToolName() const noexcept;
		/** @return target 상태. */ QaAttemptState state() const noexcept;
		/** @return target identity. */ const QaToolTargetIdentity& target() const noexcept;
		/** @return target 전용 입력 snapshot. */ const QaInputBindingSet& inputBindings() const noexcept;
		/** @return target 전용 진단. */ const std::vector<QaDiagnostic>& diagnostics() const noexcept;
		/** @return observation 존재 여부. */ bool hasObservationSet() const noexcept;
		/** @return observation. @throws std::logic_error 없으면 발생한다. */ const QaObservationSet& observationSet() const;
		/** @return proof 존재 여부. */ bool hasExecutionProof() const noexcept;
		/** @return proof. @throws std::logic_error 없으면 발생한다. */ const QaJobExecutionProof& executionProof() const;
		/** @return 같은 attempt에서 검증한 직접 생산자 연결 증거. */ const std::vector<QaDependencyExecutionProof>& dependencyProofs() const noexcept;
	private:
		friend class QaRunRecord;
		friend class QaRecipeRunSession;
		QaMeasurementRecord(std::string executionToolName, QaAttemptState state,
			QaToolTargetIdentity target, QaInputBindingSet inputBindings,
			std::vector<QaDiagnostic> diagnostics, std::unique_ptr<QaObservationSet> observationSet,
			std::unique_ptr<QaJobExecutionProof> executionProof,
			std::vector<QaDependencyExecutionProof> dependencyProofs);
		std::string executionToolName_;
		QaAttemptState state_;
		QaToolTargetIdentity target_;
		QaInputBindingSet inputBindings_;
		std::vector<QaDiagnostic> diagnostics_;
		std::unique_ptr<QaObservationSet> observationSet_;
		std::unique_ptr<QaJobExecutionProof> executionProof_;
		std::vector<QaDependencyExecutionProof> dependencyProofs_;
	};

	/**
	 * @brief target, input/acquisition provenance, diagnostics, optional observation을 독립 소유하는 attempt 값이다.
	 * @details factory 입력 포인터는 QaRunRecord::create 호출 동안만 필요하다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaAttemptRecord final
	{
	public:
		QaAttemptRecord(const QaAttemptRecord& other); ///< @param other 깊은 복사 원본.
		QaAttemptRecord& operator=(const QaAttemptRecord& other); ///< @param other 복사 원본. @return 현재 값.
		QaAttemptRecord(QaAttemptRecord&& other) noexcept = default; ///< @param other 이동할 원본.
		QaAttemptRecord& operator=(QaAttemptRecord&& other) noexcept = default; ///< @param other 이동할 원본. @return 현재 값.
		/** @return attempt UUID. */ const std::string& attemptId() const noexcept;
		/** @return selected job identity. */ const std::string& jobId() const noexcept;
		/** @return 7-state attempt 상태. */ QaAttemptState state() const noexcept;
		/** @return accepted 여부. */ bool accepted() const noexcept;
		/** @return 단일 target snapshot. @throws std::logic_error multi-target attempt이면 발생한다. */ const QaToolTargetIdentity& target() const;
		/** @return 단일 target의 input/acquisition snapshot. @throws std::logic_error multi-target attempt이면 발생한다. */ const QaInputBindingSet& inputBindings() const;
		/** @return 전체 receipt diagnostics. */ const std::vector<QaDiagnostic>& receiptDiagnostics() const noexcept;
		/** @return 단일 target observation 존재 여부. @throws std::logic_error multi-target attempt이면 발생한다. */ bool hasObservationSet() const;
		/** @return 단일 target observation snapshot. @throws std::logic_error multi-target이거나 없으면 발생한다. */ const QaObservationSet& observationSet() const;
		/** @return 단일 target execution proof 존재 여부. @throws std::logic_error multi-target attempt이면 발생한다. */ bool hasExecutionProof() const;
		/** @return 단일 target execution proof. @throws std::logic_error multi-target이거나 없으면 발생한다. */ const QaJobExecutionProof& executionProof() const;
		/** @return schema v2 target별 측정. legacy v1도 단일 항목으로 투영한다. */ const std::vector<QaMeasurementRecord>& measurements() const noexcept;
	private:
		friend class QaRunRecord;
		friend class QaRunRecordCodecInternal;
		QaAttemptRecord(std::string attemptId, std::string jobId, QaAttemptState state, bool accepted, QaToolTargetIdentity target, QaInputBindingSet inputBindings, std::vector<QaDiagnostic> receiptDiagnostics, std::unique_ptr<QaObservationSet> observationSet, std::unique_ptr<QaJobExecutionProof> executionProof, std::vector<QaMeasurementRecord> measurements, bool authoritativeMeasurements);
		std::string attemptId_;
		std::string jobId_;
		QaAttemptState state_;
		bool accepted_;
		QaToolTargetIdentity target_;
		QaInputBindingSet inputBindings_;
		std::vector<QaDiagnostic> receiptDiagnostics_;
		std::unique_ptr<QaObservationSet> observationSet_;
		std::unique_ptr<QaJobExecutionProof> executionProof_;
		std::vector<QaMeasurementRecord> measurements_;
		bool authoritativeMeasurements_ = false;
	};

	/**
	 * @brief selected jobs와 retry attempt 전체를 보존하는 run 값이다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunRecord final
	{
	public:
		QaRunRecord(const QaRunRecord& other); ///< @param other 깊은 복사 원본.
		QaRunRecord& operator=(const QaRunRecord& other); ///< @param other 깊은 복사 원본. @return 현재 값.
		QaRunRecord(QaRunRecord&& other) noexcept = default; ///< 이동 생성.
		QaRunRecord& operator=(QaRunRecord&& other) noexcept = default; ///< 이동 대입.
		/** @param recipeIdentity run recipe. @param runId lowercase UUIDv4. @param externalRunId 선택 opaque identity. @param startedAtUtcMs 양수 Run 시작 UTC Unix milliseconds. @param finalizedAtUtcMs 시작 이상인 완료 UTC Unix milliseconds. @param selectedJobs 비어 있지 않은 고유 job set. @param attempts 전체 retry history. @param context optional run comparison context. @return 선언 순서의 ID/시간/target/snapshot/accepted 검증 결과. @details 모든 selected job이 accepted이면 과거 실패·취소보다 Completed를 먼저 계산한다. */ static QaCreateResult<QaRunRecord> create(const QaRecipeContentIdentity& recipeIdentity, std::string runId, std::string externalRunId, std::int64_t startedAtUtcMs, std::int64_t finalizedAtUtcMs, const std::vector<QaSelectedJobSpec>& selectedJobs, const std::vector<QaAttemptRecordSpec>& attempts, const QaRunContext* context = nullptr);
		/** @return recipe identity. */ const QaRecipeContentIdentity& recipeIdentity() const noexcept;
		/** @return run UUID. */ const std::string& runId() const noexcept;
		/** @return external run id 존재 여부. */ bool hasExternalRunId() const noexcept;
		/** @return external run id 또는 빈 문자열. */ const std::string& externalRunId() const noexcept;
		/** @return Run 시작 UTC Unix milliseconds. */ std::int64_t startedAtUtcMs() const noexcept;
		/** @return Run 완료 UTC Unix milliseconds. */ std::int64_t finalizedAtUtcMs() const noexcept;
		/** @return selected job snapshots. */ const std::vector<QaSelectedJob>& selectedJobs() const noexcept;
		/** @return retry history와 provenance snapshots. */ const std::vector<QaAttemptRecord>& attempts() const noexcept;
		/** @return 비교 context 존재 여부. */ bool hasContext() const noexcept;
		/** @return 비교 context. @throws std::logic_error 없으면 발생한다. */ const QaRunContext& context() const;
		/** @return 계산된 run 상태. */ QaRunStatus status() const noexcept;
	private:
		friend class QaRunRecordRepositoryInspection;
		friend class QaRunRecordCodecInternal;
		QaRunRecord(QaRecipeContentIdentity recipeIdentity, std::string runId, std::string externalRunId, std::int64_t startedAtUtcMs, std::int64_t finalizedAtUtcMs, std::vector<QaSelectedJob> selectedJobs, std::vector<QaAttemptRecord> attempts, std::unique_ptr<QaRunContext> context, QaRunStatus status);
		QaRecipeContentIdentity recipeIdentity_;
		std::string runId_;
		std::string externalRunId_;
		std::int64_t startedAtUtcMs_;
		std::int64_t finalizedAtUtcMs_;
		std::vector<QaSelectedJob> selectedJobs_;
		std::vector<QaAttemptRecord> attempts_;
		std::unique_ptr<QaRunContext> context_;
		QaRunStatus status_;
		bool legacyCodecV1_ = false;
	};

	/**
	 * @return BCrypt system RNG가 생성한 lowercase UUIDv4 결과 또는 RNG 실패 진단.
	 * @ingroup QaFunction
	 */ RIGELQA_API QaCreateResult<std::string> createQaUuidV4();
	/**
	 * @param value 검사할 문자열. @return lowercase UUIDv4 형식이면 true.
	 * @ingroup QaFunction
	 */ RIGELQA_API bool isQaUuidV4(const std::string& value) noexcept;
	/**
	 * @return 현재 UTC Unix milliseconds.
	 * @ingroup QaFunction
	 */ RIGELQA_API std::int64_t qaUtcNowMilliseconds() noexcept;
}

#ifdef _MSC_VER
# pragma warning(pop)
#endif
