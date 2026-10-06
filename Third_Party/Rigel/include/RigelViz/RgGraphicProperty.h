#pragma once
#include "RgLineStyle.h"



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `GraphicProperty` 구조체는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		struct RIGELVIZ_API GraphicProperty : public Object
		{
			/// @brief `GraphicProperty` 객체를 생성합니다.
			GraphicProperty();


			/// @brief `GraphicProperty` 객체를 생성합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			GraphicProperty(const GraphicProperty& rhs);

			/// @brief `GraphicProperty` 객체가 보유한 리소스를 정리합니다.
			~GraphicProperty();


			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GraphicProperty operator=(const GraphicProperty& rhs);


			/// @brief `operator==` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator==(const GraphicProperty& rhs) const;


			/// @brief `operator!=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator!=(const GraphicProperty& rhs) const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicProperty& rhs);

			/// @brief `m_ID` 값을 저장합니다.
			long m_ID;
			/// @brief `m_lineColor` 값을 저장합니다.
			rgba m_lineColor;
			/// @brief `m_lineStyle` 값을 저장합니다.
			LineStyle m_lineStyle;
			/// @brief `m_selected` 값을 저장합니다.
			bool m_selected;
			/// @brief `m_interactive` 값을 저장합니다.
			bool m_interactive;
			/// @brief `m_moveable` 값을 저장합니다.
			bool m_moveable;
			/// @brief `m_selectable` 값을 저장합니다.
			bool m_selectable;
			/// @brief `m_resizable` 값을 저장합니다.
			bool m_resizable;
			/// @brief `m_visible` 값을 저장합니다.
			bool m_visible;
			/// @brief `m_showID` 값을 저장합니다.
			bool m_showID;
			/// @brief `m_showAnnotation` 값을 저장합니다.
			bool m_showAnnotation;
			/// @brief `m_showName` 값을 저장합니다.
			bool m_showName;
			/// @brief `m_showBoundingBox` 값을 저장합니다.
			bool m_showBoundingBox;
			/// @brief `m_fill` 값을 저장합니다.
			bool m_fill;
			/// @brief `m_drawLine` 값을 저장합니다.
			bool m_drawLine;
			/// @brief `m_fillColor` 값을 저장합니다.
			rgba m_fillColor;
			/// @brief `m_selectedSpaceName` 값을 저장합니다.
			String m_selectedSpaceName;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicProperty, rg::Object, 0);
