#pragma once

#include "RigelUI/RgD2DCommand.h"
#include "RigelCore/RgString.h"

#include <vector>
#include <windows.h>

/**
 * @file RgD2DContextMenu.h
 * @brief Win32 context menu item 모델과 표시 helper를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief context menu item 정의이다.
		 */
		struct RIGELUI_API D2DContextMenuItem
		{
			/// menu item id이다.
			UINT_PTR Id = 0;
			/// menu item 표시 text이다.
			String Text;
			/// enabled 상태이면 true이다.
			bool Enabled = true;
			/// check mark slot을 표시할 수 있으면 true이다.
			bool Checkable = false;
			/// checked 상태이면 true이다.
			bool Checked = false;
			/// separator item이면 true이다.
			bool Separator = false;
		};

		/**
		 * @brief Win32 TrackPopupMenu 기반 context menu helper이다.
		 */
		class RIGELUI_API D2DContextMenu
		{
		public:
			/**
			 * @brief menu item을 모두 제거한다.
			 */
			void clear();

			/**
			 * @brief menu item을 추가한다.
			 * @param id menu item id.
			 * @param text 표시 text.
			 * @param enabled enabled 상태이면 true.
			 * @param checked checked 상태이면 true.
			 * @param checkable check mark slot을 표시할 수 있으면 true.
			 */
			void addItem(UINT_PTR id, const String& text, bool enabled = true, bool checked = false, bool checkable = false);

			/**
			 * @brief separator item을 추가한다.
			 */
			void addSeparator();

			/**
			 * @brief menu item 개수를 반환한다.
			 * @return item 개수.
			 */
			size_t numberOfItems() const;

			/**
			 * @brief 지정 index의 menu item을 반환한다.
			 * @param index item index.
			 * @return menu item 참조.
			 */
			const D2DContextMenuItem& getItem(size_t index) const;

			/**
			 * @brief context menu를 표시하고 선택 id를 반환한다.
			 * @param owner owner HWND.
			 * @param screenPosition menu를 표시할 화면 좌표.
			 * @return 선택된 item id. 선택이 없으면 0.
			 */
			UINT_PTR show(HWND owner, POINT screenPosition) const;

			/**
			 * @brief command list를 Win32 context menu로 표시한다.
			 * @param owner owner HWND.
			 * @param screenPosition menu를 표시할 화면 좌표.
			 * @param commands command list.
			 * @return 선택된 command id. 선택이 없으면 0.
			 */
			static UINT_PTR show(HWND owner, POINT screenPosition, const D2DCommandList& commands);

		private:
			std::vector<D2DContextMenuItem> m_items;
		};
	}
}
