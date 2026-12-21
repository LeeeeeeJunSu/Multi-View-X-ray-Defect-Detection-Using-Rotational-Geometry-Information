#pragma once
#include "AngleModels.h"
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
    return method == Method::Anomaly ? L"method_1" : L"method_2";
}

struct View
{
    rg::String imagePath;
    rg::String sourceImagePath;
    unsigned int viewIndex = 0;
    float gantryAngleScalarDeg = 0;
    double scanZMm = 0;
    rg::String annotationsPath;
    bool hasDefectAnnotations = false;
};

struct TrainingSettings
{
    rg::String engineHost = L"127.0.0.1";
    int enginePort = 8002;
    int epochs = 100;
    rg::String networkType = L"normal";
    std::array<int, 2> inputSize{512, 512};
    double validationFraction = 0.2;
    unsigned int seed = 1729;
    int timeoutSeconds = 21600;
    int pollIntervalMs = 2000;
    bool noAugmentation = false;
};

struct Config
{
    rg::String executionMode = L"train_infer";
    TrainingSettings training;
    rg::String modelGrouping = L"all_views";
    double angleGroupPeriodDeg = 360.0;
    std::vector<AngleModel> angleModels;
    rg::String modelPath;
    rg::String outputDirectory;
    rg::String dataGenerationDirectory;
    rg::String preprocessingDirectory;
    rg::String preprocessingManifestPath;
    rg::String preprocessingProjectionsManifestPath;
    rg::String datasetManifestPath;
    rg::String projectionsManifestPath;
    rg::String volumeId;
    rg::String volumePath;
    rg::String volumeMetadataPath;
    rg::String defectsPath;
    rg::String sourceConfigurationPath;
    rg::String projectionImage = L"normalized_image_path";
    rg::String reconstructionGrid = L"source_grid";
    rg::String reconstructionOutput = L"detection";
    std::size_t photons = 0;
    int neuroDevice = 0;
    int rigelDevice = 0;
    bool rigelGpu = true;
    unsigned int width = 0;
    unsigned int height = 0;
    std::array<float, 2> pixelPitchMm{};
    std::array<unsigned int, 3> volumeSize{};
    std::array<float, 3> voxelSpacingMm{};
    float sodMm = 0;
    float sddMm = 0;
    float detectorThicknessMm = 1;
    rg::String rotationAxis = L"z";
    float inputMin = 0;
    float inputMax = 65535;
    int inputChannels = 3;
    float volumeThreshold = 0.6f;
    std::vector<int> defectClasses;
    std::vector<View> views;
};

std::vector<Config> loadDatasetConfigs(const rg::String& path);
void validateConfig(const Config& config, Method method);
rg::String resolvePath(const rg::String& parent, const rg::String& path);
rg::String defaultConfigPath(Method method);
} // namespace xray
