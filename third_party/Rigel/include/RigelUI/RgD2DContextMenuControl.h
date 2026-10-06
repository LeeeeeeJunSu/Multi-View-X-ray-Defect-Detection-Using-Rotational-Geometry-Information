#pragma once

#include "RigelUI/RgD2DContextMenu.h"
#include "RigelUI/RgD2DControl.h"

#include <memory>
#include <vector>

/**
 * @file RgD2DContextMenuControl.h
 * @brief D2D popup host 안에서 그리는 context menu control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DContextMenuControl);

		/**
		 * @brief D2DControl 기반 context menu item list이다.
		 *
		 * D2DPopupService가 context menu popup을 표시할 때 content로 사용하며, hover, click,
		 * keyboard navigation, cancel 요청을 처리한다.
		 */
		class RIGELUI_API D2DContextMenuControl : public D2DControl
		{
		public:
			using Self = D2DContextMenuControl;
			using Pointer = D2DContextMenuControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DContextMenuControl);
			~D2DContextMenuControl();

			/**
			 * @brief 표시할 menu item 목록을 설정한다.
			 * @param items menu item 목록.
			 */
			void setItems(const std::vector<D2DContextMenuItem>& items);

			/**
			 * @brief 현재 menu item 목록을 반환한다.
			 * @return item 목록 참조.
			 */
			const std::vector<D2DContextMenuItem>& getItems() const;

			/**
			 * @brief menu item 목록 기준 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief context menu item을 렌더링한다.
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
			 * @brief mouse down으로 menu item 실행을 요청한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief keyboard navigation과 cancel을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/// menu item 실행 시 item id를 전달하는 signal이다.
			RgFastSignal<void(UINT_PTR)> ItemInvokedEvent;
			/// menu cancel 요청 시 발생하는 signal이다.
			RgFastSignal<void()> CancelRequestedEvent;

		protected:
			D2DContextMenuControl();

		private:
			struct Impl;

			bool hitTestItem(float x, float y, size_t& index) const;

		private:
			std::unique_ptr<Impl> m_impl;
		};
	}
}
