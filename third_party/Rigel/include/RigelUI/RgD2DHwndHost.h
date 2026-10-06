#pragma once

#include "RigelUI/RgD2DInputInteractor.h"
#include "RigelUI/RgD2DPopupService.h"
#include "RigelUI/RgD2DTooltipService.h"


#include <functional>
#include <memory>

/**
 * @file RgD2DHwndHost.h
 * @brief Win32 HWND와 RigelUI control tree를 연결하는 host를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DHwndHost);

		/**
		 * @brief D2DControl tree를 HWND에 붙여 paint, resize, input, popup, tooltip을 처리하는 bridge이다.
		 *
		 * D2DHwndHost는 Direct2D/DWrite 리소스를 관리하고, Win32 message를 D2DInputInteractor와
		 * D2DRootView로 라우팅한다. control은 HWND를 직접 소유하지 않고 이 host를 통해 그려진다.
		 */
		class RIGELUI_API D2DHwndHost : public Object
		{
		public:
			using Self = D2DHwndHost;
			using Pointer = D2DHwndHostPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DHwndHost);

			/**
			 * @brief HWND subclass와 D2D 리소스를 해제한다.
			 */
			~D2DHwndHost();

			/**
			 * @brief host를 지정 HWND에 연결한다.
			 * @param hwnd 연결할 HWND.
			 */
			void attach(HWND hwnd);

			/**
			 * @brief 연결된 HWND와 subclass 상태를 해제한다.
			 */
			void detach();

			/**
			 * @brief 현재 연결된 HWND를 반환한다.
			 * @return 연결된 HWND. 없으면 nullptr.
			 */
			HWND getHwnd() const;

			/**
			 * @brief 이 host의 parent HWND에서 native child show defer를 시작한다.
			 */
			void beginNativeChildWindowShowDefer();

			/**
			 * @brief 이 host의 parent HWND에서 native child show defer를 종료한다.
			 */
			void endNativeChildWindowShowDefer();

			/**
			 * @brief 이 host의 parent HWND가 native child show defer 중인지 반환한다.
			 * @return defer 중이면 true.
			 */
			bool isNativeChildWindowShowDeferred() const;

			/**
			 * @brief 지정 parent HWND에서 native child show defer를 시작한다.
			 * @param parentHwnd parent HWND.
			 */
			static void beginNativeChildWindowShowDefer(HWND parentHwnd);

			/**
			 * @brief 지정 parent HWND에서 native child show defer를 종료한다.
			 * @param parentHwnd parent HWND.
			 */
			static void endNativeChildWindowShowDefer(HWND parentHwnd);

			/**
			 * @brief 지정 parent HWND가 native child show defer 중인지 반환한다.
			 * @param parentHwnd parent HWND.
			 * @return defer 중이면 true.
			 */
			static bool isNativeChildWindowShowDeferred(HWND parentHwnd);

			/**
			 * @brief 연결된 HWND를 subclass하여 message를 host로 전달한다.
			 * @return subclass에 성공하면 true.
			 */
			bool subclassWindow();

			/**
			 * @brief HWND subclass를 해제하고 이전 window proc을 복원한다.
			 */
			void unsubclassWindow();

			/**
			 * @brief 현재 subclass 상태를 반환한다.
			 * @return subclass 중이면 true.
			 */
			bool isSubclassed() const;

			/**
			 * @brief root control을 설정한다.
			 * @param control 표시할 root control.
			 */
			void setRootControl(D2DControlPtr control);

			/**
			 * @brief 현재 root control을 반환한다.
			 * @return root control. 없으면 nullptr.
			 */
			D2DControlPtr getRootControl() const;

			/**
			 * @brief root view 객체를 반환한다.
			 * @return D2DRootView.
			 */
			D2DRootViewPtr getRootView() const;

			/**
			 * @brief popup service를 반환한다.
			 * @return popup service 포인터. host lifetime 동안 유효하다.
			 */
			D2DPopupService* getPopupService() const;

			/**
			 * @brief Win32 message를 paint/resize/input/popup 처리 경로로 분배한다.
			 * @param hwnd message HWND.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result 처리 결과를 받을 값.
			 * @return 처리 상태.
			 */
			D2DMessageResult processMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

			/**
			 * @brief 입력 관련 Win32 message를 control tree에 라우팅한다.
			 * @param hwnd message HWND.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result 처리 결과를 받을 값.
			 * @return 처리 상태.
			 */
			D2DMessageResult routeInputMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

			/**
			 * @brief mouse capture를 요청한다.
			 * @return capture를 얻었으면 true.
			 */
			bool requestMouseCapture();

			/**
			 * @brief mouse capture를 해제한다.
			 */
			void releaseMouseCapture();

			/**
			 * @brief mouse capture 보유 여부를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool hasMouseCapture() const;

			/**
			 * @brief message를 처리하고 bool 형태로 처리 여부를 반환한다.
			 * @param hwnd message HWND.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result 처리 결과를 받을 값.
			 * @return message를 처리했으면 true.
			 */
			bool handleMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

			/**
			 * @brief root control tree를 paint한다.
			 * @return paint에 성공하면 true.
			 */
			bool paint();

			/**
			 * @brief draw 직전 callback을 실행한 뒤 paint한다.
			 * @param beforeDrawCallback draw 직전에 호출할 callback.
			 * @return paint에 성공하면 true.
			 */
			bool paintWithCallback(std::function<void(const D2DRenderContext&)> beforeDrawCallback);

			/**
			 * @brief layout 전/paint 전 callback을 실행한 뒤 paint한다.
			 * @param beforeLayoutCallback layout 직전에 호출할 callback.
			 * @param beforeDrawCallback draw 직전에 호출할 callback.
			 * @return paint에 성공하면 true.
			 */
			bool paintWithCallbacks(
				std::function<void(const D2DRenderContext&)> beforeLayoutCallback,
				std::function<void(const D2DRenderContext&)> beforeDrawCallback);

			/**
			 * @brief render target 크기를 변경하고 root bounds를 갱신한다.
			 * @param width HWND client 영역의 물리 픽셀 width.
			 * @param height HWND client 영역의 물리 픽셀 height.
			 * @return resize에 성공하면 true.
			 */
			bool resize(UINT width, UINT height);

			/**
			 * @brief 연결 HWND를 invalidation한다.
			 */
			void invalidate();

			/**
			 * @brief Direct2D/DWrite 리소스를 준비한다.
			 * @return 리소스 준비에 성공하면 true.
			 */
			bool ensureD2DResources();

			/**
			 * @brief Direct2D/DWrite 리소스를 해제한다.
			 */
			void discardD2DResources();

			/**
			 * @brief 현재 render context를 반환한다.
			 * @return D2DRenderContext.
			 */
			D2DRenderContext getRenderContext() const;

			/**
			 * @brief host 전체에 적용할 base theme을 설정한다.
			 * @param theme base theme brush 묶음.
			 */
			void setBaseTheme(const D2DTheme& theme);

			/**
			 * @brief host 전체에 적용할 base theme preset을 설정한다.
			 * @param preset 적용할 theme preset.
			 * @return preset이 유효하고 적용됐으면 true.
			 */
			bool setBaseThemePreset(D2DThemePreset preset);

			/**
			 * @brief base theme override를 제거한다.
			 */
			void clearBaseTheme();

			/**
			 * @brief base theme override 존재 여부를 반환한다.
			 * @return base theme이 있으면 true.
			 */
			bool hasBaseTheme() const;

			/**
			 * @brief 현재 base theme override를 반환한다.
			 * @return base theme.
			 */
			D2DTheme getBaseTheme() const;

		protected:
			D2DHwndHost();

		private:
			struct Resources;

			struct BaseThemeBrush
			{
				bool HasColor = false;
				D2D1_COLOR_F Color = {};
			};

			struct BaseThemeSnapshot
			{
				BaseThemeBrush BackgroundBrush;
				BaseThemeBrush PanelBrush;
				BaseThemeBrush HeaderBrush;
				BaseThemeBrush RowBrush;
				BaseThemeBrush AlternateRowBrush;
				BaseThemeBrush HoverBrush;
				BaseThemeBrush SelectedBrush;
				BaseThemeBrush BorderBrush;
				BaseThemeBrush TextBrush;
				BaseThemeBrush MutedTextBrush;
				BaseThemeBrush FocusedBorderBrush;
				BaseThemeBrush PrimaryBrush;
				BaseThemeBrush SecondaryBrush;
				BaseThemeBrush SuccessBrush;
				BaseThemeBrush DangerBrush;
				BaseThemeBrush DisabledBrush;
				BaseThemeBrush WhiteBrush;
				BaseThemeBrush DisabledForegroundBrush;
			};

			static LRESULT CALLBACK subclassWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			LRESULT handleSubclassMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
			LRESULT callPreviousWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) const;
			void updateDpi(UINT dpiX, UINT dpiY);
			float getDpiScaleX() const;
			float getDpiScaleY() const;
			void updateRootBounds();
			void layoutRoot();
			void updateAnimationTimer();
			void syncComboBoxPopup();
			void applyBaseThemeSnapshot(const BaseThemeSnapshot& snapshot);

		private:
			HWND m_hwnd;
			WNDPROC m_previousWndProc;
			D2DRootViewPtr m_rootView;
			D2DInputInteractorPtr m_inputInteractor;
			std::unique_ptr<D2DPopupService> m_popupService;
			std::unique_ptr<D2DTooltipService> m_tooltipService;
			std::unique_ptr<Resources> m_resources;
			bool m_subclassed;
			bool m_hasBaseTheme;
			BaseThemeSnapshot m_baseTheme;
		};
	}
}
