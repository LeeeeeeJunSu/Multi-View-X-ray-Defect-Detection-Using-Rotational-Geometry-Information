#ifndef __RIGELRADEX_LIB_HEADER__
#define __RIGELRADEX_LIB_HEADER__





#ifdef RIGELRADEX_EXPORTS
#	define RIGELRADEX_API __declspec(dllexport)
#else
#	define RIGELRADEX_API __declspec(dllimport)
#	ifndef __RIGELRADEX_LINKAGE__
#	define __RIGELRADEX_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelRadEx")
#	endif
#endif

#include "RigelCore/RigelCore.h"

#pragma push_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")
#undef RIGEL_TRANSITIVE_HEADER_INCLUDE
#define RIGEL_TRANSITIVE_HEADER_INCLUDE
#include "RigelImageProcessing/RigelImageProcessing.h"
#if defined(RIGEL_INTERNAL_BUILD)
#include "RigelPipeline/RigelPipeline.h"
#endif
#include "RigelRad/RigelRad.h"
#include "RigelOptimizer/RigelOptimizer.h"
#include "RigelRegistration/RigelRegistration.h"
#include "RigelRegistration2D3D/RigelRegistration2D3D.h"
#pragma pop_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")

#include "RgRadExDef.h"

namespace rg
{
	namespace rad
	{
		template <uint Dim>
		class ProjectionGeometry;
		rgPointerDeclaration(ThreeDGeometry);
	}
}

namespace rg
{
	namespace rad
	{
		enum class ExReconFunctionType{
			Basic,	// Basic License
			MEC,	// Mechanical Error Compensation
			CBFR,	// Conebeam Artifact Free Reconstruction (Helical)
		};
		RIGELRADEX_API bool checkExternalReconstructionModuleLicense(ExReconFunctionType type, int timeout_milliseconds = 2000);
	}
}

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelRadExAll.h"
#endif
