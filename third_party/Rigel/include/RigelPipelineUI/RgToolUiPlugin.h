#pragma once

namespace rg
{
	namespace pipelineui
	{
		constexpr const char* ToolUiPluginAbiTagEntryName = "rgToolUiPluginAbiTag";
		constexpr const char* ToolUiPluginRegisterEntryName =
			"rgRegisterPipelineToolUiContributions";

		inline const wchar_t* ToolUiPluginAbiTag()
		{
			return L"RigelPipelineUI.ToolUiContribution.v1";
		}

		using ToolUiPluginAbiTagFn = const wchar_t* (*)();
		using ToolUiPluginRegisterFn = bool (*)();
	}
}
