#pragma once
#include "RgVisionStudioApplication.h"
#include "RigelAnalysis/RgQaRecipeReport.h"
#include "RigelCore/RgThreadSync.h"
#include "RigelPipeline/RgPipelineJob.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include "RigelPipeline/RgReportWriter.h"

#include <functional>
#include <vector>

namespace rg
{
	namespace rvs
	{
		/** @brief 배치 보고서 생성 전체의 종료 상태이다. */
		enum class StudioBatchReportStatus
		{
			Succeeded, ///< 모든 항목을 처리했다.
			Canceled, ///< 취소 요청으로 중간에 멈췄다.
			InvalidArguments, ///< 인자나 출력 폴더 상태가 유효하지 않다.
			JobNotRunnable, ///< Job 구성이 배치 실행 조건을 만족하지 않는다.
			RunFailed, ///< 항목 실행이 실패했고 계속 진행하지 않도록 설정됐다.
			WriteFailed ///< 보고서 문서 또는 색인 기록에 실패했다.
		};

		/** @brief 영상 한 장에 대한 실행과 보고서 저장 결과이다. */
		struct RIGELVISIONSTUDIO_API StudioBatchReportItemResult
		{
			String SourceName; ///< 보고서 제목과 색인에 쓰는 영상 이름.
			String ReportFolder; ///< 이 항목의 보고서 폴더 경로.
			PipelineRunStatus RunStatus = PipelineRunStatus::NotRun; ///< Job 실행 상태.
			String Message; ///< 실패 진단 메시지.
			double ElapsedMilliseconds = 0.0; ///< 실행과 저장에 걸린 시간.
			/// 보고서에 싣지 못하고 캡션만 남은 영상 개수. HTML은 임베드 실패와 총량 상한 초과를,
			/// Markdown은 PNG 저장 실패를 센다. 0이면 누락이 없었다는 뜻이다.
			size_t SkippedImageCount = 0;
			bool Succeeded = false; ///< 실행과 저장이 모두 성공하면 true이다.
		};

		/** @brief 배치 보고서 생성 옵션이다. */
		struct RIGELVISIONSTUDIO_API StudioBatchReportOptions
		{
			String OutputFolder; ///< 항목별 보고서 폴더를 만들 상위 폴더. 필수이다.
			String LayoutTemplateFile; ///< 적용할 레이아웃 템플릿 파일. 비우면 기본 배치이다.
			/// 보고서 출력 형식. 색인 파일 형식도 이 값을 따른다. 기본값은 Html 이다.
			ReportOutputFormat Format = ReportOutputFormat::Html;
			bool ContinueOnItemFailure = true; ///< 항목이 실패해도 다음 항목을 계속 처리한다.
			bool WriteIndex = true; ///< 출력 폴더에 색인 파일(index.md 또는 index.html)을 만든다.
			bool ForceLazyLoading = true; ///< 입력 Tool의 loading mode를 LazyLoad로 강제한다.
			bool AllowNonEmptyOutput = false; ///< 비어 있지 않은 출력 폴더를 허용한다.
		};

		/** @brief 실행 결과 하나를 문서 하나로 저장할 때의 옵션이다. */
		struct RIGELVISIONSTUDIO_API StudioReportWriteOptions
		{
			String OutputFolder; ///< 보고서를 쓸 폴더. 필수이다.
			String LayoutTemplateFile; ///< 적용할 레이아웃 템플릿 파일. 비우면 기본 배치이다.
			String Title; ///< 문서 제목. 비우면 실행 결과가 만든 제목을 유지한다.
			/// 보고서 출력 형식. 기본값은 Html 이다.
			ReportOutputFormat Format = ReportOutputFormat::Html;
			bool AllowNonEmptyOutput = false; ///< 비어 있지 않은 출력 폴더를 허용한다.
		};

		/** @brief 항목 하나를 시작할 때 전달하는 진행 상태이다. */
		struct RIGELVISIONSTUDIO_API StudioBatchReportProgress
		{
			size_t ItemIndex = 0; ///< 0-base 항목 인덱스.
			size_t ItemCount = 0; ///< 전체 항목 수.
			String SourceName; ///< 이 항목의 영상 이름.
		};

		/**
		 * @brief 항목 단위 진행 상태 콜백이다.
		 * @note 드라이버를 호출한 스레드에서 동기 호출된다. UI 갱신은 호출자가 marshalling한다.
		 */
		using StudioBatchReportProgressCallback = std::function<void(const StudioBatchReportProgress&)>;

