#include "VolumeGeneration.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <type_traits>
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
} // namespace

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
    settings.physicalSizeMm = array<double, 3>(root.child(L"physical_size_mm"));
    settings.volumeSize = array<unsigned int, 3>(root.child(L"volume_size"));
    const auto object = root.child(L"object");
    if (!object.isObject())
        throw rg::Exception(L"object is required and must be a JSON object.");
    settings.objectShape = object.value(L"shape", L"");
    if (settings.objectShape.empty())
        throw rg::Exception(L"object.shape is required and must explicitly name box or cylinder.");
    settings.objectAxis = object.value(L"axis", L"x");
    if (settings.objectShape == L"cylinder")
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
    validateSettings(settings);
    return settings;
}

void validateSettings(const Settings& settings)
{
    if (settings.executionMode != L"generate" && settings.executionMode != L"validate")
        throw rg::Exception(L"Volume execution_mode must be generate or validate.");
    if (settings.outputRoot.empty() || settings.volumeCount == 0 || settings.volumeCount > 100000)
        throw rg::Exception(L"A nonempty output directory and volume_count in [1,100000] are required.");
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
        const auto minimumWidth =
            settings.defectDiameterMmRange[1] * (settings.defectShape == L"sphere" ? 1.0 : settings.defectMinAxisRatio);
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
