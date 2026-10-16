#include "DataGeneration.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <type_traits>
#include <RigelCore/RgFilePath.h>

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

void readVolumeSpec(VolumeInput& input, const rg::JsonNode& node)
{
    if (node.has(L"background_material_index"))
        input.backgroundMaterialIndex = integer<unsigned int>(node.child(L"background_material_index"), 255);
    if (node.has(L"object"))
    {
        const auto object = node.child(L"object");
        const auto shape = object.value(L"shape", L"");
        if ((shape == L"cylinder" || shape == L"layered_cylinder") && object.value(L"axis", L"") == L"z")
        {
            input.objectRadiusMm = number(object.child(L"diameter_mm")) / 2;
            input.objectHalfLengthMm = number(object.child(L"length_mm")) / 2;
            if (object.has(L"center_mm"))
                for (auto value : array<double, 3>(object.child(L"center_mm")))
                    if (value != 0)
                        throw rg::Exception(L"Z scans require an object centered on the volume origin.");
        }
    }
    input.volumeSize = array<unsigned int, 3>(node.child(L"size"));
    const auto spacing = array<double, 3>(node.child(L"spacing_mm"));
    for (int axis = 0; axis < 3; ++axis)
        input.voxelSpacingMm[axis] = static_cast<float>(spacing[axis]);
    input.pixelType = node.value(L"pixel_type", L"");
    input.voxelValues = node.value(L"voxel_values", L"");
    if (node.value(L"byte_order", L"") != L"little")
        throw rg::Exception(L"This Windows RAW loader requires byte_order: little.");
    requireArray(node.child(L"materials"));
    input.materials.clear();
    for (const auto& material : node.child(L"materials").children())
        input.materials.push_back(material.as(L""));
    input.materialRanges.clear();
    if (node.has(L"material_ranges"))
    {
        requireArray(node.child(L"material_ranges"));
        for (const auto& range : node.child(L"material_ranges").children())
            input.materialRanges.push_back({number(range.child(L"min")), number(range.child(L"max_exclusive")),
                                            integer<unsigned int>(range.child(L"material_index"), 255)});
    }
    if (node.has(L"origin_mm"))
    {
        const auto origin = array<double, 3>(node.child(L"origin_mm"));
        for (int axis = 0; axis < 3; ++axis)
            if (std::abs(origin[axis] + (static_cast<double>(input.volumeSize[axis]) - 1) * spacing[axis] / 2) >
                1e-5 * std::max(1.0, std::abs(origin[axis])))
                throw rg::Exception(L"GGEMS index volumes require a centered voxel grid.");
    }
    if (node.has(L"direction_vectors"))
    {
        const auto directions = node.child(L"direction_vectors");
        if (!directions.isArray() || directions.numChildren() != 3)
            throw rg::Exception(L"Volume direction_vectors must contain three axes.");
        for (int axis = 0; axis < 3; ++axis)
        {
            const auto vector = array<double, 3>(directions.at(axis));
            for (int component = 0; component < 3; ++component)
                if (std::abs(vector[component] - (axis == component ? 1.0 : 0.0)) > 1e-8)
                    throw rg::Exception(L"GGEMS RAW input requires identity volume directions (+X/+Y/+Z).");
        }
    }
    if (node.has(L"physical_size_mm"))
    {
        const auto size = array<double, 3>(node.child(L"physical_size_mm"));
        for (int axis = 0; axis < 3; ++axis)
            if (std::abs(size[axis] - input.volumeSize[axis] * spacing[axis]) >
                1e-5 * std::max(1.0, std::abs(size[axis])))
                throw rg::Exception(L"physical_size_mm must equal size times spacing_mm.");
    }
}

