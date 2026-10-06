#pragma once

#include "RigelUI/RgD2DControl.h"

#include <dwrite.h>
#include <memory>

/**
 * @file RgD2DCheckBox.h
 * @brief 체크 상태와 label text를 표시하는 checkbox control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DCheckBox);

		/**
		 * @brief bool 상태를 표시하고 토글할 수 있는 checkbox control이다.
		 */
		class RIGELUI_API D2DCheckBox : public D2DControl
		{
		public:
			using Self = D2DCheckBox;
			using Pointer = D2DCheckBoxPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DCheckBox);

			~D2DCheckBox() override;

			/**
			 * @brief checkbox label text를 설정한다.
			 * @param text 표시할 문자열.
			 */
			void setText(const String& text);

			/**
			 * @brief checkbox label text를 반환한다.
			 * @return text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief checked 상태를 설정한다.
			 * @param checked checked 상태이면 true.
			 */
			void setChecked(bool checked);

			/**
			 * @brief checked 상태를 반환한다.
			 * @return checked 상태이면 true.
			 */
			bool isChecked() const;

			/**
			 * @brief checked 상태를 토글한다.
			 */
			void toggle();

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
			 * @return 상태 변경이 발생했으면 true.
			 */
			bool mouseUp(float x, float y);

			/**
			 * @brief checkbox desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief 현재 theme으로 checkbox를 렌더링한다.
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
			 * @brief mouse up 입력을 처리하고 필요 시 checked 상태를 토글한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief Space key 입력으로 checked 상태를 토글한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 명시 brush 묶음으로 checkbox를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush checkbox fill brush.
			 * @param borderBrush checkbox border brush.
			 * @param checkBrush check mark brush.
			 * @param textBrush label text brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* checkBrush,
				ID2D1Brush* textBrush) const;

			/// checked 상태가 변경될 때 발생하는 signal이다.
			RgFastSignal<void(D2DCheckBox*)> CheckedChangedEvent;

		protected:
			D2DCheckBox();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			float m_boxSize;
		};
	}
}
