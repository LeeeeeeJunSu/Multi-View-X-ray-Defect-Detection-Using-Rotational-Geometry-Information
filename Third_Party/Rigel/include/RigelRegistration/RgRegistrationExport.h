#pragma once

#include "Rigel/RgLibraryDef.h"

#ifdef RIGELREGISTRATION_EXPORTS
#	define RIGELREGISTRATION_API __declspec(dllexport)
#else
#	define RIGELREGISTRATION_API __declspec(dllimport)
#	ifndef __RIGELREGISTRATION_LINKAGE__
#	define __RIGELREGISTRATION_LINKAGE__
__RG_LINK_LIBRARY__("RigelRegistration")
#	endif
#endif
