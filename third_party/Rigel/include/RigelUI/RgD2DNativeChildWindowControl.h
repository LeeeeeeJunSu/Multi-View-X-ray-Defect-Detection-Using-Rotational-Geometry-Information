#pragma once

/**
 * @file RgD2DNativeChildWindowControl.h
 * @brief D2D 컨트롤 수명주기 안에서 native child window를 생성하고 배치하는 컨트롤을 정의한다.
 */

#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DWindow.h"

#include <memory>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DNativeChildWindowControl);

		/**
		 * @brief 자체 child HWND를 생성해 RigelUI 레이아웃 영역에 맞게 관리하는 컨트롤이다.
		 *
		 * D2DNativeChildWindowControl은 D2DWindow 기반 child window를 필요 시 생성하고,
		 * 부모 HWND에 attach/detach하며, 컨트롤의 arrange 결과를 native window bounds와
		 * 표시 상태에 반영한다. D2D 기반 레이아웃 위에 GDI/Win32/외부 렌더러 기반 뷰를
		 * 호스팅해야 할 때 상속 지점으로 사용되며, protected hook을 통해 child window 생성,
		 * paint, size, user message 처리를 확장할 수 있다.
		 */
		class RIGELUI_API D2DNativeChildWindowControl : public D2DControl
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DNativeChildWindowControl;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DNativeChildWindowControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DNativeChildWindowControl);

			/**
			 * @brief child window를 분리하고 컨트롤을 소멸한다.
			 */
			~D2DNativeChildWindowControl();

			/**
			 * @brief 부모 HWND에 native child window를 attach한다.
			 * @param parentHwnd child window의 부모 HWND이다.
			 * @return attach에 성공하면 true이다.
			 */
			virtual bool attachToParent(HWND parentHwnd);
			/**
			 * @brief 현재 부모 HWND에서 native child window를 detach한다.
			 */
			virtual void detachFromParent();
			/**
			 * @brief 생성된 child HWND를 반환한다.
			 * @return child window 핸들이다.
			 */
			HWND getChildHwnd() const;
			/**
			 * @brief child window 객체를 반환한다.
			 * @return child window 포인터이다.
			 */
			D2DWindowPtr getChildWindow() const;
			/**
			 * @brief child window class name을 설정한다.
			 * @param className 생성할 child window의 class name이다.
			 */
			void setChildClassName(const String& className);
			/**
			 * @brief child window class name을 반환한다.
			 * @return class name 참조이다.
			 */
			const String& getChildClassName() const;
			/**
			 * @brief attach 시 child window를 자동 생성할지 설정한다.
			 * @param enabled true이면 필요할 때 child window를 자동 생성한다.
			 */
			void setAutoCreate(bool enabled);
			/**
			 * @brief child window 자동 생성 여부를 반환한다.
			 * @return 자동 생성이면 true이다.
			 */
			bool getAutoCreate() const;

			/**
			 * @brief 사용 가능한 영역에서 필요한 크기를 계산한다.
			 * @param context 렌더링 컨텍스트이다.
			 * @param availableSize 사용 가능한 크기이다.
			 * @return 원하는 크기이다.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			/**
			 * @brief 컨트롤의 최종 배치 영역을 설정하고 child HWND bounds를 적용한다.
			 * @param bounds 배치 영역이다.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DNativeChildWindowControl();
			virtual void configureChildWindow(D2DWindow& childWindow);
			virtual bool onChildWindowCreated(HWND hwnd);
			virtual void onChildWindowDestroyed();
			virtual bool onChildPaint(LRESULT& result);
			virtual bool onChildSize(UINT type, int width, int height, LRESULT& result);
			virtual bool onChildEraseBackground(HDC hdc, LRESULT& result);
			virtual bool onChildUserMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);
			void applyChildWindowBounds() const;

		private:
			class ChildWindow;
			bool ensureChildWindow();
			void handleChildWindowCreated(HWND hwnd);
			void handleChildWindowDestroyed(HWND hwnd);
			void resetAppliedChildWindowState() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
