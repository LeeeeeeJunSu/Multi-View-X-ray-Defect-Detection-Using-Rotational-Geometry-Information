#pragma once

#include "RigelUI/RgD2DCommand.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelCore/RgHistogram.h"

#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DPixelMapEditor);

		enum class D2DPixelMapType
		{
			LinearPixelMap,
			GammaPixelMap,
			PiecewiseLinearPixelMap
		};

		struct RIGELUI_API D2DPixelMapState
		{
			D2DPixelMapType Type = D2DPixelMapType::LinearPixelMap;
			float WindowMin = 0.0f;
			float WindowMax = 256.0f;
			float Gamma = 1.0f;
			std::vector<RgPoint2f> PiecewisePoints;
		};

		struct D2DPixelMapEditorPMResult;
		struct D2DPixelMapEditorPMState;

		class RIGELUI_API D2DPixelMapEditor : public D2DControl
		{
		public:
			using Self = D2DPixelMapEditor;
			using Pointer = D2DPixelMapEditorPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DPixelMapEditor);

			~D2DPixelMapEditor() override;

			void setPixelMapType(D2DPixelMapType type);
			D2DPixelMapType getPixelMapType() const;

			void setIntensityRange(float minVal, float maxVal);
			float getIntensityRangeMin() const;
			float getIntensityRangeMax() const;

			void setPixelMapState(const D2DPixelMapState& state);
			D2DPixelMapState getPixelMapState() const;
			D2DPixelMapState getPixelMapState(D2DPixelMapType type) const;
			D2DPixelMapState getCurrentPixelMapState() const;

			void setHistogram(HistogramPtr histogram);
			HistogramPtr getHistogram() const;

			void fitImage();

			void setAllowOutsideBoundingBox(bool allow);
			bool getAllowOutsideBoundingBox() const;

			void setUseInternalContextMenu(bool useContextMenu);
			bool getUseInternalContextMenu() const;

			rgba getBackColor() const;
			void setBackColor(rgba color);
			rgba getTextColor() const;
			void setTextColor(rgba color);

			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;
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

			RgFastSignal<void(D2DPixelMapType, D2DPixelMapState)> PixelMapChangedEvent;
			RgFastSignal<void(float, float)> IntensityRangeChangedEvent;
			RgFastSignal<void()> PixelMapEditFinishedEvent;

		protected:
			D2DPixelMapEditor();

		private:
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
				RgPoint2f LastPoint;
			};

			struct PanState
			{
				bool Active = false;
				float LastClientX = 0.0f;
			};

			float viewportWidth() const;
			float viewportHeight() const;
			float viewWidth() const;
			float normalizedToWindow(float normalizedX, float windowMin, float windowMax) const;
			float windowToNormalized(float windowX, float windowMin, float windowMax) const;
			RgPoint2f clientToNormalized(float x, float y) const;
			D2D1_POINT_2F normalizedToClient(const RgPoint2f& point) const;
			float linearWindowMin() const;
			float linearWindowMax() const;
			float gammaWindowMin() const;
			float gammaWindowMax() const;
			float gammaValue() const;
			std::vector<RgPoint2f> piecewiseWindowControlPoints() const;
			float piecewiseCurveYAt(float x) const;
			int findPiecewiseInsertSegment(const RgPoint2f& point, float tolerance) const;
			bool pointOnLinear(const RgPoint2f& point) const;
			bool pointOnGamma(const RgPoint2f& point) const;
			bool pointOnPiecewise(const RgPoint2f& point) const;
			HitResult hitTestPixelMap(float x, float y) const;
			bool insertPiecewisePoint(float x, float y, size_t& insertedIndex);
			bool deletePiecewisePoint(float x, float y);
			bool updateDrag(float x, float y);
			bool updatePan(float x);
			bool zoomAtClientX(float clientX, int wheelDelta, bool horizontal);
			void emitCurrentPixelMapChanged();
			void emitCurrentIntensityRangeChanged();
			float currentWindowMin() const;
			float currentWindowMax() const;
			const D2DPixelMapEditorPMState& state() const;
			bool applyPMResult(const D2DPixelMapEditorPMResult& result);

			struct Impl;
			std::unique_ptr<Impl> m_impl;
			bool m_useInternalContextMenu;
			mutable bool m_suppressNextContextMenu;
			HitResult m_hoverHit;
			DragState m_drag;
			PanState m_pan;
			float m_lastMouseX;
			float m_lastMouseY;
			bool m_hasLastMouse;
		};
	}
}
