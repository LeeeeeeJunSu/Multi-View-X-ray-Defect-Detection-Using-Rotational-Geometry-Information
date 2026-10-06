#pragma once
#include "RgVisionStudioApplication.h"
#include "RigelPipeline/RgPipelineRunResult.h"

#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioHeadlessRunStatus
		{
			Succeeded,
			InvalidArguments,
			LoadPackageFailed,
			JobSelectionFailed,
			InputLoadFailed,
			RunFailed,
			ResultExportFailed
		};

		struct RIGELVISIONSTUDIO_API StudioHeadlessRunOptions
		{
			String PackageFolder;
			size_t JobIndex = 0;
			std::vector<String> InputFiles;
			String ResultOutputFolder;
			StudioOptions Studio;
		};

		struct RIGELVISIONSTUDIO_API StudioHeadlessRunResult
		{
			StudioHeadlessRunStatus Status = StudioHeadlessRunStatus::Succeeded;
			StudioRecipeDocumentDiagnostic Diagnostic;
			PipelineRunStatus PipelineStatus = PipelineRunStatus::NotRun;
			String Message;
			String ResultSummaryPath;
			int ExitCode = 0;

			bool succeeded() const;
		};

		RIGELVISIONSTUDIO_API StudioHeadlessRunResult RunStudioRecipeHeadless(
			const StudioHeadlessRunOptions& options,
			PipelineToolRegistryPtr registry);
	}
}
