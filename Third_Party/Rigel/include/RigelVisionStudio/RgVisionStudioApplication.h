#pragma once
#include "RgVisionStudioDomain.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineImageProviderDataObject.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"
#include "RigelPipelineUI/RgCommand.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioMode
		{
			Authoring,
			RuntimeTuning
		};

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
			ImagesAddNoChange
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
			bool canRunSelectedJob();
			bool isDirty() const;
			bool hasPackageFolder() const;
			const String& getPackageFolder() const;
			bool hasDeploySchemaFolder() const;
			const String& getDeploySchemaFolder() const;
			bool flushPendingEdits();

			void setPendingEditFlushCallback(std::function<bool()> callback);
			StudioPendingEditFlushCallbackId addPendingEditFlushCallback(std::function<bool()> callback);
			bool removePendingEditFlushCallback(StudioPendingEditFlushCallbackId callbackId);
			void setCommandBusyProvider(pipelineui::CommandBusyProvider provider);

			bool addJobFromTemplate(const String& jobKindId);
			bool selectJob(StudioJobId jobId);
			bool selectJobByIndex(size_t index);
			bool deleteSelectedJob();
			bool requestLoadImages();
			bool loadImagesForSelectedJob(const std::vector<String>& fileNames);
			bool loadImagesForSelectedJob(
				const std::vector<String>& fileNames,
				PipelineToolNodeId targetNodeId,
				const std::vector<String>& targetToolScopePath = {});
			bool loadRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info);
			bool loadRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId);
			/**
			 * @brief 선택 Image2D 입력 목록에 표준 영상 파일을 추가한다.
			 * @param fileNames 추가할 파일. Windows 절대경로를 대소문자 구분 없이 비교한다.
			 * @return 추가 또는 전부 중복인 no-op이면 true. 실패 시 기존 입력과 실행 결과를 유지한다.
			 * @note Controller는 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool addImagesForSelectedJob(const std::vector<String>& fileNames);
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
				PipelineToolNodeId targetNodeId);
			/**
			 * @brief 선택 Image2D 입력 목록에 RAW 파일을 추가한다.
			 * @param fileNames 추가할 RAW 파일.
			 * @param info 기존 RAW 항목과 일치해야 하는 pixel type, size, spacing.
			 * @return 추가 또는 전부 중복인 no-op이면 true. 실패 시 기존 입력과 실행 결과를 유지한다.
			 * @note Controller는 Job을 자동 실행하지 않는다.
			 * @ingroup Pipeline
			 */
			bool addRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info);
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
				PipelineToolNodeId targetNodeId);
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
			bool selectLoadedImageForSelectedJob(size_t imageIndex, bool notifyChanged = true);
			bool selectLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId,
				bool notifyChanged = true);
			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				bool notifyChanged = true);
			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				PipelineToolNodeId targetNodeId,
				bool notifyChanged = true);
			void reportImage2DLoadFailure(const String& message, bool notifyChanged = true);
			bool deleteLoadedImageForSelectedJob(size_t imageIndex);
			bool deleteLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineToolNodeId targetNodeId);
			PipelineToolNodeId getActiveImage2DInputNodeId() const;
			bool setActiveImage2DInputNodeId(PipelineToolNodeId nodeId);
			bool reconcileImage2DInputSourcesForSelectedJob();
			bool canShowImage2DThumbnails() const;
			size_t numberOfImage2DThumbnailItems() const;
			StudioImage2DThumbnailItem getImage2DThumbnailItem(size_t index) const;
			int getSelectedImage2DThumbnailIndex() const;
			PipelineImage2DDataObjectPtr getImage2DThumbnailData(size_t index) const;
			StudioImage2DProviderItem getImage2DProviderItemForSelectedJob(size_t index) const;
			StudioImage2DProviderItem getImage2DProviderItemForSelectedJob(
				size_t index,
				PipelineToolNodeId targetNodeId) const;
			bool requestSavePackage();
			bool requestSavePackageAs(const String& folder);
			bool requestOpenPackage(const String& folder, StudioUnsavedChangeDecision decision);
			bool requestExportDeploySchema(const String& folder);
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
			StudioShellStatusSnapshot getStatusSnapshot() const;

			RgFastSignal<void()> ChangedEvent;

		protected:
			explicit StudioApplicationController(const StudioApplicationOptions& options);

		private:
			friend class StudioJobTemplateConfigurationHostState;
			bool replaceTemplateCatalogForConfiguration(
				std::shared_ptr<const StudioTemplateCatalog> expectedCatalog,
				std::shared_ptr<const StudioTemplateCatalog> replacementCatalog,
				const std::function<void()>& commitHost,
				String& diagnostic);
			class CommandHandlerExecutionScope;

			void beginCommandHandlerExecution();
			void endCommandHandlerExecution();
			void publishChanged();
			void completeCommandChange();
			void publishPendingCommandChanged();
			bool flushPendingEdits(StudioShellIntent failureIntent, const String& failureText);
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
