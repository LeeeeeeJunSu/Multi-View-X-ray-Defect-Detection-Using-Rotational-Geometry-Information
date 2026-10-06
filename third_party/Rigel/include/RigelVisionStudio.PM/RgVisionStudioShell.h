#pragma once
#include "RigelVisionStudio/RgVisionStudioApplication.h"
#include "RigelVisionStudio/RgVisionStudioDomain.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipelineUI/RgCommand.h"
#include "RigelPipelineUI/RgJobLayoutPresets.h"
#include "RigelPipelineUI/RgToolUiService.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DThumbnailControl.h"
#include "RigelUI/RgD2DWindow.h"

#include <functional>
#include <cstdint>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		RIGELVISIONSTUDIO_PM_API String GetStudioModeDisplayName(StudioMode mode);
		RIGELVISIONSTUDIO_PM_API bool ApplyStudioModeTheme(pipelineui::D2DWindowPtr window, StudioMode mode);
		using StudioImageSelectionLoader = std::function<PipelineImage2DDataObjectPtr(const String&, String&)>;
		using StudioThumbnailImageLoader = std::function<bool(
			PipelineImage2DProviderDataObjectPtr,
			size_t,
			pipelineui::D2DThumbnailImage&)>;

		struct RIGELVISIONSTUDIO_PM_API StudioShellOptions : public StudioApplicationOptions
		{
			StudioApplicationControllerPtr Application;
			pipelineui::ToolUiServicePtr ToolUiService;
			std::function<bool()> LoadImagesDialogHandler;
			std::function<bool()> OpenPackageDialogHandler;
			StudioImageSelectionLoader ImageSelectionLoader;
			StudioThumbnailImageLoader ThumbnailImageLoader;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioTemplateOption
		{
			String JobKindId;
			String DisplayName;
			String Description;
			bool IsSelected = false;
			bool IsEnabled = true;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioJobComboItem
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
			String JobKindId;
			bool IsSelected = false;
		};

		rgPointerDeclaration(StudioShellPM);

		class RIGELVISIONSTUDIO_PM_API StudioShellPM : public Object
		{
		public:
			using Self = StudioShellPM;
			using Pointer = StudioShellPMPtr;

			rgClassNameMacro(StudioShellPM);

			static StudioShellPMPtr New(const StudioShellOptions& options);
			~StudioShellPM() override;

			StudioApplicationControllerPtr getApplicationController() const;
			StudioRecipeDocumentPtr getDocument() const;
			PipelineToolRegistryPtr getToolRegistry() const;
			pipelineui::ToolUiServicePtr getToolUiService() const;
			StudioImageSelectionLoader getImageSelectionLoader() const;
			StudioThumbnailImageLoader getThumbnailImageLoader() const;
			const StudioOptions& getStudioOptions() const;

			bool isEmptyStateVisible() const;
			bool hasSelectedJob() const;
			StudioJobId getSelectedJobId() const;
			int getSelectedJobIndex() const;

			size_t numberOfJobComboItems() const;
			StudioJobComboItem getJobComboItem(size_t index) const;

			bool canAddJob() const;
			bool canDeleteSelectedJob() const;
			bool canRenameSelectedJob() const;
			bool canDeleteLoadedImageForSelectedJob() const;
			bool canLoadImages() const;
			bool canExportDeploySchema() const;
			bool isDirty() const;
			bool hasPackageFolder() const;
			const String& getPackageFolder() const;
			bool hasDeploySchemaFolder() const;
			const String& getDeploySchemaFolder() const;
			bool flushPendingEdits();
			void setPendingEditFlushCallback(std::function<bool()> callback);
			StudioPendingEditFlushCallbackId addPendingEditFlushCallback(std::function<bool()> callback);
			bool removePendingEditFlushCallback(StudioPendingEditFlushCallbackId callbackId);

			void requestAddJobPopup();
			void cancelAddJobPopup();
			SigConnectionPtr connectTemplatePickerChanged(std::function<void()> callback);
			bool isTemplatePickerVisible() const;
			size_t numberOfTemplateOptions() const;
			StudioTemplateOption getTemplateOption(size_t index) const;
			bool selectTemplate(const String& jobKindId);
			bool activateTemplate(const String& jobKindId);
			bool confirmAddJob();

			bool selectJob(StudioJobId jobId);
			bool selectJobByIndex(size_t index);
			bool deleteSelectedJob();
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
			/** @brief 표준 영상 파일을 원자적으로 추가한다. @param fileNames 추가할 파일. @return 추가 또는 경로 중복 no-op이면 true. 실패하면 기존 상태를 유지한다. @note PM API는 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool addImagesForSelectedJob(const std::vector<String>& fileNames);
			/** @brief 지정 입력에 표준 영상 파일을 원자적으로 추가한다. @param fileNames 추가할 파일. @param targetNodeId 입력 Tool node ID. @return 추가 또는 경로 중복 no-op이면 true. 실패하면 기존 상태를 유지한다. @note PM API는 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool addImagesForSelectedJob(
				const std::vector<String>& fileNames,
				PipelineToolNodeId targetNodeId);
			/** @brief 기존 RAW 계약과 일치하는 파일을 원자적으로 추가한다. @param fileNames 추가할 RAW 파일. @param info pixel type, size, spacing. @return 추가 또는 경로 중복 no-op이면 true. 실패하면 기존 상태를 유지한다. @note PM API는 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool addRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info);
			/** @brief 지정 입력에 기존 RAW 계약과 일치하는 파일을 원자적으로 추가한다. @param fileNames 추가할 RAW 파일. @param info pixel type, size, spacing. @param targetNodeId 입력 Tool node ID. @return 추가 또는 경로 중복 no-op이면 true. 실패하면 기존 상태를 유지한다. @note PM API는 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool addRawImagesForSelectedJob(
				const std::vector<String>& fileNames,
				const StudioRawImage2DInfo& info,
				PipelineToolNodeId targetNodeId);
			/** @brief 선택 입력을 검증된 외부 Provider로 교체한다. @param provider shared ownership으로 보관할 non-empty File/Memory Provider. @return 성공하면 true. descriptor/storage/RAW 계약이 잘못되면 false이며 기존 상태를 유지한다. @note PM API는 materialize하거나 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool setImageProviderForSelectedJob(PipelineImage2DProviderPtr provider);
			/** @brief 선택 입력에 검증된 외부 Provider를 lazy append한다. @param provider shared ownership으로 보관할 non-empty File/Memory Provider. @return 원자적 추가에 성공하면 true. identity 중복 또는 descriptor/storage/RAW 계약 오류는 false이며 기존 상태를 유지한다. @note PM API는 materialize하거나 Job을 자동 실행하지 않는다. @ingroup Pipeline */
			bool addImageProviderForSelectedJob(PipelineImage2DProviderPtr provider);
			/** @brief 선택 Job의 RAW 3D 입력을 준비한다. @param fileName RAW 경로. @param info RAW metadata. @return 준비에 성공하면 true. */
			bool loadRawVolumeForSelectedJob(const String& fileName, const StudioRawImage3DInfo& info);
			/** @brief 선택 Job에 메모리 3D 입력을 주입한다. @param data 3D 데이터. @return 준비에 성공하면 true. */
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
			pipelineui::CommandSubmitResult submitCommand(
				pipelineui::CommandPtr command,
				pipelineui::CommandSubmitOptions options = pipelineui::CommandSubmitOptions::None);
			bool canUndo() const;
			bool canRedo() const;
			bool undo();
			bool redo();
			void clearCommandHistory();
			bool requestLoadImages();
			bool hasLoadImagesDialogHandler() const;
			bool requestLoadImagesFromHostDialog() const;
			/** @brief Shell의 Add Images 요청을 처리할 host callback을 지정한다. @param handler 추가 대화상자와 명령 제출을 수행할 callback. 빈 callback은 host handler만 해제하며 ToolUiService가 있으면 기본 파일 대화상자를 계속 사용할 수 있다. @ingroup Pipeline */
			void setAddImagesDialogHandler(std::function<bool()> handler);
			bool hasOpenPackageDialogHandler() const;
			bool requestOpenPackageFromHostDialog() const;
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

			StudioShellIntent getLastIntent() const;
			const String& getStatusText() const;
			StudioShellStatusSnapshot getStatusSnapshot() const;

			RgFastSignal<void()> StateChanged;

		protected:
			explicit StudioShellPM(const StudioShellOptions& options);

		private:
			friend class StudioShellView;
			bool hasAddImagesDialogHandler() const;
			bool requestAddImagesFromHostDialog() const;
			void syncFromApplication(bool notifyChanged);
			void handleApplicationChanged();

			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioShellView);

		class RIGELVISIONSTUDIO_PM_API StudioShellView : public Object
		{
		public:
			using Self = StudioShellView;
			using Pointer = StudioShellViewPtr;

			rgClassNameMacro(StudioShellView);

			static StudioShellViewPtr New(StudioShellPMPtr pm);
			~StudioShellView() override;

			StudioShellPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::layout::JobLayoutPresetInstancePtr getActiveLayoutPreset() const;
			size_t numberOfToolListButtons() const;
			String getToolListButtonLabel(size_t index) const;
			bool showToolList(size_t index);

			void refresh();
			bool addImageSource();
			bool requestLoadImagesFromDialog();
			bool attachToWindow(pipelineui::D2DWindowPtr window);
			void detachNativeChildren();
			bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

		protected:
			explicit StudioShellView(StudioShellPMPtr pm);

		private:
			enum class TemplatePickerAction
			{
				Select,
				Confirm,
				Cancel,
				Activate
			};

			pipelineui::ToolUiServicePtr resolveToolUiService();
			void rebuildTemplatePickerContent();
			void refreshTemplatePicker();
			void refreshStatusBar();
			void beginJobRename();
			void commitJobRename();
			void cancelJobRename();
			void syncJobRenameControls();
			bool showDeployParameterPopup();
			void releaseDeployParameterPopup();
			void configureDeployParameterCommandExtension();
			void clearDeployParameterCommandExtension();
			void syncTemplatePickerPopup();
			void releaseTemplatePickerPopup(bool restoreOwner);
			void handleTemplatePickerPopupClosing(bool ownerDestroy);
			void handleTemplatePickerPopupClosed();
			void enqueueTemplatePickerAction(TemplatePickerAction action, const String& jobKindId = String());
			bool processTemplatePickerActions();
			void selectActiveInputToolForLoadedJob();
			pipelineui::CommandSubmitResult submitActiveJobForInputImage(bool selectInputTool);
			bool runActiveJobForInputImage(bool selectInputTool);
			bool requestLoadImagesFromDialog(bool submitThroughCommand, bool runAfterLoad);
			bool requestAddImagesFromDialog();
			bool canRequestInitialImageLoadDialog() const;
			void requestInitialImageLoadDialogIfNeeded();
			void enqueueThumbnailRequests(
				pipelineui::D2DThumbnailControlPtr thumbnails,
				const pipelineui::D2DThumbnailRequestBatch& batch);
			bool processThumbnailResults();
			void enqueueImageSelection(size_t imageIndex);
			void startPendingImageSelection();
			void completeActiveImageSelection();
			bool processImageSelectionResults();
			void retryActiveImageSelectionRun();
			bool scheduleActiveImageSelectionRunRetry();
			void cancelActiveImageSelectionRunRetry();
			void invalidateImageSelectionGeneration(StudioJobId contextJobId);
			void handleActiveJobRunFinished();
			void requestActiveImageSourceSelection(PipelineToolNodeId nodeId);
			void applyActiveImageSourceSelection(PipelineToolNodeId nodeId);
			void refreshAddImageSourceLauncher();
			void refreshImageListButtons();
			void syncProgressPopupThemeProvider();

			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
