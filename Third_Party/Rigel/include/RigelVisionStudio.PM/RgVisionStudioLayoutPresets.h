#pragma once
#include "RigelVisionStudio/RgVisionStudioApplication.h"
#include "RigelVisionStudio/RgVisionStudioDomain.h"
#include "RigelPipeline/RgJobTemplate.h"
#include "RigelPipelineUI/RgJobLayoutPresets.h"
#include "RigelPipelineUI/RgToolListPanel.h"

#include <vector>

namespace rg
{
	namespace rvs
	{
		struct RIGELVISIONSTUDIO_PM_API StudioToolPaletteView
		{
			String Id;
			String Label;
			pipelineui::ToolListFilter Filter;
			bool Visible = false;
		};

		RIGELVISIONSTUDIO_PM_API std::vector<StudioResolvedToolPalette> ResolveStudioToolPalettes(
			const StudioTemplateCatalog& catalog,
			const String& jobTemplateId);

		RIGELVISIONSTUDIO_PM_API StudioToolPaletteView ProjectCombinedStudioToolPaletteView(
			const std::vector<StudioResolvedToolPalette>& palettes,
			const String& jobTemplateId);
		RIGELVISIONSTUDIO_PM_API StudioToolPaletteView ProjectCombinedStudioToolPaletteView(
			const std::vector<StudioResolvedToolPalette>& palettes,
			const String& jobTemplateId,
			const pipelineui::D2DStringResolver& strings);

		RIGELVISIONSTUDIO_PM_API std::vector<StudioToolPaletteView> GetStudioToolPaletteViews(
			const JobTemplate& jobTemplate,
			const StudioOptions& studioOptions,
			const JobEditorPolicy* policy);
		RIGELVISIONSTUDIO_PM_API std::vector<StudioToolPaletteView> GetStudioToolPaletteViews(
			const JobTemplate& jobTemplate,
			const StudioOptions& studioOptions,
			const JobEditorPolicy* policy,
			const pipelineui::D2DStringResolver& strings);
		RIGELVISIONSTUDIO_PM_API std::vector<StudioToolPaletteView> GetStudioToolPaletteViews(
			const StudioJobPresentation& presentation,
			const pipelineui::D2DStringResolver& strings = pipelineui::D2DStringResolver());

		RIGELVISIONSTUDIO_PM_API pipelineui::layout::JobLayoutPresetInstancePtr CreateLayoutForJobTemplate(
			const JobTemplate& jobTemplate,
			PipelineToolRegistryPtr registry,
			const StudioOptions& studioOptions,
			const pipelineui::layout::JobLayoutPresetOptions& layoutOptions = pipelineui::layout::JobLayoutPresetOptions());

		RIGELVISIONSTUDIO_PM_API pipelineui::layout::JobLayoutPresetInstancePtr CreateLayoutForStudioJob(
			const StudioApplicationController& application,
			StudioJobId jobId,
			const pipelineui::layout::JobLayoutPresetOptions& layoutOptions = pipelineui::layout::JobLayoutPresetOptions());
	}
}
