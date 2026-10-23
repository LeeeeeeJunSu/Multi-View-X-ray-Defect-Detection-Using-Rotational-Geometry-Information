#pragma once
#include "Config.h"

namespace xray
{
struct TrainingData
{
    rg::String taskDirectory;
    rg::String reportPath;
};

TrainingData prepareTrainingData(const std::vector<Config>& configs, Method method,
                                 const rg::String& trainingDirectory);
} // namespace xray
