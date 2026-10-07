#pragma once

#include "RigelUI/RgD2DComboBox.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DTextBox.h"

#include <dwrite.h>
#include <limits>
#include <memory>
#include <vector>


/**
 * @file RgD2DGridControl.h
 * @brief editable column/cell grid control을 정의한다.
 */

namespace rg
{
		namespace pipelineui
	{
		class D2DTextInputTargetAdapter;
		rgPointerDeclaration(D2DGridControl);

		/**
		 * @brief grid column text 정렬 방식이다.
		 */
		enum class D2DGridColumnAlignment
		{
			/// 왼쪽 정렬.
			Left,
			/// 가운데 정렬.
			Center,
			/// 오른쪽 정렬.
			Right
		};

		/**
		 * @brief grid cell editor 종류이다.
		 */
		enum class D2DGridColumnEditorKind
		{
			/// text editor.
			Text,
			/// numeric editor.
			Numeric,
			/// combo box editor.
			Combo
		};

		/**
		 * @brief grid column 정의이다.
		 */
		struct RIGELUI_API D2DGridColumn
		{
			/// column key이다.
			String Key;
			/// column header title이다.
			String Title;
			/// column width이다.
			float Width = 96.0f;
			/// text 정렬 방식이다.
			D2DGridColumnAlignment Alignment = D2DGridColumnAlignment::Left;
			/// cell 편집 가능 여부이다.
			bool Editable = true;
			/// cell editor 종류이다.
			D2DGridColumnEditorKind EditorKind = D2DGridColumnEditorKind::Text;
			/// combo editor item 목록이다.
			std::vector<D2DComboBoxItem> ComboItems;
		};

		/**
		 * @brief grid row 데이터이다.
		 */
		struct RIGELUI_API D2DGridRow
		{
			/// cell text 목록이다.
			std::vector<String> Cells;
			/// client가 지정한 사용자 index이다.
			size_t UserIndex = 0;
            /// 지정한 셀만 사용하는 텍스트 색상이며 미지정은 theme을 따른다.
            struct TextColor { bool Enabled = false; D2D1_COLOR_F Color = {}; };
            std::vector<TextColor> TextColors;
		};

		/**
		 * @brief grid 렌더링에 사용할 brush 묶음이다.
		 */
		struct RIGELUI_API D2DGridTheme
		{
			/// background brush이다.
			ID2D1Brush* BackgroundBrush = nullptr;
			/// header brush이다.
			ID2D1Brush* HeaderBrush = nullptr;
			/// row brush이다.
			ID2D1Brush* RowBrush = nullptr;
			/// alternate row brush이다.
			ID2D1Brush* AlternateRowBrush = nullptr;
			/// hover brush이다.
			ID2D1Brush* HoverBrush = nullptr;
			/// selected brush이다.
			ID2D1Brush* SelectedBrush = nullptr;
			/// border brush이다.
			ID2D1Brush* BorderBrush = nullptr;
			/// text brush이다.
			ID2D1Brush* TextBrush = nullptr;
			/// muted text brush이다.
			ID2D1Brush* MutedTextBrush = nullptr;
			/// focused border brush이다.
			ID2D1Brush* FocusedBorderBrush = nullptr;
		};

		/**
		 * @brief row/column cell 표시와 inline editing을 지원하는 grid control이다.
		 */
		class RIGELUI_API D2DGridControl : public D2DControl
		{
		public:
			using Self = D2DGridControl;
			using Pointer = D2DGridControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DGridControl);

			/**
			 * @brief editor child와 연결을 해제한다.
			 */
			~D2DGridControl() override;

			/**
			 * @brief Grid가 소유한 visual 갱신 요청을 batch 처리하기 시작한다.
			 * @details UI thread에서만 호출한다. 호출은 중첩할 수 있다.
			 */
			void beginUpdate() noexcept;

