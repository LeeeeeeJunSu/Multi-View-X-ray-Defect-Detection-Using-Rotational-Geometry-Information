#pragma once
#include <vector>
#include <RigelCore/RigelCore.h>

namespace xray::analysis
{
struct MethodResult
{
    rg::String name;
    rg::String directory;
};
struct Settings
{
    rg::String dataGenerationDirectory;
    std::vector<MethodResult> methodResults;
    rg::String outputDirectory;
    rg::String executionMode = L"analyze";
    // Secondary score metrics only; primary metrics evaluate the supplied final masks.
    double scoreThreshold = 0.5;
};
Settings loadSettings(const rg::String& configPath);
void validateInputs(const Settings& settings);
rg::String analyzeDataset(const Settings& settings);
} // namespace xray::analysis
