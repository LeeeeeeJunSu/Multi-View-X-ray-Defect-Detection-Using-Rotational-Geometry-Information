#pragma once

#include "RigelUI/RgD2DLayout.h"

#include <dwrite.h>
#include <memory>
#include <vector>

/**
 * @file RgD2DTabControl.h
 * @brief tab header와 선택 content를 표시하는 tab control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DTabControl);
		struct D2DTabControlPMResult;

		/**
		 * @brief tab 하나의 표시 text와 content control이다.
		 */
		struct RIGELUI_API D2DTabItem
		{
			/// tab header text이다.
			String Text;
			/// tab 선택 시 표시할 content control이다.
			D2DControlPtr Content;
		};

		/**
		 * @brief 여러 content control 중 선택된 tab content만 표시하는 panel이다.
		 */
		class RIGELUI_API D2DTabControl : public D2DPanel
		{
		public:
			using Self = D2DTabControl;
			using Pointer = D2DTabControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DTabControl);
			~D2DTabControl() override;

			/**
			 * @brief tab을 모두 제거한다.
			 */
			void clearTabs();

			/**
			 * @brief content 없는 tab을 추가한다.
			 * @param text tab header text.
			 */
			void addTab(const String& text);

			/**
			 * @brief content가 있는 tab을 추가한다.
			 * @param text tab header text.
			 * @param content tab content control.
			 */
			void addTab(const String& text, D2DControlPtr content);

			/**
			 * @brief tab 개수를 반환한다.
			 * @return tab 개수.
			 */
			size_t numberOfTabs() const;

			/**
			 * @brief 지정 index의 tab을 반환한다.
			 * @param index tab index.
			 * @return tab item 참조.
			 */
			const D2DTabItem& getTab(size_t index) const;

			/**
			 * @brief 지정 tab의 content control을 설정한다.
			 * @param index tab index.
			 * @param content 새 content control.
			 * @return 설정에 성공하면 true.
			 */
			bool setTabContent(size_t index, D2DControlPtr content);

			/**
			 * @brief 현재 선택된 tab content를 반환한다.
			 * @return 선택 content. 없으면 nullptr.
			 */
			D2DControlPtr getSelectedContent() const;

			/**
			 * @brief 지정 tab을 선택한다.
			 * @param index 선택할 tab index.
			 * @return 선택에 성공하면 true.
			 */
			bool selectTab(size_t index);

			/**
			 * @brief 선택 tab index를 반환한다.
			 * @return 선택 tab index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedTabIndex() const;

			/**
			 * @brief tab header 높이를 반환한다.
			 * @return header height.
			 */
			float getTabHeaderHeight() const;

			/**
			 * @brief tab header 높이를 설정한다.
			 * @param height header height.
			 */
			void setTabHeaderHeight(float height);

			/**
			 * @brief 최소 tab 너비를 반환한다.
			 * @return 최소 tab width.
			 */
			float getMinTabWidth() const;

			/**
			 * @brief 최소 tab 너비를 설정한다.
			 * @param width 최소 tab width.
			 */
			void setMinTabWidth(float width);

			/**
			 * @brief 지정 좌표의 tab index를 찾는다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param index 찾은 tab index를 받을 출력 값.
			 * @return tab을 찾았으면 true.
			 */
			bool hitTestTab(float x, float y, size_t& index) const;

			/**
			 * @brief 지정 tab의 bounds를 반환한다.
			 * @param index tab index.
			 * @return control 좌표계 tab bounds.
			 */
			RgBox2f getTabBounds(size_t index) const;

			/**
			 * @brief content 영역 bounds를 반환한다.
			 * @return control 좌표계 content bounds.
			 */
			RgBox2f getContentBounds() const;

			/**
			 * @brief tab header와 selected content 기준 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief tab header와 selected content를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief tab header와 selected content를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief mouse down으로 tab 선택 또는 content 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief key 입력을 선택 content에 전달한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key 입력을 선택 content에 전달한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 선택 content에 전달한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief 명시 brush 묶음으로 tab header를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush header fill brush.
			 * @param selectedFillBrush selected tab fill brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 * @param selectedTextBrush selected text brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* selectedFillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* selectedTextBrush) const;

			/// 선택 tab이 변경될 때 발생하는 signal이다.
			RgFastSignal<void(D2DTabControl*)> SelectionChangedEvent;

		protected:
			D2DTabControl();

		private:
			struct Impl;
			D2D1_RECT_F tabBoundsD2D(size_t index) const;
			D2D1_RECT_F contentBoundsD2D() const;
			void syncTabContentVisibility();
			void clearContentFocus(D2DControlPtr content);
			void applyPMResult(const D2DTabControlPMResult& result);

		private:
			std::unique_ptr<Impl> m_impl;
			std::vector<D2DTabItem> m_tabs;
		};
	}
}
