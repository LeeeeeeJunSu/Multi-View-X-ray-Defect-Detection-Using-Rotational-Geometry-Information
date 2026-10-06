#pragma once
#include "Defect.h"
#include "ObjectGeometry.h"
#include <array>
#include <cstdint>
#include <vector>
#include <RigelCore/RigelCore.h>

namespace xray::volume_generation
{
struct Settings
{
    rg::String executionMode = L"generate";
    rg::String outputRoot;
    unsigned int volumeCount = 1;
    std::array<unsigned int, 2> defectCountRange{1, 5};
    // Physical defect size is the longest principal-axis diameter, in millimetres.
    std::array<double, 2> defectDiameterMmRange{1, 3};
    rg::String defectShape = L"ellipsoid";
    double defectMinAxisRatio = 0.5;
    std::array<std::array<double, 2>, 3> defectRotationDegRanges{{{0, 360}, {0, 360}, {0, 360}}};
    std::array<double, 3> physicalSizeMm{64, 64, 64};
    std::array<unsigned int, 3> volumeSize{256, 256, 256};
    rg::String objectShape = L"cylinder";
    rg::String objectAxis = L"x";
    double objectLengthMm = 56;
    double objectDiameterMm = 40;
    std::vector<rg::String> materials{L"Galactic", L"Al"};
    unsigned int hostMaterialIndex = 1;
    unsigned int defectMaterialIndex = 0;
    unsigned int backgroundMaterialIndex = 0;
    std::uint64_t randomSeed = 1729;
};

struct GeneratedVolume
{
    // Headerless uint8 RAW: X varies fastest, followed by Y and Z.
    std::vector<unsigned char> pixels;
    std::array<unsigned int, 3> size{};
    std::array<double, 3> spacingMm{};
    std::array<double, 3> originMm{};
    std::vector<xray::Defect> defects;
};

rg::String defaultConfigPath();
Settings loadSettings(const rg::String& configPath);
void validateSettings(const Settings& settings);
GeneratedVolume generateVolume(const Settings& settings, unsigned int volumeIndex);
// Returns the new run directory; latest.json is updated only after every volume succeeds.
rg::String generateDataset(const Settings& settings);
} // namespace xray::volume_generation
