#pragma once
#include "RigelVisionStudio/RgVisionStudioApplication.h"
#include "RigelVisionStudio/RgVisionStudioDomain.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipelineUI/RgCommand.h"
#include "RigelPipelineUI/RgJobLayoutPresets.h"
#include "RigelPipelineUI/RgToolUiService.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DThumbnailControl.h"
#include "RigelUI/RgD2DStringResolver.h"
#include "RigelUI/RgD2DWindow.h"

#include <functional>
#include <cstdint>
#include <memory>
#include <vector>

namespace rg
{
	class Win32Event;

	namespace rvs
	{
		struct StudioShellViewAccess;
		RIGELVISIONSTUDIO_PM_API String GetStudioModeDisplayName(StudioMode mode);
		RIGELVISIONSTUDIO_PM_API bool ApplyStudioModeTheme(pipelineui::D2DWindowPtr window, StudioMode mode);
		/** @brief 지정 테마를 Studio 창에 적용한다. @param window 대상 창. @param mode 현재 Studio 모드. @param themePresetId 설정에 저장된 테마 식별자. @return 적용에 성공하면 true. */
		RIGELVISIONSTUDIO_PM_API bool ApplyStudioModeTheme(
			pipelineui::D2DWindowPtr window,
			StudioMode mode,
			const String& themePresetId);
		using StudioImageSelectionLoader = std::function<PipelineImage2DDataObjectPtr(
			const String&,
			String&,
			const Win32Event&)>;
		using StudioThumbnailImageLoader = std::function<bool(
			PipelineImage2DProviderDataObjectPtr,
			size_t,
			pipelineui::D2DThumbnailImage&,
			const Win32Event&)>;

		struct RIGELVISIONSTUDIO_PM_API StudioShellOptions : public StudioApplicationOptions
		{
			StudioApplicationControllerPtr Application;
			pipelineui::ToolUiServicePtr ToolUiService;
			std::function<bool()> LoadImagesDialogHandler;
			std::function<bool()> OpenPackageDialogHandler;
			StudioImageSelectionLoader ImageSelectionLoader;
			StudioThumbnailImageLoader ThumbnailImageLoader;
			std::function<void(StudioRecipeQaReportCompletionId)> RecipeQaReportCompleted;
			std::function<void(StudioRecipeReportCompletionId)> RecipeReportCompleted;
			std::function<void()> BatchImageRunRequested;
			std::function<void()> BatchImageResultsRequested;
			String ActiveLocaleId = L"en-US";
			pipelineui::D2DStringResolver Strings;
			pipelineui::D2DStringResolver PipelineStrings;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioTemplateOption
		{
			String JobKindId;
			String DisplayName;
			String Description;
			/// 이 Template 이 런타임에 입력을 어떻게 받는지. 상세 패널의 입력 행이 쓴다.
			StudioInputSourceCapability InputCapability = StudioInputSourceCapability::None;
			/// resolve 가 끝난 Tool 팔레트 표시 이름. View 는 도메인을 직접 조회하지 않는다.
			std::vector<String> ToolPaletteNames;
			bool IsSelected = false;
			bool IsEnabled = true;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioJobComboItem
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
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
			pipelineui::ToolUiServicePtr getToolUiService() const;
			StudioImageSelectionLoader getImageSelectionLoader() const;
			StudioThumbnailImageLoader getThumbnailImageLoader() const;
			const String& getActiveLocaleId() const;
			const pipelineui::D2DStringResolver& getStringResolver() const;
			const pipelineui::D2DStringResolver& getPipelineStringResolver() const;
			String resolveString(const String& key, const String& englishFallback) const;

			bool isEmptyStateVisible() const;
			size_t numberOfJobComboItems() const;
			StudioJobComboItem getJobComboItem(size_t index) const;
			/** @brief 현재 Image2D 썸네일 선택 인덱스를 반환한다. 활성 입력 문맥이 바뀌면 활성 항목으로 초기화한다. */
			std::vector<size_t> getSelectedImage2DThumbnailIndices() const;
			/** @brief 현재 Image2D 썸네일 선택을 UI 상태로 저장한다. @return 저장 상태가 바뀌었으면 true이다. */
			bool setSelectedImage2DThumbnailIndices(const std::vector<size_t>& imageIndices);

			void requestAddJobPopup();
			void cancelAddJobPopup();
			SigConnectionPtr connectTemplatePickerChanged(std::function<void()> callback);
			bool isTemplatePickerVisible() const;
			size_t numberOfTemplateOptions() const;
			StudioTemplateOption getTemplateOption(size_t index) const;
			bool selectTemplate(const String& jobKindId);
			bool activateTemplate(const String& jobKindId);
			bool confirmAddJob();

			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId,
				bool notifyChanged = true);
			bool applyLoadedImageForSelectedJob(
				size_t imageIndex,
				PipelineImage2DDataObjectPtr imageData,
				bool notifyChanged) = delete;
			void reportImage2DLoadFailure(const String& message, bool notifyChanged = true);
			pipelineui::CommandSubmitResult submitCommand(
				pipelineui::CommandPtr command,
				pipelineui::CommandSubmitOptions options = pipelineui::CommandSubmitOptions::None);
			bool hasLoadImagesDialogHandler() const;
			bool requestLoadImagesFromHostDialog() const;
			/** @brief Shell의 Add Images 요청을 처리할 host callback을 지정한다. @param handler 추가 대화상자와 명령 제출을 수행할 callback. 빈 callback은 host handler만 해제하며 ToolUiService가 있으면 기본 파일 대화상자를 계속 사용할 수 있다. @ingroup Pipeline */
			void setAddImagesDialogHandler(std::function<bool()> handler);
			bool hasOpenPackageDialogHandler() const;
			bool requestOpenPackageFromHostDialog() const;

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
			/** @brief 초기 사용자 UI 배율로 Shell view를 만든다. @param pm Shell PM. @param uiScale 사용자 UI 배율. @return 새 Shell view. */
			static StudioShellViewPtr New(StudioShellPMPtr pm, float uiScale);
			~StudioShellView() override;

			StudioShellPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::layout::JobLayoutPresetInstancePtr getActiveLayoutPreset() const;
			size_t numberOfToolListButtons() const;
			String getToolListButtonLabel(size_t index) const;
			bool showToolList(size_t index);
			/** @brief 현재 Shell chrome의 사용자 UI 배율을 반환한다. @return 정규화된 UI 배율. */
			float getUiScale() const;
			/** @brief 동일 workspace를 유지하며 Shell chrome을 새 배율로 교체한다. @param uiScale 새 UI 배율. @return 교체에 성공하면 true. */
			bool setUiScale(float uiScale);

			void refresh();
			bool addImageSource();
			bool requestLoadImagesFromDialog();
			bool attachToWindow(pipelineui::D2DWindowPtr window);
			void detachNativeChildren();
			bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

		protected:
			explicit StudioShellView(StudioShellPMPtr pm);
			/** @brief 초기 UI 배율로 Shell view를 초기화한다. @param pm Shell PM. @param uiScale 사용자 UI 배율. */
			StudioShellView(StudioShellPMPtr pm, float uiScale);

		private:
			friend struct StudioShellViewAccess;
			enum class TemplatePickerAction
			{
				Select,
				Confirm,
				Cancel,
				Activate
			};
			/// 랜딩 전용 지연 실행. 팝업 액션 큐와 별개 경로다(모달·generation 개념이 없다).
			enum class LandingAction
			{
				None,
				Activate,
				CreateNew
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
			void requestLandingAction(LandingAction action, const String& jobKindId = String());
			bool processLandingAction();
			void refreshLandingChooser();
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
			void promoteCandidateJobRunScope();
			void cacheFullJobRunResultForReport(PipelineRunResultPtr result);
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
