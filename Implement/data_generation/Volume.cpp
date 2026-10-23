#include "DataGeneration.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelRad/RigelRad.h>
#include <RigelRad/RgRadUtil.h>
#include <RigelRad/RgXraySpectrum.h>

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
    input->load(L"%ls", path.c_str());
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
    if (!settings.volumes.empty())
    {
        size_t total = 0;
        for (size_t index = 0; index < settings.volumes.size(); ++index)
        {
            const auto count = acquisitionCount(selectVolume(settings, index));
            require(total <= static_cast<size_t>(std::numeric_limits<int>::max()) - count,
                    L"Total acquisitions must fit the JSON array index range.");
            total += count;
        }
        return total;
    }
    size_t count = 1;
    for (size_t factor : {settings.photonCounts.size(), static_cast<size_t>(projectionViewCount(settings))})
    {
        require(factor > 0 && count <= static_cast<size_t>(std::numeric_limits<int>::max()) / factor,
                L"Acquisition count must fit the JSON array index range.");
        count *= factor;
    }
    return count;
}

size_t volumeCount(const Settings& settings)
{
    return settings.volumes.empty() ? 1 : settings.volumes.size();
}

Settings selectVolume(const Settings& settings, size_t volumeIndex)
{
    require(volumeIndex < volumeCount(settings), L"Invalid volume index.");
    auto selected = settings;
    if (!settings.volumes.empty())
    {
        static_cast<VolumeInput&>(selected) = settings.volumes[volumeIndex];
        if (selected.viewCountOverride)
            selected.viewCount = selected.viewCountOverride;
    }
    selected.volumes.clear();
    return selected;
}

