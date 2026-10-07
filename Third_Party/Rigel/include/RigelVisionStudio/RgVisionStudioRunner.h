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
			ResultExportFailed,
			/// 실행은 끝났지만 보고서 문서나 색인을 쓰지 못했다.
			ReportExportFailed
		};

		struct RIGELVISIONSTUDIO_API StudioHeadlessRunOptions
		{
			String PackageFolder;
			size_t JobIndex = 0;
			PipelineToolNodeId InputNodeId = InvalidPipelineToolNodeId;
			std::vector<String> InputFiles;
			String ResultOutputFolder;
			/// 보고서를 만들 상위 폴더. 비어 있으면 보고서를 만들지 않는다.
			String ReportOutputFolder;
			/// 보고서에 적용할 레이아웃 템플릿 파일. 선택 항목이다.
			String ReportLayoutTemplateFile;
			/// 보고서 출력 형식. 기본값은 Html 이다.
			ReportOutputFormat ReportFormat = ReportOutputFormat::Html;
			StudioOptions Studio;
		};

		struct RIGELVISIONSTUDIO_API StudioHeadlessRunResult
		{
			StudioHeadlessRunStatus Status = StudioHeadlessRunStatus::Succeeded;
			StudioRecipeDocumentDiagnostic Diagnostic;
			PipelineRunStatus PipelineStatus = PipelineRunStatus::NotRun;
			String Message;
			String ResultSummaryPath;
			/// 기록한 색인 파일(index.md 또는 index.html) 경로. 장별 반복이 아니면 비어 있다.
			String ReportIndexPath;
			/// 처리한 보고서 항목 수. 단일 문서 경로에서는 1이다.
			size_t ReportItemCount = 0;
			/// 성공한 보고서 항목 수.
			size_t ReportSucceededItemCount = 0;
			/// 보고서에 싣지 못하고 캡션만 남은 영상 개수의 합계. 출력 형식과 무관하게
			/// 0이면 누락이 없었다는 뜻이다.
			size_t ReportSkippedImageCount = 0;
			int ExitCode = 0;

			bool succeeded() const;
		};

		RIGELVISIONSTUDIO_API StudioHeadlessRunResult RunStudioRecipeHeadless(
			const StudioHeadlessRunOptions& options,
			PipelineToolRegistryPtr registry);

		/**
		 * @brief 레시피 패키지를 열어 실행하고 실행 결과를 보고서로 남긴다.
		 * @details 로드, Job 선택, 입력 주입, 실행 가능 검증은 RunStudioRecipeHeadless() 와 같은
		 * 경로를 쓴다. 입력 능력이 ExternalImage2D 이면 영상마다 실행하며 영상별 보고서를 쓰고,
		 * 그 외에는 한 번 실행한 뒤 문서 하나를 쓴다. CLI 는 Job 을 독점하므로 복제하지 않는다.
		 * @param options 실행 옵션. ReportOutputFolder 는 필수이다.
		 * @param registry Tool registry.
		 * @return 실행과 보고서 기록 결과.
		 * @ingroup Pipeline
		 */
		RIGELVISIONSTUDIO_API StudioHeadlessRunResult RunStudioBatchReportHeadless(
			const StudioHeadlessRunOptions& options,
			PipelineToolRegistryPtr registry);
	}
}
