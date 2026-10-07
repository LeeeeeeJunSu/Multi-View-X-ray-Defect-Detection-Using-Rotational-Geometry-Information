#pragma once

#include "RgVisionStudioApplication.h"
#include "RgVisionStudioDomain.h"
#include "RigelPipelineUI/RgCommand.h"

#include <limits>
#include <vector>

namespace rg
{
	namespace rvs
	{
		class RIGELVISIONSTUDIO_API StudioApplicationCommandContext final : public pipelineui::CommandContext
		{
		public:
			explicit StudioApplicationCommandContext(StudioApplicationController* application);

			StudioApplicationController* Application = nullptr;
		};

		using StudioShellCommandContext = StudioApplicationCommandContext;

		/** @brief QA Monitor의 명시적으로 확인한 참조를 하나의 undo 단위로 적용한다. */
		class RIGELVISIONSTUDIO_API StudioSetQaMonitorReferenceCommand final : public pipelineui::Command
		{
		public:
			/** @brief 비동기 확인 당시의 document, Job, Tool 및 이전 값을 보존한다. */
			StudioSetQaMonitorReferenceCommand(StudioRecipeDocumentPtr document, StudioJobId jobId,
				std::vector<String> scope, PipelineToolPtr tool, String oldPayload, String newPayload);
			String getCommandTypeId() const override;
			pipelineui::CommandExecutionKind executionKind() const override;
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;
			std::weak_ptr<StudioRecipeDocument> Document; ///< 확인 당시 문서.
			StudioJobId JobId; ///< 안정적인 Job 식별자.
			std::vector<String> ToolScopePath; ///< 영속 Tool 경로.
			std::weak_ptr<PipelineTool> Tool; ///< 최초 적용 시 교체 여부 검증.
			String OldPayload, NewPayload; ///< 원자적으로 교체할 참조.
		};

		class RIGELVISIONSTUDIO_API StudioSetQaMonitorPlanCommand final : public pipelineui::Command
		{
		public:
			/** @brief 비동기 확인 당시의 document, Job, Tool 및 이전 값을 보존한다. */
			StudioSetQaMonitorPlanCommand(StudioRecipeDocumentPtr document, StudioJobId jobId,
				std::vector<String> scope, PipelineToolPtr tool, String oldPayload, String newPayload);
			String getCommandTypeId() const override;
			pipelineui::CommandExecutionKind executionKind() const override;
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;
			std::weak_ptr<StudioRecipeDocument> Document; ///< 확인 당시 문서.
			StudioJobId JobId; ///< 안정적인 Job 식별자.
			std::vector<String> ToolScopePath; ///< 영속 Tool 경로.
			std::weak_ptr<PipelineTool> Tool; ///< 최초 적용 시 교체 여부 검증.
			String OldPayload, NewPayload; ///< 원자적으로 교체할 참조.
		};

		class RIGELVISIONSTUDIO_API StudioRequestAddJobPopupCommand final : public pipelineui::Command
		{
		public:
			StudioRequestAddJobPopupCommand();
			String getCommandTypeId() const override;
		};

		class RIGELVISIONSTUDIO_API StudioSelectTemplateCommand final : public pipelineui::Command
		{
		public:
			explicit StudioSelectTemplateCommand(const String& jobKindId);
			String getCommandTypeId() const override;

			String JobKindId;
		};

		class RIGELVISIONSTUDIO_API StudioAddJobCommand final : public pipelineui::Command
		{
		public:
			explicit StudioAddJobCommand(const String& jobKindId = String());
			String getCommandTypeId() const override;

			String JobKindId;
			StudioJobId PreviousSelectedJobId = InvalidStudioJobId;
			StudioJobRecordSnapshot CreatedJob;
			size_t InsertIndex = (std::numeric_limits<size_t>::max)();
		};

		class RIGELVISIONSTUDIO_API StudioSelectJobCommand final : public pipelineui::Command
		{
		public:
			explicit StudioSelectJobCommand(StudioJobId jobId);
			String getCommandTypeId() const override;

			StudioJobId JobId = InvalidStudioJobId;
		};

		class RIGELVISIONSTUDIO_API StudioDeleteSelectedJobCommand final : public pipelineui::Command
		{
		public:
			StudioDeleteSelectedJobCommand();
			String getCommandTypeId() const override;

			StudioJobId PreviousSelectedJobId = InvalidStudioJobId;
			StudioJobId SelectionAfterDeleteJobId = InvalidStudioJobId;
			StudioJobRecordSnapshot DeletedJob;
			size_t DeletedIndex = (std::numeric_limits<size_t>::max)();
		};

		class RIGELVISIONSTUDIO_API StudioRenameJobCommand final : public pipelineui::Command
		{
		public:
			explicit StudioRenameJobCommand(const String& newName);
			String getCommandTypeId() const override;

			StudioJobId JobId = InvalidStudioJobId;
			String OldName;
			String NewName;
		};

		class RIGELVISIONSTUDIO_API StudioSetParameterDeployVisibilityCommand final : public pipelineui::Command
		{
		public:
			StudioSetParameterDeployVisibilityCommand(StudioJobId jobId,
				std::vector<String> toolScopePath, const String& parameterPath, bool visible);
			String getCommandTypeId() const override;

