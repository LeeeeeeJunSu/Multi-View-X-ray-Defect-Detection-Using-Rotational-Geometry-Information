#pragma once

#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DParameterGrid.h"
#include <functional>

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief ParameterGrid의 설정 행은 scroll하고 description은 하단에 고정하는 host를 만든다.
		 */
		RIGELPIPELINEUI_API D2DPanelPtr CreateParameterGridSplitHost(
			const D2DParameterGridPtr& parameterGrid,
			const D2DThickness& settingsMargin = D2DThickness(),
			std::function<void()> interactionEnded = {});

		namespace detail
		{
			struct ParameterGridSplitHostLayoutState
			{
				float SettingsScrollY = 0.0f;
				D2D1_RECT_F DescriptionBounds =
					D2D1::RectF();
			};

			RIGELPIPELINEUI_API bool
				TryGetParameterGridSplitHostLayoutState(
					const D2DPanelPtr& host,
					ParameterGridSplitHostLayoutState& state);
		}
	}
}
