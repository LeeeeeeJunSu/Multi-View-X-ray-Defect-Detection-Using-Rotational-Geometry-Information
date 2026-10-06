#ifndef RIGEL_ANALYSIS_HEADER_INCLUDED
#define RIGEL_ANALYSIS_HEADER_INCLUDED




#ifdef RIGELANALYSIS_EXPORTS
#	define RIGELANALYSIS_API __declspec(dllexport)
#else
#	define RIGELANALYSIS_API __declspec(dllimport)
#	ifndef __RIGELANALYSIS_LINKAGE__
#	define __RIGELANALYSIS_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelAnalysis")
#	endif
#endif



#include "RigelCore/RigelCore.h"

#pragma push_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")
#undef RIGEL_TRANSITIVE_HEADER_INCLUDE
#define RIGEL_TRANSITIVE_HEADER_INCLUDE
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelPipeline/RigelPipeline.h"
#pragma pop_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")

#include "RgAnalysisDef.h"

#endif
