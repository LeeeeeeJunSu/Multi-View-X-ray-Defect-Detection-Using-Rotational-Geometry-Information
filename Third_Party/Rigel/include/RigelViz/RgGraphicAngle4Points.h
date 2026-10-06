#pragma once
#include "RgGraphicObject.h"
#include <cereal/access.hpp>
#include "RigelCore/RgLineSegment.hpp"

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicAngle4Points);

		/// @ingroup VizClass
		/// @brief `GraphicAngle4Points` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicAngle4Points : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Angle, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicAngle4Points;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicAngle4PointsPtr;
			/// @brief `LineType` 타입 별칭입니다.
			using LineType = LineSegment<float, 2>;

			rgClassNameMacro(GraphicAngle4Points);

			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicAngle4PointsPtr New();

			/// @brief `New` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @param pt3 `pt3` 인자를 전달합니다.
			/// @param pt4 `pt4` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicAngle4PointsPtr New(const RgPoint2f& pt1, const RgPoint2f& pt2, const RgPoint2f& pt3, const RgPoint2f& pt4);

		public:
			/// @brief `getPoint` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPoint(uint idx) const;

			/// @brief `setPoint` 값을 설정합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint(uint idx, const RgPoint2f& val);

			/// @brief `valid` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool valid() const;

			/// @brief `valid` 작업을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool valid(uint idx) const;

			/// @brief `getLine1` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineType getLine1() const;

			/// @brief `getLine2` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineType getLine2() const;

			/// @brief `getIntersectionPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getIntersectionPoint() const;

			/// @brief `getAngleInDegree` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getAngleInDegree() const;

			/// @brief `getAngleInRadian` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getAngleInRadian() const;

			/// @brief `setExtensionHintRatio` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setExtensionHintRatio(float val);

			/// @brief `getExtensionHintRatio` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getExtensionHintRatio() const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicAngle4PointsPtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicAngle4Points* rhs);

			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicAngle4PointsPtr rhs) const;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicAngle4Points* rhs) const;

		public:
			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;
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

		public:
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
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

			DrawingViewDependence getDrawingViewDependence() const override;
			RgPoint2f getAnnotationPoint() const;
			RgPoint2f getNearestPointOnLine1ToIntersection() const;
			RgPoint2f getNearestPointOnLine2ToIntersection() const;
			bool hasValidIntersection() const;

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

			void printSelf(std::wostream& os, Indent indent) const override;

		public:
			/// @brief `GraphicAngle4Points` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicAngle4Points();

		private:
			GraphicAngle4Points();
			GraphicAngle4Points(const RgPoint2f& pt1, const RgPoint2f& pt2, const RgPoint2f& pt3, const RgPoint2f& pt4);

		private:
			RgPoint2f m_pt[4];
			bool m_valid[4];
			float m_extensionHintRatio;

			mutable bool m_validAngle;
			mutable float m_angle;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicAngle4Points, rg::viz::GraphicObject, 0);
