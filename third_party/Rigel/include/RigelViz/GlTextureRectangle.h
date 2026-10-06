#ifndef INCLUDE_RV_GLTEXTURERECTANGLE_H_
#define INCLUDE_RV_GLTEXTURERECTANGLE_H_


#include "GlObject.h"
#include "GlPixelFormat.h"
#include "GlTextureFormat.h"




namespace rg {
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlTexture` 클래스의 전방 선언입니다.
		class GlTexture;

		/// @ingroup VizEnum
		/// @brief `TexRectMinOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexRectMinOp { LINEAR = GL_LINEAR, NEAREST = GL_NEAREST };

		/// @ingroup VizEnum
		/// @brief `TexRectMagOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexRectMagOp { LINEAR = GL_LINEAR, NEAREST = GL_NEAREST };


		/// @ingroup VizEnum
		/// @brief `TexRectWrapOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexRectWrapOp {
			CLAMP_TO_EDGE = GL_CLAMP_TO_EDGE, ///< CLAMP_TO_EDGE 옵션을 의미합니다.
			CLAMP_TO_BORDER = GL_CLAMP_TO_BORDER, ///< CLAMP_TO_BORDER 옵션을 의미합니다.
			MIRRORED_REPEAT = GL_MIRRORED_REPEAT, ///< MIRRORED_REPEAT 옵션을 의미합니다.
			MIRROR_CLAMP_TO_EDGE = GL_MIRROR_CLAMP_TO_EDGE ///< MIRROR_CLAMP_TO_EDGE 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `TexRectSwizzle` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexRectSwizzle { R = GL_RED, G = GL_GREEN, B = GL_BLUE, A = GL_ALPHA, ZERO = GL_ZERO, ONE = GL_ONE };


		/// @ingroup VizClass
		/// @brief `GlTextureRectangle` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class GlTextureRectangle : public GlObject {
		public:
			friend class GlFrameBuffer;


			/// @brief `GlTextureRectangle` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param TextureFormat `TextureFormat` 인자를 전달합니다.
			GlTextureRectangle(uint32_t width, uint32_t height, TextureFormat);

			/// @brief `GlTextureRectangle` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlTextureRectangle();


			/// @brief `clone` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GlTextureRectangle clone() const;


			/// @brief `copy` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			void copy(const GlTextureRectangle& other);


			/// @brief `copy` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			void copy(const GlTexture& other);


			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;


		public:

			/// @brief `setMinifyingOperation` 값을 설정합니다.
			/// @param minifyingOperation `minifyingOperation` 인자를 전달합니다.
			void setMinifyingOperation(TexRectMinOp minifyingOperation);

			/// @brief `setMagnifyingOperation` 값을 설정합니다.
			/// @param magnifyingOperation `magnifyingOperation` 인자를 전달합니다.
			void setMagnifyingOperation(TexRectMagOp magnifyingOperation);


			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			/// @param wrap_t `wrap_t` 인자를 전달합니다.
			void setWrapOperation(TexRectWrapOp wrap_s, TexRectWrapOp wrap_t);


			/// @brief `setTextureSwizzle` 값을 설정합니다.
			/// @param red `red` 인자를 전달합니다.
			/// @param green `green` 인자를 전달합니다.
			/// @param blue `blue` 인자를 전달합니다.
			/// @param alpha `alpha` 인자를 전달합니다.
			void setTextureSwizzle(TexRectSwizzle red, TexRectSwizzle green, TexRectSwizzle blue, TexRectSwizzle alpha);


			/// @brief `assign` 작업을 수행합니다.
			/// @param pixelfmt `pixelfmt` 인자를 전달합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param data `data` 인자를 전달합니다.
			template <typename T>
			void assign(PixelFormat pixelfmt, PixelType type, T* data);


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			void resize(uint32_t width, uint32_t height);

			/// @brief `width` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t width() const;

			/// @brief `height` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t height() const;


			/// @brief `save` 작업을 수행합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool save(const std::string& filename) const;


			/// @brief `loadTexture` 작업을 수행합니다.
			/// @param filename `filename` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GlTextureRectangle loadTexture(const std::string& filename);


			/// @brief `download` 작업을 수행합니다.
			/// @param data `data` 인자를 전달합니다.
			template <typename T>
			void download(std::vector<T>& data) const;

			/// @brief `download` 작업을 수행합니다.
			/// @param ptr `ptr` 인자를 전달합니다.
			template <typename T>
			void download(T* ptr) const;

			/// @brief `download` 작업을 수행합니다.
			/// @param pixelfmt `pixelfmt` 인자를 전달합니다.
			/// @param ptr `ptr` 인자를 전달합니다.
			template <typename T>
			void download(PixelFormat pixelfmt, T* ptr) const;

		protected:
			GLuint bindTransparently() const;
			void releaseTransparently(GLuint old_id) const;

			void allocateMemory();

			static uint32_t numComponents(TextureFormat format);

			uint32_t width_, height_;
			TextureFormat format_;
		};

		template <typename T>
		void GlTextureRectangle::assign(PixelFormat pixelfmt, PixelType pixeltype, T* data) {
			GLuint old_id = bindTransparently();


			glTexImage2D(GL_TEXTURE_RECTANGLE, 0, static_cast<GLint>(format_), width_, height_, 0, static_cast<GLenum>(pixelfmt),
				static_cast<GLenum>(pixeltype), data);

			releaseTransparently(old_id);
		}
	}
}


#endif
