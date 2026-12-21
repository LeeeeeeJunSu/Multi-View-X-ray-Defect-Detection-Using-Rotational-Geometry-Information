#pragma once
#include "AngleModels.h"
#include "Config.h"

namespace xray
{
// Prepare the same volume holdouts for each angle and train/export one method-specific predictor at a time.
std::vector<AngleModel> trainAngleModels(const std::vector<Config>& configs, Method method,
                                         const rg::String& runDirectory, bool prepareOnly);
} // namespace xray
