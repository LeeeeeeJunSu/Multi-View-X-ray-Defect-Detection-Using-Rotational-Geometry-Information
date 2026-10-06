#ifndef INCLUDE_RV_GLRENDERBUFFER_H_
#define INCLUDE_RV_GLRENDERBUFFER_H_

#include "GlObject.h"

namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlFrameBuffer` 클래스의 전방 선언입니다.
		class GlFrameBuffer;

		/// @ingroup VizEnum
		/// @brief `RenderbufferFormat` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class RenderbufferFormat
		{
			RGBA = GL_RGBA, ///< RGBA 옵션을 의미합니다.
			RGB = GL_RGB, ///< RGB 옵션을 의미합니다.
			RG = GL_RG, ///< RG 옵션을 의미합니다.
			R = GL_R, ///< R 옵션을 의미합니다.
			DEPTH = GL_DEPTH, ///< DEPTH 옵션을 의미합니다.
			DEPTH_STENCIL = GL_DEPTH24_STENCIL8 ///< DEPTH_STENCIL 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `GlRenderbuffer` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlRenderbuffer : public GlObject {
		public:
			friend class GlFrameBuffer;

			/// @brief `GlRenderbuffer` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param fmt `fmt` 인자를 전달합니다.
			GlRenderbuffer(uint32_t width, uint32_t height, RenderbufferFormat fmt = RenderbufferFormat::RGB);

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;
			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

			/// @brief `width` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t width() const;
			/// @brief `height` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t height() const;

		protected:
			GLenum format_;
			uint32_t width_, height_;
		};
	}
}

#endif
