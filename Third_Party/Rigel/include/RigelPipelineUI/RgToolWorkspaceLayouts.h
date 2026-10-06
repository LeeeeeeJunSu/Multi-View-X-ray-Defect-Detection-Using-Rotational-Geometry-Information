#pragma once
#include "RgToolWorkspace.h"
#include "RgToolEditorPanelCollection.h"
#include "RigelCore/RgSignal.hpp"

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(ToolWorkspaceViewParts);

		/**
		 * @brief ToolWorkspace가 소유한 핵심 UI part를 외부 composition에 넘기는 public facade다.
		 *
		 * ToolWorkspaceViewParts는 layout tree를 만들지 않는다. 클라이언트는 JobEditor,
		 * Tool editor panel collection, Tool display control을 원하는 D2D layout에 직접 배치한다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolWorkspaceViewParts : public Object
		{
		public:
			using Self = ToolWorkspaceViewParts;
			using Pointer = ToolWorkspaceViewPartsPtr;

			static Pointer New(ToolWorkspacePtr workspace);
			rgClassNameMacro(ToolWorkspaceViewParts);

			~ToolWorkspaceViewParts();

			ToolWorkspacePtr getWorkspace() const;
			bool activate() const;

			D2DControlPtr getJobEditorControl() const;
			D2DControlPtr getToolDisplayControl() const;
			ToolEditorPanelCollection claimToolPanelCollection() const;

			ToolWorkspaceNativeAttachmentPtr attachToNativeParent(
				HWND hwnd,
				D2DPopupService* popupService = nullptr) const;

			ToolWorkspaceNativeAttachmentPtr attachToNativeParents(
				HWND editorPanelsHwnd,
				HWND displayHwnd,
				D2DPopupService* editorPanelsPopupService = nullptr,
				D2DPopupService* displayPopupService = nullptr) const;

			bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) const;

			RgFastSignal<void(ToolEditorPanelCollection)> ToolPanelsChanged;

		protected:
			explicit ToolWorkspaceViewParts(ToolWorkspacePtr workspace);

		private:
			struct EventBridge;
			ToolWorkspacePtr m_workspace;
			std::shared_ptr<EventBridge> m_eventBridge;
			mutable bool m_active = false;
		};
	}
}
