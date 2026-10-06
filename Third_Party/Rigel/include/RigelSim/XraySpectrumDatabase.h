#pragma once

#include "XraySpectrumConfig.h"
#include "RigelRad/RgXraySpectrum.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @brief 배치 스펙트럼 한 건의 불변 실행 조건.
 *
 * conditionId는 편집 수명 동안 유지되는 UI/직렬화 식별자이고, 실제 데이터베이스
 * 동일성은 config와 numberOfElectrons 전체에서 계산한 canonical hash로 판정한다.
 */
struct RIGELSIM_API XraySpectrumBatchCondition
{
	rg::String conditionId;
	XraySpectrumConfig config;
	std::uint64_t numberOfElectrons = 0;
};

/**
 * @brief spectrum-database.json에 기록되는 완료 레코드의 공개 스냅샷.
 */
struct RIGELSIM_API XraySpectrumDatabaseRecord
{
	rg::String conditionId;
	std::string conditionHash;
	rg::String relativeCsvPath;
	XraySpectrumConfig config;
	std::uint64_t numberOfElectrons = 0;
	std::uint64_t numberOfPhotons = 0;
	double elapsedTimeSec = 0.0;
	std::string csvSha256;
	std::uint64_t csvSize = 0;
	rg::String completedUtc;
	rg::String generatorSignature;
};

/**
 * @brief 데이터베이스 manifest의 읽기 전용 스냅샷.
 */
struct RIGELSIM_API XraySpectrumDatabaseSnapshot
{
	std::uint64_t revision = 0;
	std::vector<XraySpectrumDatabaseRecord> records;
};

/**
 * @brief 완료 spectrum 레코드를 다른 database로 내보낸 결과.
 */
struct RIGELSIM_API XraySpectrumExportResult
{
	size_t requested = 0;
	size_t exported = 0;
	size_t skipped = 0;
	size_t unavailable = 0;
	size_t failed = 0;
	size_t notAttempted = 0;
	rg::String message;
};

enum class XraySpectrumBatchJournalStatus
{
	Running,
	Completed,
	Failed,
	Canceled
};

enum class XraySpectrumJournalConditionStatus
{
	Pending,
	Running,
	Completed,
	Failed,
	Canceled
};

struct RIGELSIM_API XraySpectrumJournalConditionSnapshot
{
	std::string conditionHash;
	rg::String conditionId;
	XraySpectrumJournalConditionStatus status =
		XraySpectrumJournalConditionStatus::Pending;
	std::uint64_t attemptCount = 0;
	rg::String lastError;
};

/**
 * @brief 현재 배치 journal 상태의 공개 스냅샷.
 */
struct RIGELSIM_API XraySpectrumBatchJournalSnapshot
{
	rg::String batchId;
	std::string planHash;
	XraySpectrumBatchJournalStatus status = XraySpectrumBatchJournalStatus::Running;
	std::vector<XraySpectrumJournalConditionSnapshot> conditions;
	rg::String message;
};

class RIGELSIM_API XraySpectrumDatabaseCanceled
	: public std::runtime_error
{
public:
	XraySpectrumDatabaseCanceled()
		: std::runtime_error(
			"Spectrum database commit was canceled.")
	{
	}
};

/**
 * @brief RigelSim 소유 X-ray spectrum 데이터베이스.
 *
 * manifest가 유일한 진실 공급원이며 파일 이름을 역파싱하지 않는다. writer lock을
 * 잡은 인스턴스만 journal/CSV/manifest를 변경할 수 있다.
 */
class RIGELSIM_API XraySpectrumDatabase
{
public:
	static constexpr int SchemaVersion = 1;

	explicit XraySpectrumDatabase(const rg::String& rootDirectory);
	~XraySpectrumDatabase();

	XraySpectrumDatabase(const XraySpectrumDatabase&) = delete;
	XraySpectrumDatabase& operator=(const XraySpectrumDatabase&) = delete;

	const rg::String& rootDirectory() const;

	/**
	 * @brief writer lock을 non-blocking으로 획득한다.
	 * @return 획득 성공 여부. 실패 이유는 getLastError()에서 확인한다.
	 */
	bool acquireWriterLock();
	void releaseWriterLock();
	bool ownsWriterLock() const;
	const rg::String& getLastError() const;

