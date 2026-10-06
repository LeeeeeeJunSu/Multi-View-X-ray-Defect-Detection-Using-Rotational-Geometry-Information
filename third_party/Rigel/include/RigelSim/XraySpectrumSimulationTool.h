#pragma once
#include "XraySpectrumConfig.h"
#include "XraySpectrumDatabase.h"
#include "XraySpectrumDataObject.h"
#include "XraySpectrumSimulation.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <utility>

// ---------------------------------------------------------------------------
//  XraySpectrumSimulationTool 파라미터 스키마와 변환 함수
//
//  파라미터 이름 상수와 파라미터→XraySpectrumConfig 변환은 free function 으로
//  분리해 몬테카를로 실행 없이 단위 테스트할 수 있게 한다. Tool 본체는 이
//  상수/함수를 사용해 스키마를 구성하고 run 시점에 변환한다.
// ---------------------------------------------------------------------------

namespace xrayspectrumtool
{
	// 파라미터 그룹 이름
	constexpr const wchar_t* SourceGroup = L"source";
	constexpr const wchar_t* TargetGroup = L"target";
	constexpr const wchar_t* WindowGroup = L"window";
	constexpr const wchar_t* FiltersGroup = L"filters";
	constexpr const wchar_t* SimulationGroup = L"simulation";
	constexpr const wchar_t* OutputDatabaseDirectoryParameter = L"outputDatabaseDirectory";
	constexpr const wchar_t* BatchConditionsJsonParameter = L"batchConditionsJson";

	// source 그룹
	constexpr const wchar_t* SourceTypeParameter = L"sourceType";
	constexpr const wchar_t* TubeVoltageKvpParameter = L"tubeVoltageKvp";
	constexpr const wchar_t* EnergyBinKevParameter = L"energyBinKev";
	constexpr const wchar_t* EnergySpreadSigmaPercentParameter = L"energySpreadSigmaPercent";

	// target 그룹 (MaterialParameter/ThicknessMmParameter 는 window 그룹과 공용 이름)
	constexpr const wchar_t* GeometryParameter = L"geometry";
	constexpr const wchar_t* MaterialParameter = L"material";
	constexpr const wchar_t* AnodeAngleDegParameter = L"anodeAngleDeg";
	constexpr const wchar_t* ThicknessMmParameter = L"thicknessMm";
	constexpr const wchar_t* BackingMaterialParameter = L"backingMaterial";
	constexpr const wchar_t* BackingThicknessMmParameter = L"backingThicknessMm";

	// filters 그룹: 고정 슬롯. 재질이 비었거나 두께 <= 0 인 슬롯은 건너뛴다.
	constexpr int FilterSlotCount = 3;
	RIGELSIM_API rg::String filterMaterialParameterName(int slotIndex);      // 1-base
	RIGELSIM_API rg::String filterThicknessParameterName(int slotIndex);     // 1-base

	// simulation 그룹
	constexpr const wchar_t* NumOfElectronsMillionParameter = L"numOfElectronsMillion";
	constexpr const wchar_t* ProductionCutUmParameter = L"productionCutUm";
	constexpr const wchar_t* BremSplittingFactorParameter = L"bremSplittingFactor";
	constexpr const wchar_t* MaxEmissionAngleDegParameter = L"maxEmissionAngleDeg";
}

// 파라미터 값을 그대로 XraySpectrumConfig 로 매핑한다(프리셋 재적용 없음 — 프리셋은
// Tool 의 onParameterEdited 가 파라미터 값에 이미 반영해 두는 단방향 규약).
RIGELSIM_API XraySpectrumConfig makeXraySpectrumConfigFromParameters(const rg::ParameterGroup& parameters);

// numOfElectronsMillion(백만 단위) → 전자 수.
RIGELSIM_API size_t resolveNumOfElectronsFromParameters(const rg::ParameterGroup& parameters);

// Applies one persisted batch condition to an existing editable Tool parameter schema.
// Database path and hidden batch JSON values are intentionally left unchanged.
RIGELSIM_API bool applyXraySpectrumConditionToParameters(
	rg::ParameterGroup& parameters,
	const XraySpectrumConfig& config,
	std::uint64_t numberOfElectrons);

// Applies the selected source preset to an existing editable Tool parameter schema.
RIGELSIM_API void applyXraySpectrumSourcePresetToParameters(
	rg::ParameterGroup& parameters,
	XraySourceType type);

// 파라미터 조합 오류 검사. 빈 문자열이면 유효. (개별 범위는 파라미터 min/max 가 담당.
// 직렬화 라운드트립 도구가 String 파라미터를 임의 값으로 바꿔도 통과해야 하므로
// set 시점 검증은 두지 않고 run 시점에 이 함수로 일원화한다.)
RIGELSIM_API rg::String validateXraySpectrumParameters(const rg::ParameterGroup& parameters);

