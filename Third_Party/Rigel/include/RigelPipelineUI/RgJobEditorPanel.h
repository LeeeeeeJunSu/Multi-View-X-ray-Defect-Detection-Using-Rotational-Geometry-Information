#pragma once
#include "RgCommand.h"
#include "RigelPipeline/RgPipelineToolNodeId.h"
#include "RigelUI/RgD2DCommand.h"
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DToolBar.h"
#include "RigelUI/RgD2DStringResolver.h"
#include <functional>
#include <memory>

/**
 * @file RgJobEditorPanel.h
 * @brief PipelineJob 편집 panel과 호환 window wrapper를 정의한다.
 */

namespace rg
{
	class JobEditorPolicy;
	struct PipelineProgressSnapshot;
	rgPointerDeclaration(PipelineJob);
	rgPointerDeclaration(PipelineRunResult);
	rgPointerDeclaration(PipelineTerminal);
	rgPointerDeclaration(PipelineTool);
	rgPointerDeclaration(PipelineToolGroup);
	rgPointerDeclaration(PipelineToolRegistry);

	namespace pipelineui
	{
		rgPointerDeclaration(ToolListPanel);
		rgPointerDeclaration(JobEditorPanel);
		struct JobEditorPanelAccess;
		class ToolWorkspace;


		/**
		 * @brief PipelineJob 그래프를 편집하는 내장 가능한 D2D control이다.
		 *
		 * JobEditorPanel은 PipelineJob의 시각적 그래프/목록 편집면을 소유한다. Tool 선택, 추가, 삭제, 이동,
		 * 우회, 펼침/접힘, job 이름 편집, context menu 요청, ToolEditor 활성화 요청을 처리한다.
		 * ToolEditor를 어떤 방식으로 표시할지는 결정하지 않는다. 사용자는 ToolEditRequestedEvent를 직접
		 * 처리하거나, 표준 실시간 편집 ToolEditor session과 layout 흐름이 필요하면 ToolWorkspace를 사용한다.
		 *
		 * @code
		 * auto panel = JobEditorPanel::New();
		 * panel->setPipelineJob(job);
		 * panel->setToolRegistry(registry);
		 * panel->ToolEditRequestedEvent.connect([](PipelineToolPtr tool) {
		 *     return openCustomToolEditor(tool);
		 * });
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API JobEditorPanel : public D2DGridPanel, public std::enable_shared_from_this<JobEditorPanel>
		{
		public:
			using Self = JobEditorPanel;
			using Pointer = JobEditorPanelPtr;
			using ToolListRequestCallback = std::function<bool()>;
			using ToolEditRequestedCallback = std::function<bool(PipelineToolPtr)>;
			using ToolDeleteConfirmationRequestCallback = std::function<bool(PipelineToolPtr)>;
			using ContextMenuRequestCallback = std::function<bool(RgPoint2i)>;
			using CommandBusyProvider = std::function<bool()>;
			using RunCommandPreflightCallback = std::function<bool(std::shared_ptr<RunJobCommand>)>;
			using HeaderCommandCallback = std::function<void(const String&)>;

			rgNewMacro(Self);
			rgClassNameMacro(JobEditorPanel);

			/// Tool 선택이 변경될 때 선택 Tool을 전달하는 signal이다.
			RgFastSignal<void(PipelineToolPtr)> ToolSelectedEvent;
			/// Tool 편집/활성화가 요청될 때 Tool을 전달하는 signal이다.
			RgFastSignal<void(PipelineToolPtr)> ToolActivatedEvent;
			/// Tool이 Job에 추가되었을 때 추가된 Tool을 전달하는 signal이다.
			RgFastSignal<void(PipelineToolPtr)> ToolAddedEvent;
			RgFastSignal<void()> GraphTopologyChangedEvent;
			RgFastSignal<void(PipelineToolPtr)> ExecutionStateChangedEvent;
			/// Tool 이름 변경과 Undo/Redo 후 발생한다. 그래프 실행이나 파라미터 갱신을 요청하지 않는다.
			RgFastSignal<void(PipelineToolPtr)> ToolNameChangedEvent;
			/// Job 실행이 끝났을 때 run result를 전달하는 signal이다.
			RgFastSignal<void(PipelineRunResultPtr)> JobRunFinishedEvent;
			RgFastSignal<void()> JobRunStartedEvent;
			RgFastSignal<void(std::shared_ptr<RunJobCommand>)> JobRunCommandStartedEvent;
			RgFastSignal<void(const PipelineProgressSnapshot&)> JobRunProgressEvent;
			RgFastSignal<void(const PipelineProgressSnapshot&)> JobRunPreviewEvent;
			/// panel redraw가 필요할 때 발생하는 signal이다.
			RgFastSignal<void()> ViewInvalidatedEvent;
			/// Tool list 표시가 요청될 때 발생하는 signal이다.
			RgFastSignal<void()> ToolListRequestedEvent;
			/// 선택 Tool editor 표시가 요청될 때 request를 전달하는 signal이다.
			RgFastSignal<void(PipelineToolPtr)> ToolEditRequestedEvent;
			/// Tool 삭제 확인이 필요할 때 대상 Tool을 전달하는 signal이다.
			RgFastSignal<void(PipelineToolPtr)> ToolDeleteConfirmationRequestedEvent;
			/// context menu 표시가 요청될 때 화면 좌표를 전달하는 signal이다.
			RgFastSignal<void(RgPoint2i)> ContextMenuRequestedEvent;
			/// Job 실행이 요청될 때 발생하는 signal이다.
			/// Tool 추가 feedback 표시가 요청될 때 발생하는 signal이다.
			RgFastSignal<void()> AddFeedbackRequestedEvent;
			/// Job 이름 편집이 시작될 때 발생하는 signal이다.
			RgFastSignal<void()> JobNameEditStartedEvent;
			/// Job 이름 편집이 끝날 때 발생하는 signal이다.
			RgFastSignal<void()> JobNameEditFinishedEvent;

			/**
			 * @brief 편집할 PipelineJob을 설정한다.
			 * @param job 편집 대상 PipelineJob.
			 */
			void setPipelineJob(PipelineJobPtr job);

