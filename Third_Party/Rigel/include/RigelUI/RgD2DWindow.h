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

		/** @brief custom client frame의 client 영역 hit-test 결과이다. */
		enum class D2DClientFrameHitTarget
		{
			Client,
			Caption,
			SystemMenu,
			MinimizeButton,
			MaximizeButton,
			CloseButton
		};

		/** @brief custom client frame provider에 전달되는 hit-test snapshot이다. */
		struct RIGELUI_API D2DClientFrameHitTestInput
		{
			/// client 좌표계의 96-DPI DIP point이다.
			D2D1_POINT_2F ClientPointDip = D2D1::Point2F();
			/// client 영역의 96-DPI DIP 크기이다.
			D2D1_SIZE_F ClientSizeDip = D2D1::SizeF();
			/// 현재 OS DPI이다.
			UINT Dpi = USER_DEFAULT_SCREEN_DPI;
			/// 창이 최대화 상태이면 true이다.
			bool Maximized = false;
		};

		/** @brief custom client frame의 pointer visual 상태이다. */
		struct RIGELUI_API D2DClientFramePointerState
		{
			D2DClientFrameHitTarget Hovered = D2DClientFrameHitTarget::Client;
			D2DClientFrameHitTarget Pressed = D2DClientFrameHitTarget::Client;
			bool Active = true;
			bool Maximized = false;
		};

		/**
		 * @brief D2DWindow의 opt-in custom client frame 배치와 visual state를 제공한다.
		 *
		 * provider는 HWND나 Win32 message를 소유하지 않는다. D2DWindow가 물리 좌표와
		 * system message를 정규화한 뒤 이 인터페이스에 전달한다.
		 */
		class RIGELUI_API D2DClientFrameProvider
		{
		public:
			virtual ~D2DClientFrameProvider() = default;
			virtual D2DClientFrameHitTarget hitTest(const D2DClientFrameHitTestInput& input) const = 0;
			virtual void updatePointerState(const D2DClientFramePointerState& state) = 0;
		};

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
			/// top-level client 영역이 non-client frame을 그리면 true이다. 기본값은 false이다.
			bool UseCustomClientFrame = false;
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

			/** @brief 생성 전에 custom client frame provider를 설치한다. */
			void setClientFrameProvider(std::shared_ptr<D2DClientFrameProvider> provider);

			/** @brief 현재 custom client frame provider를 반환한다. */
			std::shared_ptr<D2DClientFrameProvider> getClientFrameProvider() const;

			/** @brief 현재 생성된 창이 custom client frame을 사용하는지 반환한다. */
			bool isCustomClientFrameEnabled() const;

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
			bool validateCustomClientFrameOptions(const D2DWindowCreateOptions& options) const;
			bool handleCustomClientFrameMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);
			LRESULT hitTestCustomClientFrame(HWND hwnd, LPARAM lParam) const;
			void updateCustomClientFramePointerState(D2DClientFrameHitTarget hovered, D2DClientFrameHitTarget pressed);
			void resetCustomClientFramePointerState();

		private:
			HWND m_hwnd;
			D2DHwndHostPtr m_host;
			MessageHandler m_messageHandler;
			bool m_quitOnDestroy;
			bool m_useHwndHost;
			bool m_preProcessMessageHandler;
			bool m_customClientFrame;
			bool m_customClientFrameActive;
			D2DClientFrameHitTarget m_customClientFrameHovered;
			D2DClientFrameHitTarget m_customClientFramePressed;
			std::weak_ptr<D2DClientFrameProvider> m_clientFrameProvider;
		};
	}
}
