#pragma once

#include "XrayScatterKernelResultDatabase.h"
#include "XrayScatterKernelResultDatabaseDataObject.h"
#include "ScatterModelDatabaseExportService.h"
#include "XrayScatterSimulation.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

#include <atomic>
#include <functional>
#include <mutex>

namespace xrayscatterkerneltool
{
	constexpr const wchar_t* GeometryParametersGroup = L"geometry";
	constexpr const wchar_t* DetectorGroup = L"detector";
	constexpr const wchar_t* MaterialStackGroup = L"materialStack";
	constexpr const wchar_t* SimulationGroup = L"simulation";

	constexpr const wchar_t* SodMmParameter = L"sodMm";
	constexpr const wchar_t* SddMmParameter = L"sddMm";
	constexpr const wchar_t* DetectorWidthParameter = L"width";
	constexpr const wchar_t* DetectorHeightParameter = L"height";
	constexpr const wchar_t* DetectorPitchXParameter = L"pitchXmm";
	constexpr const wchar_t* DetectorPitchYParameter = L"pitchYmm";
	constexpr const wchar_t* MaterialParameter = L"material";
	constexpr const wchar_t* ThicknessMmParameter = L"thicknessMm";
	constexpr const wchar_t* SheetWidthMmParameter = L"widthMm";
	constexpr const wchar_t* SheetHeightMmParameter = L"heightMm";
	constexpr const wchar_t* SheetThicknessMmParameter =
		L"thicknessStepMm";
	constexpr const wchar_t* NumberOfSheetsParameter = L"numberOfSheets";
	constexpr const wchar_t* NumOfPhotonsMillionParameter =
		L"numOfPhotonsMillion";
	constexpr const wchar_t* RandomSeedParameter = L"randomSeed";
	constexpr const wchar_t* SpectrumFileParameter =
		L"spectrumFile";
	constexpr const wchar_t* OutputResultDirectoryParameter =
		L"outputResultDirectory";
	constexpr const wchar_t* BatchConditionsJsonParameter =
		L"batchConditionsJson";
}

RIGELSIM_API XrayScatterConfig
	makeXrayScatterKernelConfigFromParameters(
		const rg::ParameterGroup& parameters);
RIGELSIM_API size_t
	resolveNumOfScatterKernelPhotonsFromParameters(
		const rg::ParameterGroup& parameters);
RIGELSIM_API bool
	applyXrayScatterKernelConditionToParameters(
		rg::ParameterGroup& parameters,
		const XrayScatterKernelBatchCondition& condition);
RIGELSIM_API rg::String
	validateXrayScatterKernelParameters(
		const rg::ParameterGroup& parameters);

enum class XrayScatterKernelConditionExecutionStatus
{
	Succeeded,
	RecoverableFailure,
	FatalFailure,
	Canceled
};

struct RIGELSIM_API XrayScatterKernelConditionExecutionResult
{
	XrayScatterKernelConditionExecutionStatus status =
		XrayScatterKernelConditionExecutionStatus::FatalFailure;
	XrayScatterResultPtr result;
	rg::String message;
};

struct RIGELSIM_API XrayScatterKernelBatchStateSnapshot
{
	bool running = false;
	rg::String activeBatchId;
	rg::String activeConditionId;
	float activeConditionProgress = 0.0f;
	rg::String currentMessage;
	std::vector<XrayScatterKernelBatchCondition> conditions;
	rg::String error;
};

struct RIGELSIM_API XrayScatterKernelResultConditionSnapshot
{
	XrayScatterKernelBatchCondition condition;
	XrayScatterKernelJournalStatus status =
		XrayScatterKernelJournalStatus::Pending;
	rg::String message;
};

struct RIGELSIM_API XrayScatterKernelResultSetSnapshot
{
	bool hasStarted = false;
	bool usesSessionStorage = false;
	bool succeeded = false;
	rg::String effectiveDatabaseRoot;
	rg::String batchId;
	size_t completedConditionCount = 0;
	rg::String message;
	std::vector<XrayScatterKernelResultConditionSnapshot> conditions;
};

rgPointerDeclaration(XrayScatterKernelSimulationTool);
rgPointerDeclaration(XrayScatterKernelSimulationToolFactory);

class RIGELSIM_API XrayScatterKernelSimulationTool
	: public rg::PipelineTool
{
public:
	using Self = XrayScatterKernelSimulationTool;
	using Pointer = XrayScatterKernelSimulationToolPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayScatterKernelSimulationTool);

	~XrayScatterKernelSimulationTool() override;
	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	rg::PipelineToolPtr copy() const override;
	void copyFrom(const rg::PipelineTool* rhs) override;
	float estimateProgressWeight() const override;
	bool hasInputSnapshotChanged() const override;
	void updateInputSnapshot() override;
	bool saveExternalAssets(
		const rg::PipelineSerializationContext& context,
		rg::String* errorMessage = nullptr) const override;
	bool loadExternalAssets(
		const rg::PipelineSerializationContext& context,
		rg::String* errorMessage = nullptr) override;

	void setOutputResultDirectory(const rg::String& directory);
	const rg::String& getOutputResultDirectory() const;
	void setSpectrumFile(const rg::String& path);
	const rg::String& getSpectrumFile() const;

	std::vector<XrayScatterKernelBatchCondition>
		getBatchConditions() const;
	rg::String addBatchCondition();
	rg::String addBatchCondition(
		const rg::String& spectrumFile,
		const XrayScatterConfig& config,
		std::uint64_t numberOfPhotons);
	bool updateBatchCondition(const rg::String& conditionId);
	bool updateBatchCondition(
		const rg::String& conditionId,
		const rg::String& spectrumFile,
		const XrayScatterConfig& config,
		std::uint64_t numberOfPhotons);
	rg::String duplicateBatchCondition(
		const rg::String& conditionId);
	rg::String duplicateBatchCondition(
		const rg::String& conditionId,
		const rg::String& replacementSpectrumFile,
		const XrayScatterConfig& replacementConfig,
		std::uint64_t replacementPhotonCount);
	bool removeBatchCondition(const rg::String& conditionId);
	bool clearBatchConditions();

	XrayScatterKernelBatchStateSnapshot
		getBatchStateSnapshot() const;
	XrayScatterKernelResultSetSnapshot
		getResultSetSnapshot() const;
	rg::rad::ScatterKernelStackPtr loadCompletedKernelStack(
		const std::string& conditionHash) const;
	ScatterModelDatabaseExportResult exportCompletedResults(
		const rg::String& targetDirectory) const;
	ScatterModelDatabaseExportResult exportSelectedResult(
		const std::string& conditionHash,
		const rg::String& targetDirectory) const;

