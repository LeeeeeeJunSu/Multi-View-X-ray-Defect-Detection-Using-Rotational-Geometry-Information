#pragma once

#include "RigelUI/RgD2DControl.h"

#include <dwrite.h>
#include <memory>

/**
 * @file RgD2DTextBox.h
 * @brief 단일 행 text edit control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DTextBox);

		/**
		 * @brief 단일 행 text 입력, caret, selection, placeholder를 제공하는 edit control이다.
		 *
		 * D2DTextBox는 keyboard 입력과 mouse drag selection을 처리하고, edit 시작/변경/완료
		 * signal을 발생시킨다. 숫자 입력 등 특수 edit control은 insertChar(), getTextRect()를
		 * override해 확장한다.
		 */
		class RIGELUI_API D2DTextBox : public D2DControl
		{
		public:
			using Self = D2DTextBox;
			using Pointer = D2DTextBoxPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DTextBox);

			~D2DTextBox() override;

			/**
			 * @brief 편집 text를 설정한다.
			 * @param text 새 text.
			 */
			void setText(const String& text);

			/**
			 * @brief 편집 text를 반환한다.
			 * @return text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief placeholder text를 설정한다.
			 * @param placeholder text가 비었을 때 표시할 문자열.
			 */
			void setPlaceholder(const String& placeholder);

			/**
			 * @brief placeholder text를 반환한다.
			 * @return placeholder 참조.
			 */
			const String& getPlaceholder() const;

			/**
			 * @brief text 수정 가능 여부를 설정한다.
			 * @param readOnly true이면 selection은 허용하지만 text 수정은 차단한다.
			 */
			void setReadOnly(bool readOnly);

			/**
			 * @brief read-only 상태를 반환한다.
			 * @return read-only이면 true.
			 */
			bool isReadOnly() const;

			/**
			 * @brief 현재 선택된 text를 clipboard로 복사한다.
			 * @return 복사에 성공하면 true.
			 */
			bool copySelectionToClipboard() const;

			/**
			 * @brief 현재 선택된 text를 clipboard로 복사한 뒤 삭제한다.
			 * @return cut에 성공하면 true.
			 */
			bool cutSelectionToClipboard();

			/**
			 * @brief 현재 caret 또는 selection 위치에 text를 삽입한다.
			 * @param text 삽입할 text.
			 * @return text가 삽입되었으면 true.
			 */
			bool pasteText(const String& text);

			/**
			 * @brief clipboard text를 현재 caret 또는 selection 위치에 삽입한다.
			 * @return paste에 성공하면 true.
			 */
			bool pasteFromClipboard();

			/**
			 * @brief focus 상태를 설정하고 edit 상태를 갱신한다.
			 * @param focused focus 상태이면 true.
			 */
			void setFocused(bool focused) override;

			/**
			 * @brief caret 표시 여부를 설정한다.
			 * @param visible caret을 표시하면 true.
			 */
			void setCaretVisible(bool visible);

			/**
			 * @brief caret 표시 여부를 반환한다.
			 * @return caret 표시 중이면 true.
			 */
			bool isCaretVisible() const;

			/**
			 * @brief caret index를 설정한다.
			 * @param index 새 caret index.
			 */
			void setCaretIndex(size_t index);

			/**
			 * @brief caret index를 반환한다.
			 * @return caret index.
			 */
			size_t getCaretIndex() const;

			/**
			 * @brief 지정 X 좌표에 대응하는 caret index를 계산한다.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param x control 좌표계 X.
			 * @return caret index.
			 */
			virtual size_t hitTestCaretIndex(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat, float x) const;

			/**
			 * @brief 마지막 렌더링 context를 사용해 지정 X 좌표의 caret index를 계산한다.
			 * @param x control 좌표계 X.
			 * @return caret index.
			 */
			size_t hitTestCaretIndex(float x) const;

			/**
			 * @brief caret이 text viewport 안에 보이도록 가로 scroll offset을 조정한다.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 */
			void scrollCaretIntoView(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief caret을 text 시작 위치로 이동한다.
			 */
			void moveCaretToStart();

			/**
			 * @brief caret을 text 끝 위치로 이동한다.
			 */
			void moveCaretToEnd();

			/**
			 * @brief caret을 이전 단어 경계로 이동한다.
			 */
			void moveCaretWordLeft();

			/**
			 * @brief caret을 다음 단어 경계로 이동한다.
			 */
			void moveCaretWordRight();

			/**
			 * @brief 선택 영역을 text 시작까지 확장한다.
			 */
			void extendSelectionToStart();

			/**
			 * @brief 선택 영역을 text 끝까지 확장한다.
			 */
			void extendSelectionToEnd();

			/**
			 * @brief 선택 영역을 왼쪽으로 한 문자 확장한다.
			 */
			void extendSelectionLeft();

			/**
			 * @brief 선택 영역을 오른쪽으로 한 문자 확장한다.
			 */
			void extendSelectionRight();

			/**
			 * @brief 선택 영역을 이전 단어 경계까지 확장한다.
			 */
			void extendSelectionWordLeft();

			/**
			 * @brief 선택 영역을 다음 단어 경계까지 확장한다.
			 */
			void extendSelectionWordRight();

			/**
			 * @brief border corner radius를 설정한다.
			 * @param radius corner radius.
			 */
			void setCornerRadius(float radius);

			/**
			 * @brief border corner radius를 반환한다.
			 * @return corner radius.
			 */
			float getCornerRadius() const;

			/**
			 * @brief selection 범위를 설정한다.
			 * @param start selection 시작 index.
			 * @param end selection 끝 index.
			 */
			void setSelection(size_t start, size_t end);

			/**
			 * @brief selection을 해제한다.
			 */
			void clearSelection();

			/**
			 * @brief 전체 text를 선택한다.
			 */
			void selectAll();

			/**
			 * @brief selection 존재 여부를 반환한다.
			 * @return selection이 있으면 true.
			 */
			bool hasSelection() const;

			/**
			 * @brief selection 시작 index를 반환한다.
			 * @return selection 시작 index.
			 */
			size_t getSelectionStart() const;

			/**
			 * @brief selection 끝 index를 반환한다.
			 * @return selection 끝 index.
			 */
			size_t getSelectionEnd() const;

			/**
			 * @brief selection text를 반환한다.
			 * @return 선택된 text.
			 */
			String getSelectedText() const;

			/**
			 * @brief selection text를 삭제한다.
			 */
			void deleteSelection();

			/**
			 * @brief text 끝에 문자를 추가한다.
			 * @param ch 추가할 문자.
			 */
			void appendChar(wchar_t ch);

			/**
			 * @brief caret 위치에 문자를 삽입한다.
			 * @param ch 삽입할 문자.
			 */
			virtual void insertChar(wchar_t ch);

			/**
			 * @brief caret 앞 문자를 삭제한다.
			 */
			void backspace();

			/**
			 * @brief caret 뒤 문자를 삭제한다.
			 */
			void deleteForward();

			/**
			 * @brief caret을 왼쪽으로 한 문자 이동한다.
			 */
			void moveCaretLeft();

			/**
			 * @brief caret을 오른쪽으로 한 문자 이동한다.
			 */
			void moveCaretRight();

			/**
			 * @brief text를 비운다.
			 */
			void clear();

			/**
			 * @brief 편집 완료 상태로 전환하고 EditFinishedEvent를 발생시킨다.
			 */
			void finishEdit();

			/**
			 * @brief 현재 편집 중인지 반환한다.
			 * @return 편집 중이면 true.
			 */
			bool isEditing() const;

			/**
			 * @brief 실제 그릴 text를 반환한다.
			 * @return text 또는 placeholder.
			 */
			String getDisplayText() const;

			/**
			 * @brief placeholder를 표시 중인지 반환한다.
			 * @return placeholder 표시 중이면 true.
			 */
			bool isShowingPlaceholder() const;

			/**
			 * @brief text box desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief 현재 theme으로 text box를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief text 영역 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief selection drag capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief mouse down으로 focus/caret/selection을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief mouse double click으로 단어 selection을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief mouse move로 selection drag를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up으로 selection drag를 종료한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief pointer/capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief text editing key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief modifier 상태를 포함한 text editing key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift key가 눌렸으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 text에 반영한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief 현재 text 폭을 측정한다.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return text width.
			 */
			float measureTextWidth(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat) const;

			/**
			 * @brief 가로 scroll offset을 반환한다.
			 * @return horizontal offset.
			 */
			float getHorizontalOffset() const;

			/**
			 * @brief 가로 scroll offset을 설정한다.
			 * @param offset horizontal offset.
			 */
			void setHorizontalOffset(float offset);

			/**
			 * @brief 명시 brush 묶음으로 text box를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param focusedBorderBrush focus border brush.
			 * @param textBrush text brush.
			 * @param placeholderBrush placeholder text brush.
			 * @param caretBrush caret brush.
			 * @param selectionBrush selection background brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteFactory* writeFactory,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* focusedBorderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* placeholderBrush,
				ID2D1Brush* caretBrush,
				ID2D1Brush* selectionBrush = nullptr) const;

			/// 편집 시작 시 발생하는 signal이다.
			RgFastSignal<void(D2DTextBox*)> EditStartedEvent;
			/// text 변경 시 발생하는 signal이다.
			RgFastSignal<void(D2DTextBox*)> TextChangedEvent;
			/// 편집 완료 시 발생하는 signal이다.
			RgFastSignal<void(D2DTextBox*)> EditFinishedEvent;

		protected:
			D2DTextBox();
			virtual D2D1_RECT_F getTextRect() const;
			void rememberTextLayoutContext(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat) const;
			float measurePrefixWidth(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat, size_t index) const;
			float measurePrefixWidth(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat, size_t index, const D2D1_RECT_F& textRect) const;
			void scrollCaretIntoView(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat, const D2D1_RECT_F& textRect);
			void notifyTextEdited(const String& oldText);
			void beginEdit();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
