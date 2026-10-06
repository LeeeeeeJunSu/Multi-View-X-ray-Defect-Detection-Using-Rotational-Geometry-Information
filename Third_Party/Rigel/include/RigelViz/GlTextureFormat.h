#pragma once



namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `TextureFormat` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TextureFormat
		{
			RGBA = GL_RGBA8, ///< RGBA 옵션을 의미합니다.
			RGB = GL_RGB8, ///< RGB 옵션을 의미합니다.
			RG = GL_RG8, ///< RG 옵션을 의미합니다.
			R = GL_R8, ///< R 옵션을 의미합니다.

			RGBA8 = GL_RGBA8, ///< RGBA8 옵션을 의미합니다.
			RGB8 = GL_RGB8, ///< RGB8 옵션을 의미합니다.
			RG8 = GL_RG8, ///< RG8 옵션을 의미합니다.
			R8 = GL_R8, ///< R8 옵션을 의미합니다.

			R_HALF = GL_R16F, ///< R_HALF 옵션을 의미합니다.
			RG_HALF = GL_RG16F, ///< RG_HALF 옵션을 의미합니다.
			RGB_HALF = GL_RGB16F, ///< RGB_HALF 옵션을 의미합니다.
			RGBA_HALF = GL_RGBA16F, ///< RGBA_HALF 옵션을 의미합니다.

			R_SHORT = GL_R16I, ///< R_SHORT 옵션을 의미합니다.
			RG_SHORT = GL_RG16I, ///< RG_SHORT 옵션을 의미합니다.
			RGB_SHORT = GL_RGB16I, ///< RGB_SHORT 옵션을 의미합니다.
			RGBA_SHORT = GL_RGBA16I, ///< RGBA_SHORT 옵션을 의미합니다.

			R_USHORT = GL_R16UI, ///< R_USHORT 옵션을 의미합니다.
			RG_USHORT = GL_RG16UI, ///< RG_USHORT 옵션을 의미합니다.
			RGB_USHORT = GL_RGB16UI, ///< RGB_USHORT 옵션을 의미합니다.
			RGBA_USHORT = GL_RGBA16UI, ///< RGBA_USHORT 옵션을 의미합니다.

			R_INTEGER = GL_R32I, ///< R_INTEGER 옵션을 의미합니다.
			RG_INTEGER = GL_RG32I, ///< RG_INTEGER 옵션을 의미합니다.
			RGB_INTEGER = GL_RGB32I, ///< RGB_INTEGER 옵션을 의미합니다.
			RGBA_INTEGER = GL_RGBA32I, ///< RGBA_INTEGER 옵션을 의미합니다.

			R_UINTEGER = GL_R32UI, ///< R_UINTEGER 옵션을 의미합니다.
			RG_UINTEGER = GL_RG32UI, ///< RG_UINTEGER 옵션을 의미합니다.
			RGB_UINTEGER = GL_RGB32UI, ///< RGB_UINTEGER 옵션을 의미합니다.
			RGBA_UINTEGER = GL_RGBA32UI, ///< RGBA_UINTEGER 옵션을 의미합니다.

			R_FLOAT = GL_R32F, ///< R_FLOAT 옵션을 의미합니다.
			RG_FLOAT = GL_RG32F, ///< RG_FLOAT 옵션을 의미합니다.
			RGB_FLOAT = GL_RGB32F, ///< RGB_FLOAT 옵션을 의미합니다.
			RGBA_FLOAT = GL_RGBA32F, ///< RGBA_FLOAT 옵션을 의미합니다.

			DEPTH = GL_DEPTH_COMPONENT32F, ///< DEPTH 옵션을 의미합니다.
			DEPTH_STENCIL = GL_DEPTH_STENCIL, ///< DEPTH_STENCIL 옵션을 의미합니다.
		};




		/// @ingroup VizFunction
		/// @brief `getInternalTextureFormat` 값을 반환합니다.
		/// @param fmt `fmt` 인자를 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline TextureFormat getInternalTextureFormat(rg::ImageFormat fmt)
		{
			switch (fmt)
			{
			case ImageFormat::UnsignedChar:		return TextureFormat::R8;
			case ImageFormat::Short:			return TextureFormat::R_SHORT;
			case ImageFormat::UnsignedShort:	return TextureFormat::R_USHORT;
			case ImageFormat::Int:				return TextureFormat::R_INTEGER;
			case ImageFormat::UnsignedInt:		return TextureFormat::R_UINTEGER;
			case ImageFormat::Half:				return TextureFormat::R_HALF;
			case ImageFormat::Float:			return TextureFormat::R_FLOAT;
			case ImageFormat::RGBA:				return TextureFormat::RGBA;
			case ImageFormat::RGB:				return TextureFormat::RGB;
			case ImageFormat::Complex:			return TextureFormat::RG_FLOAT;
			case ImageFormat::Point1:			return TextureFormat::R_FLOAT;
			case ImageFormat::Point2:			return TextureFormat::RG_FLOAT;
			case ImageFormat::Point3:			return TextureFormat::RGB_FLOAT;
			case ImageFormat::Vector1:			return TextureFormat::R_FLOAT;
			case ImageFormat::Vector2:			return TextureFormat::RG_FLOAT;
			case ImageFormat::Vector3:			return TextureFormat::RGB_FLOAT;
			case ImageFormat::Vector4:			return TextureFormat::RGBA_FLOAT;
			}
			rgGenericExceptionMacro(InvalidArgument, L"Unsupported Texture Format");
		}








		/// @ingroup VizFunction
		/// @brief `numComponents` 작업을 수행합니다.
		/// @param fmt `fmt` 인자를 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline uint32_t numComponents(TextureFormat fmt) {
			switch (fmt) {
			case TextureFormat::R:
			case TextureFormat::R_SHORT:
			case TextureFormat::R_USHORT:
			case TextureFormat::R_HALF:
			case TextureFormat::R_INTEGER:
			case TextureFormat::R_UINTEGER:
			case TextureFormat::R_FLOAT:
				return 1;
			case TextureFormat::RG:
			case TextureFormat::RG_SHORT:
			case TextureFormat::RG_USHORT:
			case TextureFormat::RG_HALF:
			case TextureFormat::RG_INTEGER:
			case TextureFormat::RG_UINTEGER:
			case TextureFormat::RG_FLOAT:
				return 2;
			case TextureFormat::RGB:
			case TextureFormat::RGB_SHORT:
			case TextureFormat::RGB_USHORT:
			case TextureFormat::RGB_HALF:
			case TextureFormat::RGB_INTEGER:
			case TextureFormat::RGB_UINTEGER:
			case TextureFormat::RGB_FLOAT:
				return 3;
			case TextureFormat::RGBA:
			case TextureFormat::RGBA_SHORT:
			case TextureFormat::RGBA_USHORT:
			case TextureFormat::RGBA_HALF:
			case TextureFormat::RGBA_INTEGER:
			case TextureFormat::RGBA_UINTEGER:
			case TextureFormat::RGBA_FLOAT:
				return 4;
			case TextureFormat::DEPTH:
				return 1;
			case TextureFormat::DEPTH_STENCIL:
				return 2;
			}

			return 4;
		}




		/// @ingroup VizFunction
		/// @brief `getPixelType` 값을 반환합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline GLenum getPixelType(TextureFormat val)
		{
			GLenum pixType = GL_UNSIGNED_BYTE;

			switch (val) {
			case TextureFormat::R:
			case TextureFormat::RG:
			case TextureFormat::RGB:
			case TextureFormat::RGBA:
				pixType = GL_UNSIGNED_BYTE;
				break;

			case TextureFormat::R_SHORT:
			case TextureFormat::RG_SHORT:
			case TextureFormat::RGB_SHORT:
			case TextureFormat::RGBA_SHORT:
				pixType = GL_SHORT;
				break;

			case TextureFormat::R_USHORT:
			case TextureFormat::RG_USHORT:
			case TextureFormat::RGB_USHORT:
			case TextureFormat::RGBA_USHORT:
				pixType = GL_UNSIGNED_SHORT;
				break;

			case TextureFormat::R_HALF:
			case TextureFormat::RG_HALF:
			case TextureFormat::RGB_HALF:
			case TextureFormat::RGBA_HALF:
				pixType = GL_HALF_FLOAT;
				break;

			case TextureFormat::R_INTEGER:
			case TextureFormat::RG_INTEGER:
			case TextureFormat::RGB_INTEGER:
			case TextureFormat::RGBA_INTEGER:
				pixType = GL_INT;
				break;

			case TextureFormat::R_UINTEGER:
			case TextureFormat::RG_UINTEGER:
			case TextureFormat::RGB_UINTEGER:
			case TextureFormat::RGBA_UINTEGER:
				pixType = GL_UNSIGNED_INT;
				break;

			case TextureFormat::R_FLOAT:
			case TextureFormat::RG_FLOAT:
			case TextureFormat::RGB_FLOAT:
			case TextureFormat::RGBA_FLOAT:
				pixType = GL_FLOAT;
				break;

			case TextureFormat::DEPTH:
				pixType = GL_FLOAT;
				break;

			case TextureFormat::DEPTH_STENCIL:
				pixType = GL_DEPTH24_STENCIL8;
				break;
			}
			return pixType;
		}


		/// @ingroup VizFunction
		/// @brief `getPixelFormat` 값을 반환합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline GLenum getPixelFormat(TextureFormat val)
		{
			GLenum pixFormat = GL_RGBA;

			switch (val) {
			case TextureFormat::R:
			case TextureFormat::R_HALF:
			case TextureFormat::R_FLOAT:
				pixFormat = GL_RED;
				break;

			case TextureFormat::R_SHORT:
			case TextureFormat::R_USHORT:
			case TextureFormat::R_INTEGER:
			case TextureFormat::R_UINTEGER:
				pixFormat = GL_RED_INTEGER;
				break;

			case TextureFormat::RG:
			case TextureFormat::RG_HALF:
			case TextureFormat::RG_FLOAT:
				pixFormat = GL_RG;
				break;

			case TextureFormat::RG_SHORT:
			case TextureFormat::RG_USHORT:
			case TextureFormat::RG_INTEGER:
			case TextureFormat::RG_UINTEGER:
				pixFormat = GL_RG_INTEGER;
				break;

			case TextureFormat::RGB:
			case TextureFormat::RGB_HALF:
			case TextureFormat::RGB_FLOAT:
				pixFormat = GL_RGB;
				break;

			case TextureFormat::RGB_SHORT:
			case TextureFormat::RGB_USHORT:
			case TextureFormat::RGB_INTEGER:
			case TextureFormat::RGB_UINTEGER:
				pixFormat = GL_RGB_INTEGER;
				break;

			case TextureFormat::RGBA:
			case TextureFormat::RGBA_HALF:
			case TextureFormat::RGBA_FLOAT:
				pixFormat = GL_RGBA;
				break;

			case TextureFormat::RGBA_SHORT:
			case TextureFormat::RGBA_USHORT:
			case TextureFormat::RGBA_INTEGER:
			case TextureFormat::RGBA_UINTEGER:
				pixFormat = GL_RGBA_INTEGER;
				break;

			case TextureFormat::DEPTH:
				pixFormat = GL_DEPTH_COMPONENT;
				break;

			case TextureFormat::DEPTH_STENCIL:
				pixFormat = GL_DEPTH_STENCIL;
				break;
			}
			return pixFormat;
		}



		/// @ingroup VizFunction
		/// @brief `numChannels` 작업을 수행합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline size_t numChannels(TextureFormat val)
		{
			switch (val) {
			case TextureFormat::R:
			case TextureFormat::R_HALF:
			case TextureFormat::R_FLOAT:
			case TextureFormat::R_SHORT:
			case TextureFormat::R_USHORT:
			case TextureFormat::R_INTEGER:
			case TextureFormat::R_UINTEGER:
			case TextureFormat::DEPTH:
			case TextureFormat::DEPTH_STENCIL:
				return 1;

			case TextureFormat::RG:
			case TextureFormat::RG_HALF:
			case TextureFormat::RG_FLOAT:
			case TextureFormat::RG_SHORT:
			case TextureFormat::RG_USHORT:
			case TextureFormat::RG_INTEGER:
			case TextureFormat::RG_UINTEGER:
				return 2;

			case TextureFormat::RGB:
			case TextureFormat::RGB_HALF:
			case TextureFormat::RGB_FLOAT:
			case TextureFormat::RGB_SHORT:
			case TextureFormat::RGB_USHORT:
			case TextureFormat::RGB_INTEGER:
			case TextureFormat::RGB_UINTEGER:
				return 3;

			case TextureFormat::RGBA:
			case TextureFormat::RGBA_HALF:
			case TextureFormat::RGBA_FLOAT:
			case TextureFormat::RGBA_SHORT:
			case TextureFormat::RGBA_USHORT:
			case TextureFormat::RGBA_INTEGER:
			case TextureFormat::RGBA_UINTEGER:
				return 4;
			}
			return 0;
		}



		/// @ingroup VizFunction
		/// @brief `getBytesPerPixel` 값을 반환합니다.
		/// @param val `val` 설정하거나 사용할 값을 전달합니다.
		/// @return 계산되거나 조회된 값을 반환합니다.
		inline size_t getBytesPerPixel(TextureFormat val)
		{
			const auto ch = numComponents(val);
			const auto pixelType = getPixelType(val);

			switch (pixelType)
			{
			case GL_UNSIGNED_BYTE:
				return ch;
			case GL_SHORT:
			case GL_UNSIGNED_SHORT:
			case GL_HALF_FLOAT:
				return ch * 2;
			case GL_INT:
			case GL_UNSIGNED_INT:
			case GL_FLOAT:
			case GL_DEPTH_COMPONENT32:
			case GL_DEPTH24_STENCIL8:
				return ch * 4;
			default:
				return ch;
			}
			return ch;
		}
	}
}
