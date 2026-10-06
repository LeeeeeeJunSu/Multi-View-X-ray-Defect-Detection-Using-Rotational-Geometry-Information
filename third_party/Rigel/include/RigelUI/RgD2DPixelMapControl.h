#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelCore/RgHistogram.h"

#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DPixelMapControl);
		struct D2DPixelMapControlPMResult;

		enum class D2DPixelMapControlType
		{
			LinearPixelMap,
			GammaPixelMap,
			PiecewiseLinearPixelMap
		};

		struct RIGELUI_API D2DPixelMapControlState
		{
			D2DPixelMapControlType Type = D2DPixelMapControlType::LinearPixelMap;
			float IntensityMin = 0.0f;
			float IntensityMax = 256.0f;
			float LinearWindowMin = 0.0f;
			float LinearWindowMax = 256.0f;
			float GammaWindowMin = 0.0f;
			float GammaWindowMax = 256.0f;
			float Gamma = 1.0f;
			float PiecewiseWindowMin = 0.0f;
			float PiecewiseWindowMax = 256.0f;
			std::vector<RgPoint2f> PiecewisePoints;
			HistogramPtr Histogram;
			bool AllowOutsideBoundingBox = true;
			float ViewMinX = -0.04f;
			float ViewMaxX = 1.04f;
			float VerticalWindowMargin = 0.6363636f;
			bool BodyHighlight = false;
			int HighlightedHandleIndex = -1;
			rgba BackColor = rgba(0, 0, 0, 255);
			rgba TextColor = rgba(255, 255, 255, 255);
			rgba LineColor = rgba(200, 0, 0, 255);
			rgba FillColor = rgba(97, 98, 100, 100);
			rgba HistogramLineColor = rgba(160, 160, 160, 255);
			rgba HistogramFillColor = rgba(97, 98, 100, 100);
		};

		class RIGELUI_API D2DPixelMapControl : public D2DControl
		{
		public:
			using Self = D2DPixelMapControl;
			using Pointer = D2DPixelMapControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DPixelMapControl);

			~D2DPixelMapControl() override;

			void setPixelMapType(D2DPixelMapControlType type);
			D2DPixelMapControlType getPixelMapType() const;

			void setIntensityRange(float minVal, float maxVal);
			float getIntensityRangeMin() const;
			float getIntensityRangeMax() const;

			void setLinearWindow(float minVal, float maxVal);
			void setGammaWindow(float minVal, float maxVal, float gamma);
			void setPiecewiseWindow(float minVal, float maxVal, const std::vector<RgPoint2f>& points);

			void setPixelMapState(const D2DPixelMapControlState& state);
			D2DPixelMapControlState getPixelMapState() const;
			D2DPixelMapControlState getCurrentPixelMapState() const;

			void setHistogram(HistogramPtr histogram);
			HistogramPtr getHistogram() const;

			void fitImage();

			void setAllowOutsideBoundingBox(bool allow);
			bool getAllowOutsideBoundingBox() const;
			void setUseInternalContextMenu(bool useContextMenu);
			bool getUseInternalContextMenu() const;
			bool consumeSuppressNextContextMenu() const;

			void setViewRange(float minX, float maxX);
			float getViewRangeMin() const;
			float getViewRangeMax() const;

			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void draw(const D2DRenderContext& context) const override;
			D2DControlCursor getCursor(float x, float y) const override;
			bool isMouseCaptureActive() const override;
			bool handleMouseDown(float x, float y) override;
			bool handleRightMouseDown(float x, float y) override;
			bool handleMiddleMouseDown(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleRightMouseUp(float x, float y) override;
			bool handleMiddleMouseUp(float x, float y) override;
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;
			bool cancelPointerState() override;
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const override;

			RgFastSignal<void(D2DPixelMapControlType, D2DPixelMapControlState)> PixelMapStateChangedEvent;
			RgFastSignal<void(float, float)> IntensityRangeChangedEvent;
			RgFastSignal<void()> PixelMapEditFinishedEvent;

		protected:
			D2DPixelMapControl();

		private:
			D2DPixelMapControlState normalizedState(const D2DPixelMapControlState& state) const;
			void emitStateChanged();
			void emitCurrentIntensityRangeChanged();
			bool setStateIfChanged(const D2DPixelMapControlState& state, bool emitIntensityRange);
			float currentWindowMin() const;
			float currentWindowMax() const;
			float viewWidth() const;
			float normalizedXFromWindow(float value, float minVal, float maxVal) const;
			float windowXFromNormalized(float value, float minVal, float maxVal) const;
			RgPoint2f clientToNormalized(float x, float y) const;
			float linearNormalizedMin() const;
			float linearNormalizedMax() const;
			float gammaNormalizedMin() const;
			float gammaNormalizedMax() const;
			float gammaHalfNormalized() const;
			std::vector<RgPoint2f> normalizedPiecewisePoints() const;
			float piecewiseCurveYAt(float x) const;
			bool pointOnLinear(const RgPoint2f& point) const;
			bool pointOnGamma(const RgPoint2f& point) const;
			bool pointOnPiecewise(const RgPoint2f& point) const;
			int findPiecewiseInsertSegment(const RgPoint2f& point, float tolerance) const;
			void setHoverHighlight(int handleIndex, bool bodyHighlight);
			void clearHoverHighlight();

			enum class HitKind
			{
				None,
				MinHandle,
				MaxHandle,
				GammaHandle,
				Body,
				PiecewiseHandle,
				PiecewiseSegment
			};

			struct HitResult
			{
				HitKind Kind = HitKind::None;
				size_t Index = 0;
			};

			struct DragState
			{
				bool Active = false;
				HitResult Hit;
				RgPoint2f LastPoint = rgPoint2f(0.0f, 0.0f);
			};

			struct PanState
			{
				bool Active = false;
				float LastClientX = 0.0f;
			};

			HitResult hitTestPixelMap(float x, float y) const;
			bool insertPiecewisePoint(float x, float y, size_t& insertedIndex);
			bool deletePiecewisePoint(float x, float y);
			bool updateDrag(float x, float y);
			bool updatePan(float x);
			D2DPixelMapControlState& state();
			const D2DPixelMapControlState& state() const;
			void applyPMResult(const D2DPixelMapControlPMResult& result);

			struct Impl;
			std::unique_ptr<Impl> m_impl;
			HitResult m_hoverHit;
			DragState m_drag;
			PanState m_pan;
			float m_lastMouseX = 0.0f;
			float m_lastMouseY = 0.0f;
			bool m_hasLastMouse = false;
			bool m_useInternalContextMenu = false;
			mutable bool m_suppressNextContextMenu = false;
		};
	}
}
