#pragma once

#include "RigelUI/RgD2DControl.h"

#include <dwrite.h>
#include <memory>

/**
 * @file RgD2DButton.h
 * @brief 텍스트 버튼 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DButton);

		/**
		 * @brief 텍스트를 표시하고 click event를 발생시키는 기본 button control이다.
		 *
		 * D2DButton은 hover/pressed/disabled visual state를 사용하고, mouse 또는 Space/Enter
		 * key 입력으로 ClickedEvent를 발생시킨다.
		 */
		class RIGELUI_API D2DButton : public D2DControl
		{
		public:
			using Self = D2DButton;
			using Pointer = D2DButtonPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DButton);

			~D2DButton() override;

			/**
			 * @brief button 표시 text를 설정한다.
			 * @param text 표시할 문자열.
			 */
			void setText(const String& text);

			/**
			 * @brief button 표시 text를 반환한다.
			 * @return text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief button corner radius를 설정한다.
			 * @param radius corner radius.
			 */
			void setCornerRadius(float radius);

			/**
			 * @brief button corner radius를 반환한다.
			 * @return corner radius.
			 */
			float getCornerRadius() const;

			/**
			 * @brief legacy mouse down helper이다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return press가 시작되었으면 true.
			 */
			bool mouseDown(float x, float y);

			/**
			 * @brief legacy mouse up helper이다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return click이 발생했으면 true.
			 */
			bool mouseUp(float x, float y);

			/**
			 * @brief hover 상태를 설정한다.
			 * @param hovered hover 상태이면 true.
			 */
			void setHovered(bool hovered);

			/**
			 * @brief button text 기준 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief 현재 theme으로 button을 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief mouse down 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief mouse move 입력으로 hover 상태를 갱신한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 상태가 변경되었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up 입력을 처리하고 필요 시 click을 발생시킨다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief Space/Enter key 입력으로 click을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 명시 brush 묶음으로 button을 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param normalFillBrush normal fill brush.
			 * @param hoverFillBrush hover fill brush.
			 * @param pressedFillBrush pressed fill brush.
			 * @param disabledFillBrush disabled fill brush.
			 * @param textBrush text brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* normalFillBrush,
				ID2D1Brush* hoverFillBrush,
				ID2D1Brush* pressedFillBrush,
				ID2D1Brush* disabledFillBrush,
				ID2D1Brush* textBrush) const;

			/// button click 시 발생하는 signal이다.
			RgFastSignal<void(D2DButton*)> ClickedEvent;

		protected:
			D2DButton();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
