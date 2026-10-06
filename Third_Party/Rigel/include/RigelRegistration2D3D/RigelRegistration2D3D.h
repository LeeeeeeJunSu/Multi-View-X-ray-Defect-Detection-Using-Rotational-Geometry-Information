#ifndef RIGEL_REGISTRATION_2D3D_HEADER_INCLUDED
#define RIGEL_REGISTRATION_2D3D_HEADER_INCLUDED


#ifdef RIGELREGISTRATION2D3D_EXPORTS
#	define RIGELREGISTRATION2D3D_API __declspec(dllexport)
#else
#	define RIGELREGISTRATION2D3D_API __declspec(dllimport)
#	ifndef __RIGELREGISTRATION2D3D_LINKAGE__
#	define __RIGELREGISTRATION2D3D_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelRegistration2D3D")
#	endif
#endif


#include "RigelCore/RigelCore.h"

#pragma push_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")
#undef RIGEL_TRANSITIVE_HEADER_INCLUDE
#define RIGEL_TRANSITIVE_HEADER_INCLUDE
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelOptimizer/RigelOptimizer.h"
#include "RigelRegistration/RigelRegistration.h"
#include "RigelRad/RigelRad.h"
#pragma pop_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")

#include "RgRegistration2D3DDef.h"

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelRegistration2D3DAll.h"
#endif
