#pragma once

#include "RigelUI/RgD2DControl.h"
#include <dwrite.h>
#include <memory>
#include <vector>

/**
 * @file RgD2DComboBox.h
 * @brief ComboBox item 모델과 popup 기반 combo box control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DComboBox);

		/**
		 * @brief ComboBox item의 표시 text와 정수 value이다.
		 */
		struct RIGELUI_API D2DComboBoxItem
		{
			/// item 표시 text이다.
			String Text;
			/// item value이다.
			int Value;
		};

		/**
		 * @brief item 목록 중 하나를 선택하는 combo box control이다.
		 *
		 * dropdown 자체는 D2DPopupService가 별도 popup host로 표시하며, ComboBox는 선택 상태와
		 * popup 요청 signal을 관리한다.
		 */
		class RIGELUI_API D2DComboBox : public D2DControl
		{
		public:
			using Self = D2DComboBox;
			using Pointer = D2DComboBoxPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DComboBox);

			~D2DComboBox() override;

			/**
			 * @brief item 목록을 비운다.
			 */
			void clearItems();

			/**
			 * @brief item을 추가한다.
			 * @param text 표시 text.
			 * @param value item value.
			 */
			void addItem(const String& text, int value);

			/**
			 * @brief item 개수를 반환한다.
			 * @return item 개수.
			 */
			size_t numberOfItems() const;

			/**
			 * @brief 지정 index의 item을 반환한다.
			 * @param index item index.
			 * @return item 참조.
			 */
			const D2DComboBoxItem& getItem(size_t index) const;

			/**
			 * @brief index로 item을 선택한다.
			 * @param index 선택할 item index.
			 * @return 선택에 성공하면 true.
			 */
			bool selectIndex(size_t index);

			/**
			 * @brief value로 item을 선택한다.
			 * @param value 선택할 item value.
			 * @return 선택에 성공하면 true.
			 */
			bool selectValue(int value);

			/**
			 * @brief 이전 item을 선택한다.
			 * @return 선택에 성공하면 true.
			 */
			bool selectPrevious();

			/**
			 * @brief 다음 item을 선택한다.
			 * @return 선택에 성공하면 true.
			 */
			bool selectNext();

			/**
			 * @brief 현재 선택을 commit하고 SelectionCommittedEvent를 발생시킨다.
			 * @return commit할 선택이 있으면 true.
			 */
			bool commitSelection();

			/**
			 * @brief selection commit의 dropdown close 단계가 진행 중인지 반환한다.
			 * @return Closed event 처리 중이면 true.
			 */
			bool isSelectionCommitTransitionActive() const;

			/**
			 * @brief 선택 item index를 반환한다.
			 * @return 선택 index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedIndex() const;

			/**
			 * @brief 선택 item value를 반환한다.
			 * @param fallback 선택이 없을 때 반환할 값.
			 * @return 선택 value.
			 */
			int getSelectedValue(int fallback = 0) const;

			/**
			 * @brief 선택 item text를 반환한다.
			 * @return 선택 text. 선택이 없으면 빈 문자열.
			 */
			String getSelectedText() const;

			/**
			 * @brief focus 상태를 설정하고 dropdown 상태를 갱신한다.
			 * @param focused focus 상태이면 true.
			 */
			void setFocused(bool focused) override;

			/**
			 * @brief dropdown 펼침 상태를 설정한다.
			 * @param expanded 펼침 상태이면 true.
			 */
			void setExpanded(bool expanded);

			/**
			 * @brief dropdown 펼침 상태를 반환한다.
			 * @return 펼쳐져 있으면 true.
			 */
			bool isExpanded() const;

			/**
			 * @brief dropdown 펼침 상태를 토글한다.
			 */
			void toggleExpanded();

			/**
			 * @brief legacy inline dropdown item hit-test를 수행한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param index 찾은 item index를 받을 출력 값.
			 * @return item을 찾았으면 true.
			 */
			bool hitTestItem(float x, float y, size_t& index) const;

			/**
			 * @brief dropdown popup anchor bounds를 반환한다.
			 * @return control 좌표계 dropdown bounds.
			 */
			RgBox2f getDropDownBounds() const;

			/**
			 * @brief combo box desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief combo box를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief mouse down으로 dropdown 요청 또는 선택을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief 포커스가 있는 닫힌 combo의 선택을 휠 방향으로 한 항목 이동한다.
			 * @param wheelDelta 양수는 이전 항목, 음수는 다음 항목. 크기와 무관하게 한 번 이동한다.
			 * @param horizontal 수평 휠이면 처리하지 않는다.
			 * @return 선택이 바뀌었으면 true, 경계 등으로 바뀌지 않았으면 false.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal = false) override;

			/**
			 * @brief combo bounds 안의 휠 입력만 선택 전환에 전달한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param wheelDelta 휠 delta.
			 * @param horizontal 수평 휠 여부.
			 * @return 선택이 바뀌었으면 true.
			 */
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal = false) override;

			/**
			 * @brief 진행 중인 dropdown 입력 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief keyboard selection/dropdown 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 명시 brush 묶음으로 combo box를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 * @param itemHoverBrush item hover brush.
			 * @param arrowBrush arrow brush.
			 * @param focusedBorderBrush focus border brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* itemHoverBrush,
				ID2D1Brush* arrowBrush,
				ID2D1Brush* focusedBorderBrush = nullptr) const;

			/**
			 * @brief legacy inline dropdown을 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 * @param itemHoverBrush item hover brush.
			 */
			void drawDropDown(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* itemHoverBrush) const;

			/// 선택이 변경될 때 발생하는 signal이다.
			RgFastSignal<void(D2DComboBox*)> SelectionChangedEvent;
			/// 선택이 commit될 때 발생하는 signal이다.
			RgFastSignal<void(D2DComboBox*)> SelectionCommittedEvent;
			/// dropdown 표시가 요청될 때 발생하는 signal이다.
			RgFastSignal<void(D2DComboBox*)> DropDownRequestedEvent;
			/// dropdown이 열릴 때 발생하는 signal이다.
			RgFastSignal<void(D2DComboBox*)> DropDownOpenedEvent;
			/// dropdown이 닫힐 때 발생하는 signal이다.
			RgFastSignal<void(D2DComboBox*)> DropDownClosedEvent;

		protected:
			D2DComboBox();

		private:
			D2D1_RECT_F dropDownBoundsD2D() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
