#pragma once
#include "Config.h"

namespace xray
{
// Trains through the local/shared-filesystem Neuro-T Engine and returns model.net.
rg::String trainModel(const Config& config, Method method, const rg::String& taskDirectory,
                      const rg::String& trainingDirectory);
} // namespace xray
