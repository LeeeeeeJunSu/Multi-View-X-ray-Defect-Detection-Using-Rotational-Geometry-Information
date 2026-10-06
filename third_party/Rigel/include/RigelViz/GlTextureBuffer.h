#pragma once
#include "GlBuffer.h"
#include "GlTextureFormat.h"



namespace rg
{
	namespace gl
	{

		/// @ingroup VizClass
		/// @brief `GlTextureBuffer` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlTextureBuffer : public GlObject {
		public:
			/// @brief `GlTextureBuffer` 객체를 생성합니다.
			/// @param buffer `buffer` 인자를 전달합니다.
			/// @param format `format` 인자를 전달합니다.
			template <typename T>
			GlTextureBuffer(GlBuffer<T>& buffer, TextureFormat format)
			{
				buffer_ = buffer.ptr_;
				glGenTextures(1, &id_);

				ptr_ = std::shared_ptr<GLuint>(new GLuint(id_), [](GLuint* ptr) {
					glDeleteTextures(1, ptr);
					delete ptr;
				});

				GLuint old_id = bindTransparently();
				GLint texFormat = static_cast<GLint>(format_);
				buffer.bind();
				glTexBuffer(GL_TEXTURE_BUFFER, texFormat, buffer.id());
				buffer.release();
				releaseTransparently(old_id);
				CheckGlError();
			}

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

		protected:
			GLuint bindTransparently() const;

			void releaseTransparently(GLuint old_id) const;

			std::shared_ptr<GLuint> buffer_;
			TextureFormat format_;
		};

	}
}
