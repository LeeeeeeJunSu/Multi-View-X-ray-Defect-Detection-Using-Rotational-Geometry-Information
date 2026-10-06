///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RigelImageProcessing.h

#ifndef RIGEL_IMAGE_PROCESSING_HEADER_INCLUDED
#define RIGEL_IMAGE_PROCESSING_HEADER_INCLUDED

#define NOMINMAX

#ifdef RIGELIMAGEPROCESSING_EXPORTS
#	define RIGELIMAGEPROCESSING_API __declspec(dllexport)
#else
#	define RIGELIMAGEPROCESSING_API __declspec(dllimport)
#	ifndef __RIGELIMAGEPROCESSING_LINKAGE__
#	define __RIGELIMAGEPROCESSING_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelImageProcessing")
#	endif
#endif

#include "RigelCore/RigelCore.h"

#pragma push_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")
#undef RIGEL_TRANSITIVE_HEADER_INCLUDE
#define RIGEL_TRANSITIVE_HEADER_INCLUDE
#include "RigelPipeline/RigelPipeline.h"
#pragma pop_macro("RIGEL_TRANSITIVE_HEADER_INCLUDE")

#include "RgImageProcessingDef.h"

/// @brief	namespace for rigel library.
namespace rg
{
	template <typename T, uint Dim>
	struct ScratchBuffer;

	template <typename T, uint Dim, uint NumImgs>
	struct ScratchBufferN;
}

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelImageProcessingAll.h"
#endif
