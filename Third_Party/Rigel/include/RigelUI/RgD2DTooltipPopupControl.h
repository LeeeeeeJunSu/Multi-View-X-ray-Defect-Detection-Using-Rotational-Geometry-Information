#pragma once

#include "RigelUI/RgD2DControl.h"

#include <memory>

/**
 * @file RgD2DTooltipPopupControl.h
 * @brief tooltip popup HWND 안에 표시할 간단한 text control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DTooltipPopupControl);

		/**
		 * @brief tooltip text를 측정하고 그리는 popup content control이다.
		 */
		class RIGELUI_API D2DTooltipPopupControl : public D2DControl
		{
		public:
			using Self = D2DTooltipPopupControl;
			using Pointer = D2DTooltipPopupControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DTooltipPopupControl);

			~D2DTooltipPopupControl() override;

			/**
			 * @brief tooltip text를 설정한다.
			 * @param text 표시할 tooltip text.
			 */
			void setText(const String& text);

			/**
			 * @brief tooltip text를 반환한다.
			 * @return tooltip text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief tooltip text에 필요한 popup 크기를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief tooltip background와 text를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

		protected:
			D2DTooltipPopupControl();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
