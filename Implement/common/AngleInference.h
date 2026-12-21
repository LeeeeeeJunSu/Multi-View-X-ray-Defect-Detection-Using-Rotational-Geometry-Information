#pragma once
#include "AngleModels.h"
#include "Config.h"
#include <vector>

namespace xray
{
struct CachedAnglePrediction
{
    RgImage2fPtr score;
    double inferenceMs = 0;
    float imageScore = -1;
    size_t modelIndex = 0;
};

struct AnglePredictions
{
    std::vector<std::vector<CachedAnglePrediction>> groups;
    std::vector<double> modelLoadMs;
    size_t inferredViews = 0;
};

// Load one method-specific angle model at a time, retaining every source view's host score map between models.
AnglePredictions prepareAnglePredictions(const std::vector<Config>& configs, Method method,
                                         const std::vector<AngleModel>& models);
} // namespace xray
