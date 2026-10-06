#pragma once

#include "RigelCore/RgString.h"

#include <cstdint>
#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioProfileIconPreviewStatus
		{
			Unavailable,
			DefaultEmbedded,
			ValidCustom,
			InvalidConfigured
		};

		struct RIGELVISIONSTUDIO_PM_API StudioProfileIconPreview
		{
			StudioProfileIconPreviewStatus Status = StudioProfileIconPreviewStatus::Unavailable;
			uint32_t Width = 0;
			uint32_t Height = 0;
			uint32_t Stride = 0;
			std::vector<uint8_t> Pbgra;
			String Diagnostic;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioProfileIconImportResult
		{
			String IconFileName;
			String Diagnostic;
			bool Succeeded = false;
			bool Cancelled = false;
		};
	}
}
