#pragma once
#include "GlBuffer.h"
#include "GlQuery.h"



namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlProgram` 클래스의 전방 선언입니다.
		class GlProgram;


		/// @ingroup VizEnum
		/// @brief `TransformFeedbackMode` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TransformFeedbackMode { POINTS = GL_POINTS, LINES = GL_LINES, TRIANGLES = GL_TRIANGLES };


		/// @ingroup VizClass
		/// @brief `GlTransformFeedback` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class GlTransformFeedback : public GlObject {
		public:
			friend class GlProgram;

			/// @brief `GlTransformFeedback` 객체를 생성합니다.
			GlTransformFeedback();


			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;


			/// @brief `begin` 작업을 수행합니다.
			/// @param mode `mode` 인자를 전달합니다.
			void begin(TransformFeedbackMode mode);


			/// @brief `end` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t end();

#if __GL_VERSION >= 400L

			/// @brief `pause` 작업을 수행합니다.
			void pause();


			/// @brief `resume` 작업을 수행합니다.
			void resume();


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param mode `mode` 인자를 전달합니다.
			void draw(GLenum mode) const;
#endif


			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;


			/// @brief `attach` 작업을 수행합니다.
			/// @param varyings `varyings` 인자를 전달합니다.
			/// @param buffer `buffer` 인자를 전달합니다.
			template <typename T>
			void attach(const std::vector<std::string>& varyings, GlBuffer<T>& buffer);

		protected:

			void registerVaryings(GLuint program_id);

			std::shared_ptr<bool> bound_;
			std::shared_ptr<bool> linked_;
			std::vector<std::pair<std::vector<std::string>, std::shared_ptr<GLuint> > > buffers_;
			GlQuery countquery_{ QueryTarget::TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN };
		};

		template <typename T>
		void GlTransformFeedback::attach(const std::vector<std::string>& varyings, GlBuffer<T>& buffer) {
			GLint maxBuffers = 0;
			glGetIntegerv(GL_MAX_TRANSFORM_FEEDBACK_BUFFERS, &maxBuffers);
			if (buffers_.size() + 1 > static_cast<size_t>(maxBuffers)) {
				std::stringstream msg;
				msg << "Only " << maxBuffers << " transform feedback buffers allowed. See also GL_MAX_TRANSFORM_FEEDBACK_BUFFERS.";
				throw std::runtime_error(msg.str());
			}
			buffers_.push_back(std::make_pair(varyings, buffer.ptr_));
		}

	}
}
