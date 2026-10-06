#pragma once
#include <gl/glew.h>
#include <iostream>


namespace rg
{
	/// @ingroup VizFunction
	/// @brief `initializeGLEW` 초기화 작업을 수행합니다.
	RIGELVIZ_API void initializeGLEW();

	/// @ingroup VizFunction
	/// @brief `getGlErrorMessage` 값을 반환합니다.
	/// @param error `error` 인자를 전달합니다.
	/// @return 계산되거나 조회된 값을 반환합니다.
	RIGELVIZ_API String getGlErrorMessage(GLenum error);

	/// @ingroup VizFunction
	/// @brief `_CheckGlError` 작업을 수행합니다.
	RIGELVIZ_API void _CheckGlError();
}



#undef CheckGlError
#ifdef NDEBUG
#	define CheckGlError() (0)
#else
#	define CheckGlError() 		{GLenum glError = glGetError();	\
								if (glError != GL_NO_ERROR)		\
									rgGenericExceptionMacro(RuntimeError, getGlErrorMessage(glError)); }
#endif




#ifdef _DEBUG
#	define GL_CHECK(stmt)	stmt; \
							{GLenum glError = glGetError();	\
							if (glError != GL_NO_ERROR)		\
								rgGenericExceptionMacro(RuntimeError, getGlErrorMessage(glError)); }
#else
#	define GL_CHECK(stmt) stmt
#endif



#define ThrowIfGlError()


#define PRINT_VALUE(CMD) std::cout << #CMD << " = " << CMD << std::endl;
#define PRINT_CLASSVALUE(CLASS, CMD) std::cout << #CLASS << "::" << #CMD << " = " << CMD << std::endl;