			/**
			 * @brief 편집할 PipelineJob과 UI 편집 정책을 함께 설정한다.
			 * @param job 편집 대상 PipelineJob.
			 * @param policy JobEditor/UI 계층에서 적용할 편집 정책.
			 */
			void setPipelineJob(PipelineJobPtr job, const JobEditorPolicy& policy);

			/**
			 * @brief 현재 PipelineJob을 반환한다.
			 * @return 설정된 PipelineJob.
			 */
			PipelineJobPtr getPipelineJob() const;
			/** @brief 마지막 편집 명령을 되돌린다. @return 실행 중이거나 되돌릴 수 없으면 false. */
			bool undo();
			/** @brief 되돌린 편집 명령을 다시 적용한다. @return 실행 중이거나 재실행할 수 없으면 false. */
			bool redo();

			/**
			 * @brief PipelineToolGroup 내부 graph를 편집 대상으로 설정한다.
			 * @param toolGroup 편집 대상 ToolGroup.
			 */
			void setPipelineToolGroup(PipelineToolGroupPtr toolGroup);

			/**
			 * @brief 현재 편집 중인 PipelineToolGroup을 반환한다.
			 * @return 설정된 ToolGroup. Job 편집 모드이면 nullptr.
			 */
			PipelineToolGroupPtr getPipelineToolGroup() const;

			/**
			 * @brief JobEditor/UI 계층에서 적용할 편집 정책을 설정한다.
			 * @param policy 적용할 정책.
			 */
			void setJobEditorPolicy(const JobEditorPolicy& policy);

			/**
			 * @brief JobEditor/UI 편집 정책을 제거해 unrestricted 동작으로 되돌린다.
			 */
			void clearJobEditorPolicy();

			/**
			 * @brief 현재 JobEditor/UI 편집 정책을 반환한다.
			 * @return 설정된 정책. 없으면 nullptr.
			 */
			const JobEditorPolicy* getJobEditorPolicy() const;

