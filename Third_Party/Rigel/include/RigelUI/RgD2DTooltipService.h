#pragma once

#include "RigelUI/RgD2DRenderContext.h"

/**
 * @file RgD2DTooltipService.h
 * @brief RigelUI tooltip popup 표시 상태를 관리하는 service를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		class D2DPopupService;
		rgPointerDeclaration(D2DTooltipPopupControl);

		/**
		 * @brief tooltip text를 D2DPopupService를 통해 popup으로 표시하는 service이다.
		 *
		 * D2DTooltipService는 현재 tooltip text와 anchor 위치를 추적하고, mouse leave나 text 변경에
		 * 따라 tooltip popup을 갱신하거나 닫는다.
		 */
		class RIGELUI_API D2DTooltipService
		{
		public:
			/**
			 * @brief tooltip service를 생성한다.
			 * @param popupService tooltip 표시를 위임할 popup service.
			 */
			explicit D2DTooltipService(D2DPopupService* popupService = nullptr);

			/**
			 * @brief tooltip popup 상태를 해제한다.
			 */
			~D2DTooltipService();

			/**
			 * @brief 사용할 popup service를 설정한다.
			 * @param popupService tooltip 표시를 위임할 popup service.
			 */
			void setPopupService(D2DPopupService* popupService);

			/**
			 * @brief tooltip owner HWND를 연결한다.
			 * @param ownerHwnd owner HWND.
			 */
			void attach(HWND ownerHwnd);

			/**
			 * @brief tooltip owner HWND 연결을 해제하고 popup을 닫는다.
			 */
			void detach();

			/**
			 * @brief tooltip text와 anchor 위치를 갱신한다.
			 * @param ownerHwnd owner HWND.
			 * @param text 표시할 tooltip text.
			 * @param clientX owner client 좌표 X.
			 * @param clientY owner client 좌표 Y.
			 */
			void update(HWND ownerHwnd, const String& text, int clientX, int clientY);

			/**
			 * @brief base theme을 적용해 tooltip text와 anchor 위치를 갱신한다.
			 * @param ownerHwnd owner HWND.
			 * @param text 표시할 tooltip text.
			 * @param clientX owner client 좌표 X.
			 * @param clientY owner client 좌표 Y.
			 * @param baseTheme tooltip popup에 적용할 base theme.
			 */
			void update(HWND ownerHwnd, const String& text, int clientX, int clientY, const D2DTheme& baseTheme);

			/**
			 * @brief 현재 tooltip을 닫고 상태를 초기화한다.
			 */
			void clear();

			/**
			 * @brief owner HWND mouse leave 시 tooltip을 닫는다.
			 * @param ownerHwnd mouse leave가 발생한 owner HWND.
			 */
			void clearOnMouseLeave(HWND ownerHwnd);

			/**
			 * @brief owner HWND mouse move 시 anchor에서 충분히 벗어나면 tooltip을 닫는다.
			 * @param ownerHwnd mouse move가 발생한 owner HWND.
			 * @param clientX owner client 좌표 X.
			 * @param clientY owner client 좌표 Y.
			 */
			void clearOnMouseMove(HWND ownerHwnd, int clientX, int clientY);

			/**
			 * @brief 현재 tooltip text를 반환한다.
			 * @return tooltip text. 없으면 빈 문자열.
			 */
			String getCurrentText() const;

			/**
			 * @brief tooltip 표시 여부를 반환한다.
			 * @return 표시 중이면 true.
			 */
			bool isVisible() const;

		private:
			UINT_PTR targetIdFromText(const String& text) const;
			void updateCore(HWND ownerHwnd, const String& text, int clientX, int clientY, const D2DTheme& baseTheme, bool hasBaseTheme);

		private:
			HWND m_ownerHwnd;
			D2DPopupService* m_popupService;
			D2DTooltipPopupControlPtr m_popupControl;
			String m_currentText;
			int m_anchorClientX;
			int m_anchorClientY;
			bool m_visible;
		};
	}
}
