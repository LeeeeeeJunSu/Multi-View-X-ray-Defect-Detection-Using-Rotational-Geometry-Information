#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgLineSegment.hpp"




namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicParallelLine);
		/// @ingroup VizClass
		/// @brief `GraphicParallelLine` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicParallelLine : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `MeasureID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum MeasureID { Length, Ratio, NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicParallelLine;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicParallelLinePtr;


			rgClassNameMacro(GraphicParallelLine);


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicParallelLinePtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param baseLinePt1 `baseLinePt1` 인자를 전달합니다.
			/// @param baseLinePt2 `baseLinePt2` 인자를 전달합니다.
			/// @param perpendicularPt `perpendicularPt` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicParallelLinePtr New(const RgPoint2f& baseLinePt1, const RgPoint2f& baseLinePt2, const RgPoint2f& perpendicularPt);

		public:
			/// @brief `GraphicParallelLine` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicParallelLine();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicParallelLinePtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicParallelLine* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicParallelLinePtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicParallelLine* rhs) const;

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


			/// @brief `setBaseLinePoint1` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBaseLinePoint1(const rg::Point<float, 2>& val);


			/// @brief `getBaseLinePoint1` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const rg::Point<float, 2>& getBaseLinePoint1() const;


			/// @brief `setBaseLinePoint2` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBaseLinePoint2(const rg::Point<float, 2>& val);


			/// @brief `getBaseLinePoint2` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const rg::Point<float, 2>& getBaseLinePoint2() const;


			/// @brief `setPerpendicularPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPerpendicularPoint(const rg::Point<float, 2>& val);


			/// @brief `getPerpendicularPoint` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const rg::Point<float, 2>& getPerpendicularPoint() const;


			/// @brief `setBaseLine` 값을 설정합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			void setBaseLine(const rg::Point<float, 2>& pt1, const rg::Point<float, 2>& pt2);


			/// @brief `setBaseLine` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBaseLine(const rg::LineSegment<float, 2>& val);


			/// @brief `getBaseLine` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const rg::LineSegment<float, 2>& getBaseLine() const;


			/// @brief `getPerpendicularFootPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rg::Point<float, 2> getPerpendicularFootPoint() const;


			/// @brief `getCenterOfPerpendicular` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rg::Point<float, 2> getCenterOfPerpendicular() const;


			/// @brief `getCenterOfBaseline` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rg::Point<float, 2> getCenterOfBaseline() const;


			/// @brief `length` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float length() const;


			/// @brief `ratio` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float ratio() const;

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


			/// @brief `valid` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool valid() const;


			/// @brief `valid` 작업을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool valid(uint idx) const;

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
			GraphicParallelLine();


			GraphicParallelLine(const RgPoint2f& baseLinePt1, const RgPoint2f& baseLinePt2, const RgPoint2f& perpendicularPt);


		private:
			LineSegment<float, 2> m_baseLine;
			Point<float, 2> m_perpendicularPt;
			bool m_valid[2];
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicParallelLine, rg::viz::GraphicObject, 0);