void validateSettings(const Settings& settings)
{
    if (!settings.volumes.empty())
    {
        std::set<rg::String> ids;
        for (size_t index = 0; index < settings.volumes.size(); ++index)
        {
            require(ids.insert(settings.volumes[index].id).second, L"Volume IDs must be unique.");
            validateSettings(selectVolume(settings, index));
        }
        require(settings.baseSeed > 0 && acquisitionCount(settings) - 1 <=
                                             static_cast<size_t>(std::numeric_limits<long>::max() - settings.baseSeed),
                L"All volume acquisition seeds must fit the SDK long seed range.");
        return;
    }
    require(settings.executionMode == L"generate" || settings.executionMode == L"prepare" ||
                settings.executionMode == L"validate",
            L"execution_mode must be generate, prepare, or validate.");
    require(!settings.volumePath.empty() && rg::FilePath::isAbsolute(settings.volumePath),
            L"Volume path must resolve to an absolute RAW file path.");
    require(!settings.outputRoot.empty(), L"Output directory is missing.");
    require(!settings.id.empty(), L"Volume ID must not be empty.");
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
    require(settings.viewCount >= 1 && settings.viewCount <= 100000 && std::isfinite(settings.startAngleDeg) &&
                std::isfinite(settings.angleSpanDeg) && settings.angleSpanDeg > 0 && settings.angleSpanDeg <= 360,
            L"Require at least one view and 0 < angle span <= 360 degrees.");
    require(settings.baseSeed > 0 && acquisitionCount(settings) - 1 <=
                                         static_cast<size_t>(std::numeric_limits<long>::max() - settings.baseSeed),
            L"Nonzero deterministic seeds must fit the SDK long seed range.");
    require(std::isfinite(settings.sodMm) && std::isfinite(settings.sddMm) && settings.sodMm > 0 &&
                settings.sddMm > settings.sodMm,
            L"Require 0 < SOD < SDD (mm).");
    require(settings.rotationAxis == L"z",
            L"Bundled GGEMS requires acquisition.rotation_axis = z. Align the cylinder axis with z.");
    const size_t transverseAxis = 0;
    const double halfTransverse =
        settings.volumeSize[transverseAxis] * static_cast<double>(settings.voxelSpacingMm[transverseAxis]) / 2;
    const double halfY = settings.volumeSize[1] * static_cast<double>(settings.voxelSpacingMm[1]) / 2;
    require(std::hypot(halfTransverse, halfY) < std::min(settings.sodMm, settings.sddMm - settings.sodMm),
            L"The rotating volume must stay between the source and detector.");
    for (int axis = 0; axis < 2; ++axis)
        require(settings.detectorSize[axis] > 0 && settings.detectorSize[axis] <= 65536 &&
                    std::isfinite(settings.detectorPitchMm[axis]) && settings.detectorPitchMm[axis] > 0,
                L"Invalid detector size or pixel pitch (mm).");
    require(std::isfinite(settings.focalSpotMm) && settings.focalSpotMm >= 0,
            L"Focal spot size must be nonnegative and finite (mm).");
    require(std::isfinite(settings.monochromaticEnergyKeV) && settings.monochromaticEnergyKeV > 0,
            L"Monochromatic energy must be positive and finite (keV).");
    if (settings.hasFocalSpotUv)
        for (auto size : settings.focalSpotUvMm)
            require(std::isfinite(size) && size >= 0, L"Focal spot U/V dimensions must be nonnegative and finite.");
    require(!settings.detectorMaterial.empty() && std::isfinite(settings.detectorThicknessMm) &&
                settings.detectorThicknessMm > 0,
            L"Detector material and positive finite thickness are required.");
    require(settings.sddMm - settings.sodMm - settings.detectorThicknessMm / 2 > std::hypot(halfTransverse, halfY),
            L"The rotating volume must stay in front of the detector entrance surface.");
    require(settings.backgroundMaterialIndex < settings.materials.size(), L"Invalid background material index.");
    scanZPositions(settings);
    require(settings.detectorBlurModel == L"none" || settings.detectorBlurModel == L"gaussian" ||
                settings.detectorBlurModel == L"mtf_curve",
            L"Detector blur model must be none, gaussian, or mtf_curve.");
    if (settings.detectorBlurModel != L"none")
        require(settings.detectorMaterial == L"Galactic", L"Detector blur requires Galactic ideal scoring material.");
    require(std::isfinite(settings.detectorGaussianSigmaMm) && settings.detectorGaussianSigmaMm >= 0 &&
                std::isfinite(settings.detectorMtfMeasurementPitchMm) && settings.detectorMtfMeasurementPitchMm >= 0,
            L"Detector blur dimensions must be nonnegative and finite.");
    if (settings.detectorBlurModel == L"mtf_curve")
    {
        require(settings.detectorMtfValues.size() >= 2 &&
                    settings.detectorMtfValues.size() == settings.detectorMtfFrequencyLpMm.size(),
                L"MTF frequency and value arrays must have matching lengths of at least two.");
        for (size_t index = 0; index < settings.detectorMtfValues.size(); ++index)
            require(std::isfinite(settings.detectorMtfFrequencyLpMm[index]) &&
                        settings.detectorMtfFrequencyLpMm[index] >= 0 &&
                        (!index ||
                         settings.detectorMtfFrequencyLpMm[index] > settings.detectorMtfFrequencyLpMm[index - 1]) &&
                        std::isfinite(settings.detectorMtfValues[index]) && settings.detectorMtfValues[index] >= 0 &&
                        settings.detectorMtfValues[index] <= 1,
                    L"MTF frequencies must increase and MTF values must be finite in [0,1].");
        require(settings.detectorMtfFrequencyLpMm.front() == 0 && settings.detectorMtfValues.front() > 0,
                L"MTF curve must start at zero frequency with a positive value.");
    }
    std::set<rg::String> defectIds;
    for (const auto& defect : settings.defects)
    {
        require(!defect.id.empty() && defectIds.insert(defect.id).second,
                L"Defect IDs must be nonempty and unique within each volume.");
        xray::validateDefectGeometry(defect);
        const auto halfExtents = xray::defectHalfExtents(defect);
        for (int axis = 0; axis < 3; ++axis)
        {
            const double halfPhysical =
                settings.volumeSize[axis] * static_cast<double>(settings.voxelSpacingMm[axis]) / 2;
            // Rigel stores spacing in float, while generated annotations retain double precision.
            const double tolerance = std::max(1e-6, std::numeric_limits<float>::epsilon() * halfPhysical);
            require(std::isfinite(defect.centerMm[axis]) &&
                        std::abs(defect.centerMm[axis]) + halfExtents[axis] <= halfPhysical + tolerance,
                    L"The rotated defect must lie inside the physical volume extent.");
        }
    }
}

