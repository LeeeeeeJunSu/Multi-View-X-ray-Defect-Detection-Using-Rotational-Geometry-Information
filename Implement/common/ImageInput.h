#pragma once
#include "Config.h"

namespace xray
{
RgImage2fPtr loadXray(const rg::String& path, const Config& config);
// Training export and inference share the same clamped linear remap and uint8 cast.
RgImage2bPtr prepareInputImage(RgImage2f* image, const Config& config);
} // namespace xray