			/**
			 * @brief 가장 바깥쪽 batch를 끝내고 대기 중인 visual 갱신을 한 번 전달한다.
			 * @details UI thread에서만 호출한다. 대응하는 beginUpdate()가 없으면 아무 작업도 하지 않는다.
			 *          visual listener가 예외를 던지면 batch 상태를 먼저 복구한 뒤 예외를 전파한다.
			 */
			void endUpdate();

			/**
			 * @brief column 목록을 비운다.
			 */
			void clearColumns();
            /** @param count 왼쪽 고정 열 수. 기본값 0이며 기존 좌표를 유지한다. */ void setFixedColumnCount(size_t count);
            /** @return 요청한 고정 열 수. */ size_t getFixedColumnCount() const;

			/**
			 * @brief column을 추가한다.
			 * @param column 추가할 column.
			 */
			void addColumn(const D2DGridColumn& column);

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
			const D2DGridColumn& getColumn(size_t index) const;

			/**
			 * @brief column width를 설정한다.
			 * @param index column index.
			 * @param width 새 width.
			 * @return 설정에 성공하면 true.
			 */
			bool setColumnWidth(size_t index, float width);

			/**
			 * @brief 최소 column width를 설정한다.
			 * @param width 최소 width.
			 */
			void setMinColumnWidth(float width);

			/**
			 * @brief 최소 column width를 반환한다.
			 * @return 최소 width.
			 */
			float getMinColumnWidth() const;

			/**
			 * @brief row 목록을 비운다.
			 */
			void clearRows();

			/**
			 * @brief row를 추가한다.
			 * @param row 추가할 row.
			 */
			void addRow(const D2DGridRow& row);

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
			const D2DGridRow& getRow(size_t index) const;

			/**
			 * @brief row를 선택한다.
			 * @param index 선택할 row index.
			 * @return 선택에 성공하면 true.
			 */
			bool selectRow(size_t index);

			/**
			 * @brief row 선택을 해제한다.
			 */
			void clearSelection();

			/**
			 * @brief 선택 row index를 반환한다.
			 * @return 선택 row index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedRowIndex() const;

			/**
			 * @brief 선택 row의 user index를 반환한다.
			 * @return user index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedUserIndex() const;

			/**
			 * @brief 선택 row를 자동으로 보이게 할지 설정한다.
			 * @param ensureVisible 선택 시 scroll하면 true.
			 */
			void setEnsureSelectedRowVisible(bool ensureVisible);

			/**
			 * @brief 선택 row 자동 표시 여부를 반환한다.
			 * @return 자동 표시하면 true.
			 */
			bool getEnsureSelectedRowVisible() const;

			/**
			 * @brief row가 viewport 안에 보이도록 scroll한다.
			 * @param index 표시할 row index.
			 * @return scroll 상태가 변경되었으면 true.
			 */
			bool ensureRowVisible(size_t index);

			/**
			 * @brief column이 viewport 안에 보이도록 scroll한다.
			 * @param index 표시할 column index.
			 * @return scroll 상태가 변경되었으면 true.
			 */
			bool ensureColumnVisible(size_t index);

			/**
			 * @brief scroll offset을 설정한다.
			 * @param x 가로 scroll offset.
			 * @param y 세로 scroll offset.
			 */
			void setScrollOffset(float x, float y);
			/** @brief 이 그리드의 가로·세로 스크롤바 폭을 논리 픽셀로 설정한다. @param thickness 8~32 범위로 제한할 폭. */
			void setScrollbarThickness(float thickness);
			/** @return 이 그리드의 스크롤바 폭. 기본값은 10 논리 픽셀이다. */
			float getScrollbarThickness() const;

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
			 * @brief 지정 좌표의 cell을 찾는다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param rowIndex 찾은 row index를 받을 출력 값.
			 * @param columnIndex 찾은 column index를 받을 출력 값.
			 * @return cell을 찾았으면 true.
			 */
			bool hitTestCell(float x, float y, size_t& rowIndex, size_t& columnIndex) const;

