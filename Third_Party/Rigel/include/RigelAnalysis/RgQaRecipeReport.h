#pragma once

#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineRecipe.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include <functional>
#include <vector>

namespace rg
{
	enum class QaRecipeReportStatus
	{
		Succeeded,
		CompletedWithDiagnostics,
		Failed,
		Canceled
	};

	enum class QaRecipeReportDiagnosticSeverity
	{
		Info,
		Warning,
		Error
	};

	struct RIGELANALYSIS_API QaRecipeReportDiagnostic
	{
		QaRecipeReportDiagnosticSeverity Severity = QaRecipeReportDiagnosticSeverity::Info;
		String Code;
		String Message;
		size_t JobIndex = static_cast<size_t>(-1);
		size_t ToolIndex = static_cast<size_t>(-1);
	};

	/**
	 * @brief 완료된 Recipe Job의 QA 보고서 후보 또는 진단 snapshot이다.
	 * @details Recipe, Job, Tool과 live output/display pointer를 보관하지 않는다. 반환 후 값과
	 * report section은 불변으로 취급해야 한다.
	 * @ingroup Analysis
	 */
	struct RIGELANALYSIS_API QaRecipeReportSnapshotItem
	{
		size_t JobIndex = static_cast<size_t>(-1);
		String JobName;
		size_t ToolIndex = static_cast<size_t>(-1);
		PipelineToolNodeId ToolNodeId = InvalidPipelineToolNodeId;
		String ToolName;
		String ToolTypeId;
		String ToolCategory;
		String CandidateOutputTerminalId;
		PipelineRunStatus SourceStatus = PipelineRunStatus::NotRun;
		String SourceMessage;
		ReportSectionPtr ReportSection;
		std::vector<QaRecipeReportDiagnostic> Diagnostics;
	};

	struct RIGELANALYSIS_API QaRecipeReportComposition
	{
		ReportSectionPtr Section;
		std::vector<QaRecipeReportDiagnostic> Diagnostics;
	};

	struct RIGELANALYSIS_API QaRecipeReportOptions
	{
		String ProfileId = L"generic-qa";
		bool ContinueOnJobFailure = true;
	};

	struct RIGELANALYSIS_API QaRecipeReportProgress
	{
		size_t JobIndex = 0;
		size_t JobCount = 0;
		String JobName;
	};

	using QaRecipeReportProgressCallback = std::function<void(const QaRecipeReportProgress&)>;

	struct RIGELANALYSIS_API QaRecipeReportRunResult
	{
		QaRecipeReportStatus Status = QaRecipeReportStatus::Failed;
		std::vector<QaRecipeReportSnapshotItem> Snapshots;
		std::vector<QaRecipeReportDiagnostic> Diagnostics;
		PipelineRunResultPtr AggregateResult;

		bool succeeded() const;
	};

	/** @brief QA snapshot만으로 aggregate report section을 구성한다. */
	class RIGELANALYSIS_API QaRecipeReportComposer
	{
	public:
		QaRecipeReportComposition compose(
			const std::vector<QaRecipeReportSnapshotItem>& snapshots,
			const String& profileId) const;
	};

	/**
	 * @brief 이미 load/configure/input 주입이 끝난 Recipe를 실행하고 QA 보고서 snapshot을 집계한다.
	 * @warning 실행 중에는 같은 Recipe, Job, Tool을 다른 caller가 실행하거나 변경하면 안 된다.
	 */
	class RIGELANALYSIS_API QaRecipeReportRunner
	{
	public:
		QaRecipeReportRunResult run(const PipelineRecipePtr& recipe) const;
		QaRecipeReportRunResult run(const PipelineRecipePtr& recipe,
			const QaRecipeReportOptions& options) const;
		QaRecipeReportRunResult run(const PipelineRecipePtr& recipe,
			const QaRecipeReportOptions& options, Win32Event& stopEvent) const;
		QaRecipeReportRunResult run(const PipelineRecipePtr& recipe,
			const QaRecipeReportOptions& options, Win32Event& stopEvent,
			const QaRecipeReportProgressCallback& onProgress) const;
	};
}
