#include "FieldOfView.h"
#include "AcquisitionGeometry.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <RigelCore/RgFilePath.h>

namespace xray::volume_generation
{
namespace
{
double number(const rg::JsonNode& node)
{
    const auto value = node.as(std::numeric_limits<double>::quiet_NaN());
    if (!std::isfinite(value))
        throw rg::Exception(L"Defect placement requires finite numeric acquisition geometry.");
    return value;
}

unsigned int integer(const rg::JsonNode& node, unsigned int maximum)
{
    const double value = number(node);
    if (value < 0 || value != std::floor(value) || value > maximum)
        throw rg::Exception(L"Defect placement acquisition integer is negative, fractional, or out of range.");
    return static_cast<unsigned int>(value);
}

template <size_t N> std::array<double, N> array(const rg::JsonNode& node)
{
    if (!node.isArray() || node.numChildren() != static_cast<int>(N))
        throw rg::Exception(L"Defect placement acquisition has an invalid numeric array length.");
    std::array<double, N> result{};
    for (size_t axis = 0; axis < N; ++axis)
        result[axis] = number(node.at(static_cast<int>(axis)));
    return result;
}

template <typename T, size_t N> void writeArray(rg::JsonNode node, const std::array<T, N>& values)
{
    for (const auto value : values)
        node.append().assign(static_cast<double>(value));
}

rg::String resolve(const rg::String& parent, const rg::String& path)
{
    return rg::FilePath::getAbsolutePath(rg::FilePath::isAbsolute(path) ? path : parent + L"/" + path);
}

void canonicalVector(const rg::JsonNode& node, const std::array<double, 3>& expected)
{
    const auto actual = array<3>(node);
    for (size_t axis = 0; axis < 3; ++axis)
        if (std::abs(actual[axis] - expected[axis]) > 1e-8)
            throw rg::Exception(L"Defect placement requires canonical source/detector positions and directions.");
}

void readAcquisition(DefectPlacement& placement, const rg::JsonNode& acquisition, const rg::JsonNode& geometry,
                     const rg::JsonNode& detector, const rg::JsonNode& source)
{
    if (!acquisition.isObject() || !geometry.isObject() || !detector.isObject())
        throw rg::Exception(L"Defect placement requires acquisition, geometry, and detector objects.");
    if (acquisition.value(L"rotation_axis", L"z") != L"z")
        throw rg::Exception(L"Defect placement requires acquisition.rotation_axis=z.");
    placement.viewCount = integer(acquisition.child(L"view_count"), 100000);
    // Match data_generation's float view-angle arithmetic and detector pixel pitches.
    placement.startAngleDeg = static_cast<float>(number(acquisition.child(L"start_angle_deg")));
    placement.angleSpanDeg = static_cast<float>(number(acquisition.child(L"angle_span_deg")));
    if (acquisition.has(L"z_scan"))
    {
        const auto scan = acquisition.child(L"z_scan");
        const auto positions = scan.child(L"positions_mm");
        if (!scan.isObject() || scan.value(L"mode", L"manual") != L"manual" || !positions.isArray() ||
            positions.numChildren() != 1 || number(positions.at(0)) != 0)
            throw rg::Exception(L"Defect placement supports only a single manual Z scan at positions_mm=[0].");
    }
    placement.sodMm = number(geometry.child(L"sdo_mm"));
    placement.sddMm = number(geometry.child(L"sdd_mm"));
    const auto size = detector.child(L"size");
    if (!size.isArray() || size.numChildren() != 2)
        throw rg::Exception(L"Defect placement detector.size must contain two positive integers.");
    for (size_t axis = 0; axis < 2; ++axis)
        placement.detectorSize[axis] = integer(size.at(static_cast<int>(axis)), 65536);
    const auto pitch = array<2>(detector.child(L"pixel_pitch_mm"));
    for (size_t axis = 0; axis < 2; ++axis)
        placement.detectorPitchMm[axis] = static_cast<float>(pitch[axis]);
    placement.detectorThicknessMm = detector.has(L"thickness_mm") ? number(detector.child(L"thickness_mm")) : 1.0;
    if (source.has(L"position_mm"))
        canonicalVector(source.child(L"position_mm"), {0, -placement.sodMm, 0});
    if (source.has(L"mean_direction"))
        canonicalVector(source.child(L"mean_direction"), {0, 1, 0});
    if (detector.has(L"position_mm"))
        canonicalVector(detector.child(L"position_mm"), {0, placement.sddMm - placement.sodMm, 0});
    if (detector.has(L"normal_direction"))
        canonicalVector(detector.child(L"normal_direction"), {0, -1, 0});
    if (detector.has(L"up_direction"))
        canonicalVector(detector.child(L"up_direction"), {0, 0, 1});
}

std::array<double, 3> halfVoxelPitch(const Settings& settings)
{
    std::array<double, 3> result{};
    for (size_t axis = 0; axis < 3; ++axis)
        result[axis] = settings.physicalSizeMm[axis] / settings.volumeSize[axis] / 2;
    return result;
}

double axialHalfWindow(const Settings& settings)
{
    const auto& placement = settings.defectPlacement;
    const auto padding = halfVoxelPitch(settings);
    // Actual material points lie inside the object radius; include voxel-cell corners.
    const double nearDepth = placement.sodMm - settings.objectDiameterMm / 2 - std::hypot(padding[0], padding[1]);
    return placement.detectorSize[1] * placement.detectorPitchMm[1] / 2 * nearDepth /
           (placement.sddMm - placement.detectorThicknessMm / 2);
}
} // namespace

void readDefectPlacement(Settings& settings, const rg::JsonNode& root, const rg::String& configParent)
{
    if (!root.has(L"defect_placement"))
    {
        settings.defectPlacement = DefectPlacement{};
        return;
    }
    const auto node = root.child(L"defect_placement");
    if (!node.isObject())
        throw rg::Exception(L"defect_placement must be an object.");
    if (node.has(L"enabled"))
    {
        if (node.child(L"enabled").as(true) != node.child(L"enabled").as(false))
            throw rg::Exception(L"defect_placement.enabled must be a boolean.");
        if (!node.child(L"enabled").as(false))
        {
            settings.defectPlacement.enabled = false;
            return;
        }
    }
    auto placement = DefectPlacement{};
    placement.enabled = true;
    const auto visibility = node.has(L"visibility") ? node.value(L"visibility", L"") : rg::String(L"any_view");
    if (visibility != L"any_view" && visibility != L"all_views")
        throw rg::Exception(L"defect_placement.visibility must be any_view or all_views.");
    placement.requireAllViews = visibility == L"all_views";
    const auto path = node.value(L"acquisition_config", L"");
    if (!path.empty())
        placement.configPath = resolve(configParent, path);
    const bool hasSnapshot =
        node.has(L"resolved_acquisition") || node.has(L"resolved_geometry") || node.has(L"resolved_detector");
    if (hasSnapshot)
    {
        // A complete archived snapshot takes precedence over a subsequently edited source file.
        readAcquisition(placement, node.child(L"resolved_acquisition"), node.child(L"resolved_geometry"),
                        node.child(L"resolved_detector"), {});
    }
    else
    {
        if (placement.configPath.empty())
            throw rg::Exception(L"defect_placement.acquisition_config must name a data-generation configuration.");
        rg::JsonDocument document;
        if (!document.load(placement.configPath) || !document.root().isObject())
            throw rg::Exception(L"Cannot read defect_placement.acquisition_config.");
        const auto acquisitionRoot = document.root();
        readAcquisition(placement, acquisitionRoot.child(L"acquisition"), acquisitionRoot.child(L"geometry"),
                        acquisitionRoot.child(L"detector"), acquisitionRoot.child(L"source"));
    }
    settings.defectPlacement = placement;
    validateDefectPlacement(settings);
}

void validateDefectPlacement(const Settings& settings)
{
    const auto& placement = settings.defectPlacement;
    if (!placement.enabled)
        return;
    auto positive = [](double value) { return std::isfinite(value) && value > 0; };
    if (settings.objectShape != L"layered_cylinder" || settings.objectAxis != L"z")
        throw rg::Exception(L"Acquisition FOV defect placement requires object.shape=layered_cylinder and axis=z.");
    if (!positive(settings.objectDiameterMm) || !positive(settings.objectLengthMm))
        throw rg::Exception(L"Acquisition FOV defect placement requires positive cylinder dimensions.");
    for (size_t axis = 0; axis < 3; ++axis)
        if (!settings.volumeSize[axis] || !positive(settings.physicalSizeMm[axis]))
            throw rg::Exception(L"Acquisition FOV defect placement requires positive volume size and spacing.");
    if (!placement.viewCount || placement.viewCount > 100000 || !std::isfinite(placement.startAngleDeg) ||
        !positive(placement.angleSpanDeg) || placement.angleSpanDeg > 360)
        throw rg::Exception(
            L"Acquisition FOV placement requires finite angles, 0 < angle_span_deg <= 360, and positive view_count.");
    if (!positive(placement.sodMm) || !positive(placement.sddMm) || placement.sddMm <= placement.sodMm ||
        !positive(placement.detectorThicknessMm))
        throw rg::Exception(L"Acquisition FOV placement requires 0 < SOD < SDD and positive detector thickness.");
    for (size_t axis = 0; axis < 2; ++axis)
        if (!placement.detectorSize[axis] || placement.detectorSize[axis] > 65536 ||
            !positive(placement.detectorPitchMm[axis]) ||
            !positive(placement.detectorSize[axis] * placement.detectorPitchMm[axis] / 2))
            throw rg::Exception(L"Acquisition FOV placement requires positive detector dimensions and pitch.");
    const auto padding = halfVoxelPitch(settings);
    const double paddedRadius = settings.objectDiameterMm / 2 + std::hypot(padding[0], padding[1]);
    const double entranceSdd = placement.sddMm - placement.detectorThicknessMm / 2;
    if (placement.sodMm <= paddedRadius || entranceSdd - placement.sodMm <= paddedRadius)
        throw rg::Exception(
            L"The complete cylinder and voxel cells must stay between the source and detector entrance plane.");
    if (!std::isfinite(axialHalfWindow(settings)) || axialHalfWindow(settings) < 2 * padding[2])
        throw rg::Exception(
            L"Acquisition FOV is too short axially to contain even a one-voxel defect and its voxel cells.");
}

void writeDefectPlacement(rg::JsonNode root, const Settings& settings)
{
    const auto& placement = settings.defectPlacement;
    root.removeChild(L"defect_placement");
    if (!placement.enabled)
        return;
    auto node = root.touch(L"defect_placement");
    node.set(L"enabled", true);
    node.set(L"visibility", placement.requireAllViews ? L"all_views" : L"any_view");
    node.set(L"acquisition_config", placement.configPath.empty()
                                        ? placement.configPath
                                        : rg::String(rg::FilePath::getAbsolutePath(placement.configPath)));
    node.set(
        L"containment_model",
        placement.requireAllViews
            ? L"complete defect AABB plus half-voxel padding in every configured view; ideal point-source cone"
            : L"complete defect AABB plus half-voxel padding in at least one configured view; ideal point-source cone");
    node.set(L"projection_plane_convention", L"detector entrance: sdd_mm - thickness_mm / 2");
    auto acquisition = node.touch(L"resolved_acquisition");
    acquisition.set(L"view_count", static_cast<INT32>(placement.viewCount));
    acquisition.set(L"rotation_axis", L"z");
    acquisition.set(L"start_angle_deg", placement.startAngleDeg);
    acquisition.set(L"angle_span_deg", placement.angleSpanDeg);
    auto scan = acquisition.touch(L"z_scan");
    scan.set(L"mode", L"manual");
    writeArray(scan.touch(L"positions_mm"), std::array<double, 1>{0});
    auto geometry = node.touch(L"resolved_geometry");
    geometry.set(L"sdo_mm", placement.sodMm);
    geometry.set(L"sdd_mm", placement.sddMm);
    auto detector = node.touch(L"resolved_detector");
    writeArray(detector.touch(L"size"), placement.detectorSize);
    writeArray(detector.touch(L"pixel_pitch_mm"), placement.detectorPitchMm);
    detector.set(L"thickness_mm", placement.detectorThicknessMm);
}

double defectAxialHalfRange(const Settings& settings, const xray::Defect& defect)
{
    const auto extent = xray::defectHalfExtents(defect);
    const double objectRange = settings.objectLengthMm / 2 - extent[2];
    if (!settings.defectPlacement.enabled)
        return objectRange;
    validateDefectPlacement(settings);
    return std::min(objectRange, axialHalfWindow(settings) - extent[2] - halfVoxelPitch(settings)[2]);
}

bool defectInsideAcquisitionFov(const Settings& settings, const xray::Defect& defect)
{
    const auto& placement = settings.defectPlacement;
    if (!placement.enabled)
        return true;
    validateDefectPlacement(settings);
    xray::validateDefectGeometry(defect);
    auto extent = xray::defectHalfExtents(defect);
    const auto padding = halfVoxelPitch(settings);
    for (size_t axis = 0; axis < 3; ++axis)
        extent[axis] += padding[axis];
    const double entranceSdd = placement.sddMm - placement.detectorThicknessMm / 2;
    const double halfWidth = placement.detectorSize[0] * placement.detectorPitchMm[0] / 2;
    const double halfHeight = placement.detectorSize[1] * placement.detectorPitchMm[1] / 2;
    for (unsigned int view = 0; view < placement.viewCount; ++view)
    {
        const float angle =
            placement.startAngleDeg + placement.angleSpanDeg * static_cast<float>(view) / placement.viewCount;
        const auto rotation = xray::acquisitionRotation(L"z", -static_cast<double>(angle));
        bool inside = true;
        // Cone half-spaces are linear: checking all AABB corners contains the entire defect and voxel cells.
        for (unsigned int corner = 0; corner < 8 && inside; ++corner)
        {
            std::array<double, 3> point{};
            for (size_t axis = 0; axis < 3; ++axis)
                point[axis] = defect.centerMm[axis] + (corner & (1u << axis) ? extent[axis] : -extent[axis]);
            const auto camera = xray::rotateAcquisitionPoint(rotation, point);
            const double depth = placement.sodMm + camera[1];
            inside = depth > 0 && depth < entranceSdd && std::abs(camera[0]) / depth <= halfWidth / entranceSdd &&
                     std::abs(camera[2]) / depth <= halfHeight / entranceSdd;
        }
        if (inside && !placement.requireAllViews)
            return true;
        if (!inside && placement.requireAllViews)
            return false;
    }
    return placement.requireAllViews;
}
} // namespace xray::volume_generation
