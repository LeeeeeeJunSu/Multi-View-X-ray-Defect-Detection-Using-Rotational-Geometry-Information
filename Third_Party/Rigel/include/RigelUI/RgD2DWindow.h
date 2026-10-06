#pragma once

#include "RigelUI/RgD2DHwndHost.h"

#include <functional>

/**
 * @file RgD2DWindow.h
 * @brief RigelUI control tree를 독립 Win32 window에 호스팅하는 wrapper를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DWindow);

		/**
		 * @brief D2DWindow 생성 옵션이다.
		 */
		struct RIGELUI_API D2DWindowCreateOptions
		{
			/// window title이다.
			String Title = L"RigelUI Window";
			/// Win32 window class name이다.
			String ClassName = L"RigelUI.D2DWindow";
			/// 초기 X 위치이다.
			int X = CW_USEDEFAULT;
			/// 초기 Y 위치이다.
			int Y = CW_USEDEFAULT;
			/// 초기 width이다.
			int Width = 800;
			/// 초기 height이다.
			int Height = 600;
			/// Win32 window style이다. 0이면 기본 overlapped style을 사용한다.
			DWORD Style = 0;
			/// Win32 extended style이다.
			DWORD ExStyle = 0;
			/// parent HWND이다.
			HWND ParentHwnd = nullptr;
			/// window menu handle이다.
			HMENU Menu = nullptr;
			/// 생성 직후 표시하면 true이다.
			bool Visible = true;
			/// destroy 시 message loop 종료를 요청하면 true이다.
			bool QuitOnDestroy = true;
		};

		/**
		 * @brief 표준 Win32 message loop helper이다.
		 */
		class RIGELUI_API D2DMessageLoop
		{
		public:
			/**
			 * @brief GetMessage/DispatchMessage loop를 실행한다.
			 * @return message loop 종료 코드.
			 */
			static int run();
		};

		/**
		 * @brief D2DHwndHost를 내장한 독립 Win32 window wrapper이다.
		 *
		 * D2DWindow는 window class 등록, HWND 생성/파괴, 기본 message dispatch를 관리한다.
		 * 화면 본문은 D2DHwndHost의 root control로 제공하며, subclass는 protected on* hook을
		 * override해 window message를 확장할 수 있다.
		 */
		class RIGELUI_API D2DWindow : public Object
		{
		public:
			using Self = D2DWindow;
			using Pointer = D2DWindowPtr;
			using MessageHandler = std::function<bool(HWND, UINT, WPARAM, LPARAM, LRESULT&)>;

			rgNewMacro(Self);
			rgClassNameMacro(D2DWindow);

			/**
			 * @brief window와 host 리소스를 해제한다.
			 */
			~D2DWindow();

			/**
			 * @brief 옵션에 따라 HWND를 생성한다.
			 * @param options window 생성 옵션.
			 * @return 생성에 성공하면 true.
			 */
			bool create(const D2DWindowCreateOptions& options);

			/**
			 * @brief HWND를 파괴한다.
			 */
			void destroy();

			/**
			 * @brief HWND를 표시한다.
			 * @param command ShowWindow command.
			 */
			void show(int command = SW_SHOW);

			void showNoActivate();

			/**
			 * @brief HWND를 숨긴다.
			 */
			void hide();

			/**
			 * @brief HWND에 close를 요청한다.
			 */
			void close();

			/**
			 * @brief window client 영역을 invalidation한다.
			 */
			void invalidate();

			/**
			 * @brief host root control을 설정한다.
			 * @param control 표시할 root control.
			 */
			void setRootControl(D2DControlPtr control);

			/**
			 * @brief host root control을 반환한다.
			 * @return root control. 없으면 nullptr.
			 */
			D2DControlPtr getRootControl() const;

			/**
			 * @brief 내장 D2DHwndHost를 반환한다.
			 * @return D2DHwndHost.
			 */
			D2DHwndHostPtr getHost() const;

			/**
			 * @brief window HWND를 반환한다.
			 * @return HWND. 생성 전이면 nullptr.
			 */
			HWND getHwnd() const;

			/**
			 * @brief 외부 message handler를 설정한다.
			 * @param handler message handler callback.
			 */
			void setMessageHandler(MessageHandler handler);

			/**
			 * @brief 외부 message handler를 virtual hook 전처리로 실행할지 설정한다.
			 * @param enabled 전처리로 실행하면 true.
			 */
			void setMessageHandlerPreProcess(bool enabled);

			/**
			 * @brief D2DHwndHost 사용 여부를 설정한다.
			 * @param enabled host를 사용하면 true.
			 */
			void setUseHwndHost(bool enabled);

			/**
			 * @brief D2DHwndHost 사용 여부를 반환한다.
			 * @return host를 사용하면 true.
			 */
			bool getUseHwndHost() const;

		protected:
			D2DWindow();

			/**
			 * @brief WM_CREATE hook이다.
			 * @param hwnd 생성된 HWND.
			 * @param create CREATESTRUCTW 포인터.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onCreate(HWND hwnd, CREATESTRUCTW* create, LRESULT& result);

			/**
			 * @brief WM_CLOSE hook이다.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onClose(LRESULT& result);

			/**
			 * @brief WM_DESTROY hook이다.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onDestroy(LRESULT& result);

			/**
			 * @brief WM_NCDESTROY hook이다.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onNcDestroy(LRESULT& result);

			/**
			 * @brief WM_SIZE hook이다.
			 * @param type resize type.
			 * @param width client width.
			 * @param height client height.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onSize(UINT type, int width, int height, LRESULT& result);

			/**
			 * @brief WM_PAINT hook이다.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onPaint(LRESULT& result);

			/**
			 * @brief WM_ERASEBKGND hook이다.
			 * @param hdc paint DC.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onEraseBackground(HDC hdc, LRESULT& result);

			/**
			 * @brief WM_COMMAND hook이다.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onCommand(WPARAM wParam, LPARAM lParam, LRESULT& result);

			/**
			 * @brief 사용자 정의 message hook이다.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result message result를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			virtual bool onUserMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

		private:
			static LRESULT CALLBACK wndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			LRESULT handleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			bool dispatchVirtualMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);
			bool registerWindowClass(const String& className) const;
			DWORD resolvedStyle(const D2DWindowCreateOptions& options) const;
			bool resolvedQuitOnDestroy(const D2DWindowCreateOptions& options) const;

		private:
			HWND m_hwnd;
			D2DHwndHostPtr m_host;
			MessageHandler m_messageHandler;
			bool m_quitOnDestroy;
			bool m_useHwndHost;
			bool m_preProcessMessageHandler;
		};
	}
}
