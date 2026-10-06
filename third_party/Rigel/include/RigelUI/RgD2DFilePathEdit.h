#pragma once

#include "RigelUI/RgD2DTextBox.h"

#include <memory>

/**
 * @file RgD2DFilePathEdit.h
 * @brief 경로 text box와 browse button을 결합한 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DFilePathEdit);

		/**
		 * @brief D2DTextBox 오른쪽에 browse button 영역을 추가한 file path edit control이다.
		 *
		 * browse button 클릭 시 BrowseRequestedEvent를 발생시키며, 실제 파일 대화상자 표시는
		 * 외부 client가 처리한다.
		 */
		class RIGELUI_API D2DFilePathEdit : public D2DTextBox
		{
		public:
			using Self = D2DFilePathEdit;
			using Pointer = D2DFilePathEditPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DFilePathEdit);

			~D2DFilePathEdit() override;

			/**
			 * @brief browse button 너비를 설정한다.
			 * @param width button width.
			 */
			void setBrowseButtonWidth(float width);

			/**
			 * @brief browse button 너비를 반환한다.
			 * @return button width.
			 */
			float getBrowseButtonWidth() const;

			/**
			 * @brief text 영역 bounds를 반환한다.
			 * @return control 좌표계 text bounds.
			 */
			RgBox2f getTextBounds() const;

			/**
			 * @brief browse button 영역 bounds를 반환한다.
			 * @return control 좌표계 button bounds.
			 */
			RgBox2f getBrowseButtonBounds() const;

			/**
			 * @brief 지정 좌표가 browse button 안인지 검사한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return button 안이면 true.
			 */
			bool hitTestBrowseButton(float x, float y) const;

			/**
			 * @brief browse button 영역을 제외하고 caret index를 계산한다.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param x control 좌표계 X.
			 * @return caret index.
			 */
			size_t hitTestCaretIndex(IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat, float x) const override;

			/**
			 * @brief text box와 browse button을 포함한 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief 현재 theme으로 file path edit를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief text 영역 focus 또는 browse button click을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief 명시 brush 묶음으로 file path edit를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param focusedBorderBrush focus border brush.
			 * @param textBrush text brush.
			 * @param placeholderBrush placeholder brush.
			 * @param caretBrush caret brush.
			 * @param browseFillBrush browse button fill brush.
			 * @param browseTextBrush browse button text brush.
			 * @param selectionBrush selection brush.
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
				ID2D1Brush* browseFillBrush,
				ID2D1Brush* browseTextBrush,
				ID2D1Brush* selectionBrush = nullptr) const;

			/// browse button이 클릭될 때 발생하는 signal이다.
			RgFastSignal<void(D2DFilePathEdit*)> BrowseRequestedEvent;

		protected:
			D2DFilePathEdit();
			D2D1_RECT_F getTextRect() const override;

		private:
			D2D1_RECT_F textBoundsD2D() const;
			D2D1_RECT_F browseButtonBoundsD2D() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
