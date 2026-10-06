#pragma once
#include "RgGraphicObject.h"
#include <vector>

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(WidgetPiecewiseLinearPixelMap);

		/// @ingroup VizClass
		/// @brief `WidgetPiecewiseLinearPixelMap` 클래스는 영상 표시를 위한 pixel mapping과 window/level 변환을 관리하는 클래스입니다.
		/// @details
		/// 원본 픽셀 값을 화면 색상 범위로 변환하는 LUT와 조절 지점을 보관하여 표시 대비를 제어합니다.
		class RIGELVIZ_API WidgetPiecewiseLinearPixelMap : public GraphicObject
		{
		public:
			/// @brief `SfIntensityBoundChanged` 값을 저장합니다.
			static const uint SfIntensityBoundChanged = 0x00001000;

			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { WindowMin, WindowMax, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = WidgetPiecewiseLinearPixelMap;
			rgClassNameMacro(WidgetPiecewiseLinearPixelMap);
			rgNewMacro(WidgetPiecewiseLinearPixelMap);

			/// @brief `New` 작업을 수행합니다.
			/// @param boundingBox `boundingBox` 인자를 전달합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static WidgetPiecewiseLinearPixelMapPtr New(const RgBox2f& boundingBox, float minVal, float maxVal);
			/// @brief `New` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static WidgetPiecewiseLinearPixelMapPtr New(float minVal, float maxVal);

		public:
			/// @brief `getWindowBoundsMin` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowBoundsMin() const;
			/// @brief `getWindowBoundsMax` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWindowBoundsMax() const;
			/// @brief `setWindowBounds` 값을 설정합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void setWindowBounds(float minVal, float maxVal);

			/// @brief `getAllowOutsideBoundingBox` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getAllowOutsideBoundingBox() const;
			/// @brief `setAllowOutsideBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAllowOutsideBoundingBox(bool val);

			/// @brief `getBoundingBox` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getBoundingBox() const;

			/// @brief `getControlPoints` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const std::vector<RgPoint2f>& getControlPoints() const;
			/// @brief `getWindowControlPoints` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::vector<RgPoint2f> getWindowControlPoints() const;
			/// @brief `setWindowControlPoints` 값을 설정합니다.
			/// @param points `points` 좌표 값을 전달합니다.
			void setWindowControlPoints(const std::vector<RgPoint2f>& points);
			/// @brief `insertHandleOnCurve` 작업을 수행합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool insertHandleOnCurve(const RgPoint2f& point, float tolerance);
			/// @brief `removeHandle` 대상 객체를 제거합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool removeHandle(int id);

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			WidgetPiecewiseLinearPixelMapPtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const WidgetPiecewiseLinearPixelMap* rhs);
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const WidgetPiecewiseLinearPixelMapPtr rhs) const;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const WidgetPiecewiseLinearPixelMap* rhs) const;

		public:
			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `getManipulatorMovePolicy` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorMovePolicy() const override;
			/// @brief `getManipulatorResizePolicy` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorResizePolicy(int handleId) const override;
			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;
			/// @brief `numberOfHandles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numberOfHandles() const override;
			/// @brief `getHandlePosition` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getHandlePosition(int id) const override;
			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandlePosition(int id, const RgPoint2f& val) override;
			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;
			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param cmdColl `cmdColl` 인자를 전달합니다.
			/// @param annProp `annProp` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;
			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			/// @brief `getPropertyDescriptors` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::vector<GraphicPropertyDescriptor> getPropertyDescriptors() const override;
			/// @brief `readProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readProperty(int id, GraphicPropertyValue& value) const override;
			/// @brief `writeProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool writeProperty(int id, const GraphicPropertyValue& value) override;

		private:
			WidgetPiecewiseLinearPixelMap();
			WidgetPiecewiseLinearPixelMap(const RgBox2f& box, float minVal, float maxVal);

			float clampY(float val) const;
			float curveYAt(float x) const;
			int findInsertSegment(const RgPoint2f& point, float tolerance) const;
			void normalizeAndSortPoints();

		private:
			RgBox2f m_boundingBox;
			float m_windowMin;
			float m_windowMax;
			bool m_allowOutsideBoundingBox;
			std::vector<RgPoint2f> m_points;
		};
	}
}
