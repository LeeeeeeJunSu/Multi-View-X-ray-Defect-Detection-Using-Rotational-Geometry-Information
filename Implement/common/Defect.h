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
    const auto matrix = defectShapeMatrix(defect);
    return {std::sqrt(matrix[0][0]), std::sqrt(matrix[1][1]), std::sqrt(matrix[2][2])};
}

inline void validateDefectGeometry(const Defect& defect)
{
    if (defect.shape != L"sphere" && defect.shape != L"ellipsoid")
        throw rg::Exception(L"Defect shape must be sphere or ellipsoid.");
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
}
} // namespace xray
