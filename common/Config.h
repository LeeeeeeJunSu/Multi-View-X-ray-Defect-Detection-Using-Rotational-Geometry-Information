#pragma once
#include <array>
#include <vector>
#include <RigelCore/RigelCore.h>

namespace xray
{
enum class Method
{
    Anomaly,
    Segmentation
};

inline const wchar_t* projectName(Method method)
{
    return method == Method::Anomaly ? L"02_method_1" : L"03_method_2";
}

struct View
{
    rg::String imagePath;
    std::array<float, 3> gantryAngleDeg{};
    std::array<float, 2> detectorOffsetMm{};
    std::array<float, 2> sourceOffsetMm{};
};

struct Config
{
    rg::String executionMode = L"infer";
    rg::String modelPath;
    rg::String outputDirectory;
    int neuroDevice = 0;
    int rigelDevice = 0;
    bool rigelGpu = true;
    unsigned int width = 0;
    unsigned int height = 0;
    std::array<float, 2> pixelPitchMm{};
    std::array<unsigned int, 3> volumeSize{};
    std::array<float, 3> voxelSpacingMm{};
    std::array<float, 3> volumeCenterMm{};
    float sodMm = 0;
    float sddMm = 0;
    float inputMin = 0;
    float inputMax = 65535;
    int inputChannels = 3;
    float volumeThreshold = 0.6f;
    float anomalyScoreMax = 100;
    bool weightCamByScore = true;
    std::vector<int> defectClasses;
    std::vector<View> views;
};

Config loadConfig(const rg::String& path, Method method, bool checkFiles = true);
void validateConfig(const Config& config, Method method, bool checkFiles = true);
rg::String resolvePath(const rg::String& parent, const rg::String& path);
rg::String defaultConfigPath(Method method);
} // namespace xray
