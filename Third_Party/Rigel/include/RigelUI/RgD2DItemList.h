#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DIconButton.h"

#include <functional>
#include <memory>
#include <vector>

/**
 * @file RgD2DItemList.h
 * @brief 행 기반 item list control과 row/action 모델을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DItemList);
		namespace detail
		{
			class D2DItemListViewAccess;
		}
		class D2DScrollState;

		/**
		 * @brief item list row 오른쪽 action button 정의이다.
		 */
		struct RIGELUI_API D2DItemListAction
		{
			/// action id이다.
			int Id = 0;
			/// action icon이다.
			D2DIconKind Icon = D2DIconKind::None;
			/// action tooltip text이다.
			String Tooltip;
			/// active 상태이면 true이다.
			bool Active = false;
			/// enabled 상태이면 true이다.
			bool Enabled = true;
			/// action slot은 유지하되 버튼을 표시하면 true이다.
			bool Visible = true;
		};

		/**
		 * @brief item list row 표시 데이터이다.
		 */
		struct RIGELUI_API D2DItemListRow
		{
			/// client가 지정한 사용자 index이다.
			size_t UserIndex = 0;
			/// row 주 text이다.
			String Text;
			/// row 보조 metadata text이다.
			String Metadata;
			/// row leading icon이다.
			D2DIconKind LeadingIcon = D2DIconKind::Minus;
			/// 선택 가능한 row이면 true이다.
			bool Selectable = true;
			/// row 내용을 활성 상태로 그리면 true이다.
			///
			/// false 면 주 text와 leading icon을 흐리게 그린다. **선택·drag·row action은 그대로
			/// 살아 있다** — 흐린 표시는 "이 항목은 지금 정상 동작하지 않는다"는 안내이지 조작
			/// 금지가 아니다.
			bool Enabled = true;
			/// drag reorder 가능한 row이면 true이다.
			bool Draggable = true;
			/// 들여쓰기 level이다.
			int IndentLevel = 0;
			/// expander 영역을 표시하면 true이다.
			bool HasExpander = false;
			/// expanded 상태이면 true이다.
			bool Expanded = false;
			/// row action 목록이다.
			std::vector<D2DItemListAction> Actions;
		};

		/**
		 * @brief 단일 column outline/list UI를 표시하는 scrollable item list control이다.
		 *
		 * 선택, 활성화, row action, expander, drag reorder, vertical scroll, custom row drawing을
		 * 지원한다.
		 */
		class RIGELUI_API D2DItemList : public D2DControl
		{
		public:
			using Self = D2DItemList;
			using Pointer = D2DItemListPtr;
			using RowContentDrawCallback = std::function<bool(const D2DRenderContext&, const D2DItemListRow&, size_t, D2D1_RECT_F)>;

			rgNewMacro(Self);
			rgClassNameMacro(D2DItemList);

			/**
			 * @brief scroll state 리소스를 해제한다.
			 */
			~D2DItemList() override;

			/**
			 * @brief row 목록을 비운다.
			 */
			void clearRows();

			/**
			 * @brief row를 추가한다.
			 * @param row 추가할 row.
			 */
			void addRow(const D2DItemListRow& row);

			/**
			 * @brief row 목록을 설정한다.
			 * @param rows 새 row 목록.
			 */
			void setRows(const std::vector<D2DItemListRow>& rows);

			/**
			 * @brief row 개수를 반환한다.
			 * @return row 개수.
			 */
			size_t numberOfRows() const;

			/**
			 * @brief 지정 index의 row를 반환한다.
			 * @param index row index.
			 * @return row 참조.
			 */
			const D2DItemListRow& getRow(size_t index) const;

			/**
			 * @brief row index로 row를 선택한다.
			 * @param rowIndex 선택할 row index.
			 * @param notify selection signal을 발생시키면 true.
			 * @param ensureVisible 선택 row를 보이게 scroll하면 true.
			 * @return 선택에 성공하면 true.
			 */
			bool selectRow(size_t rowIndex, bool notify = true, bool ensureVisible = true);

			/**
			 * @brief user index로 row를 선택한다.
			 * @param userIndex 선택할 user index.
			 * @param notify selection signal을 발생시키면 true.
			 * @param ensureVisible 선택 row를 보이게 scroll하면 true.
			 * @return 선택에 성공하면 true.
			 */
			bool selectUserIndex(size_t userIndex, bool notify = true, bool ensureVisible = true);

			/**
			 * @brief 선택을 해제한다.
			 * @param notify selection signal을 발생시키면 true.
			 */
			void clearSelection(bool notify = true);

			/**
			 * @brief 선택 row index를 반환한다.
			 * @return 선택 row index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedRowIndex() const;

			/**
			 * @brief 선택 row의 user index를 반환한다.
			 * @return 선택 user index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedUserIndex() const;

			/**
			 * @brief Y 좌표의 row index를 찾는다.
			 * @param y control 좌표계 Y.
			 * @param rowIndex 찾은 row index를 받을 출력 값.
			 * @return row를 찾았으면 true.
			 */
			bool hitTestRowIndex(float y, size_t& rowIndex) const;

			/**
			 * @brief Y 좌표의 row user index를 찾는다.
			 * @param y control 좌표계 Y.
			 * @param userIndex 찾은 user index를 받을 출력 값.
			 * @return row를 찾았으면 true.
			 */
			bool hitTestRowUserIndex(float y, size_t& userIndex) const;

			/**
			 * @brief 지정 row가 viewport 안에 보이도록 scroll한다.
			 * @param rowIndex 표시할 row index.
			 * @return scroll 상태가 변경되었으면 true.
			 */
			bool ensureRowVisible(size_t rowIndex);

			/**
			 * @brief vertical scroll offset을 반환한다.
			 * @return scroll Y.
			 */
			float getScrollY() const;

			/**
			 * @brief mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isCapturingMouse() const;

			/**
			 * @brief mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief row/action tooltip text를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return tooltip text.
			 */
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief row 높이를 설정한다.
			 * @param rowHeight row height.
			 */
			void setRowHeight(float rowHeight);

			/**
			 * @brief row 높이를 반환한다.
			 * @return row height.
			 */
			float getRowHeight() const;

			/**
			 * @brief drag reorder 허용 여부를 설정한다.
			 * @param allow drag reorder를 허용하면 true.
			 */
			void setAllowDragReorder(bool allow);

			/**
			 * @brief drag reorder 허용 여부를 반환한다.
			 * @return 허용하면 true.
			 */
			bool getAllowDragReorder() const;

			/**
			 * @brief border 그리기 여부를 설정한다.
			 * @param draw border를 그리면 true.
			 */
			void setDrawBorder(bool draw);

			/**
			 * @brief border 그리기 여부를 반환한다.
			 * @return border를 그리면 true.
			 */
			bool getDrawBorder() const;

			/**
			 * @brief custom row content draw callback을 설정한다.
			 * @param callback row content draw callback.
			 */
			void setRowContentDrawCallback(RowContentDrawCallback callback);

			/**
			 * @brief custom row content draw callback을 반환한다.
			 * @return callback.
			 */
			RowContentDrawCallback getRowContentDrawCallback() const;

			/**
			 * @brief 지정 row bounds를 반환한다.
			 * @param rowIndex row index.
			 * @param bounds bounds를 받을 출력 값.
			 * @return bounds가 있으면 true.
			 */
			bool getRowBounds(size_t rowIndex, RgBox2f& bounds) const;

			/**
			 * @brief 지정 action button bounds를 반환한다.
			 * @param rowIndex row index.
			 * @param actionIndex action index.
			 * @param bounds bounds를 받을 출력 값.
			 * @return bounds가 있으면 true.
			 */
			bool getActionBounds(size_t rowIndex, size_t actionIndex, RgBox2f& bounds) const;

			/**
			 * @brief 현재 viewport에 보이는 row 범위를 반환한다.
			 * @param firstRow 첫 visible row index를 받을 출력 값.
			 * @param lastRow 마지막 visible row index를 받을 출력 값.
			 * @return visible row가 있으면 true.
			 */
			bool getVisibleRowRange(size_t& firstRow, size_t& lastRow) const;

			/**
			 * @brief row 목록 기준 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief row/action 위치의 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief row/action/scrollbar mouse down을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief row double click activation을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief hover, drag reorder, scrollbar drag를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief action click, row pointer release, drag reorder 종료를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief wheel로 vertical scroll을 조정한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;

			/**
			 * @brief pointer/capture/drag 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief keyboard selection/activation을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief item list를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/// 선택 row 변경 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> SelectionChangedEvent;
			/// row activation 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> RowActivatedEvent;
			/// action click 시 row index와 action id를 전달하는 signal이다.
			RgFastSignal<void(size_t, int)> ActionClickedEvent;
			/// drag reorder 완료 시 source/target row index를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t)> RowReorderedEvent;
			/// expander click 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> ExpanderClickedEvent;
			/// row pointer press 시 row index와 좌표를 전달하는 signal이다.
			RgFastSignal<void(size_t, float, float)> RowPointerPressedEvent;
			/// row pointer move 시 row index와 좌표를 전달하는 signal이다.
			RgFastSignal<void(size_t, float, float)> RowPointerMovedEvent;
			/// row pointer release 시 row index와 좌표를 전달하는 signal이다.
			RgFastSignal<void(size_t, float, float)> RowPointerReleasedEvent;

		protected:
			D2DItemList();

		private:
			friend class detail::D2DItemListViewAccess;
			struct HitAction
			{
				size_t RowIndex;
				int ActionId;
				HitAction();
			};

			size_t invalidIndex() const;
			void updateScrollState() const;
			bool hitTestRow(float y, size_t& rowIndex) const;
			bool hitTestAction(float x, float y, HitAction& action) const;
			bool hitTestExpander(float x, float y, size_t& rowIndex) const;
			D2D1_RECT_F rowRectD2D(size_t rowIndex) const;
			D2D1_RECT_F expanderRect(size_t rowIndex) const;
			D2D1_RECT_F actionRectD2D(size_t rowIndex, size_t actionIndex) const;
			D2D1_RECT_F scrollTrackRect() const;
			D2D1_RECT_F dragPreviewRect(float pointerX, float pointerY) const;
			D2D1_RECT_F dragPreviewIconRect(const D2D1_RECT_F& previewRect) const;
			D2D1_RECT_F dragPreviewTextRect(const D2D1_RECT_F& previewRect) const;
			bool hitTestScrollTrack(float x, float y) const;
			bool hitTestScrollThumb(float x, float y) const;
			size_t dropTargetRow(float y) const;
			size_t firstVisibleRow() const;
			size_t lastVisibleRow() const;
			void updateResolvedMetrics(float uiScale) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			mutable D2DScrollState* m_scrollState;
			mutable float m_rowHeight;
			mutable float m_iconSize;
			mutable float m_actionSize;
			mutable float m_scrollBarWidth;
			mutable float m_rowFillInset;
			mutable float m_rowFillVerticalInset;
			mutable float m_minTextWidth;
			mutable float m_dragMarkerInset;
			mutable float m_dragMarkerStroke;
			mutable float m_previewMinWidth;
			mutable float m_previewMaxWidth;
			mutable float m_previewOuterMargin;
			mutable float m_previewPointerOffsetX;
			mutable float m_previewPointerOffsetY;
			mutable float m_previewClampInset;
			mutable float m_previewIconLeft;
			mutable float m_previewTextLeft;
			mutable float m_previewTextRight;
			mutable float m_actionHitPadding;
			mutable float m_uiScale;
			bool m_rowHeightOverridden;
			bool m_drawBorder;
			RowContentDrawCallback m_rowContentDrawCallback;
		};
	}
}
