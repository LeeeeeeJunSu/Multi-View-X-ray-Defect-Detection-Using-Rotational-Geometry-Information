#pragma once

#include "RigelUI/RgD2DControl.h"

#include <memory>

/**
 * @file RgD2DSlider.h
 * @brief Horizontal Direct2D slider control.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DSlider);

		class RIGELUI_API D2DSlider : public D2DControl
		{
		public:
			using Self = D2DSlider;
			using Pointer = D2DSliderPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DSlider);

			~D2DSlider() override;

			void setRange(double minimumValue, double maximumValue);
			double getMinimumValue() const;
			double getMaximumValue() const;

			void setStep(double step);
			double getStep() const;

			void setValue(double value);
			double getValue() const;

			void setShowTrackFill(bool show);
			bool getShowTrackFill() const;

			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			D2DControlCursor getCursor(float x, float y) const override;
			bool isMouseCaptureActive() const override;
			bool handleMouseDown(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool cancelPointerState() override;
			bool handleKeyDown(WPARAM key) override;
			void draw(const D2DRenderContext& context) const override;

			RgFastSignal<void(D2DSlider*)> ValueChangedEvent;
			RgFastSignal<void(D2DSlider*)> ValueCommittedEvent;

		protected:
			D2DSlider();

		private:
			bool applyPMResult(bool handled, bool valueChanged, bool valueCommitted);
			float thumbRadius() const;
			float trackStart() const;
			float trackEnd() const;
			float thumbCenterX() const;
			D2D1_RECT_F trackRect() const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