void readDefects(VolumeInput& input, const rg::JsonNode& nodes)
{
    requireArray(nodes);
    input.hasDefectAnnotations = true;
    input.defects.clear();
    for (const auto& node : nodes.children())
    {
        xray::Defect defect;
        defect.shape = node.value(L"shape", L"");
        defect.id = node.value(L"id", L"");
        defect.type = node.value(L"type", L"");
        if (node.has(L"material_index"))
            defect.materialIndex = integer<unsigned int>(node.child(L"material_index"), 255);
        defect.centerMm = array<double, 3>(node.child(L"center_mm"));
        if (defect.shape == L"ellipsoid" || defect.shape == L"cylindrical_sector")
        {
            defect.axisDiametersMm = array<double, 3>(node.child(L"axis_diameters_mm"));
            defect.diameterMm = node.has(L"diameter_mm")
                                    ? number(node.child(L"diameter_mm"))
                                    : *std::max_element(defect.axisDiametersMm.begin(), defect.axisDiametersMm.end());
        }
        else
        {
            defect.diameterMm = number(node.child(L"diameter_mm"));
            if (node.has(L"axis_diameters_mm"))
            {
                const auto axes = array<double, 3>(node.child(L"axis_diameters_mm"));
                for (auto diameter : axes)
                    if (std::abs(diameter - defect.diameterMm) > 1e-9 * defect.diameterMm)
                        throw rg::Exception(L"A sphere must have three equal axis diameters.");
            }
        }
        if (node.has(L"rotation_deg"))
            defect.rotationDeg = array<double, 3>(node.child(L"rotation_deg"));
        if (defect.shape == L"cylindrical_sector")
        {
            defect.interfaceName = node.value(L"interface", L"");
            defect.interfaceRadiusMm = number(node.child(L"interface_radius_mm"));
            defect.innerRadiusMm = number(node.child(L"inner_radius_mm"));
            defect.outerRadiusMm = number(node.child(L"outer_radius_mm"));
            defect.angleDeg = number(node.child(L"angle_deg"));
            defect.angularSpanDeg = number(node.child(L"angular_span_deg"));
            defect.lengthMm = number(node.child(L"length_mm"));
            defect.arcLengthMm = number(node.child(L"arc_length_mm"));
        }
        if (node.has(L"rotation_convention") && node.value(L"rotation_convention", L"") != L"extrinsic_xyz_RzRyRx")
            throw rg::Exception(L"Defect rotation_convention must be extrinsic_xyz_RzRyRx.");
        xray::validateDefectGeometry(defect);
        if (node.has(L"voxel_count"))
            defect.voxelCount = integer<size_t>(node.child(L"voxel_count"), 9007199254740991ULL);
        input.defects.push_back(defect);
    }
}

void readDefectFile(VolumeInput& input)
{
    rg::JsonDocument document;
    if (!document.load(input.defectsPath) || !document.root().isObject())
        throw rg::Exception(L"Cannot read volume defect annotations JSON.");
    const auto root = document.root();
    if (root.value(L"coordinate_system", L"") != L"volume_centered_mm")
        throw rg::Exception(L"Defect coordinates must declare coordinate_system: volume_centered_mm.");
    if (root.has(L"rotation_convention") && root.value(L"rotation_convention", L"") != L"extrinsic_xyz_RzRyRx")
        throw rg::Exception(L"Defect rotation_convention must be extrinsic_xyz_RzRyRx.");
    readDefects(input, root.child(L"defects"));
}

VolumeInput readVolumeEntry(const rg::JsonNode& node, const rg::String& parent, size_t index)
{
    if (!node.isObject())
        throw rg::Exception(L"Each volumes entry must be an object.");
    VolumeInput input;
    input.id = node.value(L"id", rg::format(L"volume_%04zu", index));
    input.volumePath = resolve(parent, node.value(L"volume_path", L""));
    if (node.has(L"metadata_path"))
    {
        input.metadataPath = resolve(parent, node.value(L"metadata_path", L""));
        rg::JsonDocument metadata;
        if (!metadata.load(input.metadataPath) || !metadata.root().isObject())
            throw rg::Exception(L"Cannot read volume metadata JSON.");
        if (node.has(L"volume"))
            throw rg::Exception(L"Choose metadata_path or inline volume specifications, not both.");
        readVolumeSpec(input, metadata.root());
    }
    else
        readVolumeSpec(input, node.child(L"volume"));
    if (node.has(L"defects_path") && node.has(L"defects"))
        throw rg::Exception(L"Choose defects_path or inline defects, not both.");
    if (node.has(L"defects_path"))
    {
        input.defectsPath = resolve(parent, node.value(L"defects_path", L""));
        readDefectFile(input);
    }
    else if (node.has(L"defects"))
        readDefects(input, node.child(L"defects"));
    if (node.has(L"view_count"))
    {
        input.viewCountOverride = integer<unsigned int>(node.child(L"view_count"), 100000);
        if (!input.viewCountOverride)
            throw rg::Exception(L"Per-volume view_count must be positive.");
    }
    return input;
}