RgImage3bPtr loadMaterialVolume(const Settings& settings, const rg::String& path)
{
    require(rg::File::exists(path), L"RAW volume is missing. Check its volume_path in config.json.");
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
    require(viewIndex < projectionViewCount(settings), L"Invalid view index.");
    // Half-open interval avoids duplicating the 0/360-degree view.
    return settings.startAngleDeg +
           settings.angleSpanDeg * static_cast<float>(viewIndex % settings.viewCount) / settings.viewCount;
}

std::vector<double> scanZPositions(const Settings& settings)
{
    require(settings.viewCount > 0, L"Angles per Z position must be positive.");
    require(std::isfinite(settings.airMarginMm) && settings.airMarginMm >= 0,
            L"Air margin must be finite and nonnegative.");
    const double spacing = settings.voxelSpacingMm[2];
    require(std::isfinite(spacing) && spacing > 0, L"Z voxel spacing must be positive.");
    const double entranceSdd = settings.sddMm - settings.detectorThicknessMm / 2;
    double limit = 0;
    if (settings.avoidBackgroundAir || settings.automaticZPositionCount)
    {
        require(settings.rotationAxis == L"z" && std::isfinite(settings.objectRadiusMm) &&
                    settings.objectRadiusMm > 0 && std::isfinite(settings.objectHalfLengthMm) &&
                    settings.objectHalfLengthMm > 0 && settings.sodMm > settings.objectRadiusMm &&
                    entranceSdd > settings.sodMm,
                L"Air-free Z scans require centered Z-cylinder metadata and valid geometry.");
        const double halfWidth = settings.detectorSize[0] * static_cast<double>(settings.detectorPitchMm[0]) / 2;
        const double halfHeight = settings.detectorSize[1] * static_cast<double>(settings.detectorPitchMm[1]) / 2;
        // Conservative complete cone footprint over the object's full +/- radius depth.
        require(halfWidth * (settings.sodMm + settings.objectRadiusMm) / entranceSdd + settings.airMarginMm <
                    settings.objectRadiusMm,
                L"Detector cone is too wide to exclude object-exterior background Air.");
        limit = settings.objectHalfLengthMm - settings.airMarginMm -
                halfHeight * (settings.sodMm + settings.objectRadiusMm) / entranceSdd;
        require(limit >= 0, L"Detector cone is too tall to exclude the cylinder end background Air.");
        limit = std::floor(limit / spacing) * spacing;
    }
    auto positions = settings.zPositionsMm;
    if (settings.automaticZPositionCount)
    {
        positions.clear();
        for (unsigned int index = 0; index < settings.automaticZPositionCount; ++index)
        {
            const double z = settings.automaticZPositionCount == 1
                                 ? 0
                                 : -limit + 2 * limit * index / (settings.automaticZPositionCount - 1);
            positions.push_back(std::round(z / spacing) * spacing);
        }
    }
    require(!positions.empty() && positions.size() <= 10000, L"Z scan requires 1..10000 positions.");
    std::set<double> unique;
    for (double z : positions)
    {
        require(std::isfinite(z) && unique.insert(z).second, L"Z positions must be finite and distinct.");
        require(std::abs(z / spacing - std::round(z / spacing)) <= 1e-6,
                L"Z positions must align with the input voxel spacing (translation without resampling).");
        require(std::abs(z / spacing) < std::numeric_limits<int>::max() / 2,
                L"Z position exceeds the supported voxel offset range.");
        if (settings.avoidBackgroundAir || settings.automaticZPositionCount)
            require(std::abs(z) <= limit, L"Z position would expose object-exterior background Air; move it inward.");
    }
    return positions;
}

