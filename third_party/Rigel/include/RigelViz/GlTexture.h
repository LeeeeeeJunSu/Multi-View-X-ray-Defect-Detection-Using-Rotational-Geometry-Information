#pragma once
#include "GlObject.h"
#include "GlTextureFormat.h"
#include "RigelCore/RgSignal.hpp"


namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `TexMinOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexMinOp
		{
			LINEAR = GL_LINEAR, ///< LINEAR 옵션을 의미합니다.
			NEAREST = GL_NEAREST, ///< NEAREST 옵션을 의미합니다.
			NEAREST_MIPMAP_NEAREST = GL_NEAREST_MIPMAP_NEAREST, ///< NEAREST_MIPMAP_NEAREST 옵션을 의미합니다.
			NEAREST_MIPMAP_LINEAR = GL_NEAREST_MIPMAP_LINEAR, ///< NEAREST_MIPMAP_LINEAR 옵션을 의미합니다.
			LINEAR_MIPMAP_NEAREST = GL_LINEAR_MIPMAP_NEAREST, ///< LINEAR_MIPMAP_NEAREST 옵션을 의미합니다.
			LINEAR_MIPMAP_LINEAR = GL_LINEAR_MIPMAP_LINEAR ///< LINEAR_MIPMAP_LINEAR 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `TexMagOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexMagOp
		{
			LINEAR = GL_LINEAR, ///< LINEAR 옵션을 의미합니다.
			NEAREST = GL_NEAREST ///< NEAREST 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `TexWrapOp` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexWrapOp
		{
			CLAMP_TO_EDGE = GL_CLAMP_TO_EDGE, ///< CLAMP_TO_EDGE 옵션을 의미합니다.
			CLAMP_TO_BORDER = GL_CLAMP_TO_BORDER, ///< CLAMP_TO_BORDER 옵션을 의미합니다.
			MIRRORED_REPEAT = GL_MIRRORED_REPEAT, ///< MIRRORED_REPEAT 옵션을 의미합니다.
			REPEAT = GL_REPEAT, ///< REPEAT 옵션을 의미합니다.
			MIRROR_CLAMP_TO_EDGE = GL_MIRROR_CLAMP_TO_EDGE ///< MIRROR_CLAMP_TO_EDGE 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `TexSwizzle` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TexSwizzle
		{
			R = GL_RED, ///< R 옵션을 의미합니다.
			G = GL_GREEN, ///< G 옵션을 의미합니다.
			B = GL_BLUE, ///< B 옵션을 의미합니다.
			A = GL_ALPHA, ///< A 옵션을 의미합니다.
			ZERO = GL_ZERO, ///< ZERO 옵션을 의미합니다.
			ONE = GL_ONE ///< ONE 옵션을 의미합니다.
		};




		/// @ingroup VizClass
		/// @brief `GlTexture` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlTexture : public GlObject
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GlTexture;
			rgClassNameMacro(GlTexture);

		public:
			/// @brief `ResizingEvent` 값을 저장합니다.
			RgFastSignal<void(GlTexture*)> ResizingEvent;
			/// @brief `ResizedEvent` 값을 저장합니다.
			RgFastSignal<void(GlTexture*)> ResizedEvent;

		public:
			friend class GlFrameBuffer;
			friend class GlTextureRectangle;


			/// @brief `GlTexture` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param format `format` 인자를 전달합니다.
			GlTexture(uint32_t width, TextureFormat format = TextureFormat::RGBA);

			/// @brief `GlTexture` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param format `format` 인자를 전달합니다.
			GlTexture(uint32_t width, uint32_t height, TextureFormat format = TextureFormat::RGBA);

			/// @brief `GlTexture` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param depth `depth` 인자를 전달합니다.
			/// @param format `format` 인자를 전달합니다.
			GlTexture(uint32_t width, uint32_t height, uint32_t depth, TextureFormat format = TextureFormat::RGBA);

			/// @brief `GlTexture` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlTexture();


		public:

			/// @brief `clone` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GlTexture clone() const;


			/// @brief `copy` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			void copy(const GlTexture& other);


			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			/// @param textureLocation `textureLocation` 인자를 전달합니다.
			void bind(int textureLocation);

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			/// @param textureLocation `textureLocation` 인자를 전달합니다.
			void release(int textureLocation);

		public:

			/// @brief `setMinifyingOperation` 값을 설정합니다.
			/// @param minifyingOperation `minifyingOperation` 인자를 전달합니다.
			void setMinifyingOperation(TexMinOp minifyingOperation);

			/// @brief `setMagnifyingOperation` 값을 설정합니다.
			/// @param magnifyingOperation `magnifyingOperation` 인자를 전달합니다.
			void setMagnifyingOperation(TexMagOp magnifyingOperation);


			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s);

			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			/// @param wrap_t `wrap_t` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s, TexWrapOp wrap_t);

			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			/// @param wrap_t `wrap_t` 인자를 전달합니다.
			/// @param wrap_r `wrap_r` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s, TexWrapOp wrap_t, TexWrapOp wrap_r);

		public:

			/// @brief `setTextureSwizzle` 값을 설정합니다.
			/// @param red `red` 인자를 전달합니다.
			/// @param green `green` 인자를 전달합니다.
			/// @param blue `blue` 인자를 전달합니다.
			/// @param alpha `alpha` 인자를 전달합니다.
			void setTextureSwizzle(TexSwizzle red, TexSwizzle green, TexSwizzle blue, TexSwizzle alpha);


			/// @brief `assign` 작업을 수행합니다.
			/// @param data `data` 인자를 전달합니다.
			template <typename T>
			void assign(T* data);


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			void resize(uint32_t width);


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			void resize(uint32_t width, uint32_t height);


			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param depth `depth` 인자를 전달합니다.
			void resize(uint32_t width, uint32_t height, uint32_t depth);

			/// @brief `setUnpackAlignment` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setUnpackAlignment(uint val) const;

		public:
			/// @brief `width` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t width() const;
			/// @brief `height` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t height() const;
			/// @brief `depth` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t depth() const;


			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			template <uint Dim>
			Size<uint, Dim> getSize() const
			{
				uint texsize[]{ m_width, m_height, m_depth };
				return Size<uint, Dim>(texsize);
			}

			/// @brief `numTexels` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numTexels() const;
			/// @brief `getInternalFormat` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			TextureFormat getInternalFormat() const;
			/// @brief `getBufferTarget` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			GLenum getBufferTarget() const;

		public:
			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			template <typename ImageType>
			bool download(typename ImageType::Pointer img) const;

			/// @brief `download` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			template <typename T>
			bool download(std::vector<T>& pixels) const;

			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(RgImage2rgba::Pointer img) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(RgImage2b::Pointer img) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(RgImage2f::Pointer img) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(RgImage2us::Pointer img) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(RgImage2s::Pointer img) const;

			/// @brief `download` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(std::vector<BYTE>& pixels) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(std::vector<float>& pixels) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(std::vector<ushort>& pixels) const;
			/// @brief `download` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool download(std::vector<short>& pixels) const;

			/// @brief `upload2D` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			template <typename ImageType>
			bool upload2D(typename ImageType::Pointer img, const RgIndex2u& index = RgIndex2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(RgImage2rgba::Pointer img, const RgIndex2u& index = RgIndex2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(RgImage2b::Pointer img, const RgIndex2u& index = RgIndex2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(RgImage2f::Pointer img, const RgIndex2u& index = RgIndex2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(RgImage2us::Pointer img, const RgIndex2u& index = RgIndex2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(RgImage2s::Pointer img, const RgIndex2u& index = RgIndex2u());

			/// @brief `upload2D` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			template <typename T>
			bool upload2D(const std::vector<T>& pixels, const RgIndex2u& index = RgIndex2u(), const RgSize2u& sz = RgSize2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(const std::vector<uchar>& pixels, const RgIndex2u& index = RgIndex2u(), const RgSize2u& sz = RgSize2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(const std::vector<float>& pixels, const RgIndex2u& index = RgIndex2u(), const RgSize2u& sz = RgSize2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(const std::vector<ushort>& pixels, const RgIndex2u& index = RgIndex2u(), const RgSize2u& sz = RgSize2u());
			/// @brief `upload` 작업을 수행합니다.
			/// @param pixels `pixels` 인자를 전달합니다.
			/// @param index `index` 인자를 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(const std::vector<short>& pixels, const RgIndex2u& index = RgIndex2u(), const RgSize2u& sz = RgSize2u());

		public:
			/// @brief `save` 작업을 수행합니다.
			/// @param filename `filename` 인자를 전달합니다.
			void save(const String& filename) const;

		public:

			/// @brief `generateMipmaps` 작업을 수행합니다.
			void generateMipmaps();

		protected:
			GLuint bindTransparently() const;
			void releaseTransparently(GLuint old_id) const;

			void allocateMemory();


			uint32_t m_width, m_height{ 0 }, m_depth{ 0 };
			GLenum m_target;
			TextureFormat m_format;
		};



		template <typename T>
		void GlTexture::assign(T* data) {
			GLuint old_id = bindTransparently();

			const GLenum pixelFormat = getPixelFormat(m_format);
			const GLenum pixelType = getPixelType(m_format);

			if (m_target == GL_TEXTURE_1D) {
				glTexImage1D(m_target, 0, static_cast<GLint>(m_format), m_width, 0, pixelFormat, pixelType, data);
			}
			else if (m_target == GL_TEXTURE_2D) {
				glTexImage2D(m_target, 0, static_cast<GLint>(m_format), m_width, m_height, 0, pixelFormat, pixelType, data);
			}
			else if (m_target == GL_TEXTURE_3D) {
				glTexImage3D(m_target, 0, static_cast<GLint>(m_format), m_width, m_height, m_depth, 0, pixelFormat, pixelType, data);
			}
			releaseTransparently(old_id);
		}
	}
}
