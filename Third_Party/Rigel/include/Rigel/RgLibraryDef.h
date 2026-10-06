#pragma once
#include "RgVersionDef.h"

#define RG_CONCAT_HELPER(a, b, c) a ## b ## c
#define RG_CONCAT(a, b, c) RG_CONCAT_HELPER(a, b, c)
#define RG_STRINGIFY_HELPER(x) #x
#define RG_STRINGIFY(x) RG_STRINGIFY_HELPER(x)

#if defined(_MSC_VER)
#	if _MSC_VER < 1900							// Unsupported old version
#		error "This version of Visual Studio is not supported."
#	elif _MSC_VER == 1900						// Visual Studio 2015 (v140)
#		define PLATFORM_TOOLSET		v140
#	elif _MSC_VER >= 1920 && _MSC_VER < 1930	// Visual Studio 2019 (v142)
#		define PLATFORM_TOOLSET		v142
#	else
#		define PLATFORM_TOOLSET		v142
#	endif
#else
#		define PLATFORM_TOOLSET		v142		// Forces use of v142.
#endif

#ifdef _DEBUG
#	define RG_LIB_NAME(base, version, toolset)	base "_" RG_STRINGIFY(version) "d_" RG_STRINGIFY(PLATFORM_TOOLSET) ".lib"
#	define RG_LIB_NAME2(base, toolset)	base "d_" RG_STRINGIFY(PLATFORM_TOOLSET) ".lib"
#else
#	define RG_LIB_NAME(base, version, toolset)	base "_" RG_STRINGIFY(version) "_" RG_STRINGIFY(PLATFORM_TOOLSET) ".lib"
#	define RG_LIB_NAME2(base, toolset)	base "_" RG_STRINGIFY(PLATFORM_TOOLSET) ".lib"
#endif

#define __RG_LINK_LIBRARY__(name)	__pragma(comment(lib, RG_LIB_NAME(name, RG_VERSION, PLATFORM_TOOLSET)))
#define __RG_LINK_LIBRARY2__(name)	__pragma(comment(lib, RG_LIB_NAME2(name, PLATFORM_TOOLSET)))


