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

		/**
		 * @brief Tool UI plugin manifest에서 단일 DLL 경로를 해석한다.
		 * @param manifestPath UTF-8 manifest 파일 경로.
		 * @param outResolvedDll 성공 시 manifest 위치를 기준으로 해석한 DLL 경로.
		 * @param outError 실패 진단.
		 * @return 유효한 DLL entry가 정확히 하나이면 true, 그렇지 않으면 false.
		 * @details UTF-8 BOM, 빈 줄과 '#' 주석을 허용한다. DLL entry는 상대 경로를 권장하며
		 * manifest 위치를 기준으로 해석한다. 기존 호환을 위해 absolute 경로도 허용한다.
		 * 하나의 manifest에는 DLL 하나만 허용되므로 DLL마다 별도 manifest를 사용한다.
		 */
		RIGELPIPELINEUI_API bool TryResolveToolUiPluginManifest(
			const String& manifestPath,
			String& outResolvedDll,
			String& outError);

		RIGELPIPELINEUI_API size_t LoadToolUiContributionPluginsFromDirectory(
			const String& directory,
			std::vector<ToolUiPluginLoadDiagnostic>* diagnostics = nullptr);
	}
}
