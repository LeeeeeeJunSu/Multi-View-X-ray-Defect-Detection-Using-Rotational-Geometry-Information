#pragma once
#include <cstddef>
#include <vector>
#include <RigelCore/RigelCore.h>

namespace xray
{
struct AngleModel
{
    double angleDeg = 0;
    rg::String modelPath;
    rg::String trainingDirectory;
};

double normalizedModelAngle(double angle, double periodDeg = 360.0);
size_t selectAngleModel(const std::vector<AngleModel>& models, double angle, double periodDeg = 360.0);
} // namespace xray
