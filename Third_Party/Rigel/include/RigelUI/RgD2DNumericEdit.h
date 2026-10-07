#pragma once

#include "RigelUI/RgD2DTextBox.h"

#include <memory>

/**
 * @file RgD2DNumericEdit.h
 * @brief 숫자 전용 text edit와 spin/drag 조정 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DNumericEdit);

		/**
		 * @brief D2DNumericEdit가 처리할 숫자 값 종류이다.
		 */
		enum class D2DNumericEditValueType
		{
			/// 정수 값이다.
			Integer,
			/// 부동소수점 값이다.
			Float
		};

		/**
		 * @brief TextBox 기반 숫자 입력 control이다.
		 *
		 * 범위 clamp, step, 단위 text, spin button, drag 조정을 지원하며 값 변경/commit signal을
		 * 발생시킨다.
		 */
		class RIGELUI_API D2DNumericEdit : public D2DTextBox
		{
		public:
			using Self = D2DNumericEdit;
			using Pointer = D2DNumericEditPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DNumericEdit);

			~D2DNumericEdit() override;

			/**
			 * @brief 숫자 값 종류를 설정한다.
			 * @param valueType Integer 또는 Float.
			 */
			void setValueType(D2DNumericEditValueType valueType);

			/**
			 * @brief 숫자 값 종류를 반환한다.
			 * @return 현재 값 종류.
			 */
			D2DNumericEditValueType getValueType() const;

			/**
			 * @brief 입력 가능한 숫자 범위를 설정한다.
			 * @param minimumValue 최소값.
			 * @param maximumValue 최대값.
			 */
			void setRange(double minimumValue, double maximumValue);

			/**
			 * @brief 최소값을 반환한다.
			 * @return 최소값.
			 */
			double getMinimumValue() const;

			/**
			 * @brief 최대값을 반환한다.
			 * @return 최대값.
			 */
			double getMaximumValue() const;

			/**
			 * @brief 증가/감소 step을 설정한다.
			 * @param step step 값.
			 */
			void setStep(double step);

			/**
			 * @brief 증가/감소 step을 반환한다.
			 * @return step 값.
			 */
			double getStep() const;

			/**
			 * @brief 값 뒤에 표시할 단위 text를 설정한다.
			 * @param unitText 단위 문자열.
			 */
			void setUnitText(const String& unitText);

			/**
			 * @brief 단위 text를 반환한다.
			 * @return 단위 text 참조.
			 */
			const String& getUnitText() const;

			/**
			 * @brief 표시 값에 더할 offset을 설정한다.
			 * @param offset 표시 offset.
			 */
			void setDisplayOffset(double offset);

			/**
			 * @brief 표시 offset을 반환한다.
			 * @return 표시 offset.
			 */
			double getDisplayOffset() const;

			/**
			 * @brief spin button 표시 여부를 설정한다.
			 * @param visible spin button을 표시하면 true.
			 */
			void setSpinButtonsVisible(bool visible);

			/**
			 * @brief spin button 표시 여부를 반환한다.
			 * @return 표시 중이면 true.
			 */
			bool getSpinButtonsVisible() const;

			/**
			 * @brief drag 조정 사용 여부를 설정한다.
			 * @param enabled drag 조정을 사용하면 true.
			 */
			void setDragAdjustEnabled(bool enabled);

			/**
			 * @brief drag 조정 사용 여부를 반환한다.
			 * @return 사용 중이면 true.
			 */
			bool getDragAdjustEnabled() const;

			/**
			 * @brief step 하나에 대응하는 drag pixel 수를 설정한다.
			 * @param pixels step당 pixel 수.
			 */
			void setDragPixelsPerStep(float pixels);

			/**
			 * @brief step 하나에 대응하는 drag pixel 수를 반환한다.
			 * @return step당 pixel 수.
			 */
			float getDragPixelsPerStep() const;

			/**
			 * @brief numeric 값을 설정한다.
			 * @param value 새 값.
			 */
			void setValue(double value);

			/**
			 * @brief numeric 값을 반환한다.
			 * @param fallback text parsing 실패 시 반환할 값.
			 * @return numeric 값.
			 */
			double getValue(double fallback = 0.0) const;

			/**
			 * @brief integer 값으로 반환한다.
			 * @param fallback text parsing 실패 시 반환할 값.
			 * @return integer 값.
			 */
			int getIntValue(int fallback = 0) const;

			/**
			 * @brief float 값으로 반환한다.
			 * @param fallback text parsing 실패 시 반환할 값.
			 * @return float 값.
			 */
			float getFloatValue(float fallback = 0.0f) const;

			/**
			 * @brief 현재 text가 유효한 숫자인지 반환한다.
			 * @return 유효하면 true.
			 */
			bool isTextValid() const;

			/**
			 * @brief 문자를 numeric input으로 허용할지 검사한다.
			 * @param ch 검사할 문자.
			 * @return 허용하면 true.
			 */
			bool acceptsChar(wchar_t ch) const;

			/**
			 * @brief 허용된 numeric 문자를 삽입한다.
			 * @param ch 삽입할 문자.
			 */
			void insertChar(wchar_t ch) override;

			/**
			 * @brief 값을 step만큼 증가시킨다.
			 */
			void increment();

			/**
			 * @brief 값을 step만큼 감소시킨다.
			 */
			void decrement();

			/**
			 * @brief spin 영역을 포함한 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief spin/drag 영역 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief spin drag capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief text 또는 spin 영역 mouse down을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief spin drag mouse move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief spin drag mouse up을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief wheel로 값을 step만큼 조정한다.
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
			 * @brief numeric editing key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief numeric 규칙에 맞는 문자 입력만 base TextBox에 전달한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief 현재 theme으로 numeric edit를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief 명시 brush 묶음으로 numeric edit를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param focusedBorderBrush focus border brush.
			 * @param textBrush text brush.
			 * @param placeholderBrush placeholder brush.
			 * @param caretBrush caret brush.
			 * @param selectionBrush selection brush.
			 * @param spinBorderBrush spin border brush.
			 * @param spinIconBrush spin icon brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteFactory* writeFactory,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* focusedBorderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* placeholderBrush,
				ID2D1Brush* caretBrush,
				ID2D1Brush* selectionBrush,
				ID2D1Brush* spinBorderBrush,
				ID2D1Brush* spinIconBrush) const;

			/// 값이 변경될 때 발생하는 signal이다.
			RgFastSignal<void(D2DNumericEdit*)> ValueChangedEvent;
			/// 값 편집이 commit될 때 발생하는 signal이다.
			RgFastSignal<void(D2DNumericEdit*)> ValueCommittedEvent;

		protected:
			D2DNumericEdit();
			D2D1_RECT_F getTextRect() const override;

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
			D2D1_RECT_F spinBounds() const;
			D2D1_RECT_F upBounds() const;
			D2D1_RECT_F gripBounds() const;
			D2D1_RECT_F downBounds() const;
			bool applyDelta(double delta);
			void syncPMText() const;
			void applyPMText();
			void notifyValueChanged();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