			/**
			 * @brief active cell을 설정한다.
			 * @param rowIndex row index.
			 * @param columnIndex column index.
			 * @return 설정에 성공하면 true.
			 */
			bool setActiveCell(size_t rowIndex, size_t columnIndex);

			/**
			 * @brief active cell을 해제한다.
			 */
			void clearActiveCell();

			/**
			 * @brief active cell row index를 반환한다.
			 * @return row index. active cell이 없으면 size_t(-1).
			 */
			size_t getActiveCellRowIndex() const;

			/**
			 * @brief active cell column index를 반환한다.
			 * @return column index. active cell이 없으면 size_t(-1).
			 */
			size_t getActiveCellColumnIndex() const;

			/**
			 * @brief 지정 cell의 inline edit를 시작한다.
			 * @param rowIndex row index.
			 * @param columnIndex column index.
			 * @return edit 시작에 성공하면 true.
			 */
			bool beginEdit(size_t rowIndex, size_t columnIndex);

			/**
			 * @brief 현재 inline edit 값을 commit한다.
			 * @return commit에 성공하면 true.
			 */
			bool commitEdit();

			/**
			 * @brief 현재 inline edit를 취소한다.
			 * @return 취소할 edit가 있으면 true.
			 */
			bool cancelEdit();

			/**
			 * @brief cell edit 중인지 반환한다.
			 * @return edit 중이면 true.
			 */
			bool isEditingCell() const;

			/**
			 * @brief 지정 cell bounds를 반환한다.
			 * @param rowIndex row index.
			 * @param columnIndex column index.
			 * @param bounds bounds를 받을 출력 값.
			 * @return bounds가 있으면 true.
			 */
			bool getCellBounds(size_t rowIndex, size_t columnIndex, RgBox2f& bounds) const;

			/**
			 * @brief grid를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief inline editor visual child 개수를 반환한다.
			 * @return visual child 개수.
			 */
			size_t getVisualChildCount() const override;

			/**
			 * @brief inline editor visual child를 반환한다.
			 * @param index visual child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getVisualChild(size_t index) const override;

			/**
			 * @brief resize/editor 위치에 맞는 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief mouse down으로 cell selection, edit, resize/scroll drag를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief mouse double click으로 cell edit를 요청한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief hover, resize drag, scrollbar drag, editor move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief resize/scroll/editor mouse up을 처리한다.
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

			/**
			 * @brief resize/scroll/editor capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief resize/scroll/editor pointer 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief keyboard selection/edit navigation을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 keyboard navigation을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 editor에 전달하거나 edit를 시작한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief scrollbar drag 중인지 반환한다.
			 * @return drag 중이면 true.
			 */
			bool isDraggingScrollBar() const;

			/**
			 * @brief column resize drag 중인지 반환한다.
			 * @return resize 중이면 true.
			 */
			bool isResizingColumn() const;

			/**
			 * @brief 지정 좌표가 column resize handle인지 검사한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param columnIndex 찾은 column index를 받을 출력 값.
			 * @return resize handle이면 true.
			 */
			bool hitTestColumnResize(float x, float y, size_t& columnIndex) const;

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
			 * @brief 명시 grid theme으로 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param theme grid theme brush 묶음.
			 */
			void draw(ID2D1RenderTarget* renderTarget, IDWriteTextFormat* textFormat, const D2DGridTheme& theme) const;

			/// 선택 row 변경 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> SelectionChangedEvent;
            /// 크기 조절이 아닌 header click의 열 index.
            RgFastSignal<void(size_t)> ColumnClickedEvent;
			/// column width 변경 시 column index와 width를 전달하는 signal이다.
			RgFastSignal<void(size_t, float)> ColumnWidthChangedEvent;
			/// active cell 변경 시 row/column index를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t)> ActiveCellChangedEvent;
			/// cell edit 요청 시 row/column index를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t)> CellEditRequestedEvent;
			/// cell value commit 시 row/column index와 text를 전달하는 signal이다.
			RgFastSignal<void(size_t, size_t, const String&)> CellValueCommittedEvent;

