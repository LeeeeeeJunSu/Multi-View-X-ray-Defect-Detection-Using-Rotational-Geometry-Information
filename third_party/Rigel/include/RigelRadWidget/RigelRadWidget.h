#ifndef __RIGEL_RADWIDGET_HEADER__
#define __RIGEL_RADWIDGET_HEADER__



#ifdef RIGELRADWIDGET_EXPORTS
#	define RIGELRADWIDGET_API __declspec(dllexport)
#else
#	define RIGELRADWIDGET_API __declspec(dllimport)
#	ifndef __RIGELRADWIDGET_LINKAGE__
#	define __RIGELRADWIDGET_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelRadWidget")
#	endif
#endif



#include "RigelCore/RigelCore.h"
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelViz/RigelViz.h"
#include "RigelRad/RigelRad.h"
#include "RigelRadEx/RigelRadEx.h"
#include "RgRadWidgetDef.h"

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelRadWidgetAll.h"
#endif

#endif
