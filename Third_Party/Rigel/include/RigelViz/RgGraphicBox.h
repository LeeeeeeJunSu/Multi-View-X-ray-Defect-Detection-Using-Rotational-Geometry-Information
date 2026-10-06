#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgBox.hpp"





namespace rg
{

	namespace viz
	{
		rgPointerDeclaration(GraphicBox);
		/// @ingroup VizClass
		/// @brief `GraphicBox` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicBox : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Width, Height, Area, Perimeter ,NumOfMeasureItem};

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicBox;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicBoxPtr;


			rgClassNameMacro(GraphicBox);


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New(const RgBox2i& box);


			/// @brief `New` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New(const RgBox2f& box);


			/// @brief `New` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New(const RgPoint2f& pt1, const RgPoint2f& pt2);


			/// @brief `New` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New(const RgPoint2f& pt, const RgSize2f& size);


			/// @brief `New` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param w `w` 인자를 전달합니다.
			/// @param h `h` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicBoxPtr New(float x, float y, float w, float h);

		public:


			/// @brief `getGeometry` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getGeometry() const;


			/// @brief `boundingBox` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& boundingBox() const;


			/// @brief `getMin` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getMin() const;


			/// @brief `getMax` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getMax() const;


			/// @brief `getMinX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinX() const;


			/// @brief `getMinY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinY() const;


			/// @brief `getMaxX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxX() const;


			/// @brief `getMaxY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxY() const;


			/// @brief `getPoint1` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPoint1() const;


			/// @brief `setPoint1` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint1(const RgPoint2f& val);


			/// @brief `getPoint2` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPoint2() const;


			/// @brief `setPoint2` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint2(const RgPoint2f& val);


			/// @brief `setPoint1` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setPoint1(float x, float y);


			/// @brief `setPoint2` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setPoint2(float x, float y);


			/// @brief `setPointX` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPointX(int id, float val);


			/// @brief `setPointY` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPointY(int id, float val);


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

		public:


			/// @brief `getLength` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getLength() const;


			/// @brief `getArea` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getArea() const;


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

		public:


			/// @brief `getMaximumBoundingBox` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getMaximumBoundingBox() const;


			/// @brief `setMaximumBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMaximumBoundingBox(const RgBox2f& val);

		public:
			/// @brief `GraphicBox` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicBox();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicBoxPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicBox* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicBoxPtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicBox* rhs) const;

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

			/// @brief `getManipulatorResizePolicy` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicManipulatorSnapPolicy getManipulatorResizePolicy(int handleId) const override;

			/// @brief `constrainManipulatorResizePoint` 작업을 수행합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param inputPoint `inputPoint` 좌표 값을 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f constrainManipulatorResizePoint(
				int handleId,
				const RgPoint2f& inputPoint,
				bool shiftPressed) const override;

			/// @brief `getManipulatorHandleCursor` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param localToDeviceTransform `localToDeviceTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			ManipulatorCursorType getManipulatorHandleCursor(
				int handleId,
				const RgMatrix3x3f& localToDeviceTransform) const override;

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
			RgPoint2f getAnnotationReferencePoint() const override;
			RgPoint2f getAnnotationAnchor(const RgPoint2f& labelPoint) const override;

		protected:


			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

			DrawingViewDependence getDrawingViewDependence() const override;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		protected:
			GraphicBox();


			GraphicBox(const RgBox2i& box);


			GraphicBox(const RgBox2f& box);


			GraphicBox(const RgPoint2f& pt1, const RgPoint2f& pt2);


			GraphicBox(const RgPoint2f& pt, const RgSize2f& sz);

		protected:
			RgPoint2f m_pt1, m_pt2;
			RgBox2f m_data;
			RgBox2f m_maximumBox;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicBox, rg::viz::GraphicObject, 0);
