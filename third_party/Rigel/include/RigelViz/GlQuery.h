#pragma once
#include "GlObject.h"

namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `QueryTarget` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class QueryTarget {
			SAMPLES_PASSED = GL_SAMPLES_PASSED, ///< SAMPLES_PASSED 옵션을 의미합니다.
			ANY_SAMPLES_PASSED = GL_ANY_SAMPLES_PASSED, ///< ANY_SAMPLES_PASSED 옵션을 의미합니다.
			ANY_SAMPLES_PASSED_CONSERVATIVE = GL_ANY_SAMPLES_PASSED_CONSERVATIVE, ///< ANY_SAMPLES_PASSED_CONSERVATIVE 옵션을 의미합니다.
			PRIMITIVES_GENERATED = GL_PRIMITIVES_GENERATED, ///< PRIMITIVES_GENERATED 옵션을 의미합니다.
			TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN, ///< TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN 옵션을 의미합니다.
			TIME_ELAPSED = GL_TIME_ELAPSED ///< TIME_ELAPSED 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `GlQuery` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlQuery : public GlObject {
		public:
			/// @brief `GlQuery` 객체를 생성합니다.
			/// @param target `target` 인자를 전달합니다.
			GlQuery(QueryTarget target);


			/// @brief `operatoruint32_t` 연산자 동작을 수행합니다.
			operator uint32_t();
			/// @brief `operatorint32_t` 연산자 동작을 수행합니다.
			operator int32_t();


			/// @brief `begin` 작업을 수행합니다.
			/// @param index `index` 인자를 전달합니다.
			void begin(uint32_t index = 0);
			/// @brief `end` 작업을 수행합니다.
			void end();


			/// @brief `ready` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool ready() const;


			/// @brief `value` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			template <class T>
			void value(T& value) const;

		protected:
			void bind() override;
			void release() override;

			bool started_{ false };
			GLenum target_;
			GLuint index_{ 0 };
		};

		template <class T>
		void GlQuery::value(T& value) const {
			GLint params;
			glGetQueryObjectiv(id_, GL_QUERY_RESULT, &params);

			return T(params);
		}
	}
}
