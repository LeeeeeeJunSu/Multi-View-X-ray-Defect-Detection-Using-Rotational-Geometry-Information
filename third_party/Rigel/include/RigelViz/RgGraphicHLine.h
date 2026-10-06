#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgLineSegment.hpp"





namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicHLine);

		/// @ingroup VizClass
		/// @brief `GraphicHLine` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicHLine : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Length, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicHLine;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicHLinePtr;


			rgClassNameMacro(GraphicHLine);


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHLinePtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHLinePtr New(const RgPoint2f& pt1, const RgPoint2f& pt2);


			/// @brief `New` 작업을 수행합니다.
			/// @param x1 `x1` 인자를 전달합니다.
			/// @param y1 `y1` 인자를 전달합니다.
			/// @param x2 `x2` 인자를 전달합니다.
			/// @param y2 `y2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHLinePtr New(float x1, float y1, float x2, float y2);

		public:
			/// @brief `GraphicHLine` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicHLine();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicHLinePtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicHLine* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicHLinePtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicHLine* rhs) const;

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


		public:


			/// @brief `getPoint1` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPoint1();


			/// @brief `setPoint1` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint1(const RgPoint2f& val);


			/// @brief `setPoint1` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setPoint1(float x, float y);


			/// @brief `getPoint2` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getPoint2();


			/// @brief `setPoint2` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPoint2(const RgPoint2f& val);


			/// @brief `setPoint2` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setPoint2(float x, float y);


			/// @brief `length` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float length() const;


			/// @brief `center` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f center() const;


			/// @brief `getMinX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinX() const;


			/// @brief `getMaxX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxX() const;


			/// @brief `getGeometry` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineSegment<float, 2> getGeometry() const;


			/// @brief `getMinVLine` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineSegment<float, 2> getMinVLine() const;


			/// @brief `getMaxVLine` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineSegment<float, 2> getMaxVLine() const;

		public:


			/// @brief `getMaximumBoundingBox` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgBox2f& getMaximumBoundingBox() const;


			/// @brief `setMaximumBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMaximumBoundingBox(const RgBox2f& val);

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			GraphicHLine();


			GraphicHLine(const RgPoint2f& p1, const RgPoint2f& p2);


			GraphicHLine(float x1, float y1, float x2, float y2);

		private:
			RgPoint2f m_pt1;
			RgPoint2f m_pt2;
			RgBox2f m_maximumBox;
		};

	}
}

rgRegisterSerializableClass(rg::viz::GraphicHLine, rg::viz::GraphicObject, 0);
