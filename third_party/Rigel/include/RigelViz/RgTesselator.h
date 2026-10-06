#pragma once



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `TessellatedPrimitives` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		struct RIGELVIZ_API TessellatedPrimitives
		{
			/// @brief `TessellatedPrimitives` 객체를 생성합니다.
			TessellatedPrimitives();
			/// @brief `TessellatedPrimitives` 객체를 생성합니다.
			/// @param type `type` 인자를 전달합니다.
			TessellatedPrimitives(PrimitiveTypes type);
			/// @brief `TessellatedPrimitives` 객체를 생성합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			TessellatedPrimitives(const TessellatedPrimitives& rhs);
			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			TessellatedPrimitives& operator=(const TessellatedPrimitives& rhs);
			/// @brief `size` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t size() const { return m_points.size(); }
			/// @brief `operator[]` 연산자 동작을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgPoint2f& operator[](int idx) const { return m_points[idx]; }
			/// @brief `operator[]` 연산자 동작을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			RgPoint2f& operator[](int idx) { return m_points[idx]; }

			/// @brief `m_type` 값을 저장합니다.
			PrimitiveTypes m_type;
			/// @brief `m_points` 값을 저장합니다.
			std::vector<RgPoint2f> m_points;
		};
		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::ostream & operator<<(std::ostream & os, const TessellatedPrimitives& val);
		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::wostream & operator<<(std::wostream & os, const TessellatedPrimitives& val);




		/// @ingroup VizClass
		/// @brief `Tesselator` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class RIGELVIZ_API Tesselator
		{
		public:
			/// @brief `processPolygon` 작업을 수행합니다.
			/// @param polygon `polygon` 인자를 전달합니다.
			/// @param output `output` 인자를 전달합니다.
			static void processPolygon(const std::vector<RgPoint2f>& polygon, std::vector<TessellatedPrimitives>& output);
		};
	}
}
