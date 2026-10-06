#pragma once

#include "XrayScatterConfig.h"
#include "RigelRadEx/RgScatterKernel.h"
#include "RigelRadEx/RgScatterModel.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

struct RIGELSIM_API XraySpectrumFileProvenance
{
	rg::String sourceFileName;
	std::string contentSha256;
	std::uint64_t contentSize = 0;
	double minEnergyKeV = 0.0;
	double maxEnergyKeV = 0.0;
	double energyBinKeV = 0.0;
	std::uint64_t numberOfBins = 0;
	std::vector<rg::rad::XrayFilterMaterialInfo> filters;
};

struct RIGELSIM_API XrayScatterKernelBatchCondition
{
	rg::String conditionId;
	XraySpectrumFileProvenance spectrum;
	XrayScatterConfig config;
	std::uint64_t numberOfPhotons = 0;
};

struct RIGELSIM_API XrayScatterKernelResultRecord
{
	rg::String conditionId;
	std::string conditionHash;
	XraySpectrumFileProvenance spectrum;
	XrayScatterConfig config;
	std::uint64_t numberOfPhotons = 0;
	std::uint64_t totalTransportedPhotons = 0;
	double elapsedTimeSec = 0.0;
	rg::String relativeBinaryPath;
	rg::String relativeModelPath;
	std::string binarySha256;
	std::string modelSha256;
	std::uint64_t binarySize = 0;
	std::uint64_t modelSize = 0;
	rg::String completedUtc;
	rg::String generatorSignature;
};

struct RIGELSIM_API XrayScatterKernelDatabaseSnapshot
{
	std::uint64_t revision = 0;
	std::vector<XrayScatterKernelResultRecord> records;
};

enum class XrayScatterKernelJournalStatus
{
	Pending,
	Running,
	Completed,
	Failed,
	Canceled
};

struct RIGELSIM_API XrayScatterKernelJournalConditionSnapshot
{
	rg::String conditionId;
	std::string conditionHash;
	XrayScatterKernelJournalStatus status =
		XrayScatterKernelJournalStatus::Pending;
	std::uint64_t attemptCount = 0;
	rg::String message;
};

struct RIGELSIM_API XrayScatterKernelBatchJournalSnapshot
{
	rg::String batchId;
	std::string planHash;
	XrayScatterKernelJournalStatus status =
		XrayScatterKernelJournalStatus::Running;
	std::vector<XrayScatterKernelJournalConditionSnapshot> conditions;
	rg::String message;
};

class RIGELSIM_API XrayScatterKernelDatabaseCanceled
	: public std::runtime_error
{
public:
	XrayScatterKernelDatabaseCanceled()
		: std::runtime_error("Scatter kernel database commit was canceled.")
	{
	}
};

class RIGELSIM_API XrayScatterKernelResultDatabase
{
public:
	static constexpr int SchemaVersion = 2;

	explicit XrayScatterKernelResultDatabase(
		const rg::String& rootDirectory);
	~XrayScatterKernelResultDatabase();

	XrayScatterKernelResultDatabase(
		const XrayScatterKernelResultDatabase&) = delete;
	XrayScatterKernelResultDatabase& operator=(
		const XrayScatterKernelResultDatabase&) = delete;

	const rg::String& rootDirectory() const;
	bool acquireWriterLock();
	void releaseWriterLock();
	bool ownsWriterLock() const;
	const rg::String& getLastError() const;

	XrayScatterKernelDatabaseSnapshot readManifest();
	XrayScatterKernelDatabaseSnapshot openReadOnly();

	XrayScatterKernelBatchJournalSnapshot beginOrResumeBatch(
		const std::vector<XrayScatterKernelBatchCondition>& conditions);
	bool tryReadBatchJournal(
		const std::vector<XrayScatterKernelBatchCondition>& conditions,
		XrayScatterKernelBatchJournalSnapshot& journal) const;
	XrayScatterKernelBatchJournalSnapshot currentJournal() const;
	void markConditionRunning(const std::string& conditionHash);
	void markConditionCompleted(const std::string& conditionHash);
	void markConditionFailed(
		const std::string& conditionHash, const rg::String& message);
	void markConditionCanceled(
		const std::string& conditionHash, const rg::String& message);
	void completeBatch(const rg::String& message = rg::String());
	void failBatch(const rg::String& message);
	void cancelBatch(const rg::String& message = rg::String());

	const XrayScatterKernelResultRecord* findRecord(
		const std::string& conditionHash) const;
	bool hasValidRecord(const std::string& conditionHash) const;
	rg::rad::ScatterKernelStackPtr loadKernelStack(
		const std::string& conditionHash) const;
	rg::rad::ScatterModelPtr loadScatterModel(
		const std::string& conditionHash) const;

	XrayScatterKernelResultRecord storeCompletedResult(
		const XrayScatterKernelBatchCondition& condition,
		const rg::rad::ScatterKernelStackPtr& stack,
		std::uint64_t totalTransportedPhotons,
		double elapsedTimeSec,
		const std::function<bool()>& cancellationRequested = {});

	std::string buildCacheFingerprint(
		const std::vector<XrayScatterKernelBatchCondition>& conditions,
		const rg::String& batchId) const;

	static std::string canonicalConditionText(
		const XrayScatterKernelBatchCondition& condition);
	static std::string canonicalConditionHash(
		const XrayScatterKernelBatchCondition& condition);
	static std::string canonicalPlanHash(
		const std::vector<XrayScatterKernelBatchCondition>& conditions);
	static rg::String deterministicBatchId(
		const std::vector<XrayScatterKernelBatchCondition>& conditions);
	static std::string generatorSignature();

	static rg::String serializeConditions(
		const std::vector<XrayScatterKernelBatchCondition>& conditions);
	static std::vector<XrayScatterKernelBatchCondition>
		deserializeConditions(const rg::String& json);

private:
	struct Impl;
	std::unique_ptr<Impl> m_impl;
};
