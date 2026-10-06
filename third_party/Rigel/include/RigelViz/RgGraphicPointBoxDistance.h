#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgBox.hpp"







namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(GraphicPointBoxDistance);
		/// @ingroup VizClass
		/// @brief `GraphicPointBoxDistance` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicPointBoxDistance : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Width, Height, PointBoxDistance, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicPointBoxDistance;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicPointBoxDistancePtr;


			rgClassNameMacro(GraphicPointBoxDistance);


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicPointBoxDistancePtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicPointBoxDistancePtr New(const RgPoint2f& point, const RgBox2f& box);


			/// @brief `New` 작업을 수행합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @param box_pt1 `box_pt1` 인자를 전달합니다.
			/// @param box_pt2 `box_pt2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicPointBoxDistancePtr New(const RgPoint2f& point, const RgPoint2f& box_pt1, const RgPoint2f& box_pt2);


			/// @brief `New` 작업을 수행합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @param box_pt `box_pt` 인자를 전달합니다.
			/// @param box_size `box_size` 크기 또는 길이 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicPointBoxDistancePtr New(const RgPoint2f& point, const RgPoint2f& box_pt, const RgSize2f& box_size);


			/// @brief `New` 작업을 수행합니다.
			/// @param point_x `point_x` 좌표 값을 전달합니다.
			/// @param point_y `point_y` 좌표 값을 전달합니다.
			/// @param box_x `box_x` 인자를 전달합니다.
			/// @param box_y `box_y` 인자를 전달합니다.
			/// @param box_w `box_w` 인자를 전달합니다.
			/// @param box_h `box_h` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicPointBoxDistancePtr New(float point_x, float point_y, float box_x, float box_y, float box_w, float box_h);

		public:


			/// @brief `getGeometry` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getGeometry() const;


			/// @brief `boundingBox` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& boundingBox() const;


			/// @brief `getPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getPoint() const;


			/// @brief `setPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint(const RgPoint2f& val);


			/// @brief `getBoxMin` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getBoxMin() const;


			/// @brief `getBoxMax` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getBoxMax() const;


			/// @brief `getBoxMinX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBoxMinX() const;


			/// @brief `getBoxMinY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBoxMinY() const;


			/// @brief `getBoxMaxX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBoxMaxX() const;


			/// @brief `getBoxMaxY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBoxMaxY() const;


			/// @brief `getBoxPoint1` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getBoxPoint1() const;


			/// @brief `setBoxPoint1` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoxPoint1(const RgPoint2f& val);


			/// @brief `getBoxPoint2` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getBoxPoint2() const;


			/// @brief `setBoxPoint2` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoxPoint2(const RgPoint2f& val);


			/// @brief `setBoxPoint1` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setBoxPoint1(float x, float y);


			/// @brief `setBoxPoint2` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setBoxPoint2(float x, float y);


			/// @brief `setBoxPointX` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoxPointX(int id, float val);


			/// @brief `setBoxPointY` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBoxPointY(int id, float val);


			/// @brief `setRect` 값을 설정합니다.
			/// @param minX `minX` 인자를 전달합니다.
			/// @param minY `minY` 인자를 전달합니다.
			/// @param maxX `maxX` 인자를 전달합니다.
			/// @param maxY `maxY` 인자를 전달합니다.
			void setRect(float minX, float minY, float maxX, float maxY);


			/// @brief `empty` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool empty() const;
			/// @brief `makeEmpty` 작업을 수행합니다.
			void makeEmpty();


			/// @brief `getDistanceResolutionMM` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getDistanceResolutionMM() const;

			/// @brief `setDistanceResolutionMM` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDistanceResolutionMM(float val);

		public:


			/// @brief `getWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getWidth() const;


			/// @brief `setWidth` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setWidth(float val);


			/// @brief `getHeight` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getHeight() const;


			/// @brief `setHeight` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHeight(float val);


			/// @brief `getCenter` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCenter() const;


			/// @brief `setCenter` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setCenter(const RgPoint2f& val);


			/// @brief `getDistance` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getDistance() const;


		public:


			/// @brief `getMaximumBoundingBox` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getMaximumBoundingBox() const;


			/// @brief `setMaximumBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMaximumBoundingBox(const RgBox2f& val);

		public:
			/// @brief `GraphicPointBoxDistance` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicPointBoxDistance();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicPointBoxDistancePtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicPointBoxDistance* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicPointBoxDistancePtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicPointBoxDistance* rhs) const;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;


			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;

		public:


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

			/// @brief `resetPointPosition` 작업을 수행합니다.
			void resetPointPosition();

		public:


			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;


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


			void setOffset(const RgVec2f& vec);




		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		protected:
			GraphicPointBoxDistance();


			GraphicPointBoxDistance(const RgPoint2f& point, const RgBox2f& box);


			GraphicPointBoxDistance(const RgPoint2f& point, const RgPoint2f& box_pt1, const RgPoint2f& box_pt2);


			GraphicPointBoxDistance(const RgPoint2f& point, const RgPoint2f& box_pt, const RgSize2f& box_sz);

		private:
			void retifyPointPosition(const RgPoint2f& oldPosition);

		protected:
			RgPoint2f m_boxPt1, m_boxPt2;
			RgVec2f m_offset;
			RgBox2f m_data;
			RgBox2f m_maximumBox;
			bool m_axisAlignedDistance;
			bool m_pointRectSync;
			float m_distanceResolutionMM;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicPointBoxDistance, rg::viz::GraphicObject, 0);
