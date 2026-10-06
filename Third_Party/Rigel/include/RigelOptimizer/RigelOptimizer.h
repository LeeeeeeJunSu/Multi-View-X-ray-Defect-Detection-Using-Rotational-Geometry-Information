#ifndef RIGEL_OPTIMIZER_HEADER_INCLUDED
#define RIGEL_OPTIMIZER_HEADER_INCLUDED

#ifdef RIGELOPTIMIZER_EXPORTS
#	define RIGELOPTIMIZER_API __declspec(dllexport)
#else
#	define RIGELOPTIMIZER_API __declspec(dllimport)
#	ifndef __RIGELOPTIMIZER_LINKAGE__
#	define __RIGELOPTIMIZER_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RIGELOPTIMIZER")
#	endif
#endif


#include "RigelCore/RigelCore.h"
#include "RgOptimizerDef.h"

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelOptimizerAll.h"
#endif