			StudioJobId JobId = InvalidStudioJobId;
			std::vector<String> ToolScopePath;
			String ParameterPath;
			bool Visible = false;
			bool StateCaptured = false;
			PipelineParameterVisibilityState OldState;
			PipelineParameterVisibilityState NewState;
		};

		/**
		 * @brief Deploy(RuntimeTuning) 모드에서 Tool bypass 편집 허용 여부를 authoring 한다.
		 * @details 파라미터 노출(StudioSetParameterDeployVisibilityCommand)과 같은 결의 opt-in 이며,
		 * undo/redo 는 Tool 의 bypass deploy 상태를 통째로 스왑해 복원한다.
		 */
		class RIGELVISIONSTUDIO_API StudioSetBypassDeployEditableCommand final : public pipelineui::Command
		{
		public:
			StudioSetBypassDeployEditableCommand(StudioJobId jobId,
				std::vector<String> toolScopePath, bool editable);
			String getCommandTypeId() const override;

			StudioJobId JobId = InvalidStudioJobId;
			std::vector<String> ToolScopePath;
			bool Editable = false;
			bool StateCaptured = false;
			PipelineBypassDeployState OldState;
			PipelineBypassDeployState NewState;
		};

		class RIGELVISIONSTUDIO_API StudioLoadImagesCommand final : public pipelineui::Command
		{
		public:
			StudioLoadImagesCommand();
			explicit StudioLoadImagesCommand(
				std::vector<String> fileNames,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId,
				std::vector<String> targetToolScopePath = {});
			String getCommandTypeId() const override;
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;

			std::vector<String> FileNames;
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId;
			std::vector<String> TargetToolScopePath;
		};

		class RIGELVISIONSTUDIO_API StudioLoadRawImagesCommand final : public pipelineui::Command
		{
		public:
			StudioLoadRawImagesCommand();
			StudioLoadRawImagesCommand(
				std::vector<String> fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			String getCommandTypeId() const override;
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;

			std::vector<String> FileNames;
			StudioRawImage2DInfo Info;
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId;
		};

		/** @brief 선택 Image2D 입력 목록에 표준 영상 파일을 추가하는 Command이다. @ingroup Pipeline */
		class RIGELVISIONSTUDIO_API StudioAddImagesCommand final : public pipelineui::Command
		{
		public:
			/** @brief 추가할 파일과 대상 node를 보관한다. @param fileNames 추가할 파일. @param targetNodeId 대상 node. */
			explicit StudioAddImagesCommand(
				std::vector<String> fileNames,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/** @brief Command type ID를 반환한다. @return 고정 type ID. */
			String getCommandTypeId() const override;
			/** @brief 실행 예약 정책을 반환한다. @return busy이면 queue하는 정책. */
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;

			std::vector<String> FileNames; ///< 추가할 표준 영상 파일 경로.
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId; ///< 대상 입력 Tool node ID.
		};

		/** @brief 선택 Image2D 입력 목록에 RAW 영상 파일을 추가하는 Command이다. @ingroup Pipeline */
		class RIGELVISIONSTUDIO_API StudioAddRawImagesCommand final : public pipelineui::Command
		{
		public:
			/** @brief 추가할 RAW 파일과 metadata를 보관한다. @param fileNames 추가할 파일. @param info RAW metadata. @param targetNodeId 대상 node. */
			StudioAddRawImagesCommand(
				std::vector<String> fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/** @brief Command type ID를 반환한다. @return 고정 type ID. */
			String getCommandTypeId() const override;
			/** @brief 실행 예약 정책을 반환한다. @return busy이면 queue하는 정책. */
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;

			std::vector<String> FileNames; ///< 추가할 RAW 영상 파일 경로.
			StudioRawImage2DInfo Info; ///< RAW pixel type, size, spacing.
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId; ///< 대상 입력 Tool node ID.
		};

		/**
		 * @brief 선택 Job에 단일 RAW 3D 볼륨을 로드하도록 요청하는 Command이다.
		 * @ingroup Pipeline
		 */
		class RIGELVISIONSTUDIO_API StudioLoadRawVolumeCommand final : public pipelineui::Command
		{
		public:
			/** @brief RAW 경로와 metadata를 보관하는 Command를 생성한다. @param fileName RAW 경로. @param info RAW metadata. */
			StudioLoadRawVolumeCommand(String fileName, const StudioRawImage3DInfo& info);
			/** @brief Command type ID를 반환한다. @return 고정 type ID. */
			String getCommandTypeId() const override;
			/** @brief 이 Command의 실행 예약 정책을 반환한다. @return 예약 정책. */
			pipelineui::CommandSchedulePolicy schedulePolicy() const override;

			String FileName; ///< 로드할 RAW 파일 경로.
			StudioRawImage3DInfo Info; ///< RAW format, size, spacing.
		};

		class RIGELVISIONSTUDIO_API StudioSelectLoadedImageCommand final : public pipelineui::Command
		{
		public:
			explicit StudioSelectLoadedImageCommand(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			String getCommandTypeId() const override;

			size_t ImageIndex = 0;
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId;
		};

