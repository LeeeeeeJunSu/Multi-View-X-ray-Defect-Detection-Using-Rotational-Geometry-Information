#pragma once

#include "RigelUI/RgD2DControl.h"

#include <dwrite.h>
#include <memory>

/**
 * @file RgD2DMessageBoxArea.h
 * @brief 상태/검증 메시지를 표시하는 message area control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DMessageBoxArea);

		/**
		 * @brief panel 내부에 간단한 message box 형태의 안내 문구를 표시하는 control이다.
		 */
		class RIGELUI_API D2DMessageBoxArea : public D2DControl
		{
		public:
			using Self = D2DMessageBoxArea;
			using Pointer = D2DMessageBoxAreaPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DMessageBoxArea);

			~D2DMessageBoxArea() override;

			/**
			 * @brief 표시할 message를 설정한다.
			 * @param message 표시할 message.
			 */
			void setMessage(const String& message);

			/**
			 * @brief 현재 message를 반환한다.
			 * @return message 참조.
			 */
			const String& getMessage() const;

			/**
			 * @brief message를 비운다.
			 */
			void clearMessage();

			/**
			 * @brief message 표시 크기를 기준으로 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief 현재 theme으로 message box area를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief 명시 brush 묶음으로 message box area를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param fillBrush fill brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* fillBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush) const;

		protected:
			D2DMessageBoxArea();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