bool boolean(const rg::JsonNode& node)
{
    // Opposite defaults detect a JSON type mismatch without an isBool accessor.
    if (node.as(true) != node.as(false))
        throw rg::Exception(L"Configuration requires a boolean value.");
    return node.as(false);
}

void canonicalVector(const rg::JsonNode& node, const std::array<double, 3>& expected)
{
    const auto actual = array<double, 3>(node);
    for (size_t axis = 0; axis < 3; ++axis)
        if (std::abs(actual[axis] - expected[axis]) > 1e-8)
            throw rg::Exception(L"Bundled GGEMS supports the canonical world-Y source/detector pose only.");
}
} // namespace

rg::String defaultConfigPath()
{
    return xray::inputPath(L"data_generation", L"config.json");
}

Settings loadSettings(const rg::String& configPath)
{
    Settings settings;
    if (!settings.configuration.load(configPath) || !settings.configuration.root().isObject())
        throw rg::Exception(L"Cannot read data generation configuration JSON.");
    settings.configPath = rg::FilePath::getAbsolutePath(configPath);
    const auto parent = rg::FilePath::getEnclosingDirectory(settings.configPath);
    const auto root = settings.configuration.root();
    settings.executionMode = root.value(L"execution_mode", L"generate");
    settings.outputRoot = resolve(parent, root.value(L"output_directory", L""));
    const int inputModes = static_cast<int>(root.has(L"volumes")) + static_cast<int>(root.has(L"volumes_manifest"));
    if (inputModes != 1)
        throw rg::Exception(L"Choose exactly one input: volumes_manifest or volumes.");
    {
        rg::JsonDocument manifest;
        auto entries = root.child(L"volumes");
        auto entryParent = parent;
        if (root.has(L"volumes_manifest"))
        {
            const auto manifestPath = resolve(parent, root.value(L"volumes_manifest", L""));
            if (!manifest.load(manifestPath) || !manifest.root().isObject())
                throw rg::Exception(L"Cannot read volumes_manifest. Run volume_generation first.");
            if (manifest.root().value(L"status", L"") != L"complete")
                throw rg::Exception(L"Volume manifest must be complete before simulation.");
            entries = manifest.root().child(L"volumes");
            entryParent = rg::FilePath::getEnclosingDirectory(manifestPath);
        }
        requireArray(entries);
        if (entries.numChildren() == 0)
            throw rg::Exception(L"Volume list must not be empty.");
        for (const auto& entry : entries.children())
            settings.volumes.push_back(readVolumeEntry(entry, entryParent, settings.volumes.size()));
    }
    const auto acquisition = root.child(L"acquisition");
    settings.viewCount = integer<unsigned int>(acquisition.child(L"view_count"), 100000);
    settings.startAngleDeg = static_cast<float>(number(acquisition.child(L"start_angle_deg")));
    settings.angleSpanDeg = static_cast<float>(number(acquisition.child(L"angle_span_deg")));
    settings.rotationAxis = acquisition.value(L"rotation_axis", L"z");
    settings.baseSeed = integer<long>(acquisition.child(L"random_seed"));
    if (acquisition.has(L"z_scan"))
    {
        const auto scan = acquisition.child(L"z_scan");
        if (scan.has(L"axial_context_margin_mm"))
            settings.axialContextMarginMm = number(scan.child(L"axial_context_margin_mm"));
        const auto mode = scan.value(L"mode", L"manual");
        if (mode == L"auto")
        {
            settings.automaticZPositionCount = integer<unsigned int>(scan.child(L"position_count"), 10000);
            if (settings.automaticZPositionCount == 0)
                throw rg::Exception(L"Automatic Z position_count must be positive.");
        }
        else if (mode == L"manual")
        {
            requireArray(scan.child(L"positions_mm"));
            settings.zPositionsMm.clear();
            for (const auto& position : scan.child(L"positions_mm").children())
                settings.zPositionsMm.push_back(number(position));
        }
        else
            throw rg::Exception(L"z_scan.mode must be auto or manual.");
        if (scan.has(L"avoid_background_air"))
            settings.avoidBackgroundAir = boolean(scan.child(L"avoid_background_air"));
        if (scan.has(L"air_margin_mm"))
            settings.airMarginMm = number(scan.child(L"air_margin_mm"));
    }
    requireArray(acquisition.child(L"photon_counts"));
    settings.photonCounts.clear();
    for (const auto& node : acquisition.child(L"photon_counts").children())
        settings.photonCounts.push_back(integer<size_t>(node, 9007199254740991ULL));
    const auto geometry = root.child(L"geometry");
    settings.sodMm = number(geometry.child(L"sdo_mm"));
    settings.sddMm = number(geometry.child(L"sdd_mm"));
    const auto detector = root.child(L"detector");
    settings.detectorSize = array<unsigned int, 2>(detector.child(L"size"));
    settings.detectorPitchMm = array<float, 2>(detector.child(L"pixel_pitch_mm"));
    settings.detectorMaterial = detector.value(L"material", L"Galactic");
    if (detector.has(L"thickness_mm"))
        settings.detectorThicknessMm = number(detector.child(L"thickness_mm"));
    if (detector.has(L"blur"))
    {
        const auto blur = detector.child(L"blur");
        settings.detectorBlurModel = blur.value(L"model", L"none");
        if (blur.has(L"gaussian_sigma_mm"))
            settings.detectorGaussianSigmaMm = number(blur.child(L"gaussian_sigma_mm"));
        if (blur.has(L"frequency_lp_mm"))
        {
            requireArray(blur.child(L"frequency_lp_mm"));
            for (const auto& value : blur.child(L"frequency_lp_mm").children())
                settings.detectorMtfFrequencyLpMm.push_back(number(value));
        }
        if (blur.has(L"mtf"))
        {
            requireArray(blur.child(L"mtf"));
            for (const auto& value : blur.child(L"mtf").children())
                settings.detectorMtfValues.push_back(number(value));
        }
        if (blur.has(L"includes_pixel_aperture"))
            settings.detectorMtfIncludesPixelAperture = boolean(blur.child(L"includes_pixel_aperture"));
        if (blur.has(L"measurement_pitch_mm"))
            settings.detectorMtfMeasurementPitchMm = number(blur.child(L"measurement_pitch_mm"));
    }
    const auto source = root.child(L"source");
    if (source.has(L"focal_spot_mm"))
        settings.focalSpotMm = number(source.child(L"focal_spot_mm"));
    if (source.has(L"focal_spot_uv_mm"))
    {
        settings.hasFocalSpotUv = true;
        settings.focalSpotUvMm = array<double, 2>(source.child(L"focal_spot_uv_mm"));
    }
    if (source.has(L"pencil_beam"))
        settings.pencilBeam = boolean(source.child(L"pencil_beam"));
    settings.monochromaticEnergyKeV = number(source.child(L"energy_keV"));
    const auto spectrum = source.value(L"spectrum_file", L"");
    if (!spectrum.empty())
        settings.spectrumPath = resolve(parent, spectrum);
    if (source.has(L"position_mm"))
        canonicalVector(source.child(L"position_mm"), {0, -settings.sodMm, 0});
    if (source.has(L"mean_direction"))
        canonicalVector(source.child(L"mean_direction"), {0, 1, 0});
    if (detector.has(L"position_mm"))
        canonicalVector(detector.child(L"position_mm"), {0, settings.sddMm - settings.sodMm, 0});
    if (detector.has(L"normal_direction"))
        canonicalVector(detector.child(L"normal_direction"), {0, -1, 0});
    if (detector.has(L"up_direction"))
        canonicalVector(detector.child(L"up_direction"), {0, 0, 1});
    validateSettings(settings);
    return settings;
}
} // namespace xray::generation