protected:
	XrayScatterKernelSimulationTool();

	virtual XrayScatterKernelConditionExecutionResult
		executeCondition(
			const XrayScatterKernelBatchCondition& condition,
			const rg::rad::XraySpectrumPtr& spectrum,
			rg::Win32Event& stopEvent,
			const std::function<void(float)>& progress);
	virtual void persistConditionCompleted(
		XrayScatterKernelResultDatabase& database,
		const std::string& conditionHash);

private:
	bool replaceBatchConditions(
		const std::vector<XrayScatterKernelBatchCondition>& conditions);
	rg::String nextConditionId() const;
	bool captureSpectrumFileLocked(
		const rg::String& spectrumFile,
		XraySpectrumFileProvenance& provenance);
	rg::rad::XraySpectrumPtr loadSpectrumSnapshotLocked(
		const XraySpectrumFileProvenance& provenance) const;
	std::pair<rg::String, std::shared_ptr<void>>
		getOrCreateSpectrumSnapshotStoreLocked();
	std::pair<rg::String, std::shared_ptr<void>>
		getOrCreateSessionDatabase();
	void updateResultCondition(
		const std::string& conditionHash,
		XrayScatterKernelJournalStatus status,
		const rg::String& message = rg::String());
	void reconcileDurableResultSet() const;
	std::string buildExternalFingerprint(
		const std::vector<XrayScatterKernelBatchCondition>& conditions,
		const rg::String& resultDirectory,
		const rg::String& batchId,
		const rg::String& spectrumSnapshotDirectory) const;

private:
	friend class cereal::access;

	template <typename Archive>
	void save(Archive& archive, const uint version) const
	{
		UNREFERENCED_PARAMETER(version);
		rgSerializeBaseObject(
			archive, "pipelineTool", rg::PipelineTool);
	}

	template <typename Archive>
	void load(Archive& archive, const uint version)
	{
		if (version < 1)
			throw std::runtime_error(
				"Legacy XrayScatterSimulationTool archives are not supported.");
		rgSerializeBaseObject(
			archive, "pipelineTool", rg::PipelineTool);
	}

	template <typename Archive>
	static void load_and_construct(
		Archive& archive,
		cereal::construct<XrayScatterKernelSimulationTool>& construct,
		const uint version)
	{
		if (version < 1)
			throw std::runtime_error(
				"Legacy XrayScatterSimulationTool archives are not supported.");
		construct();
		construct->load(archive, version);
	}

	std::atomic<bool> m_running{ false };
	mutable std::mutex m_mutex;
	rg::String m_activeBatchId;
	rg::String m_activeConditionId;
	float m_activeConditionProgress = 0.0f;
	rg::String m_currentMessage;
	mutable XrayScatterKernelResultSetSnapshot m_lastResultSet;
	rg::String m_sessionDatabaseDirectory;
	std::shared_ptr<void> m_sessionDatabaseLease;
	rg::String m_spectrumSnapshotDirectory;
	std::shared_ptr<void> m_spectrumSnapshotLease;
	rg::String m_lastSuccessfulParameterSnapshot;
	std::vector<XrayScatterKernelBatchCondition>
		m_lastSuccessfulConditions;
	rg::String m_lastSuccessfulResultDirectory;
	rg::String m_lastSuccessfulBatchId;
	std::string m_lastExternalFingerprint;
};

class RIGELSIM_API XrayScatterKernelSimulationToolFactory
	: public rg::PipelineToolFactory
{
public:
	using Self = XrayScatterKernelSimulationToolFactory;
	using Pointer = XrayScatterKernelSimulationToolFactoryPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayScatterKernelSimulationToolFactory);

	/// 요구가 OR 조건(AAR 또는 MBIR)이라 rgToolRequiresFeatures 매크로로 표현할 수 없다.
	/// 값은 cpp 에 있다.
	bool isAvailableUnderCurrentLicense() const override;
	rg::String getLicenseRequirementMessage() const override;

	~XrayScatterKernelSimulationToolFactory() override;
	rg::String getToolTypeId() const override;
	rg::PipelineToolPtr create() const override;

protected:
	XrayScatterKernelSimulationToolFactory();
};

rgRegisterSerializableClass(
	XrayScatterKernelSimulationTool, rg::PipelineTool, 1);
