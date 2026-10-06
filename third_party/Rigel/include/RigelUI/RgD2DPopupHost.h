#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DHwndHost.h"

#include <functional>

/**
 * @file RgD2DPopupHost.h
 * @brief popup content를 borderless HWND와 D2DHwndHost로 표시하는 host를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DPopupHost);

		/**
		 * @brief popup 전용 HWND를 생성해 D2DControl content를 표시하는 native host이다.
		 *
		 * ComboBox dropdown, context menu, tooltip 같은 popup은 parent render target이 아니라
		 * 이 별도 HWND에 표시된다. 내부에는 D2DHwndHost를 사용해 일반 control tree와 같은
		 * 렌더링/입력 경로를 유지한다.
		 */
		class RIGELUI_API D2DPopupHost : public Object
		{
		public:
			using Self = D2DPopupHost;
			using Pointer = D2DPopupHostPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DPopupHost);

			/**
			 * @brief popup HWND와 host 리소스를 해제한다.
			 */
			~D2DPopupHost();

			/**
			 * @brief popup content를 지정 화면 rect에 표시한다.
			 * @param ownerHwnd popup owner HWND.
			 * @param screenRect popup 화면 좌표 rect.
			 * @param content 표시할 popup content control.
			 * @param passive 입력 capture를 최소화하는 passive popup이면 true.
			 * @return 표시 성공 시 true.
			 */
			bool show(HWND ownerHwnd, const RECT& screenRect, D2DControlPtr content, bool passive = false);

			/**
			 * @brief base theme을 적용해 popup content를 지정 화면 rect에 표시한다.
			 * @param ownerHwnd popup owner HWND.
			 * @param screenRect popup 화면 좌표 rect.
			 * @param content 표시할 popup content control.
			 * @param baseTheme popup host에 적용할 base theme.
			 * @param passive 입력 capture를 최소화하는 passive popup이면 true.
			 * @return 표시 성공 시 true.
			 */
			bool show(HWND ownerHwnd, const RECT& screenRect, D2DControlPtr content, const D2DTheme& baseTheme, bool passive = false);

			/**
			 * @brief 열린 popup HWND의 화면 rect를 변경한다.
			 * @param screenRect 새 화면 좌표 rect.
			 * @return 변경 성공 시 true.
			 */
			bool setScreenRect(const RECT& screenRect);

			/**
			 * @brief popup을 닫는다.
			 */
			void close();

			/**
			 * @brief popup 표시 여부를 반환한다.
			 * @return 열려 있으면 true.
			 */
			bool isOpen() const;

			/**
			 * @brief popup HWND를 반환한다.
			 * @return popup HWND. 닫혀 있으면 nullptr.
			 */
			HWND getHwnd() const;

			/**
			 * @brief popup 내부 D2DHwndHost를 반환한다.
			 * @return popup host.
			 */
			D2DHwndHostPtr getHost() const;

			/**
			 * @brief popup close 요청 handler를 설정한다.
			 * @param handler close 요청 시 호출할 callback.
			 */
			void setCloseRequestedHandler(std::function<void()> handler);

			/**
			 * @brief popup 위치 재계산 요청 handler를 설정한다.
			 * @param handler 위치 재계산 요청 시 호출할 callback.
			 */
			void setRepositionRequestedHandler(std::function<void()> handler);

			/**
			 * @brief 현재 message 처리 이후 popup close를 예약한다.
			 */
			void requestCloseAfterMessage();

		protected:
			D2DPopupHost();

		private:
			static LRESULT CALLBACK popupWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			LRESULT handleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			static const wchar_t* windowClassName();
			static bool registerWindowClass();
			bool show(HWND ownerHwnd, const RECT& screenRect, D2DControlPtr content, const D2DTheme& baseTheme, bool hasBaseTheme, bool passive);

		private:
			HWND m_hwnd;
			HWND m_ownerHwnd;
			D2DHwndHostPtr m_host;
			D2DControlPtr m_content;
			std::function<void()> m_closeRequestedHandler;
			std::function<void()> m_repositionRequestedHandler;
			bool m_closing;
			bool m_closeAfterMessage;
			bool m_passive;
		};
	}
}
