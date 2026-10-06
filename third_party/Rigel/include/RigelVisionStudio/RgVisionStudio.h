#pragma once

#include "RigelCore/RigelCore.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelPipelineUI/RigelPipelineUI.h"

#ifdef RIGELVISIONSTUDIO_EXPORTS
#define RIGELVISIONSTUDIO_API __declspec(dllexport)
#else
#define RIGELVISIONSTUDIO_API __declspec(dllimport)
#endif

namespace rg
{
	namespace rvs
	{
		struct StudioOptions;
		struct StudioApplicationOptions;
		struct StudioImage2DThumbnailItem;
		struct StudioJobInfo;
		struct StudioJobRecordSnapshot;
		struct StudioRecipeDocumentDiagnostic;
		struct StudioTemplateCatalogItem;
		rgPointerDeclaration(StudioApplicationController);
		rgPointerDeclaration(StudioRecipeDocument);
		class StudioSession;
	}
}

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RgVisionStudioAll.h"
#endif
