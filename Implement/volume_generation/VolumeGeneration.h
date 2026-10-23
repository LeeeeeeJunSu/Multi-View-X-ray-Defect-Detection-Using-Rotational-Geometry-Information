#pragma once
#include "Defect.h"
#include "ObjectGeometry.h"
#include <array>
#include <cstdint>
#include <vector>
#include <RigelCore/RigelCore.h>

namespace xray::volume_generation
{
struct Layer
{
    rg::String name;
    double thicknessMm = 0;
    unsigned int materialIndex = 0;
    // Original physical thickness before rounding to the voxel grid; zero means not yet resolved.
    double requestedThicknessMm = 0;
};

struct DefectRule
{
    rg::String type;
    std::array<unsigned int, 2> countRange{};
    std::array<double, 2> diameterMmRange{};
    std::array<double, 2> thicknessMmRange{};
    std::array<double, 2> lengthMmRange{};
    // Debonding: circumferential arc / axial length; Crack: second in-plane axis / length.
    double aspectRatio = 1;
    std::vector<rg::String> interfaces;
    unsigned int materialIndex = 0;
};

struct DefectPlacement
{
    bool enabled = false;
    bool requireAllViews = false;
    rg::String configPath;
    double sodMm = 1000;
    double sddMm = 1194.75;
    double detectorThicknessMm = 0.25;
    std::array<unsigned int, 2> detectorSize{512, 512};
    std::array<double, 2> detectorPitchMm{0.2f, 0.2f};
    unsigned int viewCount = 18;
    float startAngleDeg = 0;
    float angleSpanDeg = 360;
};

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
    // layered_cylinder uses radial shells, a finite axial bore, and typed defect rules.
    std::vector<Layer> layers;
    rg::String centralVoidShape = L"cylinder";
    double centralVoidDiameterMm = 0;
    double centralVoidLengthMm = 0;
    double centralVoidInnerDiameterMm = 0;
    unsigned int centralVoidPointCount = 6;
    double centralVoidRotationDeg = 0;
    double normalSampleRatio = 0;
    double minimumFeatureMm = 2;
    unsigned int slabDepth = 16;
    std::vector<double> materialDensitiesGcm3;
    std::vector<DefectRule> defectRules;
    // Optional, resolved acquisition snapshot for complete defect FOV containment in selected views.
    DefectPlacement defectPlacement;
};

struct GeneratedVolume
{
    // Headerless uint8 RAW: X varies fastest, followed by Y and Z.
    std::vector<unsigned char> pixels;
    std::array<unsigned int, 3> size{};
    std::array<double, 3> spacingMm{};
    std::array<double, 3> originMm{};
    std::vector<xray::Defect> defects;
    bool normalSample = false;
};

rg::String defaultConfigPath();
Settings loadSettings(const rg::String& configPath);
// Positive lengths round up to an integral number of spacings, with at least one voxel.
double ceilVoxelLength(double lengthMm, double spacingMm);
// Idempotent effective layer geometry; preserves requested thicknesses for metadata.
Settings voxelizedSettings(const Settings& requested);
void validateSettings(const Settings& settings);
GeneratedVolume generateVolume(const Settings& settings, unsigned int volumeIndex);
unsigned int normalSampleCount(const Settings& settings);
bool isNormalSample(const Settings& settings, unsigned int volumeIndex);
// With rawPath empty, creates a dense volume for callers; otherwise streams bounded slabs to RAW.
GeneratedVolume generateLayeredVolume(const Settings& settings, unsigned int volumeIndex,
                                      const rg::String& rawPath = L"");
unsigned char layeredMaterialAt(const Settings& settings, const std::array<double, 3>& point);
bool centralVoidContainsPoint(const Settings& settings, const std::array<double, 3>& point);
// Conservative transverse enclosing disk against the actual finite core shape.
bool centralVoidIntersectsDefect(const Settings& settings, const xray::Defect& defect);
// Returns the new run directory; latest.json is updated only after every volume succeeds.
rg::String generateDataset(const Settings& settings);
} // namespace xray::volume_generation
