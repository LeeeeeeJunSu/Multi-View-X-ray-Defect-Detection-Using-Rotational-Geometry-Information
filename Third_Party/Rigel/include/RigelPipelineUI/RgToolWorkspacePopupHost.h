#pragma once
#include "RgToolWorkspace.h"
#include "RgToolPanelTabsControl.h"

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DWindow);
		rgPointerDeclaration(D2DGridPanel);
		rgPointerDeclaration(ToolDisplayPane);
		rgPointerDeclaration(ToolDisplayRenderer);
		rgPointerDeclaration(ToolEditorInstance);
		rgPointerDeclaration(ToolWorkspacePopupHost);
		struct PopupToolEditorSuppressionLease;

		/**
		 * @brief 기존 ToolWorkspace를 기본 tabbed popup layout으로 표시하는 window shell이다.
		 *
		 * ToolWorkspacePopupHost는 edit session을 소유하지 않는다. 외부에서 workspace를 받아
		 * D2DWindow를 생성하고, tabbed layout을 활성화하며, owner message routing과 popup window에
		 * 대해 생성한 native attachment만 소유한다. close 시 pending edit를 flush하고 자신이 만든
		 * native 연결만 detach한다. 선택 Tool을 clear하거나 workspace를 파괴하지 않는다.
		 *
		 * @code
		 * auto popup = ToolWorkspacePopupHost::New(workspace);
		 * popup->create(ownerHwnd, L"Tool Editor", rgSize2i(880, 640));
		 * popup->showForTool(tool);
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolWorkspacePopupHost : public Object
		{
		public:
			using Self = ToolWorkspacePopupHost;
			using Pointer = ToolWorkspacePopupHostPtr;

			/**
			 * @brief 외부 workspace에 연결된 popup host를 생성한다.
			 */
			static Pointer New(ToolWorkspacePtr workspace);
			rgClassNameMacro(ToolWorkspacePopupHost);

			/**
			 * @brief popup을 닫고 활성 native 연결이 남아 있으면 detach한다.
			 */
			~ToolWorkspacePopupHost();

			/**
			 * @brief 내부 D2DWindow가 아직 없으면 생성한다.
			 */
			bool create(HWND owner, const String& title, const RgSize2i& size);

			/**
			 * @brief 현재 edit를 flush하고 live tool을 선택한 뒤 popup을 표시한다.
			 */
			bool showForTool(PipelineToolPtr tool);

			/**
			 * @brief pending edit를 flush하고 popup window를 숨긴 뒤 이 host의 native 연결을 detach한다.
			 */
			void close();
			bool isCreated() const;
			HWND getHwnd() const;

		protected:
			explicit ToolWorkspacePopupHost(ToolWorkspacePtr workspace);

		private:
			bool attachOwnedNativeParents();
			void detachOwnedNativeParents();
			bool configureForTool(PipelineToolPtr tool);
			void clearPopupContent();
			void rollbackFailedShow() noexcept;
			void connectDisplayUpdates();
			void disconnectDisplayUpdates();
			bool refreshPopupToolPanels(PipelineToolPtr tool);
			bool refreshPopupDisplay(const ToolDisplaySnapshot& snapshot);
			void syncEditorExternalDisplay(const ToolDisplaySnapshot& snapshot, bool forceReconnect);
			String popupId() const;
			String popupHostId() const;
			bool handleWindowMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

		private:
			ToolWorkspacePtr m_workspace;
			D2DGridPanelPtr m_root;
			ToolPanelTabsControlPtr m_panelTabs;
			ToolDisplayPanePtr m_displayPane;
			D2DWindowPtr m_window;
			ToolWorkspaceNativeAttachmentPtr m_nativeAttachment;
			ToolEditorInstancePtr m_activeEditor;
			SigConnectionPtr m_displayUpdatedConnection;
			SigConnectionPtr m_jobRunStartedConnection;
			SigConnectionPtr m_jobRunFinishedConnection;
			SigConnectionPtr m_displayPaneSelectionConnection;
			ToolDisplayRendererPtr m_popupDisplayRenderer;
			String m_popupDisplayRendererKey;
			String m_activeToolId;
			std::shared_ptr<PopupToolEditorSuppressionLease> m_suppressionLease;
			HWND m_owner;
			bool m_popupActive = false;
		};
	}
}