unsigned int projectionViewCount(const Settings& settings)
{
    const size_t count = scanZPositions(settings).size() * static_cast<size_t>(settings.viewCount);
    require(count <= static_cast<size_t>(std::numeric_limits<int>::max()), L"Too many Z/angle combinations.");
    return static_cast<unsigned int>(count);
}

double viewZPosition(const Settings& settings, unsigned int viewIndex)
{
    const auto positions = scanZPositions(settings);
    require(viewIndex < positions.size() * static_cast<size_t>(settings.viewCount), L"Invalid Z/angle index.");
    return positions[viewIndex / settings.viewCount];
}

RgImage3bPtr positionMaterialVolume(const Settings& settings, RgImage3bPtr volume, double zMm)
{
    const auto shift = static_cast<int>(std::llround(zMm / settings.voxelSpacingMm[2]));
    require(std::abs(zMm - shift * static_cast<double>(settings.voxelSpacingMm[2])) < 1e-6,
            L"Z translation must align with the voxel grid.");
    auto size = settings.volumeSize;
    require(std::isfinite(settings.axialContextMarginMm) && settings.axialContextMarginMm >= 0,
            L"Axial context margin must be finite and nonnegative.");
    const double radius =
        std::hypot(size[0] * settings.voxelSpacingMm[0] / 2.0, size[1] * settings.voxelSpacingMm[1] / 2.0);
    const double entranceSdd = settings.sddMm - settings.detectorThicknessMm / 2;
    require(entranceSdd > 0 && settings.sodMm > radius, L"Invalid axial window geometry.");
    const double focalV =
        settings.pencilBeam ? 0 : (settings.hasFocalSpotUv ? settings.focalSpotUvMm[1] : settings.focalSpotMm);
    const double coneHalfHeight =
        settings.detectorSize[1] * settings.detectorPitchMm[1] / 2.0 * (settings.sodMm + radius) / entranceSdd + focalV;
    const double halfPlanes = std::ceil((coneHalfHeight + settings.axialContextMarginMm) / settings.voxelSpacingMm[2]);
    require(halfPlanes >= 1 && halfPlanes < 32768, L"Axial simulation window is too large.");
    size[2] = static_cast<unsigned int>(2 * halfPlanes) + settings.volumeSize[2] % 2;
    const size_t plane = static_cast<size_t>(size[0]) * size[1];
    require(plane * size[2] <= static_cast<size_t>(std::numeric_limits<int>::max()),
            L"Axial window exceeds the conservative GGEMS voxel limit; reduce axial_context_margin_mm or voxel "
            L"resolution.");
    const auto info = rg::rad::createVolumeInfo(
        rgSize3u(size[0], size[1], size[2]),
        rgVec3f(settings.voxelSpacingMm[0], settings.voxelSpacingMm[1], settings.voxelSpacingMm[2]), rgVec3f(0, 0, 0));
    auto translated = RgImage3b::New(RgMemHost, info);
    for (int axis = 0; axis < 3; ++axis)
        translated->setDirectionVector(
            axis, rgVec3f(axis == 0 ? 1.0f : 0.0f, axis == 1 ? 1.0f : 0.0f, axis == 2 ? 1.0f : 0.0f));
    translated->setOrigin(rgPoint3f(-(size[0] - 1.0f) * settings.voxelSpacingMm[0] / 2,
                                    -(size[1] - 1.0f) * settings.voxelSpacingMm[1] / 2,
                                    -(size[2] - 1.0f) * settings.voxelSpacingMm[2] / 2));
    std::vector<unsigned char> pixels(plane * size[2], static_cast<unsigned char>(settings.backgroundMaterialIndex));
    const auto original = volume->download();
    // Preserve grid phase and all direct-ray paths, retaining finite axial scatter
    // context. Size is independent of scan Z. Distant scattered paths are omitted.
    const long long firstPlane = (static_cast<long long>(settings.volumeSize[2]) - size[2]) / 2 + shift;
    for (unsigned int targetZ = 0; targetZ < size[2]; ++targetZ)
    {
        const long long sourceZ = firstPlane + targetZ;
        if (sourceZ >= 0 && sourceZ < settings.volumeSize[2])
            std::copy_n(original.begin() + static_cast<size_t>(sourceZ) * plane, plane,
                        pixels.begin() + static_cast<size_t>(targetZ) * plane);
    }
    translated->upload(pixels.data());
    return translated;
}

