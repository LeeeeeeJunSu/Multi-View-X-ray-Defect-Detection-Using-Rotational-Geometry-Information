#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgLineSegment.hpp"



namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(GraphicArrow);
		/// @ingroup VizClass
		/// @brief `GraphicArrow` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicArrow : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Length, Position, NumOfMeasureItem };
			/// @ingroup VizEnum
			/// @brief `ArrowheadType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum ArrowheadType {ClosedArrow, OpenedArrow};

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicArrow;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicArrowPtr;


			rgClassNameMacro(GraphicArrow);


			rgNewMacro(Self);


			/// @brief `New` 작업을 수행합니다.
			/// @param from `from` 인자를 전달합니다.
			/// @param to `to` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicArrowPtr New(const RgPoint2f& from, const RgPoint2f& to);


			/// @brief `New` 작업을 수행합니다.
			/// @param from `from` 인자를 전달합니다.
			/// @param vec `vec` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicArrowPtr New(const RgPoint2f& from, const RgVec2f& vec);


			/// @brief `New` 작업을 수행합니다.
			/// @param from_x1 `from_x1` 인자를 전달합니다.
			/// @param from_y1 `from_y1` 인자를 전달합니다.
			/// @param to_x2 `to_x2` 인자를 전달합니다.
			/// @param to_y2 `to_y2` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicArrowPtr New(float from_x1, float from_y1, float to_x2, float to_y2);

		public:
			/// @brief `GraphicArrow` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicArrow();

		public:


			/// @brief `getFromPoint` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getFromPoint()const;


			/// @brief `setFromPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setFromPoint(const RgPoint2f& val);


			/// @brief `getToPoint` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& getToPoint()const;


			/// @brief `setToPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setToPoint(const RgPoint2f& val);


			/// @brief `length` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float length() const;


			/// @brief `getCenter` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getCenter() const;


			/// @brief `boundingBox` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f boundingBox() const;


			/// @brief `getBaseWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBaseWidth() const;


			/// @brief `setBaseWidth` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBaseWidth(float val);


			/// @brief `getVertexThetaInDegree` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getVertexThetaInDegree() const;


			/// @brief `setVertexThetaInDegree` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setVertexThetaInDegree(float val);


			/// @brief `getArrowheadShape` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			ArrowheadType getArrowheadShape() const;


			/// @brief `setArrowheadShape` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setArrowheadShape(ArrowheadType val);

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicArrowPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicArrow* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicArrowPtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicArrow* rhs) const;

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

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			GraphicArrow();


			GraphicArrow(const RgPoint2f& from, const RgPoint2f& to);


			GraphicArrow(const RgPoint2f& from, const RgVec2f& vec);


			GraphicArrow(float from_x1, float from_y1, float to_x2, float to_y2);

		private:
			LineSegment<float, 2> m_data;
			float	m_arrowBaseWidth;
			float	m_arrowVertexTheta;
			ArrowheadType m_arrowheadShape;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicArrow, rg::viz::GraphicObject, 0);
