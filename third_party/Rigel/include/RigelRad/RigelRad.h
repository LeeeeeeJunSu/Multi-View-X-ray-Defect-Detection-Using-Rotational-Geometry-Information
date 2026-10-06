#ifndef __RIGEL_RAD_LIB_HEADER__
#define __RIGEL_RAD_LIB_HEADER__
#include "RigelCore/RigelCore.h"

#pragma push_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")
#undef RIGEL_TRANSITIVE_HEADER_INCLUDE
#define RIGEL_TRANSITIVE_HEADER_INCLUDE
#include "RigelImageProcessing/RigelImageProcessing.h"
#pragma pop_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")

#include "RigelRad/RgRadDef.h"

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelRadAll.h"
#endif
