#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DIconButton.h"

#include <limits>
#include <memory>
#include <vector>

/**
 * @file RgD2DListControl.h
 * @brief column/cell 기반 scrollable list control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DListControl);

		/**
		 * @brief list column text 정렬 방식이다.
		 */
		enum class D2DListColumnAlignment
		{
			/// 왼쪽 정렬.
			Left,
			/// 가운데 정렬.
			Center,
			/// 오른쪽 정렬.
			Right
		};

		/**
		 * @brief list column 정의이다.
		 */
		struct RIGELUI_API D2DListColumn
		{
			/// column key이다.
			String Key;
			/// column header title이다.
			String Title;
			/// column width이다.
			float Width = 120.0f;
			/// column 최소 width이다.
			float MinWidth = 24.0f;
			/// column text 정렬 방식이다.
			D2DListColumnAlignment Alignment = D2DListColumnAlignment::Left;
		};

		/**
		 * @brief list cell 표시 데이터이다.
		 */
		struct RIGELUI_API D2DListCell
		{
			/// cell text이다.
			String Text;
			/// cell leading icon이다.
			D2DIconKind IconKind = D2DIconKind::None;
			/// muted text이면 true이다.
			bool Muted = false;
			/// cell 안에 배치할 custom content control이다.
			D2DControlPtr Content;
		};

		/**
		 * @brief list row 표시 데이터이다.
		 */
		struct RIGELUI_API D2DListItem
		{
			/// client가 지정한 사용자 index이다.
			size_t UserIndex = 0;
			/// row cell 목록이다.
			std::vector<D2DListCell> Cells;
			/// 선택 가능한 row이면 true이다.
			bool Selectable = true;
			/// enabled row이면 true이다.
			bool Enabled = true;
		};

		/**
		 * @brief column header, cell content, selection, scroll, column resize를 지원하는 list control이다.
		 */
		class RIGELUI_API D2DListControl : public D2DControl
		{
		public:
			using Self = D2DListControl;
			using Pointer = D2DListControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DListControl);

			/**
			 * @brief cell content 연결과 scroll state를 해제한다.
			 */
			~D2DListControl();

			/**
			 * @brief column 목록을 비운다.
			 */
			void clearColumns();

			/**
			 * @brief column을 추가한다.
			 * @param column 추가할 column.
			 */
			void addColumn(const D2DListColumn& column);

			/**
			 * @brief column 개수를 반환한다.
			 * @return column 개수.
			 */
			size_t numberOfColumns() const;

			/**
			 * @brief 지정 index의 column을 반환한다.
			 * @param index column index.
			 * @return column 참조.
			 */
			const D2DListColumn& getColumn(size_t index) const;

			/**
			 * @brief column width를 설정한다.
			 * @param index column index.
			 * @param width 새 width.
			 * @return 설정에 성공하면 true.
			 */
			bool setColumnWidth(size_t index, float width);

			/**
			 * @brief row 목록을 비운다.
			 */
			void clearItems();

			/**
			 * @brief row를 추가한다.
			 * @param item 추가할 row item.
			 */
			void addItem(const D2DListItem& item);

			/**
			 * @brief row 목록을 설정한다.
			 * @param items 새 row item 목록.
			 */
			void setItems(const std::vector<D2DListItem>& items);

			/**
			 * @brief row 개수를 반환한다.
			 * @return row 개수.
			 */
			size_t numberOfItems() const;

			/**
			 * @brief 지정 index의 row item을 반환한다.
			 * @param index row index.
			 * @return row item 참조.
			 */
			const D2DListItem& getItem(size_t index) const;

			/**
			 * @brief 지정 cell에 custom content control을 설정한다.
			 * @param itemIndex row index.
			 * @param columnIndex column index.
			 * @param content 배치할 content control.
			 * @return 설정에 성공하면 true.
			 */
			bool setCellContent(size_t itemIndex, size_t columnIndex, D2DControlPtr content);

			/**
			 * @brief row를 선택한다.
			 * @param itemIndex 선택할 row index.
			 * @param notify selection signal을 발생시키면 true.
			 * @param ensureVisible 선택 row를 보이게 scroll하면 true.
			 * @return 선택에 성공하면 true.
			 */
			bool selectItem(size_t itemIndex, bool notify = true, bool ensureVisible = true);

			/**
			 * @brief 선택을 해제한다.
			 * @param notify selection signal을 발생시키면 true.
			 */
			void clearSelection(bool notify = true);

			/**
			 * @brief 선택 row index를 반환한다.
			 * @return 선택 row index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedItemIndex() const;

			/**
			 * @brief 선택 row의 user index를 반환한다.
			 * @return user index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedUserIndex() const;

			/**
			 * @brief row가 viewport에 보이도록 scroll한다.
			 * @param itemIndex 표시할 row index.
			 * @return scroll 상태가 변경되었으면 true.
			 */
			bool ensureItemVisible(size_t itemIndex);

			/**
			 * @brief scroll offset을 설정한다.
			 * @param x 가로 scroll offset.
			 * @param y 세로 scroll offset.
			 */
			void setScrollOffset(float x, float y);

			/**
			 * @brief 가로 scroll offset을 반환한다.
			 * @return scroll X.
			 */
			float getScrollX() const;

			/**
			 * @brief 세로 scroll offset을 반환한다.
			 * @return scroll Y.
			 */
			float getScrollY() const;

			/**
			 * @brief header 표시 여부를 설정한다.
			 * @param visible header를 표시하면 true.
			 */
			void setHeaderVisible(bool visible);

			/**
			 * @brief header 표시 여부를 반환한다.
			 * @return 표시 중이면 true.
			 */
			bool isHeaderVisible() const;

			/**
			 * @brief header 높이를 설정한다.
			 * @param height header height.
			 */
			void setHeaderHeight(float height);

			/**
			 * @brief header 높이를 반환한다.
			 * @return header height.
			 */
			float getHeaderHeight() const;

			/**
			 * @brief row 높이를 설정한다.
			 * @param height row height.
			 */
			void setRowHeight(float height);

			/**
			 * @brief row 높이를 반환한다.
			 * @return row height.
			 */
			float getRowHeight() const;

			/**
			 * @brief horizontal scroll에서 고정할 column 개수를 설정한다.
			 * @param count 고정 column 수.
			 */
			void setFrozenColumnCount(size_t count);

			/**
			 * @brief 고정 column 개수를 반환한다.
			 * @return 고정 column 수.
			 */
			size_t getFrozenColumnCount() const;

			/**
			 * @brief 지정 좌표의 cell을 찾는다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param itemIndex 찾은 row index를 받을 출력 값.
			 * @param columnIndex 찾은 column index를 받을 출력 값.
			 * @return cell을 찾았으면 true.
			 */
			bool hitTestCell(float x, float y, size_t& itemIndex, size_t& columnIndex) const;

			/**
			 * @brief 지정 좌표가 column resize handle인지 검사한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param columnIndex 찾은 column index를 받을 출력 값.
			 * @return resize handle이면 true.
			 */
			bool hitTestColumnResize(float x, float y, size_t& columnIndex) const;

			/**
			 * @brief column resize drag 중인지 반환한다.
			 * @return resize 중이면 true.
			 */
			bool isResizingColumn() const;

			/**
			 * @brief scrollbar drag 중인지 반환한다.
			 * @return drag 중이면 true.
			 */
			bool isDraggingScrollBar() const;

			/**
			 * @brief list desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief custom cell content bounds를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief visible custom content child 개수를 반환한다.
			 * @return visual child 개수.
			 */
			size_t getVisualChildCount() const override;

			/**
			 * @brief visible custom content child를 반환한다.
			 * @param index visual child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getVisualChild(size_t index) const override;

			/**
			 * @brief column resize/child 위치의 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief cell selection, child input, resize/scroll drag 시작을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief row activation 또는 child double click을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief hover, resize drag, scrollbar drag, child move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief resize/scroll drag 종료 또는 child mouse up을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief wheel로 scroll을 조정한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;

			/**
			 * @brief resize/scroll/content capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief resize/scroll/content pointer 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief keyboard selection 또는 focused content key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 문자 입력을 focused content에 전달한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief list header, rows, scrollbars, custom content를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/// 선택 변경 시 row index와 user index를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t)> SelectionChangedEvent;
			/// row activation 시 row index와 user index를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t)> ItemActivatedEvent;
			/// column width 변경 시 column index와 width를 전달하는 signal이다.
			RgFastSignal<void(size_t, float)> ColumnWidthChangedEvent;

		protected:
			D2DListControl();

		private:
			enum class ScrollDragMode
			{
				None,
				Horizontal,
				Vertical
			};

			struct ContentInvalidationConnections
			{
				SigConnectionPtr Visual;
				SigConnectionPtr Measure;
				SigConnectionPtr Arrange;
			};

			struct ContentBinding
			{
				size_t ItemIndex = 0;
				size_t ColumnIndex = 0;
				D2DControlPtr Control;
				ContentInvalidationConnections Connections;
				bool DisabledByList = false;
				bool WasEnabledBeforeListDisable = true;
			};

			static size_t invalidIndex();
			float contentWidth() const;
			float contentHeight() const;
			float frozenWidth() const;
			float viewportWidth() const;
			float viewportHeight() const;
			bool hasHorizontalScrollBar() const;
			bool hasVerticalScrollBar() const;
			void clampScrollOffset();
			bool resizeColumn(size_t columnIndex, float width);
			bool isItemSelectable(size_t itemIndex) const;
			size_t firstSelectableItem() const;
			size_t lastSelectableItem() const;
			size_t nextSelectableItem(size_t from, bool forward) const;
			bool selectFirstSelectable(bool notify = true);
			bool hitTestRow(float x, float y, size_t& itemIndex) const;
			D2D1_RECT_F rowRect(size_t itemIndex) const;
			D2D1_RECT_F headerCellRect(size_t columnIndex) const;
			D2D1_RECT_F cellRectD2D(size_t itemIndex, size_t columnIndex) const;
			D2D1_RECT_F verticalScrollbarRect() const;
			D2D1_RECT_F horizontalScrollbarRect() const;
			bool hitTestVerticalScrollbar(float x, float y) const;
			bool hitTestHorizontalScrollbar(float x, float y) const;
			void scrollVerticalToTrackPosition(float y);
			void scrollHorizontalToTrackPosition(float x);
			bool visibleRowRange(size_t& firstItem, size_t& lastItem) const;
			D2D1_RECT_F bodyViewportRect() const;
			D2D1_RECT_F clippedCellRect(size_t itemIndex, size_t columnIndex) const;
			D2DControlPtr visibleContentAt(float x, float y, size_t* itemIndex = nullptr, size_t* columnIndex = nullptr) const;
			D2DControlPtr focusedVisibleContent() const;
			bool scrollByMouseWheel(int wheelDelta, bool horizontal);
			bool isContentEnabledByRow(size_t itemIndex) const;
			bool isContentInteractive(size_t itemIndex) const;
			void clearContentPointerAndFocus(D2DControlPtr content);
			void disconnectContentInvalidation(ContentInvalidationConnections& connections);
			ContentInvalidationConnections connectContentInvalidation(D2DControlPtr content);
			void disconnectAllContentBindings();
			void rebuildContentConnections();
			void syncContentVisibilityAndBounds();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			std::vector<D2DListColumn> m_columns;
			std::vector<D2DListItem> m_items;
			std::vector<ContentBinding> m_contentBindings;
			D2DControlPtr m_capturedContent;
			D2DControlPtr m_pressedContent;
			float m_scrollX;
			float m_scrollY;
			ScrollDragMode m_scrollDragMode;
		};
	}
}
