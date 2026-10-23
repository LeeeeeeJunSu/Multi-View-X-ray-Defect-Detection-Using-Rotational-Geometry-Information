#include "DefectProjection.h"
#include "AcquisitionGeometry.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgException.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray::generation
{
namespace
{
void validateGeometry(const ProjectionGeometry& geometry, double angleDeg)
{
    acquisitionRotation(geometry.rotationAxis, angleDeg);
    if (!std::isfinite(geometry.scanZMm) || (geometry.scanZMm != 0 && geometry.rotationAxis != L"z"))
        throw rg::Exception(L"Axial scan position requires finite Z and Z-axis rotation.");
    if (!std::isfinite(angleDeg) || !std::isfinite(geometry.sodMm) || !std::isfinite(geometry.sddMm) ||
        geometry.sodMm <= 0 || geometry.sddMm <= geometry.sodMm)
        throw rg::Exception(L"Projection geometry requires finite angles and 0 < SOD < SDD.");
    if (!std::isfinite(geometry.detectorThicknessMm) || geometry.detectorThicknessMm < 0 ||
        geometry.sddMm - geometry.detectorThicknessMm / 2 <= geometry.sodMm)
        throw rg::Exception(L"Detector entrance plane must remain beyond the isocenter.");
    for (size_t axis = 0; axis < 2; ++axis)
        if (geometry.detectorSize[axis] == 0 || !std::isfinite(geometry.detectorPitchMm[axis]) ||
            geometry.detectorPitchMm[axis] <= 0)
            throw rg::Exception(L"Projection geometry requires positive detector size and pixel pitch.");
}

template <typename T, size_t N> void writeArray(rg::JsonNode node, const std::array<T, N>& values)
{
    for (const auto value : values)
        node.append().assign(static_cast<double>(value));
}

DefectMatrix3 transformShape(const DefectMatrix3& matrix, const DefectMatrix3& cameraRotation)
{
    DefectMatrix3 result{};
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
        {
            for (size_t left = 0; left < 3; ++left)
                for (size_t right = 0; right < 3; ++right)
                    result[row][column] +=
                        cameraRotation[row][left] * matrix[left][right] * cameraRotation[column][right];
            if (!std::isfinite(result[row][column]))
                throw rg::Exception(L"Defect shape exceeds the supported numeric range.");
        }
    return result;
}

std::array<double, 2> ellipsoidTangents(double lateral, double depth, double lateralVariance, double depthVariance,
                                        double covariance, double sdd)
{
    // A plane lateral - slope*depth = 0 is tangent iff its distance to
    // the ellipsoid center equals its support sqrt(n^T A n).
    const double denominator = depth * depth - depthVariance;
    const double midpoint = lateral * depth - covariance;
    const double discriminant = depth * depth * lateralVariance + lateral * lateral * depthVariance -
                                2 * lateral * depth * covariance + covariance * covariance -
                                lateralVariance * depthVariance;
    if (denominator <= 0 || !std::isfinite(discriminant) || discriminant <= 0)
        throw rg::Exception(L"Projected ellipsoid tangent bounds exceed the supported numeric range.");
    const double spread = std::sqrt(discriminant);
    return {sdd * (midpoint - spread) / denominator, sdd * (midpoint + spread) / denominator};
}

bool ellipsoidIntersectsDetector(const Defect& defect, const DefectMatrix3& cameraRotation,
                                 const std::array<double, 3>& center, double sdd, double halfWidth, double halfHeight)
{
    // Inverse shape B = R diag(1/a^2) R^T. Eigenaxes avoid a numerical
    // 3x3 inverse and preserve the exact principal-axis geometry.
    const auto rotation = defectRotation(defect);
    const auto diameters = defectAxisDiameters(defect);
    DefectMatrix3 inverseShape{};
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
            for (size_t axis = 0; axis < 3; ++axis)
                inverseShape[row][column] +=
                    rotation[row][axis] * rotation[column][axis] * 4 / (diameters[axis] * diameters[axis]);
    inverseShape = transformShape(inverseShape, cameraRotation);
    std::array<double, 3> transformedCenter{};
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
            transformedCenter[row] += inverseShape[row][column] * center[column];
    double centerMetric = -1;
    for (size_t axis = 0; axis < 3; ++axis)
        centerMetric += center[axis] * transformedCenter[axis];
    DefectMatrix3 conic{};
    double scale = 0;
    for (size_t row = 0; row < 3; ++row)
        for (size_t column = 0; column < 3; ++column)
        {
            conic[row][column] =
                transformedCenter[row] * transformedCenter[column] - centerMetric * inverseShape[row][column];
            if (!std::isfinite(conic[row][column]))
                throw rg::Exception(L"Projected ellipsoid conic exceeds the supported numeric range.");
            scale = std::max(scale, std::abs(conic[row][column]));
        }
    if (!std::isfinite(scale) || scale <= 0)
        throw rg::Exception(L"Projected ellipsoid conic exceeds the supported numeric range.");
    for (auto& row : conic)
        for (auto& value : row)
            value /= scale;
    // r^T [Bc c^T B - (c^T B c - 1)B] r is the ray/ellipsoid
    // discriminant for r=(u,SDD,v). Complete positive depth makes its
    // restriction to the detector plane a concave ellipse quadratic.
    const double a = conic[0][0], b = conic[0][2], c = conic[2][2];
    const double linearU = conic[0][1] * sdd, linearV = conic[2][1] * sdd;
    const double constant = conic[1][1] * sdd * sdd;
    const double determinant = a * c - b * b;
    if (a >= 0 || c >= 0 || determinant <= 0 || !std::isfinite(constant))
        throw rg::Exception(L"Projected ellipsoid conic is not a finite bounded ellipse.");
    double maximum = -std::numeric_limits<double>::infinity();
    auto evaluate = [&](double u, double v) {
        maximum =
            std::max(maximum, a * u * u + 2 * b * u * v + c * v * v + 2 * linearU * u + 2 * linearV * v + constant);
    };
    const double ellipseU = (b * linearV - c * linearU) / determinant;
    const double ellipseV = (b * linearU - a * linearV) / determinant;
    if (std::abs(ellipseU) <= halfWidth && std::abs(ellipseV) <= halfHeight)
        evaluate(ellipseU, ellipseV);
    // Each concave edge quadratic attains its maximum at its stationary
    // point clamped to the edge; this includes all four rectangle corners.
    for (double u : {-halfWidth, halfWidth})
        evaluate(u, std::clamp(-(b * u + linearV) / c, -halfHeight, halfHeight));
    for (double v : {-halfHeight, halfHeight})
        evaluate(std::clamp(-(b * v + linearU) / a, -halfWidth, halfWidth), v);
    return maximum > 0;
}
} // namespace

ProjectedDefect projectDefect(const Defect& defect, const ProjectionGeometry& geometry, double angleDeg)
{
    validateGeometry(geometry, angleDeg);
    validateDefectGeometry(defect);
    if (defect.id.empty())
        throw rg::Exception(L"A projected defect requires an ID.");
    if (defect.shape == L"cylindrical_sector")
    {
        // Bound the curved patch by a sphere enclosing its symmetric world-axis box.
        // Ellipsoid tangent equations remain exact for the proxy, while patch bounds are conservative.
        auto proxy = defect;
        const auto extent = defectHalfExtents(defect);
        proxy.shape = L"sphere";
        proxy.diameterMm = 2 * std::hypot(extent[0], extent[1], extent[2]);
        proxy.axisDiametersMm = {proxy.diameterMm, proxy.diameterMm, proxy.diameterMm};
        auto result = projectDefect(proxy, geometry, angleDeg);
        result.shape = defect.shape;
        result.diameterMm = defect.diameterMm;
        result.axisDiametersMm = defect.axisDiametersMm;
        result.boundingBoxModel = L"conservative_sector_bounding_sphere";
        return result;
    }
    ProjectedDefect result;
    result.id = defect.id;
    result.centerMm = defect.centerMm;
    result.diameterMm = defect.diameterMm;
    result.shape = defect.shape;
    result.axisDiametersMm = defectAxisDiameters(defect);
    result.rotationDeg = defect.rotationDeg;
    const auto cameraRotation = acquisitionRotation(geometry.rotationAxis, -angleDeg);
    const auto shape = transformShape(defectShapeMatrix(defect), cameraRotation);
    auto scanCenter = defect.centerMm;
    scanCenter[2] -= geometry.scanZMm;
    const auto center = rotateAcquisitionPoint(cameraRotation, scanCenter);
    const double horizontal = center[0];
    const double depth = geometry.sodMm + center[1];
    const double vertical = center[2];
    const double projectionSdd = geometry.sddMm - geometry.detectorThicknessMm / 2.0;
    const double depthHalfExtent = std::sqrt(shape[1][1]);
    if (!std::isfinite(horizontal) || !std::isfinite(depth))
        throw rg::Exception(L"Projected defect coordinates exceed the supported numeric range.");
    if (depth <= 0)
        result.status = L"behind_source";
    else if (depth <= depthHalfExtent)
        result.status = L"intersects_source_plane";
    else if (depth - depthHalfExtent >= projectionSdd)
        result.status = L"beyond_detector";
    else if (depth + depthHalfExtent >= projectionSdd)
        result.status = L"intersects_detector_plane";
    else
    {
        result.projectable = true;
        const std::array<double, 2> offset = {(geometry.detectorSize[0] - 1.0) / 2.0,
                                              (geometry.detectorSize[1] - 1.0) / 2.0};
        result.centerDetectorMm = {projectionSdd * horizontal / depth, projectionSdd * vertical / depth};
        for (size_t axis = 0; axis < 2; ++axis)
            result.centerPixels[axis] = result.centerDetectorMm[axis] / geometry.detectorPitchMm[axis] + offset[axis];
        const auto horizontalBounds =
            ellipsoidTangents(horizontal, depth, shape[0][0], shape[1][1], shape[0][1], projectionSdd);
        const auto verticalBounds =
            ellipsoidTangents(vertical, depth, shape[2][2], shape[1][1], shape[2][1], projectionSdd);
        result.boundingBoxPixels = {horizontalBounds[0] / geometry.detectorPitchMm[0] + offset[0],
                                    verticalBounds[0] / geometry.detectorPitchMm[1] + offset[1],
                                    horizontalBounds[1] / geometry.detectorPitchMm[0] + offset[0],
                                    verticalBounds[1] / geometry.detectorPitchMm[1] + offset[1]};
        for (const auto value : result.boundingBoxPixels)
            if (!std::isfinite(value))
                throw rg::Exception(L"Projected defect bounds exceed the supported numeric range.");
        const double right = geometry.detectorSize[0] - 0.5;
        const double bottom = geometry.detectorSize[1] - 0.5;
        result.centerInsideDetector = result.centerPixels[0] >= -0.5 && result.centerPixels[0] < right &&
                                      result.centerPixels[1] >= -0.5 && result.centerPixels[1] < bottom;
        const auto& bounds = result.boundingBoxPixels;
        // Positive-area overlap of the continuous silhouette's bounds with the
        // detector aperture. Exact ellipse/corner overlap is checked below.
        result.visible = bounds[2] > -0.5 && bounds[0] < right && bounds[3] > -0.5 && bounds[1] < bottom;
        if (result.visible && !result.centerInsideDetector)
        {
            const double halfWidth = static_cast<double>(geometry.detectorSize[0]) * geometry.detectorPitchMm[0] / 2.0;
            const double halfHeight = static_cast<double>(geometry.detectorSize[1]) * geometry.detectorPitchMm[1] / 2.0;
            result.visible = ellipsoidIntersectsDetector(defect, cameraRotation, {horizontal, depth, vertical},
                                                         projectionSdd, halfWidth, halfHeight);
        }
        result.clipped =
            result.visible && (bounds[0] < -0.5 || bounds[1] < -0.5 || bounds[2] > right || bounds[3] > bottom);
        result.status = result.visible ? (result.clipped ? L"clipped" : L"visible") : L"outside_detector";
    }
    return result;
}

std::vector<ProjectedDefect> projectDefects(const std::vector<Defect>& defects, const ProjectionGeometry& geometry,
                                            double angleDeg)
{
    validateGeometry(geometry, angleDeg);
    std::vector<ProjectedDefect> result;
    result.reserve(defects.size());
    std::set<rg::String> ids;
    for (const auto& defect : defects)
    {
        if (!ids.insert(defect.id).second)
            throw rg::Exception(L"Projected defect IDs must be unique within a volume.");
        result.push_back(projectDefect(defect, geometry, angleDeg));
    }
    return result;
}

void writeDefectProjection(const rg::String& path, const std::vector<Defect>& defects,
                           const ProjectionGeometry& geometry, double angleDeg)
{
    const auto projected = projectDefects(defects, geometry, angleDeg);
    rg::JsonDocument document;
    document.parse(L"{\"defects\":[]}");
    auto root = document.root();
    root.set(L"gantry_angle_deg", angleDeg);
    root.set(L"rotation_axis", geometry.rotationAxis);
    root.set(L"scan_z_mm", geometry.scanZMm);
    root.set(L"annotation_model",
             L"ideal point source; exact sphere/ellipsoid bounds; conservative sector bounding-sphere bounds");
    root.set(
        L"transport_model",
        L"GGEMS GPU Monte Carlo image; annotations exclude transport noise, scatter, focal spot and detector blur");
    root.set(L"coordinate_convention",
             L"saved TIFF pixel centers: column +gantry-local X, row +gantry-local Z; first pixel center = (0,0)");
    root.set(L"rotation_convention",
             geometry.rotationAxis == L"x"
                 ? L"source/detector gantry Rx(+angle); equivalent stationary-beam object Rx(-angle)"
                 : L"application phantom Rz(-angle), SDK gantry 0; equivalent source/detector gantry Rz(+angle)");
    root.set(L"bounding_box_convention",
             L"[min_column,min_row,max_column,max_row]; continuous and unclipped; see per-defect bounding_box_model");
    root.set(L"detector_aperture_convention", L"[-0.5,width-0.5) x [-0.5,height-0.5) in pixel-center coordinates");
    auto configuration = root.touch(L"geometry");
    configuration.set(L"sod_mm", geometry.sodMm);
    configuration.set(L"sdd_mm", geometry.sddMm);
    configuration.set(L"scan_z_mm", geometry.scanZMm);
    configuration.set(L"detector_thickness_mm", geometry.detectorThicknessMm);
    configuration.set(L"projection_plane_sdd_mm", geometry.sddMm - geometry.detectorThicknessMm / 2.0);
    root.set(L"projection_plane_convention",
             L"GGEMS detector solid entrance plane: nominal SDD - detector thickness / 2");
    writeArray(configuration.touch(L"detector_size"), geometry.detectorSize);
    writeArray(configuration.touch(L"detector_pitch_mm"), geometry.detectorPitchMm);
    for (size_t index = 0; index < projected.size(); ++index)
    {
        const auto& defect = projected[index];
        const auto& nominal = defects[index];
        auto node = root.child(L"defects").append();
        node.set(L"id", defect.id);
        node.set(L"diameter_mm", defect.diameterMm);
        node.set(L"shape", defect.shape);
        if (!nominal.type.empty())
        {
            node.set(L"type", nominal.type);
            node.set(L"material_index", static_cast<INT32>(nominal.materialIndex));
        }
        if (!nominal.interfaceName.empty())
            node.set(L"interface", nominal.interfaceName);
        node.set(L"bounding_box_model", defect.boundingBoxModel);
        writeArray(node.touch(L"axis_diameters_mm"), defect.axisDiametersMm);
        writeArray(node.touch(L"rotation_deg"), defect.rotationDeg);
        node.set(L"rotation_convention", L"extrinsic_xyz_RzRyRx");
        writeArray(node.touch(L"center_volume_mm"), defect.centerMm);
        node.set(L"projectable", defect.projectable);
        node.set(L"center_inside_detector", defect.centerInsideDetector);
        node.set(L"visible", defect.visible);
        node.set(L"clipped", defect.clipped);
        node.set(L"status", defect.status);
        // Nonprojectable defects have explicit null coordinates, never fabricated zeros.
        auto detectorCenter = node.touch(L"center_detector_mm");
        auto pixelCenter = node.touch(L"center_pixels");
        auto bounds = node.touch(L"bounding_box_pixels");
        if (defect.projectable)
        {
            writeArray(detectorCenter, defect.centerDetectorMm);
            writeArray(pixelCenter, defect.centerPixels);
            writeArray(bounds, defect.boundingBoxPixels);
        }
    }
    if (!rg::Directory::ensureExists(rg::FilePath::getEnclosingDirectory(path)))
        throw rg::Exception(L"Cannot save projected defect annotations.");
    document.save(path);
}
} // namespace xray::generation
