#pragma once

#ifdef RIGELLEARNING_EXPORTS
#	define RIGELLEARNING_API __declspec(dllexport)
#else
#	define RIGELLEARNING_API __declspec(dllimport)
#	ifndef __RIGELLEARNING_LINKAGE__
#	define __RIGELLEARNING_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelLearning")
#	endif
#endif

#include "RigelCore/RigelCore.h"
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelLearningCommon/RigelLearningCommon.h"

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelLearningAll.h"
#endif
