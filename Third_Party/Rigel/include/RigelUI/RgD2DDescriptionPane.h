#pragma once

#include "RigelUI/RgD2DControl.h"

#include <memory>

/**
 * @file RgD2DDescriptionPane.h
 * @brief 여러 줄 설명을 접힘 상태와 확장 상태로 표시하는 공용 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DDescriptionPane);

		namespace detail
		{
			struct D2DDescriptionPaneBrushes;
			class D2DDescriptionPaneAccess;
		}

		/**
		 * @brief 긴 설명을 세 줄로 접어 표시하고 필요하면 확장·스크롤하는 control이다.
		 *
		 * text가 접힘 영역을 넘을 때만 chevron과 keyboard focus를 활성화한다.
		 * 확장 후에도 남는 overflow는 내부 세로 scrollbar로 탐색한다.
		 */
		class RIGELUI_API D2DDescriptionPane : public D2DControl
		{
		public:
			using Self = D2DDescriptionPane;
			using Pointer = D2DDescriptionPanePtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DDescriptionPane);

			~D2DDescriptionPane() override;

			/**
			 * @brief 표시할 설명 text를 설정한다.
			 * @param text 표시할 설명.
			 */
			void setText(const String& text);

			/**
			 * @brief 현재 설명 text를 반환한다.
			 * @return 설명 text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief 설명 text를 비운다.
			 */
			void clearText();

			D2D1_SIZE_F measure(
				const D2DRenderContext& context,
				D2D1_SIZE_F availableSize) const override;
			void draw(const D2DRenderContext& context) const override;
			bool handleMouseDown(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleMouseWheelAt(
				float x,
				float y,
				int wheelDelta,
				bool horizontal) override;
			bool handleKeyDown(WPARAM key) override;
			bool cancelPointerState() override;
			bool isMouseCaptureActive() const override;
			D2DControlCursor getCursor(float x, float y) const override;

			/// chevron, scrollbar, wheel 또는 keyboard interaction 시작 시 발생한다.
			RgFastSignal<void(D2DDescriptionPane*)> InteractionStartedEvent;

		protected:
			D2DDescriptionPane();

		private:
			void drawCore(
				ID2D1RenderTarget* renderTarget,
				IDWriteFactory* writeFactory,
				IDWriteTextFormat* textFormat,
				const detail::D2DDescriptionPaneBrushes& brushes) const;

			struct Impl;
			std::unique_ptr<Impl> m_impl;

			friend class detail::D2DDescriptionPaneAccess;
		};
	}
}
