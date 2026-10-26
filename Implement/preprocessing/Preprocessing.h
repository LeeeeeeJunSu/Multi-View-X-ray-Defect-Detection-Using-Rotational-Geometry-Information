#pragma once
#include <array>
#include <RigelCore/RigelCore.h>
#include <RigelCore/RgJson.h>

namespace xray::preprocessing
{
struct Settings
{
    rg::String configPath;
    rg::String executionMode = L"process";
    rg::String dataGenerationDirectory;
    rg::String outputRoot;
    rg::String projectionImage = L"image_path";
    bool rigelGpu = true;
    int rigelDevice = 0;
    float gaussianSigma = 1.0f;
    float contrast = 0.6f;
    float imageDetails = 0.7f;
    float contrastEnhance = 0.8f;
    rg::JsonDocument configuration;
};

rg::String defaultConfigPath();
Settings loadSettings(const rg::String& configPath);
// Applies the SDK AIE operation directly to scalar float pixels, preserving image geometry.
RgImage2fPtr applyAie(RgImage2f* image, const Settings& settings);
// Validation reads all source images and capture metadata without applying AIE or publishing a result.
rg::String processDataset(const Settings& settings, bool validateOnly = false);
} // namespace xray::preprocessing
