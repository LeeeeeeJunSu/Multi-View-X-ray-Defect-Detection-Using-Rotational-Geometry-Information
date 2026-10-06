#pragma once
#include "RgVisionStudioApplication.h"

namespace rg
{
	namespace rvs
	{
		class RIGELVISIONSTUDIO_API StudioSession
		{
		public:
			StudioSession();

			void setOptions(const StudioOptions& options);
			const StudioOptions& options() const;

			bool isRuntimeTuningMode() const;

		private:
			StudioOptions m_options;
		};
	}
}
