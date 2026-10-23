#pragma once
#include <array>
#include <vector>
#include "Defect.h"
#include <RigelCore/RgJson.h>

namespace xray::generation
{
struct MaterialRange
{
    double minimum = 0;
    double maximumExclusive = 0;
    unsigned int materialIndex = 0;
};

struct VolumeInput
{
    rg::String id = L"input_volume";
    rg::String volumePath;
    rg::String metadataPath;
    rg::String defectsPath;
    std::array<unsigned int, 3> volumeSize{256, 256, 256};
    std::array<float, 3> voxelSpacingMm{0.25f, 0.25f, 0.25f};
    rg::String pixelType = L"uint8";
    rg::String voxelValues = L"material_index";
    std::vector<MaterialRange> materialRanges;
    // Each uint8 voxel indexes this ordered material table. These are not HU values.
    std::vector<rg::String> materials{L"Galactic", L"Al"};
    std::vector<xray::Defect> defects;
    bool hasDefectAnnotations = false;
    // Zero uses acquisition.view_count; nonzero overrides it for this volume.
    unsigned int viewCountOverride = 0;
    double objectRadiusMm = 0;
    double objectHalfLengthMm = 0;
    unsigned int backgroundMaterialIndex = 0;
};

struct Settings : VolumeInput
{
    rg::String configPath;
    rg::String executionMode = L"generate";
    rg::String outputRoot;
    std::vector<VolumeInput> volumes;
    // Keep extension fields in archived configurations when the adapter evolves.
    rg::JsonDocument configuration;
    std::vector<size_t> photonCounts{1000000, 10000000};
    unsigned int viewCount = 36;
    float startAngleDeg = 0;
    float angleSpanDeg = 360;
    // viewCount is angles per Z position; view_index flattens Z then angle.
    std::vector<double> zPositionsMm{0};
    unsigned int automaticZPositionCount = 0;
    bool avoidBackgroundAir = false;
    double airMarginMm = 5;
    double axialContextMarginMm = 100;
    rg::String rotationAxis = L"z";
    long baseSeed = 1729;
    std::array<unsigned int, 2> detectorSize{512, 512};
    std::array<float, 2> detectorPitchMm{0.4f, 0.4f};
    double sodMm = 500;
    double sddMm = 1000;
    double focalSpotMm = 0;
    bool hasFocalSpotUv = false;
    std::array<double, 2> focalSpotUvMm{};
    bool pencilBeam = false;
    // Empty = monochromatic beam. Otherwise load a Rigel XraySpectrum data file.
    rg::String spectrumPath;
    double monochromaticEnergyKeV = 80;
    rg::String detectorMaterial = L"Galactic";
    double detectorThicknessMm = 1;
    rg::String detectorBlurModel = L"none";
    double detectorGaussianSigmaMm = 0;
    std::vector<double> detectorMtfFrequencyLpMm;
    std::vector<double> detectorMtfValues;
    bool detectorMtfIncludesPixelAperture = false;
    double detectorMtfMeasurementPitchMm = 0;
};

rg::String defaultConfigPath();
Settings loadSettings(const rg::String& configPath);
void validateSettings(const Settings& settings);
RgImage3bPtr loadMaterialVolume(const Settings& settings, const rg::String& path);
size_t acquisitionCount(const Settings& settings);
size_t volumeCount(const Settings& settings);
Settings selectVolume(const Settings& settings, size_t volumeIndex);
float viewAngle(const Settings& settings, unsigned int viewIndex);
std::vector<double> scanZPositions(const Settings& settings);
unsigned int projectionViewCount(const Settings& settings);
double viewZPosition(const Settings& settings, unsigned int viewIndex);
RgImage3bPtr positionMaterialVolume(const Settings& settings, RgImage3bPtr volume, double zMm);
// Resample material labels by Rz(-viewAngleDeg) about the world origin on the unchanged input grid.
RgImage3bPtr rotateMaterialVolume(const Settings& settings, RgImage3bPtr volume, double viewAngleDeg);
RgImage2fPtr applyDetectorBlur(RgImage2fPtr image, const Settings& settings);
long acquisitionSeed(const Settings& settings, size_t acquisitionIndex);
// Validation does not initialize RigelSim or produce files.
void validateInputs(const Settings& settings);
void validateSimulationMaterials(const Settings& settings);
rg::String generateDataset(const Settings& settings, bool prepareOnly);
int runWorker(const Settings& settings, const rg::String& jobPath);
} // namespace xray::generation
