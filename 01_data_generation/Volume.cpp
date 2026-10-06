#include "DataGeneration.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelRad/RgRadUtil.h>

namespace xray::generation
{
namespace
{
void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

size_t voxelCount(const Settings& settings)
{
    size_t count = 1;
    for (auto size : settings.volumeSize)
    {
        require(size > 0 && count <= std::numeric_limits<size_t>::max() / size, L"Invalid RAW volume size.");
        count *= size;
    }
    return count;
}

template <typename T> RgImage3bPtr loadTypedVolume(const Settings& settings, const rg::String& path)
{
    const auto count = voxelCount(settings);
    require(
        count <= std::numeric_limits<size_t>::max() / sizeof(T) && rg::File::sizeOf(path) == count * sizeof(T),
        L"RAW byte count does not match configured size and pixel_type. Headerless little-endian data is required.");
    // The SDK's rgLoadRawImageT helper calls a removed New overload; use the public Image API directly.
    const auto input = rg::Image<T, 3>::New(
        RgMemHost, rgSize3u(settings.volumeSize[0], settings.volumeSize[1], settings.volumeSize[2]));
    input->load(path);
    const auto values = input->download();
    std::vector<unsigned char> labels(values.size());
    for (size_t index = 0; index < values.size(); ++index)
    {
        const double value = static_cast<double>(values[index]);
        require(std::isfinite(value), L"RAW contains a non-finite voxel value.");
        if (settings.voxelValues == L"material_index")
        {
            require(value >= 0 && value < settings.materials.size() && value == std::floor(value),
                    L"RAW contains an unmapped material index. Configure intensity ranges for CT/HU/intensity data.");
            labels[index] = static_cast<unsigned char>(value);
        }
        else
        {
            const auto match = std::find_if(settings.materialRanges.begin(), settings.materialRanges.end(),
                                            [value](const MaterialRange& range) {
                                                return value >= range.minimum && value < range.maximumExclusive;
                                            });
            require(match != settings.materialRanges.end(), L"RAW contains a value outside all material_ranges.");
            labels[index] = static_cast<unsigned char>(match->materialIndex);
        }
    }
    const auto info = rg::rad::createVolumeInfo(
        rgSize3u(settings.volumeSize[0], settings.volumeSize[1], settings.volumeSize[2]),
        rgVec3f(settings.voxelSpacingMm[0], settings.voxelSpacingMm[1], settings.voxelSpacingMm[2]), rgVec3f(0, 0, 0));
    auto volume = RgImage3b::New(RgMemHost, info);
    // Headerless RAW uses +X/+Y/+Z axes; createVolumeInfo's legacy default flips Y/Z.
    volume->setDirectionVector(0, rgVec3f(1, 0, 0));
    volume->setDirectionVector(1, rgVec3f(0, 1, 0));
    volume->setDirectionVector(2, rgVec3f(0, 0, 1));
    volume->setOrigin(rgPoint3f(-static_cast<float>(settings.volumeSize[0] - 1) * settings.voxelSpacingMm[0] / 2.0f,
                                -static_cast<float>(settings.volumeSize[1] - 1) * settings.voxelSpacingMm[1] / 2.0f,
                                -static_cast<float>(settings.volumeSize[2] - 1) * settings.voxelSpacingMm[2] / 2.0f));
    volume->upload(labels.data());
    return volume;
}
} // namespace

size_t acquisitionCount(const Settings& settings)
{
    size_t count = 1;
    for (size_t factor : {settings.photonCounts.size(), static_cast<size_t>(settings.viewCount)})
    {
        require(factor > 0 && count <= static_cast<size_t>(std::numeric_limits<int>::max()) / factor,
                L"Acquisition count must fit the JSON array index range.");
        count *= factor;
    }
    return count;
}

void validateSettings(const Settings& settings)
{
    require(settings.executionMode == L"generate" || settings.executionMode == L"prepare" ||
                settings.executionMode == L"validate",
            L"execution_mode must be generate, prepare, or validate.");
    require(!settings.volumePath.empty() && rg::FilePath::isAbsolute(settings.volumePath),
            L"input_volume_path must resolve to an absolute RAW file path.");
    require(!settings.outputRoot.empty(), L"Output directory is missing.");
    voxelCount(settings);
    for (auto spacing : settings.voxelSpacingMm)
        require(std::isfinite(spacing) && spacing > 0, L"Voxel spacing must be positive and finite (mm).");
    require(settings.pixelType == L"uint8" || settings.pixelType == L"uint16" || settings.pixelType == L"int16" ||
                settings.pixelType == L"float32",
            L"Supported RAW pixel_type values: uint8, uint16, int16, float32.");
    require(settings.voxelValues == L"material_index" || settings.voxelValues == L"intensity",
            L"voxel_values must be material_index or intensity.");
    require(!settings.materials.empty() && settings.materials.size() <= 256, L"Require 1..256 material names.");
    for (const auto& material : settings.materials)
        require(!material.empty(), L"Material names must not be empty.");
    if (settings.voxelValues == L"intensity")
    {
        require(!settings.materialRanges.empty(), L"Intensity RAW requires explicit material_ranges.");
        for (size_t index = 0; index < settings.materialRanges.size(); ++index)
        {
            const auto& range = settings.materialRanges[index];
            require(std::isfinite(range.minimum) && std::isfinite(range.maximumExclusive) &&
                        range.minimum < range.maximumExclusive && range.materialIndex < settings.materials.size(),
                    L"Invalid material range bounds or material index.");
            for (size_t previous = 0; previous < index; ++previous)
                require(range.maximumExclusive <= settings.materialRanges[previous].minimum ||
                            range.minimum >= settings.materialRanges[previous].maximumExclusive,
                        L"material_ranges must not overlap.");
        }
    }
    std::set<size_t> counts;
    for (auto count : settings.photonCounts)
        require(count > 0 && count <= static_cast<size_t>(std::numeric_limits<INT64>::max()) &&
                    counts.insert(count).second,
                L"Photon counts must be positive, distinct, and fit INT64.");
    require(settings.viewCount >= 2 && settings.viewCount <= 100000 && std::isfinite(settings.startAngleDeg) &&
                std::isfinite(settings.angleSpanDeg) && settings.angleSpanDeg > 0 && settings.angleSpanDeg <= 360,
            L"Require at least two views and 0 < angle span <= 360 degrees.");
    require(settings.baseSeed > 0 && acquisitionCount(settings) - 1 <=
                                         static_cast<size_t>(std::numeric_limits<long>::max() - settings.baseSeed),
            L"Nonzero deterministic seeds must fit the SDK long seed range.");
    require(std::isfinite(settings.sodMm) && std::isfinite(settings.sddMm) && settings.sodMm > 0 &&
                settings.sddMm > settings.sodMm,
            L"Require 0 < SOD < SDD (mm).");
    const double halfX = settings.volumeSize[0] * static_cast<double>(settings.voxelSpacingMm[0]) / 2;
    const double halfY = settings.volumeSize[1] * static_cast<double>(settings.voxelSpacingMm[1]) / 2;
    require(std::hypot(halfX, halfY) < std::min(settings.sodMm, settings.sddMm - settings.sodMm),
            L"The rotating volume must stay between the source and detector.");
    for (int axis = 0; axis < 2; ++axis)
        require(settings.detectorSize[axis] > 0 && settings.detectorSize[axis] <= 65536 &&
                    std::isfinite(settings.detectorPitchMm[axis]) && settings.detectorPitchMm[axis] > 0,
                L"Invalid detector size or pixel pitch (mm).");
    require(std::isfinite(settings.focalSpotMm) && settings.focalSpotMm >= 0,
            L"Focal spot size must be nonnegative and finite (mm).");
    require(std::isfinite(settings.monochromaticEnergyKeV) && settings.monochromaticEnergyKeV > 0,
            L"Monochromatic energy must be positive and finite (keV).");
}

RgImage3bPtr loadMaterialVolume(const Settings& settings, const rg::String& path)
{
    require(rg::File::exists(path), L"RAW volume is missing. Check input_volume_path in config.json.");
    if (settings.pixelType == L"uint8")
        return loadTypedVolume<unsigned char>(settings, path);
    if (settings.pixelType == L"uint16")
        return loadTypedVolume<unsigned short>(settings, path);
    if (settings.pixelType == L"int16")
        return loadTypedVolume<short>(settings, path);
    if (settings.pixelType == L"float32")
        return loadTypedVolume<float>(settings, path);
    throw rg::Exception(L"Unsupported RAW pixel_type.");
}

float viewAngle(const Settings& settings, unsigned int viewIndex)
{
    require(viewIndex < settings.viewCount, L"Invalid view index.");
    // Half-open interval avoids duplicating the 0/360-degree view.
    return settings.startAngleDeg + settings.angleSpanDeg * static_cast<float>(viewIndex) / settings.viewCount;
}

long acquisitionSeed(const Settings& settings, size_t acquisitionIndex)
{
    require(acquisitionIndex < acquisitionCount(settings), L"Invalid acquisition index.");
    return settings.baseSeed + static_cast<long>(acquisitionIndex);
}

void validateInputs(const Settings& settings)
{
    validateSettings(settings);
    loadMaterialVolume(settings, settings.volumePath);
    if (!settings.spectrumPath.empty())
    {
        require(rg::File::exists(settings.spectrumPath), L"Spectrum data file is missing.");
        const auto spectrum = rg::rad::loadSpectrumData(settings.spectrumPath);
        require(spectrum && !spectrum->getSpectrum().empty(), L"Spectrum data is empty.");
        require(std::isfinite(spectrum->minEnergyKeV()) && spectrum->minEnergyKeV() > 0 &&
                    std::isfinite(spectrum->energyBinKeV()) && spectrum->energyBinKeV() > 0 &&
                    std::isfinite(spectrum->maxEnergyKeV()),
                L"Spectrum energies must be positive and finite.");
        bool positiveWeight = false;
        for (auto weight : spectrum->getSpectrum())
        {
            require(std::isfinite(weight) && weight >= 0, L"Spectrum weights must be nonnegative and finite.");
            positiveWeight = positiveWeight || weight > 0;
        }
        require(positiveWeight, L"Spectrum must contain a positive photon weight.");
    }
}
} // namespace xray::generation
