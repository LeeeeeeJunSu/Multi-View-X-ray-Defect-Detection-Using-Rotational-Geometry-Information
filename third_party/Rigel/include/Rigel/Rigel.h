#pragma once

#ifdef RIGEL_EXPORTS
#	define RIGEL_API __declspec(dllexport)
#else
#	define RIGEL_API __declspec(dllimport)
#	ifndef __RIGEL_LINKAGE__
#	define __RIGEL_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("Rigel")
#	endif
#endif