		class RIGELVISIONSTUDIO_API StudioDeleteLoadedImageCommand final : public pipelineui::Command
		{
		public:
			explicit StudioDeleteLoadedImageCommand(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			explicit StudioDeleteLoadedImageCommand(
				std::vector<size_t> imageIndices,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			String getCommandTypeId() const override;

			size_t ImageIndex = 0;
			std::vector<size_t> ImageIndices;
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId;
		};

		class RIGELVISIONSTUDIO_API StudioSavePackageCommand final : public pipelineui::Command
		{
		public:
			StudioSavePackageCommand();
			String getCommandTypeId() const override;
		};

		class RIGELVISIONSTUDIO_API StudioSavePackageAsCommand final : public pipelineui::Command
		{
		public:
			explicit StudioSavePackageAsCommand(const String& folder);
			String getCommandTypeId() const override;

			String Folder;
		};

		class RIGELVISIONSTUDIO_API StudioOpenPackageCommand final : public pipelineui::Command
		{
		public:
			StudioOpenPackageCommand(const String& folder, StudioUnsavedChangeDecision decision);
			String getCommandTypeId() const override;

			String Folder;
			StudioUnsavedChangeDecision Decision;
		};

		class RIGELVISIONSTUDIO_API StudioExportDeploySchemaCommand final : public pipelineui::Command
		{
		public:
			explicit StudioExportDeploySchemaCommand(const String& folder);
			String getCommandTypeId() const override;

			String Folder;
		};

		/**
		 * @brief 선택 Job 의 실행 결과 보고서 생성을 요청하는 Command 이다.
		 * @ingroup Pipeline
		 */
		class RIGELVISIONSTUDIO_API StudioCreateBatchReportCommand final : public pipelineui::Command
		{
		public:
			/**
			 * @brief 출력 폴더와 레이아웃 템플릿, 출력 형식을 보관하는 Command 를 만든다.
			 * @param folder 보고서를 쓸 폴더.
			 * @param layoutTemplateFile 적용할 레이아웃 템플릿 파일. 선택 항목이다.
			 * @param format 보고서 출력 형식. 기본값은 Html 이다.
			 */
			explicit StudioCreateBatchReportCommand(
				const String& folder,
				const String& layoutTemplateFile = String(),
				ReportOutputFormat format = ReportOutputFormat::Html);
			/** @brief Command type ID 를 반환한다. @return 고정 type ID. */
			String getCommandTypeId() const override;

			String Folder; ///< 보고서를 쓸 폴더.
			String LayoutTemplateFile; ///< 적용할 레이아웃 템플릿 파일.
			ReportOutputFormat Format = ReportOutputFormat::Html; ///< 보고서 출력 형식.
		};

		class RIGELVISIONSTUDIO_API StudioCreateRecipeQaReportCommand final : public pipelineui::Command
		{
		public:
			explicit StudioCreateRecipeQaReportCommand(
				const String& folder,
				ReportOutputFormat format = ReportOutputFormat::Html);
			String getCommandTypeId() const override;

			String Folder;
			ReportOutputFormat Format = ReportOutputFormat::Html;
		};

		class RIGELVISIONSTUDIO_API StudioCreateRecipeReportCommand final : public pipelineui::Command
		{
		public:
			explicit StudioCreateRecipeReportCommand(
				const String& folder,
				ReportOutputFormat format = ReportOutputFormat::Html);
			String getCommandTypeId() const override;

			String Folder;
			ReportOutputFormat Format = ReportOutputFormat::Html;
		};

		class RIGELVISIONSTUDIO_API StudioCancelBatchReportCommand final : public pipelineui::Command
		{
		public:
			StudioCancelBatchReportCommand();
			String getCommandTypeId() const override;
			bool canBypassBusyGate() const override;
		};
		class RIGELVISIONSTUDIO_API StudioCancelRecipeQaReportCommand final : public pipelineui::Command
		{
		public:
			StudioCancelRecipeQaReportCommand();
			String getCommandTypeId() const override;
			bool canBypassBusyGate() const override;
		};
		class RIGELVISIONSTUDIO_API StudioCancelRecipeReportCommand final : public pipelineui::Command
		{
		public:
			StudioCancelRecipeReportCommand();
			String getCommandTypeId() const override;
			bool canBypassBusyGate() const override;
		};

		class RIGELVISIONSTUDIO_API StudioSaveRuntimeParametersCommand final : public pipelineui::Command
		{
		public:
			StudioSaveRuntimeParametersCommand();
			String getCommandTypeId() const override;
		};

		class RIGELVISIONSTUDIO_API StudioResetRuntimeParametersCommand final : public pipelineui::Command
		{
		public:
			StudioResetRuntimeParametersCommand();
			String getCommandTypeId() const override;
		};

		class RIGELVISIONSTUDIO_API StudioNewDocumentCommand final : public pipelineui::Command
		{
		public:
			explicit StudioNewDocumentCommand(StudioUnsavedChangeDecision decision);
			String getCommandTypeId() const override;

			StudioUnsavedChangeDecision Decision;
		};
	}
}
