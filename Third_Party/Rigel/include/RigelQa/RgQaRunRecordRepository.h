#pragma once

/**
 * @file RgQaRunRecordRepository.h
 * @brief 완료된 QA RunRecord의 canonical codec과 불변 파일 저장소를 제공한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaValues.h"

#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4251)
#endif

namespace rg
{
	class QaRunRecordRepositoryInspection;
	/**
	 * @brief `rigel-qa-run-record` schema v1 canonical JSON codec이다.
	 * @details locale에 독립적인 canonical JSON과 semantic payload SHA-256을 사용하며 strict schema만 허용한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunRecordCodec final
	{
	  public:
		/** @param record 직렬화할 검증된 RunRecord. @return canonical envelope JSON 또는 codec 진단. */
		static QaCreateResult<std::string> encode(const QaRunRecord& record);
		/** @param json strict UTF-8 schema v1 envelope. @return schema, enum, identity, digest를 검증해 재구성한
		 * RunRecord 또는 codec 진단. */
		static QaCreateResult<QaRunRecord> decode(const std::string& json);
		/** @param record digest를 계산할 검증된 RunRecord. @return canonical record payload의 64자리 lowercase SHA-256
		 * 또는 codec 진단. */
		static QaCreateResult<std::string> digest(const QaRunRecord& record);
	};

	/** @brief 저장소 append 결과이다. @ingroup QaEnum */
	enum class QaRunRecordAppendStatus : std::uint32_t
	{
		Inserted,       ///< 같은 디렉터리의 임시 파일을 새 불변 final로 원자 commit했다.
		AlreadyPresent, ///< 같은 Run ID와 같은 canonical record final이 이미 있다.
		Conflict        ///< 같은 Run ID에 다른 canonical record final이 있어 변경하지 않았다.
	};

	/**
	 * @brief run ID별 immutable final 파일을 소유하는 move-only 저장소이다.
	 * @details open부터 소멸까지 root exclusive lock을 보유한다. 시작 시 정상 final만 replay하고 손상 파일은
	 * 원래 codec 진단과 함께 quarantine한다. 격리 이동이 실패해도 해당 final은 채택하지 않고 정상 record는 유지한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaRunRecordRepository final
	{
	  public:
		QaRunRecordRepository(const QaRunRecordRepository&) = delete;            ///< 복사 생성을 금지한다.
		QaRunRecordRepository& operator=(const QaRunRecordRepository&) = delete; ///< 복사 대입을 금지한다.
		/** @param other root lock과 replay snapshot 소유권을 이동할 저장소. */
		QaRunRecordRepository(QaRunRecordRepository&& other) noexcept;
		/** @param other root lock과 replay snapshot 소유권을 이동할 저장소. @return 현재 저장소. */
		QaRunRecordRepository& operator=(QaRunRecordRepository&& other) noexcept;
		/** @brief root exclusive lock과 내부 snapshot을 해제한다. */
		~QaRunRecordRepository();
		/**
		 * @param rootUtf8 저장소 디렉터리의 strict UTF-8 경로. 호출 성공부터 반환 객체 소멸까지 exclusive lock
		 * 대상이다.
		 * @return 정상 final을 Run 시작 시각과 runId 순서로 replay한 저장소 또는 root, lock, enumeration 진단.
		 */
		static QaCreateResult<QaRunRecordRepository> open(std::string rootUtf8);
		/**
		 * @param record 불변 final로 저장할 검증된 RunRecord.
		 * @return 새 삽입, canonical idempotent 또는 같은 Run ID의 충돌 상태, 혹은 I/O 진단.
		 */
		QaCreateResult<QaRunRecordAppendStatus> append(const QaRunRecord& record);
		/** @param runId 찾을 lowercase UUIDv4. @return 저장소 수명 동안 유효한 record 포인터 또는 없으면 nullptr. */
		const QaRunRecord* find(const std::string& runId) const noexcept;
		/** @return 저장소 수명 동안 유효한 `(startedAtUtcMs, runId)` 오름차순 정상 committed record snapshot. */
		const std::vector<QaRunRecord>& records() const noexcept;
		/**
		 * @param fromInclusiveUtcMs 포함할 최소 양수 Run 시작 UTC Unix milliseconds.
		 * @param toExclusiveUtcMs 제외할 최대 Run 시작 UTC Unix milliseconds.
		 * @return half-open 범위에 속한 전체 RunRecord의 `(startedAtUtcMs, runId)` 순서 deep copy 또는
		 * `qa.repository.range-invalid`.
		 */
		QaCreateResult<std::vector<QaRunRecord>> recordsStartedInRange(
			std::int64_t fromInclusiveUtcMs, std::int64_t toExclusiveUtcMs) const;
		/** @return 저장소 수명 동안 유효한 파일명 처리 순서의 replay/quarantine 진단. */
		const std::vector<QaDiagnostic>& replayDiagnostics() const noexcept;

	  private:
		friend class QaRunRecordRepositoryInspection;
		struct Impl;
		explicit QaRunRecordRepository(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};
} // namespace rg

#ifdef _MSC_VER
#pragma warning(pop)
#endif
