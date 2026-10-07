#pragma once

/** @file RgQaBaselineRepository.h @brief 승인 Baseline canonical codec과 전용 불변 저장소를 제공한다. @ingroup Qa */

#include "RgQaApi.h"
#include "RgQaBaseline.h"

#include <memory>
#include <string>
#include <vector>

namespace rg
{
	/** @brief Baseline append 결과이다. @details 같은 ID의 semantic digest 비교로 재시도와 충돌을 구분한다. @ingroup QaEnum */
	enum class QaBaselineAppendStatus : std::uint32_t
	{
		Inserted,       ///< 새 immutable final을 기록했다.
		AlreadyPresent, ///< 같은 ID와 digest가 이미 존재한다.
		Conflict        ///< 같은 ID의 다른 내용이 존재한다.
	};

	/** @brief `rigel-qa-baseline` schema v1 canonical JSON codec이다. @details typed source와 통계를 다시 계산해 검증하며 canonical payload의 SHA-256을 사용한다. @ingroup QaClass */
	class RIGELQA_API QaBaselineCodec final
	{
	  public:
		/** @param baseline 직렬화할 Baseline. @return canonical JSON envelope 또는 진단. */
		static QaCreateResult<std::string> encode(const QaBaseline& baseline);
		/** @param json strict UTF-8 JSON envelope. @return 재검증한 Baseline 또는 진단. */
		static QaCreateResult<QaBaseline> decode(const std::string& json);
		/** @param baseline digest 대상. @return canonical semantic payload SHA-256. */
		static QaCreateResult<std::string> digest(const QaBaseline& baseline);
	};

	/** @brief 저장소 replay와 lineage의 advisory 진단이다. @details 누락·cycle 관계, orphan·손상 파일 quarantine와 I/O 문제를 정상 Baseline snapshot과 분리해 제공한다. @ingroup QaClass */
	struct QaBaselineRepositoryDiagnostic final
	{
		std::string baselineId; ///< 관계 진단의 Baseline UUID이다.
		std::string code;       ///< 안정 진단 코드이다.
	};

	/** @brief 전용 root lock과 Baseline snapshot을 소유하는 move-only 저장소이다. @details open부터 소멸까지 exclusive lock을 유지하고 temporary write·flush·원자 rename으로 기존 final을 덮어쓰지 않는다. replay는 손상 final과 orphan temporary를 격리한다. @ingroup QaClass */
	class RIGELQA_API QaBaselineRepository final
	{
	  public:
		QaBaselineRepository(const QaBaselineRepository&) = delete; ///< 복사 생성을 금지한다.
		QaBaselineRepository& operator=(const QaBaselineRepository&) = delete; ///< 복사 대입을 금지한다.
		/** @param other lock과 snapshot을 이동할 저장소. */ QaBaselineRepository(QaBaselineRepository&& other) noexcept;
		/** @param other lock과 snapshot을 이동할 저장소. @return 현재 저장소. */
		QaBaselineRepository& operator=(QaBaselineRepository&& other) noexcept;
		/** @brief root lock을 해제한다. */ ~QaBaselineRepository();
		/** @param rootUtf8 전용 저장소 root. @return replay와 advisory lineage 검사를 마친 저장소. */
		static QaCreateResult<QaBaselineRepository> open(std::string rootUtf8);
		/** @param baseline 저장할 불변 Baseline. @return append 상태 또는 I/O 진단. */
		QaCreateResult<QaBaselineAppendStatus> append(const QaBaseline& baseline);
		/** @param baselineId 찾을 UUID. @return 다음 append·move 대입 또는 소멸 전까지 유효한 borrowed Baseline 포인터 또는 nullptr. 더 오래 보존할 때는 QaBaseline 값을 복사한다. */
		const QaBaseline* find(const std::string& baselineId) const noexcept;
		/** @return 다음 append·move 대입 또는 소멸 전까지 유효한 ID 오름차순 Baseline 참조. 장기 보존에는 각 QaBaseline 값을 복사한다. */ const std::vector<QaBaseline>& baselines() const noexcept;
		/** @return 다음 append·move 대입 또는 소멸 전까지 유효한 replay, quarantine, I/O와 lineage advisory 진단 참조. */
		const std::vector<QaBaselineRepositoryDiagnostic>& diagnostics() const noexcept;

	  private:
		friend class QaBaselineRepositoryInspection;
		struct Impl;
		explicit QaBaselineRepository(std::unique_ptr<Impl> impl);
		std::unique_ptr<Impl> impl_;
	};
}