			/**
			 * @brief 현재 PipelineJob을 실행한다.
			 * @return 실행 결과. 실행할 Job이 없으면 nullptr일 수 있다.
			 */
			PipelineRunResultPtr runJob();
			/**
			 * @brief 지정 Tool을 target으로 upstream 의존 Tool과 함께 실행한다.
			 * @return 실행 결과. 실행할 Job 또는 target Tool이 없으면 nullptr일 수 있다.
			 */
			PipelineRunResultPtr runTool(PipelineToolPtr targetTool);
			/**
			 * @brief 현재 선택 Tool을 target으로 upstream 의존 Tool과 함께 실행한다.
			 * @return 실행 결과. 선택 Tool이 없으면 nullptr일 수 있다.
			 */
			PipelineRunResultPtr runSelectedTool();
			/**
			 * @brief Submit a command owned by this editor. Async commands complete through Command::OnComplete.
			 */
			CommandSubmitResult submitCommand(CommandPtr command);
			/**
			 * @brief 지정 Tool target 실행을 비동기로 시작한다.
			 * @return 시작에 성공하면 true.
			 */
			CommandSubmitResult cancelJobRun();
			/**
			 * @brief 현재 선택 Tool target 실행을 비동기로 시작한다.
			 * @return 시작에 성공하면 true.
			 */
			bool isJobRunInProgress() const;
			void setCommandBusyProvider(CommandBusyProvider provider);
			void setRunCommandPreflightCallback(RunCommandPreflightCallback callback);

			/**
			 * @brief Tool 추가에 사용할 registry를 설정한다.
			 * @param registry Tool factory registry.
			 */
			void setToolRegistry(PipelineToolRegistryPtr registry);

			/**
			 * @brief 현재 Tool registry를 반환한다.
			 * @return 설정된 PipelineToolRegistry.
			 */
			PipelineToolRegistryPtr getToolRegistry() const;
			void setStringResolver(D2DStringResolver resolver);
			const D2DStringResolver& getStringResolver() const;
			void setHeaderCommandExtensions(
				std::vector<D2DToolBarItem> items,
				HeaderCommandCallback invokedCallback);
			void clearHeaderCommandExtensions();

			/**
			 * @brief Tool list 표시를 요청한다.
			 */
			void showToolList();
			void setToolListLauncherVisible(bool visible);
			bool isToolListLauncherVisible() const;
			/**
			 * @brief Tool list launcher의 입력 가능 상태를 설정한다.
			 * @param enabled 입력 가능하면 true.
			 */
			void setToolListLauncherEnabled(bool enabled);
			/**
			 * @brief Tool list launcher가 입력 가능한지 반환한다.
			 * @return 입력 가능하면 true.
			 */
			bool isToolListLauncherEnabled() const;
			/**
			 * @brief Tool list launcher의 tooltip을 설정한다.
			 * @param tooltip 표시할 tooltip.
			 */
			void setToolListLauncherTooltip(const String& tooltip);
			void setJobNameVisible(bool visible);
			bool isJobNameVisible() const;

			/**
			 * @brief 내부 ToolListPanel을 반환한다.
			 * @return ToolListPanel. 아직 생성되지 않았으면 nullptr일 수 있다.
			 */
			ToolListPanelPtr getToolListPanel() const;

			/**
			 * @brief registry의 Tool type id로 Tool을 생성해 Job에 추가한다.
			 * @param toolTypeId 추가할 Tool type id.
			 * @return 추가에 성공하면 true.
			 */
			bool addToolFromRegistry(const String& toolTypeId);

			/**
			 * @brief registry의 Tool type id로 Tool을 생성해 지정 index에 삽입한다.
			 * @param toolTypeId 삽입할 Tool type id.
			 * @param index 삽입 위치.
			 * @return 삽입에 성공하면 true.
			 */
			bool insertToolFromRegistry(const String& toolTypeId, size_t index);

			/**
			 * @brief 이미 생성된 Tool을 Job 끝에 추가한다.
			 * @param tool 추가할 Tool.
			 * @return 추가에 성공하면 true.
			 */
			bool addTool(PipelineToolPtr tool);

			/**
			 * @brief 이미 생성된 Tool을 지정 index에 삽입한다.
			 * @param tool 삽입할 Tool.
			 * @param index 삽입 위치.
			 * @return 삽입에 성공하면 true.
			 */
			bool insertTool(PipelineToolPtr tool, size_t index);

