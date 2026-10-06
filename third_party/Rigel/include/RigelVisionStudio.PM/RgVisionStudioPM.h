#pragma once

#include "RigelCore/RigelCore.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelUI/RigelUI.h"
#include "RigelPipelineUI/RigelPipelineUI.h"
#include "RigelVisionStudio/RgVisionStudio.h"

#ifdef RIGELVISIONSTUDIO_PM_EXPORTS
#define RIGELVISIONSTUDIO_PM_API __declspec(dllexport)
#else
#define RIGELVISIONSTUDIO_PM_API __declspec(dllimport)
#endif

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RgVisionStudioPMAll.h"
#endif
