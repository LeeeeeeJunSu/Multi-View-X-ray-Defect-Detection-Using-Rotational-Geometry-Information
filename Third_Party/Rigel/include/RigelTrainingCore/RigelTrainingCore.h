#pragma once

#ifdef RIGELTRAININGCORE_EXPORTS
#	define RIGELTRAININGCORE_API __declspec(dllexport)
#else
#	define RIGELTRAININGCORE_API __declspec(dllimport)
#	ifndef __RIGELTRAININGCORE_LINKAGE__
#	define __RIGELTRAININGCORE_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelTrainingCore")
#	endif

#endif

#include "RigelCore/RigelCore.h"
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelLearningCommon/RigelLearningCommon.h"
#include "RigelLearning/RigelLearning.h"
#include "RigelTrainingCore/RigelTrainingCoreDef.h"
