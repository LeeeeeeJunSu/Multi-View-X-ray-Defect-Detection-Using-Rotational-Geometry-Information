#pragma once

#include "RigelUI/RgD2DComboBox.h"

#include <memory>
#include <vector>

/**
 * @file RgD2DComboDropDownList.h
 * @brief ComboBox popup 안에 표시되는 dropdown list control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DComboDropDownList);

		/**
		 * @brief ComboBox item 목록을 popup content로 표시하는 dropdown list control이다.
		 */
		class RIGELUI_API D2DComboDropDownList : public D2DControl
		{
		public:
			using Self = D2DComboDropDownList;
			using Pointer = D2DComboDropDownListPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DComboDropDownList);

			~D2DComboDropDownList() override;

			/**
			 * @brief dropdown item 목록을 설정한다.
			 * @param items ComboBox item 목록.
			 */
			void setItems(const std::vector<D2DComboBoxItem>& items);

			/**
			 * @brief dropdown item 목록을 반환한다.
			 * @return item 목록 참조.
			 */
			const std::vector<D2DComboBoxItem>& getItems() const;

			/**
			 * @brief 선택 index를 설정한다.
			 * @param index 선택할 item index.
			 */
			void setSelectedIndex(size_t index);

			/**
			 * @brief 선택 index를 반환한다.
			 * @return 선택 index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedIndex() const;

			/**
			 * @brief item row 높이를 설정한다.
			 * @param height item height.
			 */
			void setItemHeight(float height);

			/**
			 * @brief item row 높이를 반환한다.
			 * @return item height.
			 */
			float getItemHeight() const;

			/**
			 * @brief vertical scroll offset을 반환한다.
			 * @return scroll offset.
			 */
			float getScrollOffset() const;

			/**
			 * @brief item 목록 기준 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief dropdown item 목록을 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief mouse move로 hover item을 갱신한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 상태가 변경되었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse down으로 item 선택을 요청한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief wheel로 dropdown을 scroll한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;

			/**
			 * @brief keyboard selection/cancel 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/// item 선택 시 index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> ItemSelectedEvent;
			/// dropdown 취소 요청 시 발생하는 signal이다.
			RgFastSignal<void()> CancelRequestedEvent;

		protected:
			D2DComboDropDownList();

		private:
			bool hitTestItem(float x, float y, size_t& index) const;
			float visibleHeight() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
