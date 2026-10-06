#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgImage.h"

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicPlot1D);

		/// @ingroup VizClass
		/// @brief `GraphicPlot1D` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicPlot1D : public GraphicObject
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicPlot1D;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicPlot1DPtr;

			rgClassNameMacro(GraphicPlot1D);
			rgNewMacro(Self);

		public:
			/// @brief `GraphicPlot1D` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicPlot1D();

			/// @brief `setImage` 값을 설정합니다.
			/// @param image `image` 이미지 객체 또는 이미지 데이터를 전달합니다.
			void setImage(BufferedImage<1>::Pointer image);
			/// @brief `getPlotData` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			Image<float, 1>::Pointer getPlotData() const;
			/// @brief `setHoverPhysicalPoint` 값을 설정합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setHoverPhysicalPoint(const RgPoint2f& point);
			/// @brief `clearHover` 상태나 collection을 초기화합니다.
			void clearHover();
			/// @brief `hasHover` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool hasHover() const;
			/// @brief `getHoverX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getHoverX() const;
			/// @brief `getHoverY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getHoverY() const;
			/// @brief `getMinX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinX() const;
			/// @brief `getMaxX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxX() const;
			/// @brief `getMinY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinY() const;
			/// @brief `getMaxY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaxY() const;

			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicPlot1DPtr copy() const;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;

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
			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform) const override;
			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform) const override;
			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.

		private:
			GraphicPlot1D();

			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;
			void copyOf(const GraphicPlot1D* rhs);

		private:
			Image<float, 1>::Pointer m_plotData;
			float m_origin;
			float m_spacing;
			float m_minValue;
			float m_maxValue;
			int m_hoverIndex;
			rgba m_tickColor;
			rgba m_tickLabelColor;
			rgba m_plotColor;
			rgba m_hoverColor;
		};
	}
}
