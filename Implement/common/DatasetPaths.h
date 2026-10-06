#pragma once
#include <RigelCore/RigelCore.h>

namespace xray
{
// An explicit run folder or an output root with a completed latest.json pointer.
rg::String resolveRunDirectory(const rg::String& path);
rg::String createRunDirectory(const rg::String& outputRoot);
void publishLatestRun(const rg::String& outputRoot, const rg::String& runDirectory);
} // namespace xray
