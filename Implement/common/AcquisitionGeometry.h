#pragma once
#include "Defect.h"

namespace xray
{
// Projection/reconstruction uses an equivalent source/detector gantry frame.
// The bundled SDK physically rotates the phantom with a stationary +Y beam;
// that object rotation uses the negative angle.
inline DefectMatrix3 acquisitionRotation(const rg::String& axis, double angleDeg)
{
    if (!std::isfinite(angleDeg))
        throw rg::Exception(L"Acquisition angle must be finite.");
    const double angle = std::remainder(angleDeg, 360.0) * 0.017453292519943295769;
    const double c = std::cos(angle), s = std::sin(angle);
    if (axis == L"x")
        return {{{1, 0, 0}, {0, c, -s}, {0, s, c}}};
    if (axis == L"z")
        return {{{c, -s, 0}, {s, c, 0}, {0, 0, 1}}};
    throw rg::Exception(L"acquisition.rotation_axis must be x or z.");
}

inline std::array<double, 3> rotateAcquisitionPoint(const DefectMatrix3& rotation, const std::array<double, 3>& point)
{
    std::array<double, 3> result{};
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
            result[row] += rotation[row][column] * point[column];
    return result;
}
} // namespace xray
