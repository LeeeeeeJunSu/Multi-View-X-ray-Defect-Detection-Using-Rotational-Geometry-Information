#pragma once

/**
 * @file RgD2DNativeWindowSlot.h
 * @brief 외부에서 생성된 HWND를 D2D 레이아웃 영역에 맞춰 배치하는 슬롯 컨트롤을 정의한다.
 */

#include "RigelUI/RgD2DControl.h"

#include <memory>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DNativeWindowSlot);

		/**
		 * @brief 기존 native HWND를 D2DControl 레이아웃 안에서 위치/표시 상태만 관리하는 컨트롤이다.
		 *
		 * D2DNativeWindowSlot은 HWND의 생성과 메시지 처리는 소유하지 않고, 이미 존재하는
		 * native child window를 RigelUI 컨트롤 트리의 배치 결과에 맞게 이동/표시한다.
		 * legacy Win32 컨트롤이나 외부 렌더링 뷰를 D2D 기반 레이아웃에 임베드할 때 사용한다.
		 */
		class RIGELUI_API D2DNativeWindowSlot : public D2DControl
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DNativeWindowSlot;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DNativeWindowSlotPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DNativeWindowSlot);

			~D2DNativeWindowSlot() override;

			/**
			 * @brief 슬롯이 관리할 HWND를 설정한다.
			 * @param hwnd 배치할 native window 핸들이다.
			 */
			void setWindow(HWND hwnd);
			/**
			 * @brief 슬롯이 관리 중인 HWND를 반환한다.
			 * @return native window 핸들이다.
			 */
			HWND getWindow() const;
			/**
			 * @brief arrange 시 HWND bounds를 자동 적용할지 설정한다.
			 * @param enabled true이면 배치 결과를 HWND에 자동 반영한다.
			 */
			void setAutoMoveWindow(bool enabled);
			/**
			 * @brief HWND bounds 자동 적용 여부를 반환한다.
			 * @return 자동 적용이면 true이다.
			 */
			bool getAutoMoveWindow() const;
			/**
			 * @brief 현재 컨트롤 bounds와 표시 상태를 HWND에 적용한다.
			 */
			void applyWindowBounds() const;

			/**
			 * @brief 사용 가능한 영역에서 필요한 크기를 계산한다.
			 * @param context 렌더링 컨텍스트이다.
			 * @param availableSize 사용 가능한 크기이다.
			 * @return 원하는 크기이다.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			/**
			 * @brief 컨트롤의 최종 배치 영역을 설정하고 필요 시 HWND bounds를 적용한다.
			 * @param bounds 배치 영역이다.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DNativeWindowSlot();

		private:
			void resetAppliedWindowState() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
