#pragma once

#include "RigelUI/RgD2DControl.h"
#include <dwrite.h>
#include <memory>

/**
 * @file RgD2DSpinDragBox.h
 * @brief 정수 값을 spin button과 drag grip으로 조정하는 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DSpinDragBox);

		/**
		 * @brief 정수 값을 표시하고 up/down button, drag, wheel, key로 조정하는 control이다.
		 */
		class RIGELUI_API D2DSpinDragBox : public D2DControl
		{
		public:
			using Self = D2DSpinDragBox;
			using Pointer = D2DSpinDragBoxPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DSpinDragBox);

			~D2DSpinDragBox() override;

			/**
			 * @brief 값 범위를 설정한다.
			 * @param minValue 최소값.
			 * @param maxValue 최대값.
			 */
			void setRange(int minValue, int maxValue);

			/**
			 * @brief 최소값을 반환한다.
			 * @return 최소값.
			 */
			int getMinValue() const;

			/**
			 * @brief 최대값을 반환한다.
			 * @return 최대값.
			 */
			int getMaxValue() const;

			/**
			 * @brief 현재 값을 설정한다.
			 * @param value 새 값.
			 */
			void setValue(int value);

			/**
			 * @brief 현재 값을 반환한다.
			 * @return 현재 값.
			 */
			int getValue() const;

			/**
			 * @brief 증가/감소 step을 설정한다.
			 * @param step step 값.
			 */
			void setStep(int step);

			/**
			 * @brief 증가/감소 step을 반환한다.
			 * @return step 값.
			 */
			int getStep() const;

			/**
			 * @brief 표시 suffix를 설정한다.
			 * @param suffix 값 뒤에 표시할 suffix.
			 */
			void setSuffix(const String& suffix);

			/**
			 * @brief 표시 suffix를 반환한다.
			 * @return suffix 참조.
			 */
			const String& getSuffix() const;

			/**
			 * @brief 표시 값에 더할 offset을 설정한다.
			 * @param offset 표시 offset.
			 */
			void setDisplayOffset(int offset);

			/**
			 * @brief 표시 offset을 반환한다.
			 * @return 표시 offset.
			 */
			int getDisplayOffset() const;

			/**
			 * @brief control desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief drag grip 위치에 맞는 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief drag grip capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief spin button 또는 drag grip mouse down을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief drag grip mouse move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief drag grip mouse up을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief wheel로 값을 조정한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;

			/**
			 * @brief drag/capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief key 입력으로 값을 조정한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 명시 brush 묶음으로 spin drag box를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 * @param mutedBrush muted brush.
			 * @param primaryBrush primary brush.
			 * @param focusedBorderBrush focus border brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* mutedBrush,
				ID2D1Brush* primaryBrush,
				ID2D1Brush* focusedBorderBrush = nullptr) const;

			/**
			 * @brief 현재 theme으로 spin drag box를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/// 값이 변경될 때 발생하는 signal이다.
			RgFastSignal<void(D2DSpinDragBox*)> ValueChangedEvent;

		protected:
			D2DSpinDragBox();

		private:
			enum class HitPart
			{
				None,
				Text,
				Up,
				Grip,
				Down
			};

			HitPart hitPart(float x, float y) const;
			D2D1_RECT_F textBounds() const;
			D2D1_RECT_F spinBounds() const;
			D2D1_RECT_F upBounds() const;
			D2D1_RECT_F gripBounds() const;
			D2D1_RECT_F downBounds() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
