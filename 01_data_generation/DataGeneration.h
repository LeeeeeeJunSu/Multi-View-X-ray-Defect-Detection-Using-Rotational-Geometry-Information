#pragma once
#include <array>
#include <vector>
#include <RigelSim/RigelSim.h>

namespace xray::generation
{
struct MaterialRange
{
    double minimum = 0;
    double maximumExclusive = 0;
    unsigned int materialIndex = 0;
};

struct Settings
{
    rg::String configPath;
    rg::String executionMode = L"generate";
    rg::String volumePath;
    rg::String outputRoot;
    std::array<unsigned int, 3> volumeSize{256, 256, 256};
    std::array<float, 3> voxelSpacingMm{0.25f, 0.25f, 0.25f};
    rg::String pixelType = L"uint8";
    rg::String voxelValues = L"material_index";
    std::vector<MaterialRange> materialRanges;
    // Each uint8 voxel indexes this ordered material table. These are not HU values.
    std::vector<rg::String> materials{L"Galactic", L"Al"};
    std::vector<size_t> photonCounts{1000000, 10000000};
    unsigned int viewCount = 36;
    float startAngleDeg = 0;
    float angleSpanDeg = 360;
    long baseSeed = 1729;
    std::array<unsigned int, 2> detectorSize{512, 512};
    std::array<float, 2> detectorPitchMm{0.4f, 0.4f};
    double sodMm = 500;
    double sddMm = 1000;
    double focalSpotMm = 0;
    // Empty = monochromatic beam. Otherwise load a Rigel XraySpectrum data file.
    rg::String spectrumPath;
    double monochromaticEnergyKeV = 80;
};

Settings loadSettings(const rg::String& configPath);
void validateSettings(const Settings& settings);
RgImage3bPtr loadMaterialVolume(const Settings& settings, const rg::String& path);
size_t acquisitionCount(const Settings& settings);
float viewAngle(const Settings& settings, unsigned int viewIndex);
long acquisitionSeed(const Settings& settings, size_t acquisitionIndex);
// Validation does not initialize RigelSim or produce files.
void validateInputs(const Settings& settings);
rg::String generateDataset(const Settings& settings, bool prepareOnly);
int runWorker(const Settings& settings, const rg::String& jobPath);
} // namespace xray::generation
