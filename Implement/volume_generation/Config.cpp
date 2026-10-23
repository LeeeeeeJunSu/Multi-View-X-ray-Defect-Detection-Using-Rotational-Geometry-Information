#include "VolumeGeneration.h"
#include "FieldOfView.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <type_traits>
#include <set>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray::volume_generation
{
namespace
{
constexpr std::uint64_t maximumExactJsonInteger = 9007199254740991ULL;

double number(const rg::JsonNode& node)
{
    const auto value = node.as(std::numeric_limits<double>::quiet_NaN());
    if (!std::isfinite(value))
        throw rg::Exception(L"Volume configuration requires a finite numeric value.");
    return value;
}

template <typename T> T integer(const rg::JsonNode& node, std::uint64_t maximum)
{
    const auto value = number(node);
    if (value < 0 || value != std::floor(value) || value > static_cast<double>(maximum))
        throw rg::Exception(L"Volume configuration integer is negative, fractional, or out of range.");
    return static_cast<T>(value);
}

template <typename T, size_t N> std::array<T, N> array(const rg::JsonNode& node)
{
    if (!node.isArray() || node.numChildren() != static_cast<int>(N))
        throw rg::Exception(L"Volume configuration has an invalid array length.");
    std::array<T, N> values{};
    for (size_t index = 0; index < N; ++index)
    {
        if constexpr (std::is_integral_v<T>)
            values[index] = integer<T>(node.at(static_cast<int>(index)), 65536);
        else
            values[index] = number(node.at(static_cast<int>(index)));
    }
    return values;
}

void readLayeredSettings(Settings& settings, const rg::JsonNode& root, const rg::JsonNode& object)
{
    settings.normalSampleRatio = number(root.child(L"normal_sample_ratio"));
    settings.minimumFeatureMm = number(root.child(L"minimum_feature_mm"));
    if (root.has(L"slab_depth"))
        settings.slabDepth = integer<unsigned int>(root.child(L"slab_depth"), 65536);
    if (root.child(L"allow_boundary_contact").as(true) != root.child(L"allow_boundary_contact").as(false) ||
        !root.child(L"allow_boundary_contact").as(false) ||
        root.child(L"allow_defect_overlap").as(true) != root.child(L"allow_defect_overlap").as(false) ||
        root.child(L"allow_defect_overlap").as(true))
        throw rg::Exception(L"Layered models require allow_boundary_contact=true and allow_defect_overlap=false.");
    const auto layers = object.child(L"layers");
    if (!layers.isArray())
        throw rg::Exception(L"object.layers must be an ordered array from outer case to inner liner.");
    for (const auto& node : layers.children())
    {
        Layer layer{node.value(L"name", L""), number(node.child(L"thickness_mm")),
                    integer<unsigned int>(node.child(L"material_index"), 255)};
        if (node.has(L"requested_thickness_mm"))
            layer.requestedThicknessMm = number(node.child(L"requested_thickness_mm"));
        settings.layers.push_back(layer);
    }
    const auto bore = object.child(L"central_void");
    settings.centralVoidShape = bore.value(L"shape", L"cylinder");
    settings.centralVoidDiameterMm = number(bore.child(L"diameter_mm"));
    settings.centralVoidLengthMm = number(bore.child(L"length_mm"));
    if (settings.centralVoidShape == L"star")
    {
        settings.centralVoidInnerDiameterMm = number(bore.child(L"inner_diameter_mm"));
        settings.centralVoidPointCount = integer<unsigned int>(bore.child(L"point_count"), 64);
        if (bore.has(L"rotation_deg"))
            settings.centralVoidRotationDeg = number(bore.child(L"rotation_deg"));
    }
    const auto densities = root.child(L"material_densities_g_cm3");
    if (!densities.isArray())
        throw rg::Exception(L"material_densities_g_cm3 must match materials; null means unspecified density.");
    for (const auto& node : densities.children())
    {
        if (node.as(true) == node.as(false))
            throw rg::Exception(L"Material densities must be positive numbers or null.");
        const auto density = node.as(std::numeric_limits<double>::quiet_NaN());
        // A null entry is explicitly preserved as unspecified; no Air density is invented.
        if (!std::isfinite(density) && node.valid() && !node.isObject() && !node.isArray() &&
            node.as(L"__first__") != node.as(L"__second__") && node.numChildren() == 0)
            settings.materialDensitiesGcm3.push_back(0);
        else
            settings.materialDensitiesGcm3.push_back(number(node));
    }
    const auto rules = root.child(L"defects");
    if (!rules.isArray())
        throw rg::Exception(L"defects must be an array of typed defect rules.");
    for (const auto& node : rules.children())
    {
        DefectRule rule;
        rule.type = node.value(L"type", L"");
        rule.countRange = array<unsigned int, 2>(node.child(L"count_range"));
        rule.materialIndex = integer<unsigned int>(node.child(L"material_index"), 255);
        if (rule.type == L"void" || rule.type == L"inclusion")
            rule.diameterMmRange = array<double, 2>(node.child(L"diameter_mm_range"));
        else
        {
            rule.thicknessMmRange =
                array<double, 2>(node.child(rule.type == L"crack" ? L"width_mm_range" : L"thickness_mm_range"));
            rule.lengthMmRange = array<double, 2>(node.child(L"length_mm_range"));
            rule.aspectRatio =
                number(node.child(rule.type == L"crack" ? L"in_plane_aspect_ratio" : L"arc_to_length_ratio"));
        }
        if (rule.type == L"debonding")
        {
            if (!node.child(L"interfaces").isArray())
                throw rg::Exception(L"Debonding interfaces must be an array.");
            for (const auto& name : node.child(L"interfaces").children())
                rule.interfaces.push_back(name.as(L""));
        }
        settings.defectRules.push_back(rule);
    }
    if (root.has(L"voxel_spacing_mm"))
    {
        const auto spacing = array<double, 3>(root.child(L"voxel_spacing_mm"));
        for (size_t axis = 0; axis < 3; ++axis)
            if (std::abs(spacing[axis] - settings.physicalSizeMm[axis] / settings.volumeSize[axis]) > 1e-9 ||
                spacing[axis] <= 0)
                throw rg::Exception(L"voxel_spacing_mm must equal physical_size_mm / volume_size.");
    }
}

void validateLayeredSettings(const Settings& settings)
{
    auto positive = [](double value) { return std::isfinite(value) && value > 0; };
    auto rangeValid = [&](const std::array<double, 2>& range) {
        return positive(range[0]) && positive(range[1]) && range[0] <= range[1];
    };
    if (settings.objectAxis != L"z" || !positive(settings.objectLengthMm) || !positive(settings.objectDiameterMm))
        throw rg::Exception(L"layered_cylinder requires positive dimensions and object.axis=z.");
    if (!std::isfinite(settings.normalSampleRatio) || settings.normalSampleRatio < 0 || settings.normalSampleRatio > 1)
        throw rg::Exception(L"normal_sample_ratio must be finite and in [0,1].");
    if (!positive(settings.minimumFeatureMm) || settings.slabDepth == 0 || settings.slabDepth > 65536)
        throw rg::Exception(L"minimum_feature_mm and slab_depth must be positive.");
    size_t count = 1;
    for (size_t axis = 0; axis < 3; ++axis)
    {
        const auto size = settings.volumeSize[axis];
        if (size == 0 || size > 65536 || count > std::numeric_limits<size_t>::max() / size ||
            !positive(settings.physicalSizeMm[axis]))
            throw rg::Exception(L"Invalid volume dimensions or physical_size_mm.");
        count *= size;
        const double spacing = settings.physicalSizeMm[axis] / size;
        if (spacing < std::numeric_limits<float>::min() || spacing > std::numeric_limits<float>::max())
            throw rg::Exception(L"Unsupported voxel spacing.");
        if ((axis == 2 ? settings.objectLengthMm : settings.objectDiameterMm) > settings.physicalSizeMm[axis])
            throw rg::Exception(L"The entire layered cylinder must fit inside physical_size_mm.");
    }
    if (count > std::vector<unsigned char>().max_size())
        throw rg::Exception(L"Volume byte count exceeds supported address space.");
    if (settings.materials.empty() || settings.materials.size() > 256 ||
        settings.materialDensitiesGcm3.size() != settings.materials.size() ||
        settings.hostMaterialIndex >= settings.materials.size() ||
        settings.backgroundMaterialIndex >= settings.materials.size() ||
        settings.defectMaterialIndex >= settings.materials.size() ||
        settings.hostMaterialIndex == settings.backgroundMaterialIndex ||
        settings.hostMaterialIndex == settings.defectMaterialIndex)
        throw rg::Exception(L"Invalid layered material table, densities or host/background/defect indices.");
    for (size_t index = 0; index < settings.materials.size(); ++index)
        if (settings.materials[index].empty() || !std::isfinite(settings.materialDensitiesGcm3[index]) ||
            settings.materialDensitiesGcm3[index] < 0 ||
            (index != settings.backgroundMaterialIndex && !positive(settings.materialDensitiesGcm3[index])))
            throw rg::Exception(
                L"Every solid material needs a positive finite density; background may be unspecified.");
    if (settings.layers.size() != 3 || settings.layers[0].name != L"case" || settings.layers[1].name != L"insulation" ||
        settings.layers[2].name != L"liner")
        throw rg::Exception(L"Require three radial layers ordered case, insulation, liner.");
    double fillRadius = settings.objectDiameterMm / 2;
    std::set<unsigned int> indices{settings.hostMaterialIndex, settings.backgroundMaterialIndex};
    for (const auto& layer : settings.layers)
    {
        if (!positive(layer.thicknessMm) || layer.materialIndex >= settings.materials.size() ||
            !indices.insert(layer.materialIndex).second)
            throw rg::Exception(L"Each layer needs a positive thickness and a separate solid material index.");
        fillRadius -= layer.thicknessMm;
    }
    if (!positive(settings.centralVoidDiameterMm) || !positive(settings.centralVoidLengthMm) ||
        settings.centralVoidDiameterMm / 2 >= fillRadius || settings.centralVoidLengthMm > settings.objectLengthMm)
        throw rg::Exception(L"The finite central void must fit strictly within the filler radius and object length.");
    if (settings.centralVoidShape != L"cylinder" && settings.centralVoidShape != L"star")
        throw rg::Exception(L"central_void.shape must be cylinder or star.");
    if (settings.centralVoidShape == L"star" &&
        (!positive(settings.centralVoidInnerDiameterMm) ||
         settings.centralVoidInnerDiameterMm >= settings.centralVoidDiameterMm || settings.centralVoidPointCount < 3 ||
         settings.centralVoidPointCount > 64 || !std::isfinite(settings.centralVoidRotationDeg)))
        throw rg::Exception(
            L"Star cores require 0 < inner_diameter_mm < diameter_mm, point_count in [3,64], and finite rotation_deg.");
    std::set<rg::String> types;
    const double radialPitch = std::max(settings.physicalSizeMm[0] / settings.volumeSize[0],
                                        settings.physicalSizeMm[1] / settings.volumeSize[1]);
    const double axialPitch = settings.physicalSizeMm[2] / settings.volumeSize[2];
    const double rotatedPitch = std::max(radialPitch, axialPitch);
    unsigned int maximumCount = 0;
    for (const auto& rule : settings.defectRules)
    {
        if (!types.insert(rule.type).second || rule.countRange[0] > rule.countRange[1] || rule.countRange[1] > 65536 ||
            rule.materialIndex >= settings.materials.size() || rule.materialIndex == settings.hostMaterialIndex)
            throw rg::Exception(L"Invalid or duplicate defect rule, count range, or material index.");
        maximumCount += rule.countRange[1];
        const bool enabled = rule.countRange[1] > 0 && normalSampleCount(settings) < settings.volumeCount;
        if (rule.type == L"void" || rule.type == L"inclusion")
        {
            if (!rangeValid(rule.diameterMmRange) ||
                (enabled && ceilVoxelLength(rule.diameterMmRange[1], rotatedPitch) >
                                std::min(2 * fillRadius, settings.objectLengthMm)))
                throw rg::Exception(L"Spherical defect diameter range cannot fit after voxel rounding.");
        }
        else if (rule.type == L"crack" || rule.type == L"debonding")
        {
            if (!rangeValid(rule.thicknessMmRange) || !rangeValid(rule.lengthMmRange) || !positive(rule.aspectRatio) ||
                rule.aspectRatio > 1 || rule.lengthMmRange[0] < rule.thicknessMmRange[1] ||
                (enabled &&
                 ceilVoxelLength(rule.lengthMmRange[1], rule.type == L"debonding" ? axialPitch : rotatedPitch) >
                     settings.objectLengthMm))
                throw rg::Exception(L"Invalid crack/debonding dimensions or aspect ratio (0,1].");
            if (rule.type == L"debonding")
            {
                if (rule.interfaces.empty())
                    throw rg::Exception(L"Debonding requires at least one specified interface.");
                std::set<rg::String> unique;
                for (const auto& name : rule.interfaces)
                {
                    double available = 0;
                    if (name == L"case-insulation")
                        available = settings.layers[0].thicknessMm + settings.layers[1].thicknessMm;
                    else if (name == L"insulation-liner")
                        available = settings.layers[1].thicknessMm + settings.layers[2].thicknessMm;
                    else if (name == L"liner-filler")
                        available = settings.layers[2].thicknessMm + fillRadius - settings.centralVoidDiameterMm / 2;
                    else
                        throw rg::Exception(L"Unknown debonding interface.");
                    if (!unique.insert(name).second ||
                        (enabled && ceilVoxelLength(rule.thicknessMmRange[1], radialPitch) > available))
                        throw rg::Exception(L"Voxel-rounded debonding thickness exceeds its adjacent layers or an "
                                            L"interface is duplicated.");
                }
            }
        }
        else
            throw rg::Exception(L"Defect type must be void, debonding, crack or inclusion.");
    }
    if (maximumCount > count || (normalSampleCount(settings) < settings.volumeCount && maximumCount == 0))
        throw rg::Exception(L"Defective samples require a nonzero possible count fitting the voxel grid.");
    if (types.empty())
        throw rg::Exception(L"Provide at least one supported defect rule.");
    if (settings.randomSeed > maximumExactJsonInteger ||
        settings.volumeCount - 1 > maximumExactJsonInteger - settings.randomSeed)
        throw rg::Exception(L"random_seed plus volume index must be an exactly representable JSON integer.");
}
} // namespace

double ceilVoxelLength(double lengthMm, double spacingMm)
{
    if (!std::isfinite(lengthMm) || lengthMm <= 0 || !std::isfinite(spacingMm) || spacingMm <= 0)
        throw rg::Exception(L"Voxel rounding requires positive finite lengths and spacings.");
    double voxels = lengthMm / spacingMm;
    if (!std::isfinite(voxels))
        throw rg::Exception(L"Feature size exceeds the supported voxel rounding range.");
    // Avoid adding a voxel to an exact multiple represented with floating-point roundoff.
    const double nearest = std::round(voxels);
    if (std::abs(voxels - nearest) <= 8 * std::numeric_limits<double>::epsilon() * std::max(1.0, voxels))
        voxels = nearest;
    const double rounded = std::max(1.0, std::ceil(voxels)) * spacingMm;
    if (!std::isfinite(rounded))
        throw rg::Exception(L"Rounded feature size exceeds the supported physical range.");
    return rounded;
}

Settings voxelizedSettings(const Settings& requested)
{
    Settings effective = requested;
    std::array<double, 3> spacing{};
    for (size_t axis = 0; axis < 3; ++axis)
    {
        if (requested.volumeSize[axis] == 0 || !std::isfinite(requested.physicalSizeMm[axis]) ||
            requested.physicalSizeMm[axis] <= 0)
            throw rg::Exception(L"Voxel rounding requires positive volume dimensions and physical sizes.");
        spacing[axis] = requested.physicalSizeMm[axis] / requested.volumeSize[axis];
    }
    if (effective.objectShape == L"layered_cylinder")
        for (auto& layer : effective.layers)
        {
            if (!std::isfinite(layer.requestedThicknessMm) || layer.requestedThicknessMm < 0)
                throw rg::Exception(L"Requested layer thickness must be positive when specified.");
            if (layer.requestedThicknessMm == 0)
                layer.requestedThicknessMm = layer.thicknessMm;
            layer.thicknessMm = ceilVoxelLength(layer.thicknessMm, std::max(spacing[0], spacing[1]));
        }
    return effective;
}

rg::String defaultConfigPath()
{
    return xray::inputPath(L"volume_generation", L"config.json");
}

Settings loadSettings(const rg::String& configPath)
{
    rg::JsonDocument document;
    if (!document.load(configPath) || !document.root().isObject())
        throw rg::Exception(L"Cannot read volume generation configuration JSON.");
    Settings settings;
    const auto root = document.root();
    settings.executionMode = root.value(L"execution_mode", L"generate");
    const auto output = root.value(L"output_directory", L"");
    if (output.empty())
        throw rg::Exception(L"Volume output_directory must not be empty.");
    const auto parent = rg::FilePath::getEnclosingDirectory(rg::FilePath::getAbsolutePath(configPath));
    settings.outputRoot = rg::FilePath::getAbsolutePath(
        rg::FilePath::isAbsolute(output) ? output : rg::String(rg::FilePath::join(parent, output)));
    settings.volumeCount = integer<unsigned int>(root.child(L"volume_count"), 100000);
    if (!root.has(L"defects"))
    {
        settings.defectCountRange = array<unsigned int, 2>(root.child(L"defect_count_range"));
        settings.defectDiameterMmRange = array<double, 2>(root.child(L"defect_diameter_mm_range"));
        settings.defectShape = root.value(L"defect_shape", L"");
        if (settings.defectShape.empty())
            throw rg::Exception(L"defect_shape is required and must explicitly name sphere or ellipsoid.");
        if (root.has(L"defect_min_axis_ratio"))
            settings.defectMinAxisRatio = number(root.child(L"defect_min_axis_ratio"));
        if (root.has(L"defect_rotation_deg_ranges"))
        {
            const auto ranges = root.child(L"defect_rotation_deg_ranges");
            if (!ranges.isArray() || ranges.numChildren() != 3)
                throw rg::Exception(L"defect_rotation_deg_ranges requires X/Y/Z [min,max] arrays.");
            for (int axis = 0; axis < 3; ++axis)
                settings.defectRotationDegRanges[axis] = array<double, 2>(ranges.at(axis));
        }
    }
    settings.physicalSizeMm = array<double, 3>(root.child(L"physical_size_mm"));
    settings.volumeSize = array<unsigned int, 3>(root.child(L"volume_size"));
    const auto object = root.child(L"object");
    if (!object.isObject())
        throw rg::Exception(L"object is required and must be a JSON object.");
    settings.objectShape = object.value(L"shape", L"");
    if (settings.objectShape.empty())
        throw rg::Exception(L"object.shape is required and must explicitly name box or cylinder.");
    settings.objectAxis = object.value(L"axis", L"x");
    if (settings.objectShape == L"cylinder" || settings.objectShape == L"layered_cylinder")
    {
        settings.objectLengthMm = number(object.child(L"length_mm"));
        settings.objectDiameterMm = number(object.child(L"diameter_mm"));
    }
    settings.randomSeed = integer<std::uint64_t>(root.child(L"random_seed"), maximumExactJsonInteger);
    if (root.has(L"materials"))
    {
        const auto table = root.child(L"materials");
        if (!table.isArray())
            throw rg::Exception(L"Volume materials must be a JSON array.");
        settings.materials.clear();
        for (const auto& entry : table.children())
            settings.materials.push_back(entry.as(L""));
    }
    if (root.has(L"host_material_index"))
        settings.hostMaterialIndex = integer<unsigned int>(root.child(L"host_material_index"), 255);
    if (root.has(L"defect_material_index"))
        settings.defectMaterialIndex = integer<unsigned int>(root.child(L"defect_material_index"), 255);
    if (root.has(L"background_material_index"))
        settings.backgroundMaterialIndex = integer<unsigned int>(root.child(L"background_material_index"), 255);
    if (settings.objectShape == L"layered_cylinder")
        readLayeredSettings(settings, root, object);
    else if (root.has(L"defects"))
        throw rg::Exception(L"Typed defect rules require object.shape=layered_cylinder.");
    readDefectPlacement(settings, root, parent);
    settings = voxelizedSettings(settings);
    validateSettings(settings);
    return settings;
}

void validateSettings(const Settings& requested)
{
    const auto settings = voxelizedSettings(requested);
    if (settings.executionMode != L"generate" && settings.executionMode != L"validate")
        throw rg::Exception(L"Volume execution_mode must be generate or validate.");
    if (settings.outputRoot.empty() || settings.volumeCount == 0 || settings.volumeCount > 100000)
        throw rg::Exception(L"A nonempty output directory and volume_count in [1,100000] are required.");
    if (settings.objectShape == L"layered_cylinder")
    {
        validateLayeredSettings(settings);
        validateDefectPlacement(settings);
        return;
    }
    validateDefectPlacement(settings);
    if (settings.defectCountRange[0] > settings.defectCountRange[1] || settings.defectCountRange[1] > 65536)
        throw rg::Exception(L"defect_count_range must be an inclusive ordered range in [0,65536].");
    if (!std::isfinite(settings.defectDiameterMmRange[0]) || !std::isfinite(settings.defectDiameterMmRange[1]) ||
        settings.defectDiameterMmRange[0] <= 0 || settings.defectDiameterMmRange[0] > settings.defectDiameterMmRange[1])
        throw rg::Exception(L"defect_diameter_mm_range must contain ordered, positive finite diameters.");
    if (settings.defectShape != L"sphere" && settings.defectShape != L"ellipsoid")
        throw rg::Exception(L"defect_shape must be sphere or ellipsoid.");
    if (!std::isfinite(settings.defectMinAxisRatio) || settings.defectMinAxisRatio <= 0 ||
        settings.defectMinAxisRatio > 1)
        throw rg::Exception(L"defect_min_axis_ratio must be finite and in (0,1].");
    for (const auto& range : settings.defectRotationDegRanges)
        if (!std::isfinite(range[0]) || !std::isfinite(range[1]) || range[0] > range[1] ||
            !std::isfinite(range[1] - range[0]) || range[1] - range[0] > 360)
            throw rg::Exception(
                L"Each defect rotation degree range requires ordered finite bounds spanning at most 360 degrees.");
    if (settings.objectShape != L"box" && settings.objectShape != L"cylinder")
        throw rg::Exception(L"object.shape must be box or cylinder.");
    const auto objectAxis = xray::cylinderAxisIndex(settings.objectAxis);
    if (settings.objectShape == L"cylinder" &&
        (!std::isfinite(settings.objectLengthMm) || settings.objectLengthMm <= 0 ||
         !std::isfinite(settings.objectDiameterMm) || settings.objectDiameterMm <= 0))
        throw rg::Exception(L"Cylinder length_mm and diameter_mm must be positive and finite.");
    const double featurePitch = std::max({settings.physicalSizeMm[0] / settings.volumeSize[0],
                                          settings.physicalSizeMm[1] / settings.volumeSize[1],
                                          settings.physicalSizeMm[2] / settings.volumeSize[2]});
    size_t count = 1;
    for (size_t axis = 0; axis < 3; ++axis)
    {
        const auto size = settings.volumeSize[axis];
        const auto physical = settings.physicalSizeMm[axis];
        if (size == 0 || size > 65536 || count > std::numeric_limits<size_t>::max() / size)
            throw rg::Exception(L"volume_size must contain dimensions in [1,65536] without voxel-count overflow.");
        count *= size;
        const auto spacing = physical / size;
        if (!std::isfinite(physical) || physical <= 0 || !std::isfinite(spacing) ||
            spacing < std::numeric_limits<float>::min() || spacing > std::numeric_limits<float>::max())
            throw rg::Exception(L"physical_size_mm must yield positive finite Rigel-compatible voxel spacing.");
        const auto minimumWidth = ceilVoxelLength(
            settings.defectDiameterMmRange[1] * (settings.defectShape == L"sphere" ? 1.0 : settings.defectMinAxisRatio),
            featurePitch);
        if (settings.defectCountRange[1] > 0 && minimumWidth > physical)
            throw rg::Exception(L"Requested defect diameters/axis ratio cannot fit inside physical_size_mm.");
        if (settings.objectShape == L"cylinder")
        {
            const double objectWidth = axis == objectAxis ? settings.objectLengthMm : settings.objectDiameterMm;
            if (objectWidth > physical)
                throw rg::Exception(L"The entire cylinder must fit inside physical_size_mm.");
            if (settings.defectCountRange[1] > 0 && minimumWidth > objectWidth)
                throw rg::Exception(L"Requested defect diameters/axis ratio cannot fit inside the cylinder.");
        }
    }
    if (settings.defectCountRange[1] > 0 &&
        settings.defectDiameterMmRange[1] >
            std::hypot(settings.physicalSizeMm[0], settings.physicalSizeMm[1], settings.physicalSizeMm[2]))
        throw rg::Exception(L"Longest defect diameter cannot exceed the physical block diagonal.");
    if (settings.objectShape == L"cylinder" && settings.defectCountRange[1] > 0 &&
        settings.defectDiameterMmRange[1] > std::hypot(settings.objectLengthMm, settings.objectDiameterMm))
        throw rg::Exception(L"Longest defect diameter cannot exceed the finite cylinder diagonal.");
    if (count > std::vector<unsigned char>().max_size() || settings.defectCountRange[1] > count)
        throw rg::Exception(L"Volume allocation is too large or more distinct defects than voxels were requested.");
    if (settings.materials.empty() || settings.materials.size() > 256 ||
        settings.hostMaterialIndex >= settings.materials.size() ||
        settings.defectMaterialIndex >= settings.materials.size() ||
        settings.backgroundMaterialIndex >= settings.materials.size() ||
        settings.hostMaterialIndex == settings.defectMaterialIndex)
        throw rg::Exception(
            L"Host, defect and background indices must refer to 1..256 materials, with distinct host/defect indices.");
    if (settings.objectShape == L"cylinder" && settings.backgroundMaterialIndex == settings.hostMaterialIndex)
        throw rg::Exception(L"Cylinder background and object materials must have different indices.");
    for (const auto& material : settings.materials)
        if (material.empty())
            throw rg::Exception(L"Volume material names must not be empty.");
    if (settings.randomSeed > maximumExactJsonInteger ||
        settings.volumeCount - 1 > maximumExactJsonInteger - settings.randomSeed)
        throw rg::Exception(L"random_seed plus the volume index must be an exactly representable JSON integer.");
    constexpr double pi = 3.14159265358979323846;
    double fraction = pi / 6.0;
    if (settings.objectShape == L"cylinder")
    {
        fraction = (2.0 / 3.0) * (settings.defectDiameterMmRange[0] / settings.objectLengthMm) *
                   (settings.defectDiameterMmRange[0] / settings.objectDiameterMm) *
                   (settings.defectDiameterMmRange[0] / settings.objectDiameterMm);
    }
    else
        for (const auto physical : settings.physicalSizeMm)
            fraction *= settings.defectDiameterMmRange[0] / physical;
    if (settings.defectShape == L"ellipsoid")
        fraction *= settings.defectMinAxisRatio * settings.defectMinAxisRatio;
    if (settings.defectCountRange[0] * fraction > 1.0)
        throw rg::Exception(L"Requested minimum defect volume exceeds the host object volume.");
}
} // namespace xray::volume_generation