RgImage3bPtr rotateMaterialVolume(const Settings& settings, RgImage3bPtr volume, double viewAngleDeg)
{
    require(volume && settings.rotationAxis == L"z" && std::isfinite(viewAngleDeg),
            L"Material volume rotation requires a finite Z acquisition angle.");
    const double radians = std::remainder(viewAngleDeg, 360.0) * std::acos(-1.0) / 180.0;
    // Snap cardinal angles to avoid roundoff in inverse sampling.
    const auto snap = [](double value) {
        return std::abs(value) < 1e-12 ? 0.0 : (std::abs(std::abs(value) - 1) < 1e-12 ? std::copysign(1.0, value) : value);
    };
    const double c = snap(std::cos(radians)), s = snap(std::sin(radians));
    if (c == 1 && s == 0)
        return volume;
    const auto inputSize = volume->Size;
    const double dx = volume->Spacing[0], dy = volume->Spacing[1];
    const auto size = inputSize;
    const size_t plane = static_cast<size_t>(size[0]) * size[1];
    require(plane <= static_cast<size_t>(std::numeric_limits<int>::max()) / size[2],
            L"Rotated material volume exceeds the conservative GGEMS voxel limit.");
    // The cylindrical object rotates inside the existing grid. Preserve size,
    // spacing, origin and directions rather than expanding the rectangular bounds.
    auto rotated = volume->copy(RgCopyNoPixels);
    const auto original = volume->download();
    const size_t inputPlane = static_cast<size_t>(inputSize[0]) * inputSize[1];
    std::vector<size_t> sourceIndices(plane, inputPlane);
    // Pull output centers through Rz(+angle), the inverse of the requested object
    // rotation. Work in mm so anisotropic voxels rotate without distortion.
    for (unsigned int y = 0; y < size[1]; ++y)
        for (unsigned int x = 0; x < size[0]; ++x)
        {
            const double px = volume->Origin[0] + x * dx;
            const double py = volume->Origin[1] + y * dy;
            const auto ix = static_cast<long long>(std::floor((c * px - s * py - volume->Origin[0]) / dx + 0.5));
            const auto iy = static_cast<long long>(std::floor((s * px + c * py - volume->Origin[1]) / dy + 0.5));
            if (ix >= 0 && iy >= 0 && ix < inputSize[0] && iy < inputSize[1])
                sourceIndices[static_cast<size_t>(y) * size[0] + x] = static_cast<size_t>(iy) * inputSize[0] + ix;
        }
    std::vector<unsigned char> pixels(plane * size[2], static_cast<unsigned char>(settings.backgroundMaterialIndex));
    // Nearest-neighbor sampling preserves discrete material IDs, including air.
    for (unsigned int z = 0; z < size[2]; ++z)
        for (size_t index = 0; index < plane; ++index)
            if (sourceIndices[index] != inputPlane)
                pixels[static_cast<size_t>(z) * plane + index] = original[static_cast<size_t>(z) * inputPlane + sourceIndices[index]];
    rotated->upload(pixels.data());
    return rotated;
}

long acquisitionSeed(const Settings& settings, size_t acquisitionIndex)
{
    require(acquisitionIndex < acquisitionCount(settings), L"Invalid acquisition index.");
    return settings.baseSeed + static_cast<long>(acquisitionIndex);
}

void validateInputs(const Settings& settings)
{
    validateSettings(settings);
    for (size_t index = 0; index < volumeCount(settings); ++index)
    {
        const auto selected = selectVolume(settings, index);
        loadMaterialVolume(selected, selected.volumePath);
    }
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
