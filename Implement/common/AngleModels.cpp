#include "AngleModels.h"
#include <algorithm>
#include <cmath>

namespace xray
{
double normalizedModelAngle(double angle, double periodDeg)
{
    if (!std::isfinite(angle))
        throw rg::Exception(L"Angle models require finite gantry angles.");
    if (!std::isfinite(periodDeg) || periodDeg <= 0 || periodDeg > 360.0)
        throw rg::Exception(L"Angle models require a positive period no greater than 360 degrees.");
    double value = std::fmod(angle, periodDeg);
    if (value < 0)
        value += periodDeg;
    return value < 1e-6 || periodDeg - value < 1e-6 ? 0.0 : value;
}

size_t selectAngleModel(const std::vector<AngleModel>& models, double angle, double periodDeg)
{
    const double target = normalizedModelAngle(angle, periodDeg);
    size_t found = models.size();
    for (size_t index = 0; index < models.size(); ++index)
    {
        const double distance = std::abs(normalizedModelAngle(models[index].angleDeg, periodDeg) - target);
        if (std::min(distance, periodDeg - distance) <= 1e-4)
        {
            if (found != models.size())
                throw rg::Exception(L"Multiple angle models match the same gantry angle.");
            found = index;
        }
    }
    if (found == models.size())
        throw rg::Exception(L"No angle model matches an acquisition gantry angle.");
    return found;
}
} // namespace xray