		/** @brief 배치 보고서 생성 전체 결과이다. */
		struct RIGELVISIONSTUDIO_API StudioBatchReportResult
		{
			StudioBatchReportStatus Status = StudioBatchReportStatus::InvalidArguments; ///< 종료 상태.
			String Message; ///< 종료 사유 메시지.
			/// 레이아웃 템플릿을 읽지 못해 기본 배치로 진행했을 때의 경고. 없으면 비어 있다.
			String LayoutWarning;
			/// 기록한 색인 파일(index.md 또는 index.html) 경로. 만들지 않았으면 비어 있다.
			String IndexFilePath;
			/// 모든 항목에서 보고서에 싣지 못한 영상 개수의 합계. 출력 형식과 무관하게
			/// 0이면 누락이 없었다는 뜻이다.
			size_t SkippedImageCount = 0;
			std::vector<StudioBatchReportItemResult> Items; ///< 처리한 항목 결과.

			/**
			 * @brief 전체가 성공했는지 확인한다.
			 * @return 상태가 Succeeded이면 true이다.
			 */
			bool succeeded() const;
		};

		/** @brief Recipe QA 분석과 단일 문서 저장 결과를 함께 보존한다. */
		struct RIGELVISIONSTUDIO_API StudioRecipeQaReportResult
		{
			QaRecipeReportRunResult AnalysisResult; ///< Recipe 실행 및 aggregate 결과.
			StudioBatchReportResult WriteResult; ///< 기존 단일 문서 writer 결과.
			bool ReportWriteAttempted = false; ///< 분석 완료 상태에서 writer를 호출했으면 true이다.
			String ReportFilePath; ///< 성공 시 실제 report.md 또는 report.html 경로.

			/** @brief 분석과 문서 저장이 모두 성공했는지 확인한다. */
			bool succeeded() const;
		};

		enum class StudioRecipeQaReportPhase
		{
			RunningJobs,
			WritingReport
		};

		struct RIGELVISIONSTUDIO_API StudioRecipeQaReportProgress
		{
			StudioRecipeQaReportPhase Phase = StudioRecipeQaReportPhase::RunningJobs;
			size_t JobIndex = 0;
			size_t JobCount = 0;
			String JobName;
		};

		using StudioRecipeQaReportProgressCallback =
			std::function<void(const StudioRecipeQaReportProgress&)>;

		/** @brief 일반 Recipe 보고서 생성의 전체 종료 상태이다. */
		enum class StudioRecipeReportStatus
		{
			Succeeded,
			CompletedWithDiagnostics,
			Failed,
			Canceled
		};

		/** @brief 일반 Recipe 보고서에 기록한 Job 하나의 실행 결과이다. */
		struct RIGELVISIONSTUDIO_API StudioRecipeReportJobResult
		{
			size_t JobIndex = 0;
			String JobName;
			PipelineRunStatus RunStatus = PipelineRunStatus::Failed;
			String Diagnostic;
			bool HasReportContent = false;
		};

		/** @brief 일반 Recipe 실행과 단일 문서 저장 결과이다. */
		struct RIGELVISIONSTUDIO_API StudioRecipeReportResult
		{
			StudioRecipeReportStatus Status = StudioRecipeReportStatus::Failed;
			std::vector<StudioRecipeReportJobResult> Jobs;
			StudioBatchReportResult WriteResult;
			bool ReportWriteAttempted = false;
			String ReportFilePath;
			String Diagnostic;

			bool succeeded() const;
		};

		/** @brief 일반 Recipe 보고서 worker의 취소 경계를 나타낸다. */
		enum class StudioRecipeReportPhase
		{
			RunningJobs,
			WritingReport
		};

		/** @brief 일반 Recipe 보고서의 Job 단위 진행 상태이다. */
		struct RIGELVISIONSTUDIO_API StudioRecipeReportProgress
		{
			StudioRecipeReportPhase Phase = StudioRecipeReportPhase::RunningJobs;
			size_t JobIndex = 0;
			size_t JobCount = 0;
			String JobName;
		};

		using StudioRecipeReportProgressCallback =
			std::function<void(const StudioRecipeReportProgress&)>;

