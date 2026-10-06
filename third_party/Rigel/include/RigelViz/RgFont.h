#pragma once





namespace rg
{


	namespace viz
	{
		/// @brief `FontTypeFaceConstants` 타입 별칭입니다.
		using FontTypeFaceConstants = const String&;

		/// @brief `Arial` 값을 저장합니다.
		static const LPCWSTR Arial = L"Arial";
		/// @brief `Courier` 값을 저장합니다.
		static const LPCWSTR Courier = L"Courier New";
		/// @brief `Times` 값을 저장합니다.
		static const LPCWSTR Times = L"Times New Roman";

		/// @ingroup VizClass
		/// @brief `Font` 클래스는 표시와 그래픽 객체의 스타일 또는 속성을 보관하는 클래스입니다.
		/// @details
		/// 색상, 선 모양, 글꼴, 측정 단위처럼 화면 표현에 필요한 값을 한 곳에서 관리합니다.
		class RIGELVIZ_API Font
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = Font;

			rgClassNameMacro(Font);

		public:


			/// @brief `Font` 객체를 생성합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			Font(FontTypeFaceConstants type, int size = 12);


			/// @brief `Font` 객체를 생성합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			Font(const Font& rhs);
			/// @brief `Font` 객체가 보유한 리소스를 정리합니다.
			~Font();

		public:


			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			Font& operator=(const Font& rhs);

		public:


			/// @brief `getTypeface` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			FontTypeFaceConstants getTypeface() const;


			/// @brief `setTypeface` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTypeface(FontTypeFaceConstants val);


			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t getSize() const;


			/// @brief `setSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setSize(size_t val);

		public:

			/// @brief `serialize` 작업을 수행합니다.
			/// @param archive `archive` 인자를 전달합니다.
			template <typename Archive>
			inline void serialize(Archive& archive)
			{
				archive(rgMakeNvp2("face", m_typeface));
				archive(rgMakeNvp2("size", m_size));
			}

		public:


			/// @brief `getFontFaceNames` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			static const Collection<String>& getFontFaceNames();


			/// @brief `getFontPath` 값을 반환합니다.
			/// @param typeFace `typeFace` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static String getFontPath(const String& typeFace);

		private:
			String		m_typeface;
			size_t		m_size;
		};

		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param ls `ls` 인자를 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::ostream& operator<<(std::ostream& os, const Font& ls);
		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param ls `ls` 인자를 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::wostream& operator<<(std::wostream& os, const Font& ls);


		/// @ingroup VizFunction
		/// @brief `operator==` 연산자 동작을 수행합니다.
		/// @param lhs `lhs` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
		RIGELVIZ_API bool operator==(const Font& lhs, const Font& rhs);


		/// @ingroup VizFunction
		/// @brief `operator!=` 연산자 동작을 수행합니다.
		/// @param lhs `lhs` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
		RIGELVIZ_API bool operator!=(const Font& lhs, const Font& rhs);
		/// @ingroup VizFunction
		/// @brief `operator<` 연산자 동작을 수행합니다.
		/// @param lhs `lhs` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
		RIGELVIZ_API bool operator<(const Font& lhs, const Font& rhs);
	}
}
