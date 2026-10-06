#pragma once
#include "RigelUI/RgD2DNativeChildWindowControl.h"
#include "RigelViz/RgImageDisplay.h"

#include <functional>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DImageDisplayControl);

		/// @ingroup VizClass
		/// @brief `D2DImageDisplayControl` 클래스는 2D 이미지 표시, 레이어, 그래픽 객체, 사용자 상호작용을 연결하는 중심 표시 클래스입니다.
		/// @details
		/// 입력 이미지와 표시 속성, overlay graphic, interactor를 함께 관리하여 뷰어 화면에서 필요한 렌더링 흐름을 구성합니다.
		class RIGELVIZ_API D2DImageDisplayControl : public D2DNativeChildWindowControl
		{
		public:
			/// @brief `KeyDownHandler` 타입 별칭입니다.
			using KeyDownHandler = std::function<bool(WPARAM)>;
			/// @brief `Self` 타입 별칭입니다.
			using Self = D2DImageDisplayControl;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = D2DImageDisplayControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DImageDisplayControl);

			/// @brief `D2DImageDisplayControl` 객체가 보유한 리소스를 정리합니다.
			~D2DImageDisplayControl();

			/// @brief `setDisplay` 값을 설정합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			void setDisplay(viz::ImageDisplayPtr display);
			/// @brief `getDisplay` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			viz::ImageDisplayPtr getDisplay() const;
			/// @brief `initializeDisplayIfNeeded` 초기화 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool initializeDisplayIfNeeded();
			/// @brief `render` 렌더링 작업을 수행합니다.
			void render();
			/// @brief `notifyRendered` 작업을 수행합니다.
			void notifyRendered();
			/// @brief `cleanUpDisplay` 작업을 수행합니다.
			void cleanUpDisplay();
			/// @brief `setKeyDownHandler` 값을 설정합니다.
			/// @param handler `handler` 인자를 전달합니다.
			void setKeyDownHandler(KeyDownHandler handler);
			/// @brief `handleKeyDown` 작업을 수행합니다.
			/// @param key `key` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool handleKeyDown(WPARAM key) override;

		protected:
			D2DImageDisplayControl();
			void configureChildWindow(D2DWindow& childWindow) override;
			bool onChildWindowCreated(HWND hwnd) override;
			void onChildWindowDestroyed() override;
			bool onChildPaint(LRESULT& result) override;
			bool onChildSize(UINT type, int width, int height, LRESULT& result) override;
			bool onChildEraseBackground(HDC hdc, LRESULT& result) override;

		private:
			RgSize2f currentViewportSize() const;

		private:
			viz::ImageDisplayPtr m_display;
			KeyDownHandler m_keyDownHandler;
			bool m_renderOnNextPaint;
			bool m_hasRenderedContent;
		};
	}
}
