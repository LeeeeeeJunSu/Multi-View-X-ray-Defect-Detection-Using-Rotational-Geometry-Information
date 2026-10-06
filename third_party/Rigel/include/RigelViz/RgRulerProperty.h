#pragma once


namespace rg
{
	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `XTickPosition` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum XTickPosition { Top, Bottom };
		/// @ingroup VizEnum
		/// @brief `YTickPosition` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum YTickPosition { Left, Right };

		/// @ingroup VizClass
		/// @brief `RulerProperty` 클래스는 표시와 그래픽 객체의 스타일 또는 속성을 보관하는 클래스입니다.
		/// @details
		/// 색상, 선 모양, 글꼴, 측정 단위처럼 화면 표현에 필요한 값을 한 곳에서 관리합니다.
		class RulerProperty
		{
		public:
			/// @brief `RulerProperty` 객체를 생성합니다.
			RulerProperty();
			/// @brief `RulerProperty` 객체가 보유한 리소스를 정리합니다.
			~RulerProperty();

		public:
			/// @brief `SpaceName` 값을 저장합니다.
			rg::String SpaceName;
			/// @brief `GridColor` 값을 저장합니다.
			rg::ColorTable GridColor;
			/// @brief `XTickPos` 값을 저장합니다.
			XTickPosition XTickPos;
			/// @brief `YTickPos` 값을 저장합니다.
			YTickPosition YTickPos;
		};
	}
}