enum class XraySpectrumConditionExecutionStatus
{
	Succeeded,
	RecoverableFailure,
	FatalFailure,
	Canceled
};

struct RIGELSIM_API XraySpectrumConditionExecutionResult
{
	XraySpectrumConditionExecutionStatus status =
		XraySpectrumConditionExecutionStatus::FatalFailure;
	XraySpectrumDataObjectPtr data;
	rg::String message;
};

struct RIGELSIM_API XraySpectrumBatchStateSnapshot
{
	bool running = false;
	rg::String activeBatchId;
	rg::String activeConditionId;
	float activeConditionProgress = 0.0f;
	rg::String currentMessage;
	std::vector<XraySpectrumBatchCondition> conditions;
	rg::String error;
};

struct RIGELSIM_API XraySpectrumResultConditionSnapshot
{
	XraySpectrumBatchCondition condition;
	XraySpectrumJournalConditionStatus status =
		XraySpectrumJournalConditionStatus::Pending;
	rg::String message;
};

/**
 * @brief 마지막으로 실제 database batch를 시작한 실행의 결과 스냅샷.
 *
 * 편집 중인 live condition 목록과 독립적이며 Export와 chart 조회의 기준이다.
 */
struct RIGELSIM_API XraySpectrumResultSetSnapshot
{
	bool hasStarted = false;
	bool usesSessionStorage = false;
	bool succeeded = false;
	rg::String effectiveDatabaseRoot;
	rg::String batchId;
	size_t completedConditionCount = 0;
	rg::String message;
	std::vector<XraySpectrumResultConditionSnapshot> conditions;
};

// ---------------------------------------------------------------------------
//  XraySpectrumSimulationTool
//
//  XraySpectrumSimulation(Geant4 MC)을 감싸는 Source 계열 PipelineTool.
//  현재 ParameterGroup은 draft 조건이고 CRUD로 명시적으로 추가한 불변 조건만 실행한다.
//  결과는 manifest-backed "spectrumDatabase" terminal로 전달하며 DisplayItem은 만들지 않는다.
//
//  실행 규약:
//   - 조건별 run 은 100,000 전자/배치 가중 online mean을 유지한다.
//   - 조건 목록/DB 경로는 run 시작 시 불변 snapshot으로 고정된다.
//   - Geant4 kernel 작업은 프로세스 전역 owner thread queue에서 Image/Spectrum
//     요청을 함께 직렬화한다.
//   - manifest commit 전 취소된 condition의 partial spectrum은 저장하지 않는다.
// ---------------------------------------------------------------------------

rgPointerDeclaration(XraySpectrumSimulationTool);
rgPointerDeclaration(XraySpectrumSimulationToolFactory);

class RIGELSIM_API XraySpectrumSimulationTool : public rg::PipelineTool
{
public:
	using Self = XraySpectrumSimulationTool;
	using Pointer = XraySpectrumSimulationToolPtr;

	rgNewMacro(Self);
	rgClassNameMacro(XraySpectrumSimulationTool);

public:
	~XraySpectrumSimulationTool() override;

	rg::PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
	rg::PipelineToolPtr copy() const override;
	void copyFrom(const rg::PipelineTool* rhs) override;

	void setOutputDatabaseDirectory(const rg::String& directory);
	const rg::String& getOutputDatabaseDirectory() const;

	std::vector<XraySpectrumBatchCondition> getBatchConditions() const;

	// 현재 draft ParameterGroup을 condition으로 추가/갱신한다.
	rg::String addBatchCondition();
	bool updateBatchCondition(const rg::String& conditionId);

	// 외부 batch 편집기/테스트가 완성 config를 직접 전달하는 overload.
	rg::String addBatchCondition(const XraySpectrumConfig& config,
		std::uint64_t numberOfElectrons);
	bool updateBatchCondition(const rg::String& conditionId,
		const XraySpectrumConfig& config, std::uint64_t numberOfElectrons);

	// 동일 canonical hash는 금지되므로 무인자 duplicate는 실패한다. replacement
	// overload는 원본의 위치 다음에 새 고유 조건을 삽입한다.
	rg::String duplicateBatchCondition(const rg::String& conditionId);
	rg::String duplicateBatchCondition(const rg::String& conditionId,
		const XraySpectrumConfig& replacementConfig,
		std::uint64_t replacementElectronCount);
	bool removeBatchCondition(const rg::String& conditionId);
	bool clearBatchConditions();
	XraySpectrumBatchStateSnapshot getBatchStateSnapshot() const;
	XraySpectrumResultSetSnapshot getSpectrumResultSetSnapshot() const;

	/**
	 * @brief 마지막 실제 실행에서 완료된 spectrum을 지정 database로 내보낸다.
	 */
	XraySpectrumExportResult exportCompletedSpectra(
		const rg::String& targetDirectory) const;

