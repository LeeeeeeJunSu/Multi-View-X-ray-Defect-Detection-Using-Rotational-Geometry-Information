#pragma once
#include "GlObject.h"

namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `PixelFormat` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class PixelFormat {
			R = GL_RED, ///< R 옵션을 의미합니다.
			RG = GL_RG, ///< RG 옵션을 의미합니다.
			RGB = GL_RGB, ///< RGB 옵션을 의미합니다.
			BRG = GL_BGR, ///< BRG 옵션을 의미합니다.
			RGBA = GL_RGBA, ///< RGBA 옵션을 의미합니다.
			BGRA = GL_BGRA, ///< BGRA 옵션을 의미합니다.
			R_INTEGER = GL_RED_INTEGER, ///< R_INTEGER 옵션을 의미합니다.
			RG_INTEGER = GL_RG_INTEGER, ///< RG_INTEGER 옵션을 의미합니다.
			RGB_INTEGER = GL_RGB_INTEGER, ///< RGB_INTEGER 옵션을 의미합니다.
			BGR_INTEGER = GL_BGRA_INTEGER, ///< BGR_INTEGER 옵션을 의미합니다.
			RGBA_INTEGER = GL_RGBA_INTEGER, ///< RGBA_INTEGER 옵션을 의미합니다.
			BGRA_INTEGER = GL_BGRA_INTEGER, ///< BGRA_INTEGER 옵션을 의미합니다.
			DEPTH = GL_DEPTH_COMPONENT, ///< DEPTH 옵션을 의미합니다.
			DEPTH_STENCIL = GL_DEPTH24_STENCIL8, ///< DEPTH_STENCIL 옵션을 의미합니다.
			STENCIL = GL_STENCIL_INDEX, ///< STENCIL 옵션을 의미합니다.

		};

		/// @ingroup VizEnum
		/// @brief `PixelType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class PixelType {
			UNSIGNED_BYTE = GL_UNSIGNED_BYTE, ///< UNSIGNED_BYTE 옵션을 의미합니다.
			BYTE = GL_BYTE, ///< BYTE 옵션을 의미합니다.
			UNSIGNED_SHORT = GL_UNSIGNED_SHORT, ///< UNSIGNED_SHORT 옵션을 의미합니다.
			SHORT = GL_SHORT, ///< SHORT 옵션을 의미합니다.
			UNSIGNED_INT = GL_UNSIGNED_INT, ///< UNSIGNED_INT 옵션을 의미합니다.
			INT = GL_INT, ///< INT 옵션을 의미합니다.
			HALF_FLOAT = GL_HALF_FLOAT, ///< HALF_FLOAT 옵션을 의미합니다.
			FLOAT = GL_FLOAT, ///< FLOAT 옵션을 의미합니다.
		};
	}
}
