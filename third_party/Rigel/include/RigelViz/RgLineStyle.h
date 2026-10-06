#pragma once



namespace rg
{

	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `LineStyleConstants` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum LineStyleConstants
		{
			LineStyleSolid, ///< LineStyleSolid 옵션을 의미합니다.
			LineStyleDashed, ///< LineStyleDashed 옵션을 의미합니다.
			LineStyleDotted, ///< LineStyleDotted 옵션을 의미합니다.
			LineStyleDashDot, ///< LineStyleDashDot 옵션을 의미합니다.
			LineStyleCount ///< LineStyleCount 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `LineStyle` 클래스는 표시와 그래픽 객체의 스타일 또는 속성을 보관하는 클래스입니다.
		/// @details
		/// 색상, 선 모양, 글꼴, 측정 단위처럼 화면 표현에 필요한 값을 한 곳에서 관리합니다.
		class RIGELVIZ_API LineStyle
		{
		public:
			/// @brief `LineStyle` 객체를 생성합니다.
			LineStyle();


			/// @brief `LineStyle` 객체를 생성합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			LineStyle(const LineStyle& rhs);



			/// @brief `LineStyle` 객체를 생성합니다.
			/// @param style `style` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			LineStyle(LineStyleConstants style, float width);


			/// @brief `LineStyle` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			LineStyle(float width);

			/// @brief `LineStyle` 객체가 보유한 리소스를 정리합니다.
			~LineStyle();


			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			LineStyle& operator=(const LineStyle& rhs);

		public:


			/// @brief `Width` 값을 저장합니다.
			__declspec(property(get = getWidth, put = setWidth))	float Width;


			/// @brief `Style` 값을 저장합니다.
			__declspec(property(get = getStyle, put = setStyle))	LineStyleConstants Style;


			/// @brief `getWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float	getWidth() const;


			/// @brief `setWidth` 값을 설정합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			void	setWidth(float width);


			/// @brief `getStyle` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineStyleConstants getStyle() const;


			/// @brief `setStyle` 값을 설정합니다.
			/// @param style `style` 인자를 전달합니다.
			void	setStyle(LineStyleConstants style);


			/// @brief `getMinimumLineWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMinimumLineWidth() const;
			/// @brief `getMaximumLineWidth` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaximumLineWidth() const;

			/// @brief `serialize` 작업을 수행합니다.
			/// @param archive `archive` 인자를 전달합니다.
			template <typename Archive>
			inline void serialize(Archive& archive)
			{
				archive(
					rgMakeNvp2("Style", m_style),
					rgMakeNvp2("Width", m_width),
					rgMakeNvp2("UseScreenLineWidth", m_useScreenLineWidth)
				);
			}

		public:
			/// @brief `MinimumLineWidth` 값을 저장합니다.
			const static float MinimumLineWidth;
			/// @brief `MaximumLineWidth` 값을 저장합니다.
			const static float MaximumLineWidth;
			/// @brief `m_style` 값을 저장합니다.
			LineStyleConstants m_style;
			/// @brief `m_width` 값을 저장합니다.
			float m_width;
			/// @brief `m_useScreenLineWidth` 값을 저장합니다.
			bool m_useScreenLineWidth;
		};

		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param ls `ls` 인자를 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::ostream& operator<<(std::ostream& os, const LineStyle& ls);
		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param ls `ls` 인자를 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::wostream& operator<<(std::wostream& os, const LineStyle& ls);


		/// @ingroup VizFunction
		/// @brief `operator==` 연산자 동작을 수행합니다.
		/// @param lhs `lhs` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
		RIGELVIZ_API bool operator==(const LineStyle& lhs, const LineStyle& rhs);


		/// @ingroup VizFunction
		/// @brief `operator!=` 연산자 동작을 수행합니다.
		/// @param lhs `lhs` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
		RIGELVIZ_API bool operator!=(const LineStyle& lhs, const LineStyle& rhs);
	}
}
