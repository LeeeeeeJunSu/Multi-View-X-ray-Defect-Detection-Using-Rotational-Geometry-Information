#include "VolumeGeneration.h"
#include "FieldOfView.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <filesystem>
#include <numeric>
#include <random>
#include <RigelCore/RgFile.h>

namespace xray::volume_generation
{
namespace
{
constexpr double pi = 3.14159265358979323846;
constexpr unsigned int placementAttempts = 10000;

double sample(std::mt19937_64& random, const std::array<double, 2>& range)
{
    return std::uniform_real_distribution<double>(range[0], range[1])(random);
}

double fillerRadius(const Settings& settings)
{
    double radius = settings.objectDiameterMm / 2;
    for (const auto& layer : settings.layers)
        radius -= layer.thicknessMm;
    return radius;
}

struct Interface
{
    double radius, lower, upper;
    unsigned int innerMaterial, outerMaterial;
};

Interface interfaceGeometry(const Settings& settings, const rg::String& name)
{
    double radius = settings.objectDiameterMm / 2;
    for (size_t index = 0; index < settings.layers.size(); ++index)
    {
        const auto& outer = settings.layers[index];
        radius -= outer.thicknessMm;
        const auto innerName =
            index + 1 < settings.layers.size() ? settings.layers[index + 1].name : rg::String(L"filler");
        if (name == outer.name + L"-" + innerName)
        {
            const auto lower = index + 1 < settings.layers.size() ? radius - settings.layers[index + 1].thicknessMm
                                                                  : settings.centralVoidDiameterMm / 2;
            const auto inner = index + 1 < settings.layers.size() ? settings.layers[index + 1].materialIndex
                                                                  : settings.hostMaterialIndex;
            return {radius, lower, radius + outer.thicknessMm, inner, outer.materialIndex};
        }
    }
    throw rg::Exception(L"Unknown layered interface.");
}

double boundingRadius(const xray::Defect& defect)
{
    if (defect.shape != L"cylindrical_sector")
        return defect.diameterMm / 2;
    const auto extent = xray::defectHalfExtents(defect);
    return std::hypot(extent[0], extent[1], extent[2]);
}

bool separated(const xray::Defect& candidate, const std::vector<xray::Defect>& placed)
{
    for (const auto& other : placed)
    {
        const double distance =
            std::hypot(candidate.centerMm[0] - other.centerMm[0], candidate.centerMm[1] - other.centerMm[1],
                       candidate.centerMm[2] - other.centerMm[2]);
        // Strict overlap rejection allows boundary contact. Bounding spheres conservatively certify separation.
        if (distance < boundingRadius(candidate) + boundingRadius(other))
            return false;
    }
    return true;
}

bool withinFiller(const Settings& settings, const xray::Defect& defect)
{
    if (!xray::cylinderContainsDefect(defect, 2, settings.objectLengthMm, 2 * fillerRadius(settings)))
        return false;
    return !centralVoidIntersectsDefect(settings, defect);
}

std::vector<size_t> defectVoxels(const Settings& settings, const GeneratedVolume& volume, const xray::Defect& defect)
{
    const auto extent = xray::defectHalfExtents(defect);
    std::array<int, 3> first{}, last{};
    for (size_t axis = 0; axis < 3; ++axis)
    {
        first[axis] =
            std::max(0, static_cast<int>(std::ceil((defect.centerMm[axis] - extent[axis] - volume.originMm[axis]) /
                                                   volume.spacingMm[axis])));
        last[axis] =
            std::min(static_cast<int>(volume.size[axis]) - 1,
                     static_cast<int>(std::floor((defect.centerMm[axis] + extent[axis] - volume.originMm[axis]) /
                                                 volume.spacingMm[axis])));
    }
    const auto sector = defect.shape == L"cylindrical_sector";
    const auto interface = sector ? interfaceGeometry(settings, defect.interfaceName) : Interface{};
    const auto rotation = xray::defectRotation(defect);
    const auto axes = xray::defectAxisDiameters(defect);
    std::vector<size_t> offsets;
    for (int z = first[2]; z <= last[2]; ++z)
        for (int y = first[1]; y <= last[1]; ++y)
            for (int x = first[0]; x <= last[0]; ++x)
            {
                const std::array<double, 3> point{volume.originMm[0] + x * volume.spacingMm[0],
                                                  volume.originMm[1] + y * volume.spacingMm[1],
                                                  volume.originMm[2] + z * volume.spacingMm[2]};
                bool inside = false;
                if (sector)
                    inside = xray::defectContainsPoint(defect, point);
                else
                {
                    double metric = 0;
                    for (size_t axis = 0; axis < 3; ++axis)
                    {
                        double local = 0;
                        for (size_t component = 0; component < 3; ++component)
                            local += rotation[component][axis] * (point[component] - defect.centerMm[component]);
                        metric += local * local * 4 / (axes[axis] * axes[axis]);
                    }
                    inside = metric <= 1;
                }
                if (!inside)
                    continue;
                const auto material = layeredMaterialAt(settings, point);
                if (sector ? (material != interface.innerMaterial && material != interface.outerMaterial)
                           : material != settings.hostMaterialIndex)
                    throw rg::Exception(L"Defect geometry escaped its specified material region.");
                offsets.push_back((static_cast<size_t>(z) * volume.size[1] + y) * volume.size[0] + x);
            }
    return offsets;
}

bool masksOverlap(const std::vector<size_t>& candidate, const std::vector<std::vector<size_t>>& placed)
{
    // Sorted offsets ensure even a shared boundary voxel cannot be assigned to two defects.
    for (const auto& other : placed)
    {
        auto left = candidate.begin(), right = other.begin();
        while (left != candidate.end() && right != other.end())
        {
            if (*left == *right)
                return true;
            if (*left < *right)
                ++left;
            else
                ++right;
        }
    }
    return false;
}

xray::Defect sampleGeometry(const Settings& settings, const DefectRule& rule, std::mt19937_64& random)
{
    const double radialPitch = std::max(settings.physicalSizeMm[0] / settings.volumeSize[0],
                                        settings.physicalSizeMm[1] / settings.volumeSize[1]);
    const double axialPitch = settings.physicalSizeMm[2] / settings.volumeSize[2];
    // Principal axes can rotate into any grid direction; use the coarsest spacing conservatively.
    const double rotatedPitch = std::max(radialPitch, axialPitch);
    xray::Defect defect;
    defect.type = rule.type;
    defect.materialIndex = rule.materialIndex;
    if (rule.type == L"void" || rule.type == L"inclusion")
    {
        defect.shape = L"sphere";
        defect.diameterMm = ceilVoxelLength(sample(random, rule.diameterMmRange), rotatedPitch);
        defect.axisDiametersMm = {defect.diameterMm, defect.diameterMm, defect.diameterMm};
    }
    else if (rule.type == L"crack")
    {
        defect.shape = L"ellipsoid";
        const double length = sample(random, rule.lengthMmRange);
        defect.axisDiametersMm = {sample(random, rule.thicknessMmRange), length, length * rule.aspectRatio};
        for (auto& diameter : defect.axisDiametersMm)
            diameter = ceilVoxelLength(diameter, rotatedPitch);
        defect.diameterMm = *std::max_element(defect.axisDiametersMm.begin(), defect.axisDiametersMm.end());
        for (auto& angle : defect.rotationDeg)
            angle = sample(random, {0, 360});
    }
    else
    {
        defect.shape = L"cylindrical_sector";
        defect.interfaceName =
            rule.interfaces[std::uniform_int_distribution<size_t>(0, rule.interfaces.size() - 1)(random)];
        const auto interface = interfaceGeometry(settings, defect.interfaceName);
        const double thickness = ceilVoxelLength(sample(random, rule.thicknessMmRange), radialPitch);
        if (thickness > interface.upper - interface.lower)
            throw rg::Exception(L"Rounded debonding thickness does not fit its adjacent layers.");
        // Keep the rounded thickness within the two adjacent effective material layers.
        defect.innerRadiusMm =
            std::clamp(interface.radius - thickness / 2, interface.lower, interface.upper - thickness);
        defect.outerRadiusMm = defect.innerRadiusMm + thickness;
        defect.interfaceRadiusMm = interface.radius;
        const double length = sample(random, rule.lengthMmRange);
        defect.lengthMm = ceilVoxelLength(length, axialPitch);
        defect.arcLengthMm = ceilVoxelLength(length * rule.aspectRatio, radialPitch);
        defect.angularSpanDeg = defect.arcLengthMm / interface.radius * 180 / pi;
        defect.axisDiametersMm = {thickness, defect.arcLengthMm, defect.lengthMm};
        defect.diameterMm = *std::max_element(defect.axisDiametersMm.begin(), defect.axisDiametersMm.end());
    }
    return defect;
}

bool sampleCenter(const Settings& settings, const GeneratedVolume& volume, xray::Defect& defect,
                  std::mt19937_64& random, bool anchor)
{
    const double axialAvailable = defectAxialHalfRange(settings, defect);
    if (axialAvailable < 0)
        return false;
    if (defect.shape == L"cylindrical_sector")
    {
        defect.angleDeg = sample(random, {0, 360});
        const double radius = (defect.innerRadiusMm + defect.outerRadiusMm) / 2;
        defect.centerMm = {radius * std::cos(defect.angleDeg * pi / 180), radius * std::sin(defect.angleDeg * pi / 180),
                           sample(random, {-axialAvailable, axialAvailable})};
        return defectInsideAcquisitionFov(settings, defect);
    }
    const double radialAvailable = fillerRadius(settings) - xray::defectTransverseRadius(defect, 2);
    if (radialAvailable < 0 || axialAvailable < 0)
        return false;
    const double radius = radialAvailable * std::sqrt(sample(random, {0, 1}));
    const double angle = sample(random, {0, 2 * pi});
    defect.centerMm = {radius * std::cos(angle), radius * std::sin(angle),
                       sample(random, {-axialAvailable, axialAvailable})};
    if (anchor)
        for (size_t axis = 0; axis < 3; ++axis)
            defect.centerMm[axis] = volume.originMm[axis] + std::round((defect.centerMm[axis] - volume.originMm[axis]) /
                                                                       volume.spacingMm[axis]) *
                                                                volume.spacingMm[axis];
    return withinFiller(settings, defect) && defectInsideAcquisitionFov(settings, defect);
}

std::vector<std::vector<size_t>> placeDefects(const Settings& settings, GeneratedVolume& volume,
                                              unsigned int volumeIndex)
{
    std::vector<std::vector<size_t>> masks;
    if (volume.normalSample)
        return masks;
    std::mt19937_64 random(settings.randomSeed + volumeIndex);
    std::vector<unsigned int> counts(settings.defectRules.size());
    bool nonempty = false;
    for (unsigned int attempt = 0; attempt < placementAttempts && !nonempty; ++attempt)
    {
        for (size_t index = 0; index < counts.size(); ++index)
        {
            const auto& range = settings.defectRules[index].countRange;
            counts[index] = std::uniform_int_distribution<unsigned int>(range[0], range[1])(random);
        }
        nonempty = std::any_of(counts.begin(), counts.end(), [](unsigned int count) { return count != 0; });
    }
    if (!nonempty)
        throw rg::Exception(L"Cannot sample a nonempty defective volume from the specified count ranges.");
    for (size_t ruleIndex = 0; ruleIndex < counts.size(); ++ruleIndex)
        for (unsigned int index = 0; index < counts[ruleIndex]; ++index)
        {
            auto defect = sampleGeometry(settings, settings.defectRules[ruleIndex], random);
            defect.id = rg::format(L"defect_%04zu", volume.defects.size());
            if (defectAxialHalfRange(settings, defect) < 0)
                throw rg::Exception(
                    rg::format(L"Sampled %ls (%ls) in volume %u exceeds the available object/acquisition Z range; "
                               L"reduce its dimensions or enlarge the detector FOV. No defect is discarded.",
                               defect.id.c_str(), defect.type.c_str(), volumeIndex));
            bool accepted = false;
            for (unsigned int attempt = 0; attempt < placementAttempts; ++attempt)
            {
                if (!sampleCenter(settings, volume, defect, random, false) || !separated(defect, volume.defects))
                    continue;
                auto mask = defectVoxels(settings, volume, defect);
                if (mask.empty() && defect.shape != L"cylindrical_sector")
                {
                    if (!sampleCenter(settings, volume, defect, random, true) || !separated(defect, volume.defects))
                        continue;
                    mask = defectVoxels(settings, volume, defect);
                }
                if (mask.empty() || masksOverlap(mask, masks))
                    continue;
                xray::validateDefectGeometry(defect);
                defect.voxelCount = mask.size();
                volume.defects.push_back(defect);
                masks.push_back(std::move(mask));
                accepted = true;
                break;
            }
            if (!accepted)
                throw rg::Exception(
                    rg::format(L"Cannot place %ls (%ls) in volume %u within its material and acquisition FOV "
                               L"after %u attempts; no defect is discarded.",
                               defect.id.c_str(), defect.type.c_str(), volumeIndex, placementAttempts));
        }
    return masks;
}
} // namespace

unsigned char layeredMaterialAt(const Settings& settings, const std::array<double, 3>& point)
{
    const double radial = std::hypot(point[0], point[1]);
    double radius = settings.objectDiameterMm / 2;
    if (std::abs(point[2]) > settings.objectLengthMm / 2 || radial > radius)
        return static_cast<unsigned char>(settings.backgroundMaterialIndex);
    for (const auto& layer : settings.layers)
    {
        radius -= ceilVoxelLength(layer.thicknessMm, std::max(settings.physicalSizeMm[0] / settings.volumeSize[0],
                                                              settings.physicalSizeMm[1] / settings.volumeSize[1]));
        if (radial > radius)
            return static_cast<unsigned char>(layer.materialIndex);
    }
    if (centralVoidContainsPoint(settings, point))
        return static_cast<unsigned char>(settings.backgroundMaterialIndex);
    return static_cast<unsigned char>(settings.hostMaterialIndex);
}

unsigned int normalSampleCount(const Settings& settings)
{
    // Round the requested ratio to the nearest realizable count; positive .5 ties round upward.
    return settings.objectShape == L"layered_cylinder"
               ? static_cast<unsigned int>(std::llround(settings.volumeCount * settings.normalSampleRatio))
               : 0;
}

bool isNormalSample(const Settings& settings, unsigned int volumeIndex)
{
    if (volumeIndex >= settings.volumeCount)
        throw rg::Exception(L"Volume index is outside volume_count.");
    std::vector<unsigned int> order(settings.volumeCount);
    std::iota(order.begin(), order.end(), 0);
    std::mt19937_64 random(settings.randomSeed ^ 0x9e3779b97f4a7c15ULL);
    std::shuffle(order.begin(), order.end(), random);
    return std::find(order.begin(), order.begin() + normalSampleCount(settings), volumeIndex) !=
           order.begin() + normalSampleCount(settings);
}

GeneratedVolume generateLayeredVolume(const Settings& requested, unsigned int volumeIndex, const rg::String& rawPath)
{
    const auto settings = voxelizedSettings(requested);
    validateSettings(settings);
    if (settings.objectShape != L"layered_cylinder")
        throw rg::Exception(L"Layered generation requires object.shape=layered_cylinder.");
    GeneratedVolume volume;
    volume.size = settings.volumeSize;
    volume.normalSample = isNormalSample(settings, volumeIndex);
    for (size_t axis = 0; axis < 3; ++axis)
    {
        volume.spacingMm[axis] = settings.physicalSizeMm[axis] / volume.size[axis];
        volume.originMm[axis] = -(volume.size[axis] - 1.0) * volume.spacingMm[axis] / 2;
    }
    const size_t planeSize = static_cast<size_t>(volume.size[0]) * volume.size[1];
    const size_t byteCount = planeSize * volume.size[2];
    std::vector<unsigned char> core(planeSize), bore(planeSize);
    std::vector<size_t> materialCounts(settings.materials.size());
    size_t boreSamples = 0;
    for (unsigned int y = 0; y < volume.size[1]; ++y)
        for (unsigned int x = 0; x < volume.size[0]; ++x)
        {
            const std::array<double, 3> point{volume.originMm[0] + x * volume.spacingMm[0],
                                              volume.originMm[1] + y * volume.spacingMm[1], 0};
            const size_t offset = static_cast<size_t>(y) * volume.size[0] + x;
            bore[offset] = layeredMaterialAt(settings, point);
            ++materialCounts[bore[offset]];
            boreSamples += centralVoidContainsPoint(settings, point);
            auto endPoint = point;
            endPoint[2] = settings.objectLengthMm / 2;
            core[offset] = layeredMaterialAt(settings, endPoint);
        }
    bool axialObject = false, axialBore = false;
    for (unsigned int z = 0; z < volume.size[2]; ++z)
    {
        const double position = volume.originMm[2] + z * volume.spacingMm[2];
        axialObject = axialObject || std::abs(position) <= settings.objectLengthMm / 2;
        axialBore = axialBore || std::abs(position) <= settings.centralVoidLengthMm / 2;
    }
    if (!axialObject || !axialBore || boreSamples == 0 || materialCounts[settings.hostMaterialIndex] == 0 ||
        std::any_of(settings.layers.begin(), settings.layers.end(),
                    [&](const Layer& layer) { return materialCounts[layer.materialIndex] == 0; }))
        throw rg::Exception(L"A required layer or central bore has no voxel centers; increase volume resolution.");
    const auto masks = placeDefects(settings, volume, volumeIndex);
    // Rigel File exposes whole-file RAW writes, but no byte-stream append API.
    // std::ofstream is used only for bounded binary streaming with native wide paths.
    std::ofstream file;
    if (rawPath.empty())
        volume.pixels.resize(byteCount);
    else
    {
        file.open(std::filesystem::path(rawPath.c_str()), std::ios::binary | std::ios::trunc);
        if (!file)
            throw rg::Exception(L"Cannot open generated RAW output.");
    }
    const unsigned int depth = std::min(settings.slabDepth, volume.size[2]);
    std::vector<unsigned char> slab(planeSize * depth);
    std::vector<size_t> cursors(masks.size());
    for (unsigned int first = 0; first < volume.size[2]; first += depth)
    {
        const auto planes = std::min(depth, volume.size[2] - first);
        const size_t bytes = planeSize * planes;
        for (unsigned int local = 0; local < planes; ++local)
        {
            const double z = volume.originMm[2] + (first + local) * volume.spacingMm[2];
            auto destination = slab.begin() + planeSize * local;
            if (std::abs(z) > settings.objectLengthMm / 2)
                std::fill_n(destination, planeSize, static_cast<unsigned char>(settings.backgroundMaterialIndex));
            else
            {
                const auto& plane = std::abs(z) <= settings.centralVoidLengthMm / 2 ? bore : core;
                std::copy(plane.begin(), plane.end(), destination);
            }
        }
        const size_t startOffset = planeSize * first;
        for (size_t index = 0; index < masks.size(); ++index)
            while (cursors[index] < masks[index].size() && masks[index][cursors[index]] < startOffset + bytes)
            {
                slab[masks[index][cursors[index]++] - startOffset] =
                    static_cast<unsigned char>(volume.defects[index].materialIndex);
            }
        if (rawPath.empty())
            std::copy_n(slab.begin(), bytes, volume.pixels.begin() + startOffset);
        else
        {
            file.write(reinterpret_cast<const char*>(slab.data()), static_cast<std::streamsize>(bytes));
            if (!file)
                throw rg::Exception(L"Cannot write complete generated RAW slab.");
        }
    }
    if (!rawPath.empty())
    {
        file.close();
        if (!file || rg::File::sizeOf(rawPath) != byteCount)
            throw rg::Exception(L"Generated RAW byte count does not match volume dimensions.");
    }
    return volume;
}
} // namespace xray::volume_generation