	// sourceType 편집 시(Custom 제외) 프리셋 값을 개별 파라미터에 써넣는다.
	// 변환 함수는 항상 파라미터 값 그대로를 매핑하므로 상태는 단방향이다.
	void onParameterEdited(const std::vector<size_t>& indexPath) override;

	float estimateProgressWeight() const override;

	bool hasInputSnapshotChanged() const override;
	void updateInputSnapshot() override;

protected:
	XraySpectrumSimulationTool();

	/**
	 * @brief 한 조건의 100,000-electron batch 실행과 가중 누적 경계.
	 *
	 * 테스트 subclass는 이 함수를 override하여 recoverable/fatal/cancel을 주입할 수 있다.
	 */
	virtual XraySpectrumConditionExecutionResult executeCondition(
		const XraySpectrumBatchCondition& condition,
		rg::Win32Event& stopEvent,
		const std::function<void(float)>& progress);

	/**
	 * @brief 실제 Geant4 한 batch 실행 seam.
	 */
	virtual XraySpectrumResultPtr executeElectronBatch(
		const XraySpectrumConfig& config,
		size_t numberOfElectrons,
		rg::Win32Event& stopEvent);

	/**
	 * @brief Manifest commit 이후 journal completion을 기록하는 테스트 seam.
	 */
	virtual void markConditionCompleted(
		XraySpectrumDatabase& database,
		const std::string& conditionHash);

private:
	bool replaceBatchConditions(
		const std::vector<XraySpectrumBatchCondition>& conditions);
	rg::String nextConditionId() const;
	std::string buildExternalCacheFingerprint(
		const std::vector<XraySpectrumBatchCondition>& conditions,
		const rg::String& databaseDirectory,
		const rg::String& batchId) const;
	std::pair<rg::String, std::shared_ptr<void>>
		getOrCreateSessionDatabase();
	void updateResultCondition(
		const std::string& conditionHash,
		XraySpectrumJournalConditionStatus status,
		const rg::String& message = rg::String());

private:
	friend class cereal::access;

	template <typename Archive>
	void save(Archive& archive, const uint version) const
	{
		UNREFERENCED_PARAMETER(version);
		rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
	}

	template <typename Archive>
	void load(Archive& archive, const uint version)
	{
		if (version < 1)
			throw std::runtime_error(
				"Legacy XraySpectrumSimulationTool v0 raw archives are not supported.");
		rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
	}

	template <typename Archive>
	static void load_and_construct(Archive& archive,
		cereal::construct<XraySpectrumSimulationTool>& construct,
		const uint version)
	{
		if (version < 1)
			throw std::runtime_error(
				"Legacy XraySpectrumSimulationTool v0 raw archives are not supported.");
		construct();
		construct->load(archive, version);
	}

	// 런타임 전용(복사/직렬화 제외). 최초 run 에서 생성해 재사용한다 —
	// 동일 config 면 내부에서 G4 재초기화를 생략한다.
	std::unique_ptr<XraySpectrumSimulation> m_simulation;
	std::atomic<bool> m_running{ false };
	mutable std::mutex m_batchMutex;
	rg::String m_activeBatchId;
	rg::String m_activeConditionId;
	float m_activeConditionProgress = 0.0f;
	rg::String m_currentBatchMessage;
	XraySpectrumResultSetSnapshot m_lastResultSet;
	rg::String m_sessionDatabaseDirectory;
	std::shared_ptr<void> m_sessionDatabaseLease;
	rg::String m_lastSuccessfulParameterSnapshot;
	std::vector<XraySpectrumBatchCondition>
		m_lastSuccessfulConditions;
	rg::String m_lastSuccessfulDatabaseDirectory;
	rg::String m_lastSuccessfulBatchId;
	std::string m_lastExternalCacheFingerprint;
};


class RIGELSIM_API XraySpectrumSimulationToolFactory : public rg::PipelineToolFactory
{
public:
	using Self = XraySpectrumSimulationToolFactory;
	using Pointer = XraySpectrumSimulationToolFactoryPtr;

	rgNewMacro(Self);
	rgClassNameMacro(XraySpectrumSimulationToolFactory);

	/// 요구가 OR 조건(AAR 또는 MBIR)이라 rgToolRequiresFeatures 매크로로 표현할 수 없다.
	/// 값은 cpp 에 있다.
	bool isAvailableUnderCurrentLicense() const override;
	rg::String getLicenseRequirementMessage() const override;

public:
	~XraySpectrumSimulationToolFactory() override;

	rg::String getToolTypeId() const override;
	rg::PipelineToolPtr create() const override;

protected:
	XraySpectrumSimulationToolFactory();
};

rgRegisterSerializableClass(XraySpectrumSimulationTool, rg::PipelineTool, 1);
