#pragma once

#include "Rigel/RgLibraryDef.h"

#ifdef RIGELRAD_EXPORTS
#	define RIGELRAD_API __declspec(dllexport)
#else
#	define RIGELRAD_API __declspec(dllimport)
#	ifndef __RIGELRAD_LINKAGE__
#	define __RIGELRAD_LINKAGE__
__RG_LINK_LIBRARY__("RigelRad")
#	endif
#endif
