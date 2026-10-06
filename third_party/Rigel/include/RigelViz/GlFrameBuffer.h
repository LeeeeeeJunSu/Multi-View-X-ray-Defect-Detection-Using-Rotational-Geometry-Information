#ifndef INCLUDE_RV_GLFRAMEBUFFER_H_
#define INCLUDE_RV_GLFRAMEBUFFER_H_
#include "GlTexture.h"
#include "GlTextureRectangle.h"
#include "GlRenderbuffer.h"



namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `FrameBufferTarget` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class FrameBufferTarget
		{
			BOTH = GL_FRAMEBUFFER, ///< BOTH 옵션을 의미합니다.
			READ = GL_READ_FRAMEBUFFER, ///< READ 옵션을 의미합니다.
			DRAW = GL_DRAW_FRAMEBUFFER ///< DRAW 옵션을 의미합니다.
		};


		/// @ingroup VizEnum
		/// @brief `FrameBufferAttachment` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class FrameBufferAttachment
		{
			COLOR0 = GL_COLOR_ATTACHMENT0, ///< COLOR0 옵션을 의미합니다.
			COLOR1 = GL_COLOR_ATTACHMENT1, ///< COLOR1 옵션을 의미합니다.
			COLOR2 = GL_COLOR_ATTACHMENT2, ///< COLOR2 옵션을 의미합니다.
			COLOR3 = GL_COLOR_ATTACHMENT3, ///< COLOR3 옵션을 의미합니다.
			COLOR4 = GL_COLOR_ATTACHMENT4, ///< COLOR4 옵션을 의미합니다.
			COLOR5 = GL_COLOR_ATTACHMENT5, ///< COLOR5 옵션을 의미합니다.
			COLOR6 = GL_COLOR_ATTACHMENT6, ///< COLOR6 옵션을 의미합니다.
			DEPTH = GL_DEPTH_ATTACHMENT, ///< DEPTH 옵션을 의미합니다.
			STENCIL = GL_STENCIL_ATTACHMENT, ///< STENCIL 옵션을 의미합니다.
			DEPTH_STENCIL = GL_DEPTH_STENCIL_ATTACHMENT ///< DEPTH_STENCIL 옵션을 의미합니다.
		};




		/// @ingroup VizClass
		/// @brief `GlFrameBuffer` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlFrameBuffer : public GlObject
		{
		public:
			/// @brief `GlFrameBuffer` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param target `target` 인자를 전달합니다.
			GlFrameBuffer(uint32_t width, uint32_t height, FrameBufferTarget target = FrameBufferTarget::BOTH);

			/// @brief `GlFrameBuffer` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlFrameBuffer();

		public:
			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

		public:

			/// @brief `attach` 작업을 수행합니다.
			/// @param target `target` 인자를 전달합니다.
			/// @param texture `texture` 인자를 전달합니다.
			void attach(FrameBufferAttachment target, GlTexture& texture);


			/// @brief `attach` 작업을 수행합니다.
			/// @param target `target` 인자를 전달합니다.
			/// @param texture `texture` 인자를 전달합니다.
			void attach(FrameBufferAttachment target, GlTextureRectangle& texture);


			/// @brief `attach` 작업을 수행합니다.
			/// @param target `target` 인자를 전달합니다.
			/// @param buffer `buffer` 인자를 전달합니다.
			void attach(FrameBufferAttachment target, GlRenderbuffer& buffer);

		public:

			/// @brief `valid` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool valid() const;


			/// @brief `width` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t width() const;


			/// @brief `height` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t height() const;

			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2u getSize() const;


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			void resize(uint32_t width, uint32_t height);

		protected:
			GLuint bindTransparently();
			void releaseTransparently(GLuint old_id);

			static GLuint boundFramebuffer_;

			GLenum target_;
			bool valid_{ false };
			uint32_t width_, height_;
			std::map<FrameBufferAttachment, std::shared_ptr<GLuint> > attachments_;
		};
	}
}

#endif
