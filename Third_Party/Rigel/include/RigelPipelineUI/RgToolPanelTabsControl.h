#pragma once
#include "RgToolEditorPanelCollection.h"
#include "RigelUI/RgD2DPopupService.h"
#include "RigelUI/RgD2DTabControl.h"

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(ToolPanelTabsControl);

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API ToolPanelTabsControl : public D2DDecorator
		{
		public:
			using Self = ToolPanelTabsControl;
			using Pointer = ToolPanelTabsControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(ToolPanelTabsControl);

			void setEmptyPlaceholderEnabled(bool enabled);
			bool getEmptyPlaceholderEnabled() const;
			void setPanelCollection(const ToolEditorPanelCollection& collection);
			void clearPanelCollection();
			D2DTabControlPtr getTabControl() const;
			bool attachToParent(HWND hwnd, D2DPopupService* popupService = nullptr);
			void detachFromParent();
			bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

		protected:
			ToolPanelTabsControl();

		private:
			D2DTabControlPtr m_tabs;
			String m_selectedPanelId;
			ToolEditorPanelCollection m_panelCollection;
			bool m_emptyPlaceholderEnabled = false;
			HWND m_hwnd = nullptr;
			D2DPopupService* m_popupService = nullptr;
		};
	}
}
