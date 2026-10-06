#pragma once



namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlShaderCache` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlShaderCache
		{
		public:


			/// @brief `getInstance` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			static GlShaderCache& getInstance();


			/// @brief `hasSource` 조건의 만족 여부를 반환합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool hasSource(const std::string& filename);


			/// @brief `getSource` 값을 반환합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::string getSource(const std::string& filename);


			/// @brief `insertSource` 작업을 수행합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @param source `source` 인자를 전달합니다.
			void insertSource(const std::string& filename, const std::string& source);

			/// @brief `insertSource` 작업을 수행합니다.
			/// @param filename `filename` 인자를 전달합니다.
			void insertSource(const std::string& filename);

		protected:
			GlShaderCache();
			GlShaderCache(const GlShaderCache&);
			GlShaderCache& operator=(const GlShaderCache&);

			std::string basename(const std::string& filename) const;


			std::map<std::string, std::string> sources_;
		};

	}
}
