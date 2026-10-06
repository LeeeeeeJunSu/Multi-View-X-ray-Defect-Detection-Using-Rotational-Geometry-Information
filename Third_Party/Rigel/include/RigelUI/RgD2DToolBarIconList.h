#pragma once

#include "RigelUI/RgD2DToolBar.h"
#include "RigelCore/RgImage.h"

#include <cstddef>
#include <utility>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		struct RIGELUI_API D2DToolBarIconListOptions
		{
			int IconWidth = 16;
			int IconHeight = 16;
			int MarginX = 0;
			int MarginY = 0;
			int SpacingX = 0;
			int SpacingY = 0;
			D2DToolBarBitmapOptions BitmapOptions;
		};

		class RIGELUI_API D2DToolBarIconList
		{
		public:
			static D2DToolBarIconList fromRgbImage(RgImage2rgbPtr image, const D2DToolBarIconListOptions& options);
			static D2DToolBarIconList fromRgbaImage(RgImage2rgbaPtr image, const D2DToolBarIconListOptions& options);

			size_t count() const;
			bool empty() const;

			bool setKey(size_t index, const String& key);
			D2DToolBarIcon getIcon(size_t index) const;
			D2DToolBarIcon getIcon(const String& key) const;

		private:
			size_t findKeyIndex(const String& key) const;

		private:
			std::vector<D2DToolBarIcon> m_icons;
			std::vector<std::pair<String, size_t>> m_keyIndexes;
		};
	}
}
