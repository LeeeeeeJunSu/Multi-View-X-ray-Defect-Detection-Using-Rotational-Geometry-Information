#pragma once
#include "RgJobEditorPanel.h"
#include "RgToolDisplayRenderer.h"
#include "RgToolUiService.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelUI/RgD2DRenderContext.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(JobReportPanel);
		rgPointerDeclaration(ToolWorkspace);
		rgPointerDeclaration(ToolWorkspaceNativeAttachment);
		rgPointerDeclaration(ToolWorkspaceViewParts);
		rgPointerDeclaration(ToolWorkspacePopupHost);
		struct ToolListFilter;
		class ToolWorkspaceAccess;

		enum class ToolWorkspaceProgressPopupMode
		{
			None,
			Modeless,
			Modal
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API ToolWorkspaceNativeAttachment : public Object
		{
		public:
			using Self = ToolWorkspaceNativeAttachment;
			using Pointer = ToolWorkspaceNativeAttachmentPtr;

			rgClassNameMacro(ToolWorkspaceNativeAttachment);

			~ToolWorkspaceNativeAttachment();

			bool isAttached() const;
			void detach();

		private:
			friend class ToolWorkspaceAccess;
			ToolWorkspaceNativeAttachment(
				std::function<void()> detachEditorPanels,
				std::function<void()> detachResultDisplay);

			struct State;
			std::unique_ptr<State> m_state;
		};

		/**
		 * @brief Owns a live JobEditor, selected ToolEditor session, display snapshot, and panel collection lifecycle.
		 *
		 * ToolWorkspace does not decide the application layout. Clients use ToolWorkspaceViewParts to place
		 * JobEditor, ToolDisplay, and the emitted ToolEditorPanelCollection in their own D2D composition.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolWorkspace
		{
		public:
			using Self = ToolWorkspace;
			using Pointer = ToolWorkspacePtr;
			using RunCommandPreflightCallback = JobEditorPanel::RunCommandPreflightCallback;
			using ToolDisplayCommandCallback = std::function<void(const String&)>;
			using ProgressPopupThemeProvider = std::function<D2DTheme()>;

			rgNewMacro(Self);
			rgClassNameMacro(ToolWorkspace);

			~ToolWorkspace();

			JobEditorPanelPtr getJobEditorPanel() const;

			/**
			 * @brief Job 결과 보고서 panel 을 반환한다.
			 * @details 처음 호출할 때 생성한다. ToolWorkspace 는 배치를 정하지 않으므로, 호스트가
			 * 이 panel 을 자기 구성에 놓는다. Job 실행이 끝나면 workspace 가 결과를 넣어 준다.
			 * @return 보고서 panel.
			 */
			JobReportPanelPtr getJobReportPanel() const;

			void setToolUiService(ToolUiServicePtr service);
			ToolUiServicePtr getToolUiService() const;
			void setStringResolver(D2DStringResolver resolver);
			const D2DStringResolver& getStringResolver() const;

			void setPipelineJob(PipelineJobPtr job);
			void setPipelineJob(PipelineJobPtr job, const JobEditorPolicy& policy);
			PipelineJobPtr getPipelineJob() const;

			void setJobEditorPolicy(const JobEditorPolicy& policy);
			void clearJobEditorPolicy();
			const JobEditorPolicy* getJobEditorPolicy() const;

			void setToolRegistry(PipelineToolRegistryPtr registry);
			PipelineToolRegistryPtr getToolRegistry() const;

			bool setSelectedTool(PipelineToolPtr tool);
			PipelineToolPtr getSelectedTool() const;
			void clearSelectedToolEditor();
			bool flushSelectedToolEdits();
			bool notifySelectedToolParameterChanged();

			PipelineRunResultPtr runJob();
			CommandSubmitResult submitCommand(CommandPtr command);
			CommandSubmitResult cancelJobRun();
			bool isJobRunInProgress() const;
			void setRunCommandPreflightCallback(RunCommandPreflightCallback callback);
			void setCommandBusyProvider(CommandBusyProvider provider);
			void setAutoRunImage2DProcessingGraphChangesEnabled(bool enabled);
			bool getAutoRunImage2DProcessingGraphChangesEnabled() const;
			void setToolDisplayRunCommandVisible(bool visible);
			bool getToolDisplayRunCommandVisible() const;
			/**
			 * @brief Image2D Provider renderer 내부의 thumbnail browser 표시 여부를 설정한다.
			 * @param visible 표시하면 true. Host가 별도 browser를 소유하면 false.
			 * @ingroup Pipeline
			 */
			void setImage2DProviderBrowserVisible(bool visible);
			void setImage2DProviderGeneration(std::uint64_t generation);
			void setToolDisplayCommandExtensions(
				std::vector<D2DToolBarItem> items,
				ToolDisplayCommandCallback invokedCallback);
			void clearToolDisplayCommandExtensions();
			void setProgressPopupMode(ToolWorkspaceProgressPopupMode mode);
			ToolWorkspaceProgressPopupMode getProgressPopupMode() const;
			void setProgressPopupThemeProvider(ProgressPopupThemeProvider provider);
			void clearProgressPopupThemeProvider();
			bool refreshSelectedToolResult();

			String getSelectedDisplayItemId() const;
			bool selectDisplayItem(const String& displayItemId);

			bool showJobEditorContextMenu(RgPoint2i screenPosition, RgPoint2i clientPosition);
			bool showToolList(const std::vector<String>& categoryRoots, const String& title);
			bool showToolList(const ToolListFilter& filter, const String& title);
			bool showToolList(
				const ToolListFilter& filter,
				const std::vector<String>& categoryRoots,
				const String& title);
			/**
			 * @brief 현재 열려 있는 Tool List popup을 닫습니다.
			 * @note popup이 없으면 no-op입니다. ToolWorkspace의 작업 영역과 main display 상태는
			 * 변경하지 않습니다.
			 * @ingroup Pipeline
			 */
			void closeToolList();

			RgFastSignal<void(const ToolDisplaySnapshot&)> DisplayUpdated;

		protected:
			ToolWorkspace();

		private:
			friend class ToolWorkspaceAccess;
			static void invalidateJobEditorLayout(JobEditorPanelPtr jobEditor);

			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
