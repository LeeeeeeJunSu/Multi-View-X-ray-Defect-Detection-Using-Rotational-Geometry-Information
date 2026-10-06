#pragma once
#include "RgLineStyle.h"
#include "RgFont.h"


namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `DefaultGraphicProperties` 구조체는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		struct RIGELVIZ_API DefaultGraphicProperties
		{
			/// @brief `LineColor` 값을 저장합니다.
			static rgba	LineColor;
			/// @brief `LnStyle` 값을 저장합니다.
			static LineStyle LnStyle;
			/// @brief `Fill` 값을 저장합니다.
			static bool	Fill;
			/// @brief `FillColor` 값을 저장합니다.
			static rgba	FillColor;
			/// @brief `TrackerColor` 값을 저장합니다.
			static rgba	TrackerColor;
			/// @brief `TrackerSize` 값을 저장합니다.
			static int	TrackerSize;
			/// @brief `FontSize` 값을 저장합니다.
			static int	FontSize;
			/// @brief `BoldFont` 값을 저장합니다.
			static bool	BoldFont;
			/// @brief `ItalicFont` 값을 저장합니다.
			static bool	ItalicFont;
			/// @brief `DisplayLabel` 값을 저장합니다.
			static bool	DisplayLabel;
			/// @brief `LabelConnectionLineColor` 값을 저장합니다.
			static rgba	LabelConnectionLineColor;
			/// @brief `LabelConnectionLineStyle` 값을 저장합니다.
			static LineStyle LabelConnectionLineStyle;
			/// @brief `LabelColor` 값을 저장합니다.
			static rgba	LabelColor;
		};


	}
}
