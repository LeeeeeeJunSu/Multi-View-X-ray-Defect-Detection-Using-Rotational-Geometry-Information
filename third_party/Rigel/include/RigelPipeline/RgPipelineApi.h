#pragma once

#include "Rigel/RgLibraryDef.h"

#ifdef RIGELPIPELINE_EXPORTS
#	define RIGELPIPELINE_API __declspec(dllexport)
#else
#	define RIGELPIPELINE_API __declspec(dllimport)
#	ifndef __RIGELPIPELINE_LINKAGE__
#	define __RIGELPIPELINE_LINKAGE__
__RG_LINK_LIBRARY__("RigelPipeline")
#	endif
#endif
