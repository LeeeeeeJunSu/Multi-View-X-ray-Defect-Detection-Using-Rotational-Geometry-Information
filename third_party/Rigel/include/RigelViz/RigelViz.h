#pragma once


#ifdef RIGELVIZ_EXPORTS
#	define RIGELVIZ_API __declspec(dllexport)
#else
#	define RIGELVIZ_API __declspec(dllimport)
#	ifndef __RIGELVIZ_LINKAGE__
#	define __RIGELVIZ_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelViz")
#	endif
#endif

#include "RigelCore/RigelCore.h"
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgCoordinateSpaceTree.h"

#if defined(RIGEL_INTERNAL_BUILD)
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelUI/RigelUI.h"
#endif

#include "RgVizDef.h"

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelVizAll.h"
#endif
