#pragma once

#ifdef RIGELLEARNINGCOMMON_EXPORTS
#	define RIGELLEARNINGCOMMON_API __declspec(dllexport)
#else
#	define RIGELLEARNINGCOMMON_API __declspec(dllimport)
#	ifndef __RIGELLEARNINGCOMMON_LINKAGE__
#	define __RIGELLEARNINGCOMMON_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelLearningCommon")
#	endif
#endif

#include "RigelCore/RigelCore.h"
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelRegistration/RigelRegistration.h"
#include "RigelLearningCommon/RgLearningDef.h"

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelLearningCommonAll.h"
#endif
