#pragma once
#include "RigelCore/RgString.h"
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		struct RIGELPIPELINEUI_API ToolUiPluginLoadDiagnostic
		{
			String Path;
			String ResolvedDll;
			bool Loaded = false;
			String Message;
		};

		RIGELPIPELINEUI_API bool TryResolveToolUiPluginManifest(
			const String& manifestPath,
			String& outResolvedDll,
			String& outError);

		RIGELPIPELINEUI_API size_t LoadToolUiContributionPluginsFromDirectory(
			const String& directory,
			std::vector<ToolUiPluginLoadDiagnostic>* diagnostics = nullptr);
	}
}
