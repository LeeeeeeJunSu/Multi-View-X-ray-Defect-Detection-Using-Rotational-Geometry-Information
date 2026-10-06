#pragma once
#include "GlObject.h"


namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `ShaderType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class ShaderType
		{
			VERTEX_SHADER = GL_VERTEX_SHADER, ///< VERTEX_SHADER 옵션을 의미합니다.
			TESS_CONTROL_SHADER = GL_TESS_CONTROL_SHADER, ///< TESS_CONTROL_SHADER 옵션을 의미합니다.
			TESS_EVALUTION_SHADER = GL_TESS_EVALUATION_SHADER, ///< TESS_EVALUTION_SHADER 옵션을 의미합니다.
			GEOMETRY_SHADER = GL_GEOMETRY_SHADER, ///< GEOMETRY_SHADER 옵션을 의미합니다.
			FRAGMENT_SHADER = GL_FRAGMENT_SHADER, ///< FRAGMENT_SHADER 옵션을 의미합니다.
			COMPUTE_SHADER = GL_COMPUTE_SHADER ///< COMPUTE_SHADER 옵션을 의미합니다.
		};



		/// @ingroup VizClass
		/// @brief `GlShader` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlShader : public GlObject
		{
		public:
			rgClassNameMacro(GlShader);

		public:
			friend class GlProgram;


			/// @brief `GlShader` 객체를 생성합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param source `source` 인자를 전달합니다.
			/// @param useCache `useCache` 인자를 전달합니다.
			GlShader(const ShaderType& type, const std::string& source, bool useCache = false);

			/// @brief `GlShader` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlShader();


			/// @brief `type` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			ShaderType type() const;


			/// @brief `fromFile` 작업을 수행합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GlShader fromFile(const ShaderType& type, const std::string& filename);


			/// @brief `fromCache` 작업을 수행합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GlShader fromCache(const ShaderType& type, const std::string& filename);

		protected:
			void bind() override;
			void release() override;

			ShaderType type_;

			static std::string getCachedSource(const std::string& filename);
			static std::string readSource(const std::string& filename);

			std::string preprocess(const std::string& source);

			struct Attribute {
			public:
				std::string type;
				std::string name;
			};

			std::string filename;
			bool useCache_{ false };

			std::vector<Attribute> inAttribs_;
			std::vector<Attribute> outAttribs_;
		};
	}
}
