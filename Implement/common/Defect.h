#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <RigelCore/RigelCore.h>

namespace xray
{
// Coordinates are in the centered, axis-aligned volume frame, in millimetres.
// Diameter is the longest principal-axis diameter (sphere: its sole diameter).
struct Defect
{
    rg::String id;
    std::array<double, 3> centerMm{};
    double diameterMm = 0;
    size_t voxelCount = 0;
    rg::String shape = L"sphere";
    std::array<double, 3> axisDiametersMm{};
    // Extrinsic X, then Y, then Z rotations: R = Rz * Ry * Rx, in degrees.
    std::array<double, 3> rotationDeg{};
    rg::String type;
    unsigned int materialIndex = 0;
    rg::String interfaceName;
    // Z-axis annular sector; angle is measured from +X toward +Y.
    double interfaceRadiusMm = 0;
    double innerRadiusMm = 0;
    double outerRadiusMm = 0;
    double angleDeg = 0;
    double angularSpanDeg = 0;
    double lengthMm = 0;
    double arcLengthMm = 0;
};

using DefectMatrix3 = std::array<std::array<double, 3>, 3>;

inline std::array<double, 3> defectAxisDiameters(const Defect& defect)
{
    return defect.shape == L"sphere" ? std::array<double, 3>{defect.diameterMm, defect.diameterMm, defect.diameterMm}
                                     : defect.axisDiametersMm;
}

inline DefectMatrix3 defectRotation(const Defect& defect)
{
    constexpr double radians = 0.017453292519943295769;
    const double x = std::remainder(defect.rotationDeg[0], 360.0) * radians;
    const double y = std::remainder(defect.rotationDeg[1], 360.0) * radians;
    const double z = std::remainder(defect.rotationDeg[2], 360.0) * radians;
    const double cx = std::cos(x), sx = std::sin(x), cy = std::cos(y), sy = std::sin(y), cz = std::cos(z),
                 sz = std::sin(z);
    return {{{cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx},
             {sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx},
             {-sy, cy * sx, cy * cx}}};
}

inline DefectMatrix3 defectShapeMatrix(const Defect& defect)
{
    const auto rotation = defectRotation(defect);
    const auto diameters = defectAxisDiameters(defect);
    DefectMatrix3 matrix{};
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
            for (size_t axis = 0; axis < 3; ++axis)
                matrix[row][column] +=
                    rotation[row][axis] * rotation[column][axis] * diameters[axis] * diameters[axis] / 4;
    return matrix;
}

inline std::array<double, 3> defectHalfExtents(const Defect& defect)
{
    if (defect.shape == L"cylindrical_sector")
    {
        constexpr double radians = 0.017453292519943295769;
        const double start = (defect.angleDeg - defect.angularSpanDeg / 2) * radians;
        const double finish = (defect.angleDeg + defect.angularSpanDeg / 2) * radians;
        std::array<double, 3> extents{0, 0, defect.lengthMm / 2};
        auto include = [&](double angle) {
            for (double radius : {defect.innerRadiusMm, defect.outerRadiusMm})
            {
                extents[0] = std::max(extents[0], std::abs(radius * std::cos(angle) - defect.centerMm[0]));
                extents[1] = std::max(extents[1], std::abs(radius * std::sin(angle) - defect.centerMm[1]));
            }
        };
        include(start);
        include(finish);
        constexpr double quarterTurn = 1.57079632679489661923;
        for (int turn = static_cast<int>(std::ceil(start / quarterTurn)); turn * quarterTurn <= finish; ++turn)
            include(turn * quarterTurn);
        return extents;
    }
    const auto matrix = defectShapeMatrix(defect);
    return {std::sqrt(matrix[0][0]), std::sqrt(matrix[1][1]), std::sqrt(matrix[2][2])};
}

inline void validateDefectGeometry(const Defect& defect)
{
    if (defect.shape != L"sphere" && defect.shape != L"ellipsoid" && defect.shape != L"cylindrical_sector")
        throw rg::Exception(L"Defect shape must be sphere, ellipsoid, or cylindrical_sector.");
    if (!std::isfinite(defect.diameterMm) || defect.diameterMm <= 0)
        throw rg::Exception(L"Defect diameter must be positive and finite.");
    const auto diameters = defectAxisDiameters(defect);
    for (size_t axis = 0; axis < 3; ++axis)
    {
        if (!std::isfinite(diameters[axis]) || diameters[axis] <= 0 || !std::isfinite(defect.rotationDeg[axis]) ||
            !std::isfinite(defect.centerMm[axis]))
            throw rg::Exception(L"Defect axes must be positive and centers/rotations finite.");
        const double squaredRadius = diameters[axis] * diameters[axis] / 4;
        if (!std::isfinite(squaredRadius) || squaredRadius <= 0 || !std::isfinite(1 / squaredRadius))
            throw rg::Exception(L"Defect axis diameters exceed the supported geometric numeric range.");
    }
    const auto longest = *std::max_element(diameters.begin(), diameters.end());
    if (std::abs(longest - defect.diameterMm) > 1e-9 * std::max(longest, defect.diameterMm))
        throw rg::Exception(L"Defect diameter_mm must equal its longest axis diameter.");
    if (defect.shape == L"cylindrical_sector")
    {
        if (!std::isfinite(defect.innerRadiusMm) || !std::isfinite(defect.outerRadiusMm) ||
            !std::isfinite(defect.interfaceRadiusMm) || !std::isfinite(defect.angleDeg) ||
            !std::isfinite(defect.angularSpanDeg) || !std::isfinite(defect.lengthMm) ||
            !std::isfinite(defect.arcLengthMm) || defect.innerRadiusMm <= 0 ||
            defect.innerRadiusMm >= defect.interfaceRadiusMm || defect.interfaceRadiusMm >= defect.outerRadiusMm ||
            defect.angleDeg < 0 || defect.angleDeg > 360 || defect.angularSpanDeg <= 0 || defect.angularSpanDeg > 360 ||
            defect.lengthMm <= 0 || defect.arcLengthMm <= 0)
            throw rg::Exception(L"Invalid cylindrical-sector defect geometry.");
        constexpr double radians = 0.017453292519943295769;
        const double radius = (defect.innerRadiusMm + defect.outerRadiusMm) / 2;
        const double tolerance = 1e-8 * std::max(1.0, defect.outerRadiusMm);
        if (std::abs(defect.centerMm[0] - radius * std::cos(defect.angleDeg * radians)) > tolerance ||
            std::abs(defect.centerMm[1] - radius * std::sin(defect.angleDeg * radians)) > tolerance ||
            std::abs(defect.arcLengthMm - defect.interfaceRadiusMm * defect.angularSpanDeg * radians) > tolerance ||
            std::abs(diameters[0] - (defect.outerRadiusMm - defect.innerRadiusMm)) > tolerance ||
            std::abs(diameters[1] - defect.arcLengthMm) > tolerance ||
            std::abs(diameters[2] - defect.lengthMm) > tolerance)
            throw rg::Exception(L"Sector center, arc length and principal dimensions are inconsistent.");
    }
}

inline bool defectContainsPoint(const Defect& defect, const std::array<double, 3>& point)
{
    if (defect.shape == L"cylindrical_sector")
    {
        constexpr double degrees = 57.2957795130823208768;
        const double radius = std::hypot(point[0], point[1]);
        const double angle = std::atan2(point[1], point[0]) * degrees;
        // Match material shells: the inner radial boundary belongs to the next inward material.
        return radius > defect.innerRadiusMm && radius <= defect.outerRadiusMm &&
               std::abs(std::remainder(angle - defect.angleDeg, 360.0)) <= defect.angularSpanDeg / 2 &&
               std::abs(point[2] - defect.centerMm[2]) <= defect.lengthMm / 2;
    }
    const auto rotation = defectRotation(defect);
    const auto diameters = defectAxisDiameters(defect);
    double metric = 0;
    for (size_t axis = 0; axis < 3; ++axis)
    {
        double local = 0;
        for (size_t component = 0; component < 3; ++component)
            local += rotation[component][axis] * (point[component] - defect.centerMm[component]);
        metric += local * local * 4 / (diameters[axis] * diameters[axis]);
    }
    return metric <= 1;
}
} // namespace xray
