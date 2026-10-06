#pragma once
#include "Defect.h"
#include <array>
#include <algorithm>
#include <cmath>

namespace xray
{
inline size_t cylinderAxisIndex(const rg::String& axis)
{
    if (axis == L"x")
        return 0;
    if (axis == L"y")
        return 1;
    if (axis == L"z")
        return 2;
    throw rg::Exception(L"Cylinder axis must be x, y, or z.");
}

inline bool cylinderContainsPoint(const std::array<double, 3>& point, size_t axis, double lengthMm, double diameterMm)
{
    return std::abs(point[axis]) <= lengthMm / 2 &&
           std::hypot(point[(axis + 1) % 3], point[(axis + 2) % 3]) <= diameterMm / 2;
}

// The transverse ellipse fits in a disk whose radius is sqrt(lambda_max(A_transverse)).
// Unlike the defect's 3D bounding sphere, this permits long defects parallel to the cylinder.
inline double defectTransverseRadius(const Defect& defect, size_t axis)
{
    const auto shape = defectShapeMatrix(defect);
    const auto first = (axis + 1) % 3, second = (axis + 2) % 3;
    const double a = shape[first][first], b = shape[first][second], c = shape[second][second];
    const double largest = a / 2 + c / 2 + std::hypot((a - c) / 2, b);
    return std::sqrt(std::max(0.0, largest));
}

inline bool cylinderContainsDefect(const Defect& defect, size_t axis, double lengthMm, double diameterMm)
{
    const auto extents = defectHalfExtents(defect);
    return std::abs(defect.centerMm[axis]) + extents[axis] <= lengthMm / 2 &&
           std::hypot(defect.centerMm[(axis + 1) % 3], defect.centerMm[(axis + 2) % 3]) +
                   defectTransverseRadius(defect, axis) <=
               diameterMm / 2;
}
} // namespace xray