			/**
			 * @brief 지정 index의 Tool을 선택한다.
			 * @param index 선택할 Tool index.
			 * @return 선택에 성공하면 true.
			 */
			bool selectTool(size_t index);

			/**
			 * @brief 현재 선택 Tool의 editor 활성화를 요청한다.
			 * @return 활성화 요청에 성공하면 true.
			 */
			bool activateSelectedTool();

			/**
			 * @brief 현재 선택 Tool을 삭제한다.
			 * @return 삭제에 성공하면 true.
			 */
			bool removeSelectedTool();

			/**
			 * @brief 현재 선택 Tool을 새 index로 이동한다.
			 * @param newIndex 이동할 대상 index.
			 * @return 이동에 성공하면 true.
			 */
			bool moveSelectedTool(size_t newIndex);

			/**
			 * @brief 현재 선택 Tool을 registry의 Tool type id로 교체한다.
			 * @param toolTypeId 새 Tool type id.
			 * @return 교체에 성공하면 true.
			 */
			bool replaceSelectedToolFromRegistry(const String& toolTypeId);

			/**
			 * @brief Job의 모든 Tool을 제거한다.
			 * @return 제거에 성공하면 true.
			 */
			bool clearTools();

			/**
			 * @brief Tool list 표시 요청 callback을 설정한다.
			 * @param callback Tool list 표시 요청을 처리할 callback.
			 */
			void setToolListRequestCallback(ToolListRequestCallback callback);

			/**
			 * @brief Tool list launcher 클릭 요청 callback을 설정한다.
			 * @param callback launcher 클릭 요청을 처리할 callback.
			 */
			void setToolListLauncherRequestCallback(ToolListRequestCallback callback);

			/**
			 * @brief Tool editor 표시 요청 callback을 설정한다.
			 * @param callback ToolEdit를 처리할 callback.
			 */
			void setToolEditRequestedCallback(ToolEditRequestedCallback callback);

			/**
			 * @brief Tool 삭제 확인 요청 callback을 설정한다.
			 * @param callback 삭제 대상 Tool을 받아 승인 여부를 반환하는 callback.
			 */
			void setToolDeleteConfirmationRequestCallback(ToolDeleteConfirmationRequestCallback callback);

			/**
			 * @brief context menu 요청 callback을 설정한다.
			 * @param callback 화면 좌표를 받아 menu 표시 여부를 반환하는 callback.
			 */
			void setContextMenuRequestCallback(ContextMenuRequestCallback callback);

			/**
			 * @brief 현재 선택 Tool의 editor 표시를 요청한다.
			 * @return editor 요청에 성공하면 true.
			 */
			bool editSelectedTool();

			/**
			 * @brief 삭제 확인 callback을 거쳐 현재 선택 Tool을 삭제한다.
			 * @return 삭제에 성공하면 true.
			 */
			bool deleteSelectedToolWithConfirmation();

			/**
			 * @brief 현재 선택/hover 상태에 맞는 설명 문자열을 반환한다.
			 * @return 설명 문자열.
			 */
			String getDescriptionText() const;

			/**
			 * @brief 실행 시간 표시 영역이 보이는지 반환한다.
			 * @return 표시 중이면 true.
			 */
			bool isTimingVisible() const;

			/**
			 * @brief Job 안의 Tool 수를 반환한다.
			 * @return Tool 개수.
			 */
			size_t numberOfTools() const;

			/**
			 * @brief 현재 선택 Tool index를 반환한다.
			 * @return 선택 Tool index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedToolIndex() const;

			/**
			 * @brief 현재 선택 Tool node id를 반환한다.
			 * @return 선택 Tool node id.
			 */
			PipelineToolNodeId getSelectedToolNodeId() const;

			/**
			 * @brief 현재 선택 Tool을 반환한다.
			 * @return 선택 Tool. 선택이 없으면 nullptr.
			 */
			PipelineToolPtr getSelectedTool() const;

			/**
			 * @brief Tool 추가 feedback 표시 중인지 반환한다.
			 * @return feedback이 활성 상태이면 true.
			 */
			bool isAddFeedbackActive() const;

