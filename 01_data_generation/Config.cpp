#include "DataGeneration.h"
#include "Settings.h"
#include <cmath>
#include <limits>
#include <type_traits>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray::generation
{
namespace
{
double number(const rg::JsonNode& node)
{
    const double value = node.as(std::numeric_limits<double>::quiet_NaN());
    if (!std::isfinite(value))
        throw rg::Exception(L"Configuration requires a finite numeric value.");
    return value;
}

template <typename T> T integer(const rg::JsonNode& node, T maximum = std::numeric_limits<T>::max())
{
    const auto value = number(node);
    if (value < 0 || value != std::floor(value) || value > static_cast<double>(maximum))
        throw rg::Exception(L"Configuration integer is negative, fractional, or out of range.");
    return static_cast<T>(value);
}

template <typename T, size_t N> std::array<T, N> array(const rg::JsonNode& node)
{
    if (!node.isArray() || node.numChildren() != static_cast<int>(N))
        throw rg::Exception(L"Invalid configuration array length.");
    std::array<T, N> result{};
    for (size_t index = 0; index < N; ++index)
    {
        if constexpr (std::is_integral_v<T>)
            result[index] = integer<T>(node.at(static_cast<int>(index)), 65536);
        else
            result[index] = static_cast<T>(number(node.at(static_cast<int>(index))));
    }
    return result;
}

void requireArray(const rg::JsonNode& node)
{
    if (!node.isArray())
        throw rg::Exception(L"Configuration requires a JSON array.");
}

rg::String resolve(const rg::String& parent, const rg::String& path)
{
    if (path.empty())
        throw rg::Exception(L"Configuration path must not be empty.");
    return rg::FilePath::getAbsolutePath(rg::FilePath::isAbsolute(path) ? path : parent + L"/" + path);
}
} // namespace

Settings loadSettings(const rg::String& configPath)
{
    rg::JsonDocument document;
    if (!document.load(configPath) || !document.root().isObject())
        throw rg::Exception(L"Cannot read data generation configuration JSON.");
    Settings settings;
    settings.configPath = rg::FilePath::getAbsolutePath(configPath);
    const auto parent = rg::FilePath::getEnclosingDirectory(settings.configPath);
    const auto root = document.root();
    settings.executionMode = root.value(L"execution_mode", L"generate");
    settings.volumePath = resolve(parent, root.value(L"input_volume_path", L""));
    settings.outputRoot = resolve(parent, root.value(L"output_directory", L""));
    const auto volume = root.child(L"volume");
    settings.volumeSize = array<unsigned int, 3>(volume.child(L"size"));
    settings.voxelSpacingMm = array<float, 3>(volume.child(L"spacing_mm"));
    settings.pixelType = volume.value(L"pixel_type", L"");
    settings.voxelValues = volume.value(L"voxel_values", L"");
    if (volume.value(L"byte_order", L"") != L"little")
        throw rg::Exception(L"This Windows RAW loader requires byte_order: little.");
    requireArray(volume.child(L"materials"));
    settings.materials.clear();
    for (const auto& node : volume.child(L"materials").children())
        settings.materials.push_back(node.as(L""));
    if (volume.has(L"material_ranges"))
    {
        requireArray(volume.child(L"material_ranges"));
        for (const auto& node : volume.child(L"material_ranges").children())
            settings.materialRanges.push_back({number(node.child(L"min")), number(node.child(L"max_exclusive")),
                                               integer<unsigned int>(node.child(L"material_index"), 255)});
    }
    const auto acquisition = root.child(L"acquisition");
    settings.viewCount = integer<unsigned int>(acquisition.child(L"view_count"), 100000);
    settings.startAngleDeg = static_cast<float>(number(acquisition.child(L"start_angle_deg")));
    settings.angleSpanDeg = static_cast<float>(number(acquisition.child(L"angle_span_deg")));
    settings.baseSeed = integer<long>(acquisition.child(L"random_seed"));
    requireArray(acquisition.child(L"photon_counts"));
    settings.photonCounts.clear();
    for (const auto& node : acquisition.child(L"photon_counts").children())
    {
        // JSON double conversion must remain exact for the acquisition count.
        constexpr size_t maximumExactJsonInteger = 9007199254740991ULL;
        settings.photonCounts.push_back(integer<size_t>(node, maximumExactJsonInteger));
    }
    const auto geometry = root.child(L"geometry");
    settings.sodMm = number(geometry.child(L"sod_mm"));
    settings.sddMm = number(geometry.child(L"sdd_mm"));
    const auto detector = root.child(L"detector");
    settings.detectorSize = array<unsigned int, 2>(detector.child(L"size"));
    settings.detectorPitchMm = array<float, 2>(detector.child(L"pixel_pitch_mm"));
    const auto source = root.child(L"source");
    settings.focalSpotMm = number(source.child(L"focal_spot_mm"));
    settings.monochromaticEnergyKeV = number(source.child(L"energy_keV"));
    const auto spectrum = source.value(L"spectrum_file", L"");
    if (!spectrum.empty())
        settings.spectrumPath = resolve(parent, spectrum);
    validateSettings(settings);
    return settings;
}
} // namespace xray::generation