		/**
		 * @brief 외부 Image2D 입력 Job을 영상마다 실행하며 영상별 보고서를 순차 저장한다.
		 *
		 * 이 함수는 넘겨받은 Job을 배타적으로 소유한다고 전제하고 그 입력 Tool을 직접 바꾼다.
		 * UI처럼 Job을 계속 쓰는 호출자는 PipelineJob::copy()로 복제한 Job을 넘긴다. 복제본은
		 * 런타임 입력이 비어 있지만 항목마다 ApplyStudioImage2DProviderItem()으로 다시 주입하므로
		 * 문제가 되지 않는다. 보고서 문서는 항목 하나를 저장한 즉시 해제하므로 메모리는 영상 한 장
		 * 분량을 넘지 않는다.
		 * @warning **입력 능력(capability) 판정은 호출자 책임이다.** 이 함수는 inputNodeId 가 가리키는
		 * Tool 이 Image2DSourceTool 인지만 확인한다. ExternalSequence Job 도 같은 Tool 형식을 쓰므로
		 * 여기서는 반려되지 않고 sequence 를 장별로 쪼개 실행해 버린다. 호출자가
		 * StudioApplicationController::getSelectedInputSourceCapability() 로 ExternalImage2D 임을
		 * 먼저 확인하고 넘겨야 한다.
		 * @param job 실행할 Job. 실행하는 동안 다른 곳에서 같은 Job을 실행하지 않아야 한다.
		 * @param inputNodeId 외부 Image2D 입력 Tool의 node ID.
		 * @param items 처리할 provider 항목 목록. 화면 순서 그대로 넘긴다.
		 * @param options 생성 옵션.
		 * @param stopEvent 취소 요청을 확인할 이벤트.
		 * @param onProgress 항목 단위 진행 콜백. 비어 있어도 된다.
		 * @return 배치 생성 결과.
		 * @ingroup Pipeline
		 */
		RIGELVISIONSTUDIO_API StudioBatchReportResult RunStudioBatchReport(
			const PipelineJobPtr& job,
			PipelineToolNodeId inputNodeId,
			const std::vector<StudioImage2DProviderItem>& items,
			const StudioBatchReportOptions& options,
			Win32Event& stopEvent,
			const StudioBatchReportProgressCallback& onProgress);

		/**
		 * @brief 이미 끝난 실행 결과 하나를 보고서 문서 하나로 저장한다.
		 * @details Job을 실행하지 않는다. 장별 반복이 없는 입력 방식은 이 함수를 쓴다.
		 * @param runResult 저장할 실행 결과. nullptr이면 InvalidArguments이다.
		 * @param options 저장 옵션.
		 * @return 항목 결과 하나를 담은 저장 결과. 이 경로에는 장별 영상이 없으므로 항목의
		 * SourceName 은 비어 있다. 문서 제목은 options.Title 이 정한다.
		 * @ingroup Pipeline
		 */
		RIGELVISIONSTUDIO_API StudioBatchReportResult WriteStudioReportForRunResult(
			const PipelineRunResultPtr& runResult,
			const StudioReportWriteOptions& options);

		/**
		 * @brief 준비된 Recipe를 실행해 QA aggregate를 만들고 기존 writer로 문서 하나를 저장한다.
		 * @details 분석 상태가 Succeeded 또는 CompletedWithDiagnostics일 때만 writer를 한 번 호출한다.
		 * Failed 또는 Canceled이면 출력 폴더를 만들거나 파일을 기록하지 않는다.
		 * @warning 실행 중에는 같은 Recipe, Job, Tool을 다른 caller가 실행하거나 변경하면 안 된다.
		 * @param recipe load/configure/input 주입이 끝난 Recipe.
		 * @param analysisOptions QA 분석 옵션.
		 * @param writeOptions 기존 단일 문서 저장 옵션.
		 * @param stopEvent 취소 요청을 확인할 이벤트.
		 * @return 분석 결과와 문서 저장 결과.
		 */
		RIGELVISIONSTUDIO_API StudioRecipeQaReportResult RunStudioRecipeQaReport(
			const PipelineRecipePtr& recipe,
			const QaRecipeReportOptions& analysisOptions,
			const StudioReportWriteOptions& writeOptions,
			Win32Event& stopEvent);

		RIGELVISIONSTUDIO_API StudioRecipeQaReportResult RunStudioRecipeQaReport(
			const PipelineRecipePtr& recipe,
			const QaRecipeReportOptions& analysisOptions,
			const StudioReportWriteOptions& writeOptions,
			Win32Event& stopEvent,
			const StudioRecipeQaReportProgressCallback& onProgress);

		/**
		 * @brief Recipe의 모든 Job을 순차 실행해 Job별 섹션을 가진 보고서를 저장한다.
		 * @details 일부 Job 실패는 계속 실행하고 CompletedWithDiagnostics로 저장한다.
		 * 모든 Job이 실패하거나 취소되면 문서를 쓰지 않는다.
		 */
		RIGELVISIONSTUDIO_API StudioRecipeReportResult RunStudioRecipeReport(
			const PipelineRecipePtr& recipe,
			const StudioReportWriteOptions& writeOptions,
			Win32Event& stopEvent);

		RIGELVISIONSTUDIO_API StudioRecipeReportResult RunStudioRecipeReport(
			const PipelineRecipePtr& recipe,
			const StudioReportWriteOptions& writeOptions,
			Win32Event& stopEvent,
			const StudioRecipeReportProgressCallback& onProgress);
	}
}
