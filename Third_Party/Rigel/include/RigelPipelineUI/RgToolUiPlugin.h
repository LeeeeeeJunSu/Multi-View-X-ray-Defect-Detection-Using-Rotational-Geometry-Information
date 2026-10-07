#pragma once
#include "Rigel/RgLibraryDef.h"
#include <iterator>

#if !defined(_WIN64)
#error "Tool UI plugins support x64 builds only."
#endif

#if !defined(_ITERATOR_DEBUG_LEVEL)
#error "Tool UI plugins require _ITERATOR_DEBUG_LEVEL."
#endif

#define RG_TOOL_UI_PLUGIN_WIDEN_HELPER(x) L ## x
#define RG_TOOL_UI_PLUGIN_WIDEN(x) RG_TOOL_UI_PLUGIN_WIDEN_HELPER(x)

#ifdef _DEBUG
#define RG_TOOL_UI_PLUGIN_ABI_CONFIG L"debug"
#else
#define RG_TOOL_UI_PLUGIN_ABI_CONFIG L"release"
#endif

namespace rg
{
	namespace pipelineui
	{
		constexpr const char* ToolUiPluginAbiTagEntryName = "rgToolUiPluginAbiTag";
		constexpr const char* ToolUiPluginRegisterEntryName =
			"rgRegisterPipelineToolUiContributions";

		inline const wchar_t* ToolUiPluginAbiTag()
		{
			return L"RigelPipelineUI.ToolUiContribution.v2;rigel-"
				RG_TOOL_UI_PLUGIN_WIDEN(RG_STRINGIFY(RG_VERSION))
				L";" RG_TOOL_UI_PLUGIN_WIDEN(
					RG_STRINGIFY(PLATFORM_TOOLSET))
				L";x64;" RG_TOOL_UI_PLUGIN_ABI_CONFIG L";idl"
				RG_TOOL_UI_PLUGIN_WIDEN(
					RG_STRINGIFY(_ITERATOR_DEBUG_LEVEL));
		}

		using ToolUiPluginAbiTagFn = const wchar_t* (*)();
		using ToolUiPluginRegisterFn = bool (*)();
	}
}

#undef RG_TOOL_UI_PLUGIN_ABI_CONFIG
#undef RG_TOOL_UI_PLUGIN_WIDEN
#undef RG_TOOL_UI_PLUGIN_WIDEN_HELPER
