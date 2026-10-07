#pragma once
#include "RgVisionStudioDomain.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipeline/RgImageSourceTool.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineImageProviderDataObject.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"
#include "RigelPipeline/RgReportWriter.h"
#include "RigelPipelineUI/RgCommand.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	// 실행 환경 값이라 헤더에서는 전방선언만 한다. 정의는 .cpp 에서 include 한다.
	// RgPipelineTool.h 의 같은 선언에 얹히지 않고 이 헤더가 직접 선언한다 — include 경로가
	// 바뀌면 조용히 컴파일이 깨진다.
	rgPointerDeclaration(ComputationDevices);

	namespace rvs
	{
		namespace internals
		{
			class StudioApplicationControllerAccess;
		}

		enum class DeployProfile
		{
			CTReconstruction,
			XrayImageProcessing,
			ImageAnalysis,
			AutomaticXrayInspection
		};

		struct RIGELVISIONSTUDIO_API StudioOptions
		{
			StudioMode Mode = StudioMode::Authoring;
			bool IsProfileBound = false;
			DeployProfile Profile = DeployProfile::XrayImageProcessing;
			String ProfileId;
			std::shared_ptr<const StudioTemplateCatalog> TemplateCatalog;
		};

		enum class StudioShellIntent
		{
			None,
			AddJobPopupRequested,
			TemplateSelected,
			JobAdded,
			JobSelected,
			JobDeleted,
			JobRenamed,
			LoadImagesRequested,
			ImagesLoaded,
			AddJobFailed,
			JobSelectionFailed,
			DeleteJobFailed,
			RenameJobFailed,
			LoadImagesFailed,
			JobRunFailed,
			DocumentCreated,
			PackageSaved,
			PackageOpened,
			PackageSaveFailed,
			PackageOpenFailed,
			NewDocumentFailed,
			DeploySchemaExported,
			DeploySchemaExportFailed,
			DeploySchemaOpened,
			DeploySchemaOpenFailed,
			RuntimeParametersSaved,
			RuntimeParametersSaveFailed,
			RuntimeParametersReset,
			RuntimeParametersResetFailed,
			/// 이미지 목록에 항목이 실제로 추가되었다.
			ImagesAdded,
			/// 추가 요청이 성공했지만 이미지 목록은 변경되지 않았다.
			ImagesAddNoChange,
			/// 실행 결과 보고서 생성이 끝났다.
			BatchReportCreated,
			/// 실행 결과 보고서 생성이 실패했거나 시작 조건을 갖추지 못했다.
			BatchReportFailed,
			RecipeQaReportCreated,
			RecipeQaReportCompletedWithDiagnostics,
			RecipeQaReportFailed,
			RecipeQaReportCanceled,
			/// 실행 결과 보고서 생성이 사용자 요청으로 취소되었다.
			BatchReportCanceled,
			RecipeReportCreated,
			RecipeReportCompletedWithDiagnostics,
			RecipeReportFailed,
			RecipeReportCanceled
		};

		/// 비동기 Studio 보고서 작업을 구분하는 단조 증가 ID 이다.
		using StudioReportOperationId = uint64_t;
		/// 아직 보고서 작업이 배정되지 않았음을 나타낸다.
		static constexpr StudioReportOperationId InvalidStudioReportOperationId = 0;

		/// Studio 보고서 작업의 대상 종류이다.
		enum class StudioReportKind
		{
			None,
			Job,
			Recipe
		};

		/// 활성 Studio 보고서 작업의 현재 실행 구간이다.
		enum class StudioReportPhase
		{
			Idle,
			Running,
			WritingReport,
			Canceling
		};

		/// 종료된 Studio 보고서 작업의 결과이다.
		enum class StudioReportOutcome
		{
			None,
			Succeeded,
			CompletedWithDiagnostics,
			Failed,
			Canceled
		};

		/// Studio 보고서 작업 하나의 관찰 가능한 값 snapshot 이다.
		struct RIGELVISIONSTUDIO_API StudioReportOperationSnapshot
		{
			StudioReportOperationId OperationId = InvalidStudioReportOperationId;
			StudioReportKind Kind = StudioReportKind::None;
			bool Active = false;
			StudioReportPhase Phase = StudioReportPhase::Idle;
			StudioReportOutcome Outcome = StudioReportOutcome::None;
			size_t Current = 0;
			size_t Total = 0;
			String Name;
			bool CanCancel = false;
			String OutputFolder;
			String OutputFile;
			String Diagnostic;
		};
		using StudioRecipeQaReportCompletionId = uint64_t;
		static constexpr StudioRecipeQaReportCompletionId InvalidStudioRecipeQaReportCompletionId = 0;

		enum class StudioRecipeQaReportOutcome
		{
			Succeeded,
			CompletedWithDiagnostics,
			Failed,
			Canceled
		};

		struct RIGELVISIONSTUDIO_API StudioRecipeQaReportCompletionSnapshot
		{
			StudioRecipeQaReportCompletionId CompletionId = InvalidStudioRecipeQaReportCompletionId;
			StudioRecipeQaReportOutcome Outcome = StudioRecipeQaReportOutcome::Failed;
			String ReportFilePath;
			String Diagnostic;
		};
		using StudioRecipeReportCompletionId = uint64_t;
		static constexpr StudioRecipeReportCompletionId InvalidStudioRecipeReportCompletionId = 0;

		/** @brief 일반 Recipe 보고서 비동기 완료 결과이다. */
		enum class StudioRecipeReportOutcome
		{
			Succeeded,
			CompletedWithDiagnostics,
			Failed,
			Canceled
		};

		/** @brief 가장 최근 일반 Recipe 보고서 완료 snapshot이다. */
		struct RIGELVISIONSTUDIO_API StudioRecipeReportCompletionSnapshot
		{
			StudioRecipeReportCompletionId CompletionId = InvalidStudioRecipeReportCompletionId;
			StudioRecipeReportOutcome Outcome = StudioRecipeReportOutcome::Failed;
			String ReportFilePath;
			String Diagnostic;
		};

		using StudioPendingEditFlushCallbackId = uint64_t;
		static constexpr StudioPendingEditFlushCallbackId InvalidStudioPendingEditFlushCallbackId = 0;

		enum class StudioUnsavedChangeDecision
		{
			Cancel,
			Discard,
			Save
		};

		struct RIGELVISIONSTUDIO_API StudioApplicationOptions
		{
			StudioOptions Studio;
			PipelineToolRegistryPtr ToolRegistry;
		};

		struct RIGELVISIONSTUDIO_API StudioImage2DThumbnailItem
		{
			size_t ImageIndex = 0;
			String DisplayName;
			String SourceKey;
			bool IsSelected = false;
			bool IsEnabled = false;
		};

		struct RIGELVISIONSTUDIO_API StudioRawImage2DInfo
		{
			PipelineImage2DFileType PixelType = PipelineImage2DFileType::Raw16U;
			RgSize2u Size = rgSize2u(0, 0);
			RgVec2f Spacing = rgVec2f(1.0f, 1.0f);
		};

		struct RIGELVISIONSTUDIO_API StudioRawImage2DInspection
		{
			StudioRawImage2DInfo Suggested;
			size_t FileBytes = 0;
			size_t InferredBytesPerPixel = 0;
			bool SizeInferred = false;
			bool BytesPerPixelInferred = false;
			String Diagnostic;
		};

		RIGELVISIONSTUDIO_API bool IsStudioRawImage2DFilePath(const String& fileName);
		RIGELVISIONSTUDIO_API size_t GetStudioRawImage2DPixelBytes(PipelineImage2DFileType pixelType);
		RIGELVISIONSTUDIO_API bool InspectStudioRawImage2DFile(
			const String& fileName,
			const RgSize2u& fallbackSize,
			const RgVec2f& fallbackSpacing,
			StudioRawImage2DInspection& inspection,
			String& message);
		RIGELVISIONSTUDIO_API bool ValidateStudioRawImage2DFile(
			const String& fileName,
			const StudioRawImage2DInfo& info,
			String& message);

		/** @brief headerless RAW 3D 볼륨을 해석하는 형식과 geometry 정보이다. */
		struct RIGELVISIONSTUDIO_API StudioRawImage3DInfo
		{
			ImageFormat Format = ImageFormat::UnsignedShort; ///< voxel pixel format.
			RgSize3u Size = rgSize3u(0, 0, 0); ///< width, height, depth.
			RgVec3f Spacing = rgVec3f(1.0f, 1.0f, 1.0f); ///< voxel spacing.
		};

		/** @brief RAW 3D 파일 사전 검사 결과와 사용자 입력 제안값이다. */
		struct RIGELVISIONSTUDIO_API StudioRawImage3DInspection
		{
			StudioRawImage3DInfo Suggested; ///< 확인 대화상자에 제안할 정보.
			size_t FileBytes = 0; ///< 파일 전체 byte 수.
			bool SizeInferred = false; ///< 파일명 suffix에서 크기를 추론했으면 true.
			String Diagnostic; ///< 비차단 검사 진단 메시지.
		};

		/** @brief 파일명이 RAW 확장자인지 확인한다. @param fileName 확인할 경로. @return RAW 경로이면 true. */
		RIGELVISIONSTUDIO_API bool IsStudioRawImage3DFilePath(const String& fileName);
		/** @brief pixel format의 voxel당 byte 수를 반환한다. @param format pixel format. @return 지원하지 않으면 0. */
		RIGELVISIONSTUDIO_API size_t GetStudioRawImage3DPixelBytes(ImageFormat format);
		/**
		 * @brief RAW 파일 크기와 파일명 suffix를 검사해 입력 제안값을 만든다.
		 * @param fileName 검사할 RAW 경로.
		 * @param fallback 추론할 수 없을 때 사용할 기본 정보.
		 * @param inspection 검사 결과.
		 * @param message 실패 진단.
		 * @return 파일을 검사했으면 true.
		 */
		RIGELVISIONSTUDIO_API bool InspectStudioRawImage3DFile(
			const String& fileName,
			const StudioRawImage3DInfo& fallback,
			StudioRawImage3DInspection& inspection,
			String& message);
		/**
		 * @brief RAW 파일 byte 수와 3D metadata의 유효성을 정확히 검증한다.
		 * @param fileName 검사할 RAW 경로.
		 * @param info 적용할 format, size, spacing.
		 * @param message 실패 진단.
		 * @return 정확히 일치하면 true.
		 */
		RIGELVISIONSTUDIO_API bool ValidateStudioRawImage3DFile(
			const String& fileName,
			const StudioRawImage3DInfo& info,
			String& message);
		struct RIGELVISIONSTUDIO_API StudioImage2DProviderItem
		{
			PipelineImage2DProviderDataObjectPtr ProviderData;
			size_t ItemIndex = 0;
			String Identity;
			String OriginPath;
		};

		RIGELVISIONSTUDIO_API PipelineImage2DDataObjectPtr MaterializeStudioImage2DProviderItem(
			const StudioImage2DProviderItem& item,
			String& message,
			RgMemType memType = RgMemGpu);

		/**
		 * @brief provider 항목 하나를 Image2D 입력 Tool의 런타임 입력으로 적용한다.
		 * @details Path, 파일 형식, 화소 형식, RAW 크기, spacing을 먼저 적용한 뒤 provider와 활성
		 * 항목 인덱스를 설정한다. 앞의 설정을 건너뛰면 Tool이 보고하는 설정 값이 직전 항목의 것으로
		 * 남는다.
		 * @param input 적용 대상 Image2D 입력 Tool.
		 * @param item 적용할 provider 항목.
		 * @return 적용에 성공하면 true이다. 입력 Tool이나 항목이 유효하지 않으면 false이다.
		 * @ingroup Pipeline
		 */
		RIGELVISIONSTUDIO_API bool ApplyStudioImage2DProviderItem(
			Image2DSourceToolPtr input,
			const StudioImage2DProviderItem& item);

		struct RIGELVISIONSTUDIO_API StudioShellStatusSnapshot
		{
			String Message;
			bool HasImageCount = false;
			size_t ImageCount = 0;
			bool HasImageSize = false;
			size_t ImageWidth = 0;
			size_t ImageHeight = 0;
			bool HasLastRunDuration = false;
			double LastRunElapsedMilliseconds = 0.0;
		};

		rgPointerDeclaration(StudioApplicationController);

		class RIGELVISIONSTUDIO_API StudioApplicationController : public Object
		{
		public:
			using Self = StudioApplicationController;
			using Pointer = StudioApplicationControllerPtr;

			rgClassNameMacro(StudioApplicationController);

			static StudioApplicationControllerPtr New(const StudioApplicationOptions& options);
			~StudioApplicationController() override;

			StudioRecipeDocumentPtr getDocument() const;
			PipelineToolRegistryPtr getToolRegistry() const;
			const StudioOptions& getStudioOptions() const;
			/**
			 * @brief 앱 전역 설정의 계산 디바이스를 지정한다.
			 * @details 이 값은 **Controller 가 소유한다.** Document 는 새로 만들기·package 열기·
			 * deploy schema 열기에서 통째로 교체되지만 Controller 는 교체되지 않으므로, 교체된
			 * Document 에도 이 값이 다시 적용된다. Document 는 현재 Job 과 이후 들어오는 Job 에
			 * 적용하고, Job 이 실행 직전에 각 Tool 로 주입한다. 시작 시 한 번, 설정 대화상자에서
			 * 디바이스가 바뀔 때마다 다시 호출한다.
			 * @param devices 사용할 디바이스 집합. nullptr 은 "지정 없음"이다.
			 */
			void setComputationDevices(ComputationDevicesPtr devices);
			/** @brief Document의 base presentation을 현재 Studio mode에 맞게 투영한다. */
			StudioJobPresentation getEffectiveJobPresentation(StudioJobId jobId) const;
			bool isSelectedJobBatchImageEligible() const;
			/** @brief 선택 JobTemplate이 선언한 입력 source capability를 반환한다. @return 선택 Job이 없으면 None. */
			StudioInputSourceCapability getSelectedInputSourceCapability() const;
			/** @brief 선택 JobTemplate의 잠긴 primary input Tool을 반환한다. @return 일치하는 Tool이 없으면 nullptr. */
			PipelineToolPtr getSelectedPrimaryInputTool() const;

			bool hasSelectedJob() const;
			StudioJobId getSelectedJobId() const;
			int getSelectedJobIndex() const;

			bool canAddJob() const;
			bool canDeleteSelectedJob() const;
			bool canRenameSelectedJob() const;
			bool canDeleteLoadedImageForSelectedJob() const;
			bool canLoadImages() const;
			bool canExportDeploySchema() const;
			/** @brief 선택 Job의 실행 준비 상태를 부작용 없이 조회한다. */
			bool canRunSelectedJob() const;
			/**
			 * @brief 선택 Job의 실행 준비 상태를 검증하고 실패 상태를 발행한다.
			 * @param diagnostic 실패 원인. 성공하면 비운다.
			 * @return 실행할 수 있으면 true.
			 */
			bool validateSelectedJobForRun(String& diagnostic);
			bool isDirty() const;
			bool hasPackageFolder() const;
			const String& getPackageFolder() const;
			bool hasDeploySchemaFolder() const;
			const String& getDeploySchemaFolder() const;
			bool flushPendingEdits();

			/**
			 * @brief 테스트 fixture용 legacy 단일 슬롯 callback을 교체한다.
			 * @deprecated 신규 코드는 addPendingEditFlushCallback()과
			 * removePendingEditFlushCallback()을 사용한다. 이 교체 의미론은 기존 fixture가
			 * 의존하므로 UI-16 이후 별도로 제거 여부를 판정한다.
			 * @note flush 시 이 단일 슬롯을 먼저 실행하고, add로 등록한 callback을 등록 순서대로 실행한다.
			 */
#if !defined(RIGEL_INTERNAL_BUILD)
			[[deprecated("Test-fixture single-slot replacement only; use add/remove callbacks.")]]
#endif
			void setPendingEditFlushCallback(std::function<bool()> callback);
			StudioPendingEditFlushCallbackId addPendingEditFlushCallback(std::function<bool()> callback);
			bool removePendingEditFlushCallback(StudioPendingEditFlushCallbackId callbackId);
			void setCommandBusyProvider(pipelineui::CommandBusyProvider provider);

			bool addJobFromTemplate(const String& jobKindId);
			bool selectJob(StudioJobId jobId);
			bool selectJobByIndex(size_t index);
			bool deleteSelectedJob();
			bool requestLoadImages();
			bool loadImagesForSelectedJob(
				const std::vector<String>& fileNames,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId,
				const std::vector<String>& targetToolScopePath = {});
			bool loadRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/**
			 * @brief 지정 Image2D 입력 목록에 표준 영상 파일을 추가한다.
			 * @param fileNames 추가할 파일. Windows 절대경로를 대소문자 구분 없이 비교한다.
			 * @param targetNodeId 입력 Tool node ID.
			 * @return 추가 또는 전부 중복인 no-op이면 true. 실패 시 기존 입력과 실행 결과를 유지한다.
			 * @note Controller는 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool addImagesForSelectedJob(
				const std::vector<String>& fileNames,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/**
			 * @brief 지정 Image2D 입력 목록에 RAW 파일을 추가한다.
			 * @param fileNames 추가할 RAW 파일.
			 * @param info 기존 RAW 항목과 일치해야 하는 pixel type, size, spacing.
			 * @param targetNodeId 입력 Tool node ID.
			 * @return 추가 또는 전부 중복인 no-op이면 true. 실패 시 기존 입력과 실행 결과를 유지한다.
			 * @note Controller는 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool addRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/**
			 * @brief 선택 Image2D 입력을 외부 Provider로 교체한다.
			 * @param provider 호출자와 shared ownership을 유지할 non-empty 단일 Image2D File/Memory Provider.
			 * Descriptor는 고유하고 안정적인 identity와 storage별 metadata를 가져야 하며 RAW 항목은
			 * file type, size, spacing, pixel format이 모두 일치해야 한다.
			 * @return 교체에 성공하면 true. 유효하지 않으면 false이며 기존 입력, 선택, 실행 결과를 유지한다.
			 * @note Controller는 Provider를 materialize하거나 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool setImageProviderForSelectedJob(PipelineImage2DProviderPtr provider);
			/**
			 * @brief 선택 Image2D 입력 목록에 외부 Provider를 lazy append한다.
			 * @param provider 호출자와 shared ownership을 유지할 non-empty 단일 Image2D File/Memory Provider.
			 * Descriptor 유효 조건은 setImageProviderForSelectedJob()과 같고 기존 identity와 중복되면 실패한다.
			 * @return 원자적 추가에 성공하면 true. 실패하면 기존 Provider, 선택, Source/downstream 결과를 유지한다.
			 * @note Controller는 Provider를 materialize하거나 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool addImageProviderForSelectedJob(PipelineImage2DProviderPtr provider);
			/**
			 * @brief 선택 Job의 primary 3D 입력 Tool에 RAW 볼륨을 읽어 준비한다.
			 * @param fileName RAW 파일 경로.
			 * @param info RAW format, size, spacing.
			 * @return source 실행과 출력 검증까지 성공하면 true.
			 */
			bool loadRawVolumeForSelectedJob(const String& fileName, const StudioRawImage3DInfo& info);
			/**
			 * @brief 선택 Job의 primary 3D 입력 Tool에 메모리 볼륨을 주입해 준비한다.
			 * @param data 주입할 3D 데이터.
			 * @return source 실행과 출력 검증까지 성공하면 true.
			 */
			bool setVolumeForSelectedJob(PipelineImage3DDataObjectPtr data);
			bool selectLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId,
				bool notifyChanged = true);
			// bool이 targetNodeId로 암묵 변환되지 않게 한다. 기본 node는 InvalidPipelineToolNodeId를 명시한다.
			bool selectLoadedImageForSelectedJob(size_t imageIndex, bool notifyChanged) = delete;
			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId,
				bool notifyChanged = true);
			// bool이 targetNodeId로 암묵 변환되지 않게 한다. 기본 node는 InvalidPipelineToolNodeId를 명시한다.
			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				bool notifyChanged) = delete;
			void reportImage2DLoadFailure(const String& message, bool notifyChanged = true);
			bool deleteLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			/**
			 * @brief 선택 Job의 Image2D 입력에서 여러 항목을 한 번에 삭제한다.
			 * @param imageIndices 삭제할 현재 썸네일 인덱스 목록.
			 * @param targetNodeId 대상 Image2D Source Tool node ID.
			 * @return 전체 삭제를 원자적으로 적용했으면 true이다.
			 */
			bool deleteLoadedImagesForSelectedJob(
				const std::vector<size_t>& imageIndices,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);
			PipelineToolNodeId getActiveImage2DInputNodeId() const;
			std::uint64_t getImage2DProviderGeneration() const;
			bool setActiveImage2DInputNodeId(PipelineToolNodeId nodeId);
			bool reconcileImage2DInputSourcesForSelectedJob();
			bool canShowImage2DThumbnails() const;
			size_t numberOfImage2DThumbnailItems() const;
			StudioImage2DThumbnailItem getImage2DThumbnailItem(size_t index) const;
			int getSelectedImage2DThumbnailIndex() const;
			PipelineImage2DDataObjectPtr getImage2DThumbnailData(size_t index) const;
			StudioImage2DProviderItem getImage2DProviderItemForSelectedJob(
				size_t index,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId) const;
			bool requestSavePackage();
			bool requestSavePackageAs(const String& folder);
			bool requestOpenPackage(const String& folder, StudioUnsavedChangeDecision decision);
			bool requestExportDeploySchema(const String& folder);
			/**
			 * @brief 실행 결과 보고서를 만들 수 있는 상태인지 확인한다.
			 * @details 입력 능력이 ExternalImage2D 이면 불러온 영상이 있어야 하고, 그 외에는 전체 Job
			 * 실행 결과가 캐시되어 있어야 한다.
			 * @return 만들 수 있으면 true 이다.
			 */
			bool canCreateBatchReport() const;
			/**
			 * @brief 보고서 생성이 진행 중인지 확인한다.
			 * @return 진행 중이면 true 이다.
			 */
			bool isBatchReportInProgress() const;
			/// 현재 Job 보고서 실행 구간을 취소할 수 있는지 반환한다.
			bool canCancelBatchReport() const;
			/// 취소 가능한 현재 Job 보고서 실행을 한 번 취소 요청한다.
			bool requestCancelBatchReport();
			/**
			 * @brief 실행 결과 보고서 생성을 시작한다.
			 * @details 입력 능력이 ExternalImage2D 이면 Job 을 복제해 영상마다 실행하며 영상별 보고서를
			 * 쓰고, 그 외에는 캐시된 전체 Job 실행 결과로 문서 하나를 쓴다. 실제 생성은 작업 스레드에서
			 * 진행하며 완료는 BatchReportCreated/BatchReportFailed intent 로 알린다.
			 * @param folder 보고서를 쓸 폴더.
			 * @param layoutTemplateFile 적용할 레이아웃 템플릿 파일. 선택 항목이다.
			 * @param format 보고서 출력 형식. 기본값은 Html 이다.
			 * @return 생성을 시작했으면 true 이다.
			 */
			bool requestCreateBatchReport(const String& folder,
				const String& layoutTemplateFile = String(),
				ReportOutputFormat format = ReportOutputFormat::Html);
			bool canCreateRecipeQaReport() const;
			bool isRecipeQaReportInProgress() const;
			bool canCancelRecipeQaReport() const;
			bool requestCreateRecipeQaReport(const String& folder,
				ReportOutputFormat format = ReportOutputFormat::Html);
			bool requestCancelRecipeQaReport();
			StudioRecipeQaReportCompletionSnapshot getRecipeQaReportCompletionSnapshot() const;
			/// 일반 Recipe 보고서를 시작할 수 있는지 반환한다.
			bool canCreateRecipeReport() const;
			/// 일반 Recipe 보고서 worker가 실행 중인지 반환한다.
			bool isRecipeReportInProgress() const;
			/// 일반 Recipe 보고서의 현재 Job 실행 구간을 취소할 수 있는지 반환한다.
			bool canCancelRecipeReport() const;
			/// 일반 Recipe 보고서 생성을 비동기로 시작한다.
			bool requestCreateRecipeReport(const String& folder,
				ReportOutputFormat format = ReportOutputFormat::Html);
			/// 취소 가능한 일반 Recipe 보고서 Job 실행에 취소를 요청한다.
			bool requestCancelRecipeReport();
			/// 가장 최근 일반 Recipe 보고서 완료 snapshot을 반환한다.
			StudioRecipeReportCompletionSnapshot getRecipeReportCompletionSnapshot() const;
			/// 최신 Job 또는 Recipe 보고서 작업 snapshot 을 반환한다.
			StudioReportOperationSnapshot getReportOperationSnapshot() const;
			/**
			 * @brief 전체 Job 실행이 끝났을 때 그 결과를 보고서용으로 캐시한다.
			 * @details 특정 Tool 대상 실행 결과를 넘기면 부분 결과가 "Job 전체 보고서" 로 나가므로,
			 * 호출자는 전체 실행임을 확인한 결과만 넘긴다. nullptr 을 넘기면 캐시를 지운다.
			 * @param runResult 캐시할 전체 Job 실행 결과.
			 */
			void setLastFullJobRunResult(PipelineRunResultPtr runResult);
			/**
			 * @brief 캐시된 전체 Job 실행 결과를 반환한다.
			 * @return 현재 선택 Job 의 전체 실행 결과. 없으면 nullptr 이다.
			 */
			PipelineRunResultPtr getLastFullJobRunResult() const;
			bool requestCreateDeployShortcut(
				const String& deploySchemaFolder,
				const String& shortcutPath);
			bool requestOpenDeploySchema(const String& folder, StudioUnsavedChangeDecision decision);
			bool requestSaveRuntimeParameters();
			bool requestResetRuntimeParameters();
			bool requestNewDocument(StudioUnsavedChangeDecision decision);

			pipelineui::CommandSubmitResult submitCommand(
				pipelineui::CommandPtr command,
				pipelineui::CommandSubmitOptions options = pipelineui::CommandSubmitOptions::None);
			bool canUndo() const;
			bool canRedo() const;
			bool undo();
			bool redo();
			void clearCommandHistory();

			StudioShellIntent getLastIntent() const;
			const String& getStatusText() const;
			void publishQaMonitorStatus(const String& text);
			StudioShellStatusSnapshot getStatusSnapshot() const;

			RgFastSignal<void()> ChangedEvent;

		protected:
			explicit StudioApplicationController(const StudioApplicationOptions& options);

		private:
			friend class StudioJobTemplateConfigurationHostState;
			friend class internals::StudioApplicationControllerAccess;
			bool replaceTemplateCatalogForConfiguration(
				std::shared_ptr<const StudioTemplateCatalog> expectedCatalog,
				std::shared_ptr<const StudioTemplateCatalog> replacementCatalog,
				const std::function<void()>& commitHost,
				String& diagnostic);
			class CommandHandlerExecutionScope;

			/// Controller 가 소유한 계산 디바이스를 현재 Document 에 적용한다.
			/// Document 를 교체하는 곳은 교체 직후 반드시 부른다.
			void applyComputationDevicesToDocument();

			void handleBatchReportProgress();
			void handleBatchReportCompletion();
			bool failBatchReportRequest(const String& statusText);
			void handleRecipeQaReportProgress();
			void handleRecipeQaReportCompletion();
			bool failRecipeQaReportRequest(const String& statusText);
			void handleRecipeReportProgress();
			void handleRecipeReportCompletion();
			bool failRecipeReportRequest(const String& statusText);
			bool isAnyRecipeReportInProgress() const;

			void beginCommandHandlerExecution();
			void endCommandHandlerExecution();
			void publishChanged();
			void completeCommandChange();
			void publishPendingCommandChanged();
			bool flushPendingEdits(StudioShellIntent failureIntent, const String& failureText);
			bool evaluateSelectedJobRunReadiness(String& diagnostic) const;
			void registerCommandHandlers();
			bool insertJobRecordForCommand(
				size_t index,
				const StudioJobRecordSnapshot& snapshot,
				StudioJobId selectedJobId,
				StudioShellIntent successIntent,
				const String& statusText,
				StudioShellIntent failureIntent,
				const String& failureText);
			bool removeJobRecordForCommand(
				StudioJobId jobId,
				StudioJobId preferredSelectionAfterRemove,
				StudioShellIntent successIntent,
				const String& statusText,
				StudioShellIntent failureIntent,
				const String& failureText);
			bool setJobNameForCommand(StudioJobId jobId, const String& name, const String& statusText);
			bool appendImageProviderForSelectedJob(
				PipelineImage2DProviderPtr provider,
				PipelineToolNodeId targetNodeId);

			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