			/**
			 * @brief Job 이름 편집 field가 focus 상태인지 반환한다.
			 * @return focus 상태이면 true.
			 */
			bool isJobNameFocused() const;

			/**
			 * @brief 지정 Tool row가 펼쳐진 상태인지 반환한다.
			 * @param index 확인할 Tool index.
			 * @return 펼쳐져 있으면 true.
			 */
			bool isToolExpanded(size_t index) const;

			/**
			 * @brief 지정 Tool row의 펼침 상태를 토글한다.
			 * @param index 변경할 Tool index.
			 * @return 상태 변경에 성공하면 true.
			 */
			bool toggleToolExpansion(size_t index);

			/**
			 * @brief 현재 hover 중인 terminal을 반환한다.
			 * @return hover terminal. 없으면 nullptr.
			 */
			PipelineTerminalPtr getHoveredTerminal() const;

			/**
			 * @brief client 좌표에 있는 terminal row의 terminal을 반환한다.
			 * @param clientPosition JobEditorPanel 기준 client 좌표.
			 * @return 해당 위치의 terminal. terminal row가 아니면 nullptr.
			 */
			PipelineTerminalPtr terminalAtClientPosition(RgPoint2i clientPosition);

			/**
			 * @brief terminal drag 시작 terminal을 반환한다.
			 * @return drag source terminal. drag 중이 아니면 nullptr.
			 */
			PipelineTerminalPtr getDragSourceTerminal() const;

			/**
			 * @brief Tool 추가 feedback 상태를 해제한다.
			 */
			void clearAddFeedback();

			/**
			 * @brief Job 이름 편집 caret 표시 상태를 토글한다.
			 */
			void toggleJobNameCaret();

			/**
			 * @brief 진행 중인 terminal drag 상태를 취소한다.
			 */
			void cancelDrag();

			/**
			 * @brief JobEditor 표시 상태를 다시 계산하고 redraw를 요청한다.
			 */
			void refresh();

			/**
			 * @brief context menu 표시를 요청한다.
			 * @param screenPosition menu를 띄울 화면 좌표.
			 * @return 요청 처리에 성공하면 true.
			 */
			bool requestContextMenu(RgPoint2i screenPosition);

			/**
			 * @brief 지정 client 좌표에 대한 context menu command 목록을 생성한다.
			 * @param clientPosition JobEditor client 좌표.
			 * @return context menu command 목록.
			 */
			D2DCommandList createContextMenuCommands(RgPoint2i clientPosition);

			/**
			 * @brief JobEditor body와 설명 pane을 현재 DirectWrite context로 측정한다.
			 * @param context 렌더링 및 text 측정 context.
			 * @param availableSize 사용할 수 있는 전체 크기.
			 * @return JobEditor의 desired size.
			 */
			D2D1_SIZE_F measure(
				const D2DRenderContext& context,
				D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief JobEditor 내용을 렌더링한다.
			 * @param context D2D 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief mouse down 입력을 처리한다.
			 * @param x client X 좌표.
			 * @param y client Y 좌표.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief mouse double click 입력을 처리한다.
			 * @param x client X 좌표.
			 * @param y client Y 좌표.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief mouse move 입력을 처리한다.
			 * @param x client X 좌표.
			 * @param y client Y 좌표.
			 * @return 표시 상태 또는 drag 상태가 변경되어 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up 입력을 처리한다.
			 * @param x client X 좌표.
			 * @param y client Y 좌표.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief mouse wheel 입력을 처리한다.
			 * @param wheelDelta wheel 이동량.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;

			/**
			 * @brief key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief panel 내부 상태와 active editor를 해제한다.
			 */
			~JobEditorPanel() override;

		protected:
			JobEditorPanel();

		private:
			friend struct JobEditorPanelAccess;
			friend class ToolWorkspace;

			struct State;
			static LRESULT CALLBACK jobRunMessageWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
			void handleAsyncJobRunProgress();
			void handleAsyncJobRunPreview();
			void handleAsyncJobRunCompletion();
			bool startRunCommandCore(std::shared_ptr<RunJobCommand> command);
			void invalidateLayout();

			std::unique_ptr<State> m_state;
		};

	}
}
