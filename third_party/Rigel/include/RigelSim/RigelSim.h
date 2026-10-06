#pragma once

#include "RigelCore/RigelCore.h"
#include "RigelRad/RigelRad.h"
#include "RigelRadEx/RigelRadEx.h"


#ifdef RIGELSIM_EXPORTS
#	define RIGELSIM_API __declspec(dllexport)
#else
#	define RIGELSIM_API __declspec(dllimport)
#	ifndef __RIGELSIM_LINKAGE__
#	define __RIGELSIM_LINKAGE__
#		ifdef _DEBUG
#			pragma comment(lib, "RigelSimd.lib")
#		else
#			pragma comment(lib, "RigelSim.lib")
#		endif
#	endif
#endif

#include "XrayImageSimulation.h"
#include "XraySpectrumSimulation.h"
#include "XrayScatterSimulation.h"


RIGELSIM_API void rgInitSim();
RIGELSIM_API void rgSetupSimDataPath(const rg::String& datapath = L"");
