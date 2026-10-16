#include "VolumeGeneration.h"
#include <algorithm>
#include <cmath>

namespace xray::volume_generation
{
namespace
{
constexpr double pi = 3.14159265358979323846;

bool containsXY(const Settings& settings, double x, double y)
{
    const double radius = std::hypot(x, y);
    const double outerRadius = settings.centralVoidDiameterMm / 2;
    if (radius > outerRadius + 1e-12 * outerRadius)
        return false;
    if (settings.centralVoidShape == L"cylinder" || radius == 0)
        return true;
    const double step = pi / settings.centralVoidPointCount;
    const double rotation = std::remainder(settings.centralVoidRotationDeg, 360.0) * pi / 180;
    double angle = std::fmod(std::atan2(y, x) - rotation, 2 * pi);
    if (angle < 0)
        angle += 2 * pi;
    const auto edge = std::min(static_cast<unsigned int>(angle / step), 2 * settings.centralVoidPointCount - 1);
    const double local = std::clamp(angle - edge * step, 0.0, step);
    const double firstRadius = edge % 2 == 0 ? outerRadius : settings.centralVoidInnerDiameterMm / 2;
    const double secondRadius = edge % 2 == 0 ? settings.centralVoidInnerDiameterMm / 2 : outerRadius;
    // Intersect the point's ray with the straight polygon edge between alternating radii.
    const double boundary = firstRadius * secondRadius * std::sin(step) /
                            (secondRadius * std::sin(step - local) + firstRadius * std::sin(local));
    return radius <= boundary + 1e-12 * outerRadius;
}

std::array<double, 2> vertex(const Settings& settings, unsigned int index)
{
    const double radius = (index % 2 == 0 ? settings.centralVoidDiameterMm : settings.centralVoidInnerDiameterMm) / 2;
    const double angle =
        std::remainder(settings.centralVoidRotationDeg, 360.0) * pi / 180 + index * pi / settings.centralVoidPointCount;
    return {radius * std::cos(angle), radius * std::sin(angle)};
}
} // namespace

bool centralVoidContainsPoint(const Settings& settings, const std::array<double, 3>& point)
{
    return std::abs(point[2]) <= settings.centralVoidLengthMm / 2 && containsXY(settings, point[0], point[1]);
}

bool centralVoidIntersectsDefect(const Settings& settings, const xray::Defect& defect)
{
    const auto extent = xray::defectHalfExtents(defect);
    if (std::abs(defect.centerMm[2]) - extent[2] >= settings.centralVoidLengthMm / 2)
        return false;
    const double radius = xray::defectTransverseRadius(defect, 2);
    const double radialDistance = std::hypot(defect.centerMm[0], defect.centerMm[1]);
    if (radialDistance - radius >= settings.centralVoidDiameterMm / 2)
        return false;
    if (settings.centralVoidShape == L"cylinder" || containsXY(settings, defect.centerMm[0], defect.centerMm[1]))
        return true;
    // The transverse ellipse fits in this disk. Reject disk/polygon intersections,
    // while permitting small defects in solid star valleys inside the outer circle.
    for (unsigned int index = 0; index < 2 * settings.centralVoidPointCount; ++index)
    {
        const auto first = vertex(settings, index), second = vertex(settings, index + 1);
        const double dx = second[0] - first[0], dy = second[1] - first[1];
        const double t = std::clamp(((defect.centerMm[0] - first[0]) * dx + (defect.centerMm[1] - first[1]) * dy) /
                                        (dx * dx + dy * dy),
                                    0.0, 1.0);
        const double distance =
            std::hypot(defect.centerMm[0] - first[0] - t * dx, defect.centerMm[1] - first[1] - t * dy);
        if (distance < radius)
            return true;
    }
    return false;
}
} // namespace xray::volume_generation