	/**
	 * @brief lock 획득 후 manifest를 읽는다. 부재하면 revision 0의 빈 DB이다.
	 * @throws std::runtime_error 손상되거나 지원하지 않는 manifest.
	 */
	XraySpectrumDatabaseSnapshot readManifest();

	/**
	 * @brief writer lock 없이 manifest를 열어 record를 열거할 수 있게 한다.
	 */
	XraySpectrumDatabaseSnapshot openReadOnly();

	/**
	 * @brief deterministic plan journal을 이어받거나 새 journal을 만든다.
	 *
	 * 같은 plan의 stale Running condition은 Pending으로 복구하고 다른 plan
	 * journal은 열거나 이동하지 않는다.
	 */
	XraySpectrumBatchJournalSnapshot beginOrResumeBatch(
		const std::vector<XraySpectrumBatchCondition>& conditions);

	XraySpectrumBatchJournalSnapshot openCurrentJournalReadOnly(
		const std::vector<XraySpectrumBatchCondition>& conditions) const;

	bool hasValidRecord(const std::string& conditionHash) const;
	const XraySpectrumDatabaseRecord* findRecord(const std::string& conditionHash) const;
	rg::rad::XraySpectrumPtr loadSpectrum(
		const std::string& conditionHash) const;

	/**
	 * @brief 지정한 완료 레코드를 별도 database에 원본 metadata와 CSV 그대로 복사한다.
	 *
	 * 예외를 외부로 전달하지 않고 모든 결과를 XraySpectrumExportResult에 기록한다.
	 */
	XraySpectrumExportResult exportRecordsTo(
		const std::vector<std::string>& conditionHashes,
		const rg::String& targetDirectory) const;

	/**
	 * @brief CSV를 원자 승격한 뒤 manifest를 원자 교체한다.
	 *
	 * manifest 교체가 커밋 지점이다. 저장 CSV의 filterList는 항상 비운다.
	 */
	XraySpectrumDatabaseRecord storeCompletedSpectrum(
		const XraySpectrumBatchCondition& condition,
		rg::rad::XraySpectrumPtr spectrum,
		std::uint64_t numberOfPhotons,
		double elapsedTimeSec,
		const std::function<bool()>& cancellationRequested = {});

	void markConditionRunning(const std::string& conditionHash);
	void markConditionCompleted(const std::string& conditionHash);
	void markConditionRecoverableFailure(const std::string& conditionHash,
		const rg::String& message);
	void markConditionCanceled(const std::string& conditionHash,
		const rg::String& message);
	void completeBatch(const rg::String& message = rg::String());
	void failBatch(const rg::String& message);
	void cancelBatch(const rg::String& message = rg::String());

	XraySpectrumBatchJournalSnapshot currentJournal() const;

	/**
	 * @brief 계획과 현재 manifest/journal/CSV 상태를 포함하는 cache fingerprint.
	 *
	 * batchId가 지정되면 그 journal만 보며 다른 journal은 무시한다.
	 */
	std::string buildCacheFingerprint(
		const std::vector<XraySpectrumBatchCondition>& conditions,
		const rg::String& batchId) const;

	static std::string canonicalConditionText(
		const XraySpectrumBatchCondition& condition);
	static std::string canonicalConditionHash(
		const XraySpectrumBatchCondition& condition);
	static std::string canonicalConditionHash(
		const XraySpectrumBatchCondition& condition,
		const std::string& generatorSignature);
	static std::string canonicalPlanHash(
		const std::vector<XraySpectrumBatchCondition>& conditions);
	static rg::String deterministicBatchId(
		const std::vector<XraySpectrumBatchCondition>& conditions);
	static std::string generatorSignature();
	static std::string sha256(const std::string& bytes);
	static std::string sha256File(const rg::String& filePath);

	static rg::String serializeConditions(
		const std::vector<XraySpectrumBatchCondition>& conditions);
	static std::vector<XraySpectrumBatchCondition> deserializeConditions(
		const rg::String& json);

private:
	struct Impl;
	std::unique_ptr<Impl> m_impl;
};