		protected:
			D2DGridControl();

		private:
			friend class D2DTextInputTargetAdapter;
			static size_t invalidRowIndex();
			struct Impl;
			struct EditorInvalidationConnections
			{
				SigConnectionPtr Visual;
				SigConnectionPtr Measure;
				SigConnectionPtr Arrange;
			};

			enum class ScrollDragMode
			{
				None,
				Horizontal,
				Vertical
			};

			bool hitTestRow(float x, float y, size_t& rowIndex) const;
			bool cellRectD2D(size_t rowIndex, size_t columnIndex, D2D1_RECT_F& rect) const;
			String cellText(size_t rowIndex, size_t columnIndex) const;
			void clampScrollOffset();
			bool resizeColumn(size_t index, float width);
			bool isNumericEditChar(wchar_t ch) const;
			String editingText() const;
			bool moveActiveCell(bool backward);
			float contentWidth() const;
            float fixedWidth() const;
            float columnOffset(size_t index) const;
            size_t m_fixedColumns = 0;
			float contentHeight() const;
			float viewportWidth() const;
			float viewportHeight() const;
			bool hasHorizontalScrollBar() const;
			bool hasVerticalScrollBar() const;
			bool hitTestHorizontalScrollBar(float x, float y) const;
			bool hitTestVerticalScrollBar(float x, float y) const;
			void scrollHorizontalToTrackPosition(float x);
			void scrollVerticalToTrackPosition(float y);
			void handleComboCellSelectionChanged();
			void requestVisualInvalidation();
			EditorInvalidationConnections connectEditorInvalidation(D2DControlPtr editor);
			void disconnectEditorInvalidation(EditorInvalidationConnections& connections);

		private:
			std::unique_ptr<Impl> m_impl;
			float m_scrollX;
			float m_scrollY;
			bool m_ensureSelectedRowVisible;
			ScrollDragMode m_scrollDragMode;
			D2DTextBoxPtr m_cellEditor;
			D2DComboBoxPtr m_comboCellEditor;
			EditorInvalidationConnections m_cellEditorInvalidationConnections;
			EditorInvalidationConnections m_comboCellEditorInvalidationConnections;
			bool m_suppressComboCellCommit;
			mutable IDWriteFactory* m_lastWriteFactory;
			mutable IDWriteTextFormat* m_lastTextFormat;
		};

		/**
		 * @brief D2DGridControl update batch의 begin/end 짝을 보장하는 scope guard이다.
		 * @details UI thread에서만 사용한다. null Grid는 허용하며 아무 작업도 하지 않는다.
		 *          소멸 중 visual listener 예외는 scope를 벗어나지 않도록 억제한다.
		 */
		class D2DGridControlUpdateGuard
		{
		public:
			/**
			 * @brief Grid update batch를 시작한다.
			 * @param grid batch 처리할 Grid. null이면 no-op이다.
			 */
			explicit D2DGridControlUpdateGuard(const D2DGridControlPtr& grid) noexcept
				: m_grid(grid)
			{
				if (m_grid)
					m_grid->beginUpdate();
			}

			/**
			 * @brief Grid update batch를 끝낸다.
			 */
			~D2DGridControlUpdateGuard() noexcept
			{
				if (nullptr == m_grid)
					return;
				try
				{
					m_grid->endUpdate();
				}
				catch (...)
				{
					// noexcept scope 종료 중 listener 계약 위반 예외만 억제한다.
				}
			}

			D2DGridControlUpdateGuard(const D2DGridControlUpdateGuard&) = delete;
			D2DGridControlUpdateGuard& operator=(const D2DGridControlUpdateGuard&) = delete;
			D2DGridControlUpdateGuard(D2DGridControlUpdateGuard&&) = delete;
			D2DGridControlUpdateGuard& operator=(D2DGridControlUpdateGuard&&) = delete;

		private:
			D2DGridControlPtr m_grid;
		};
	}
}
