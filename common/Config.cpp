#include "Config.h"
#include "RuntimePaths.h"
#include <cmath>
#include <limits>
#include <type_traits>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray
{
namespace
{
void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

template <typename T, std::size_t N>
std::array<T, N> readArray(const rg::JsonNode& parent, const wchar_t* key, std::array<T, N> fallback,
                           bool required = true)
{
    const auto node = parent.child(key);
    if (!node.valid() && !required)
        return fallback;
    require(node.isArray() && node.numChildren() == static_cast<int>(N), L"Invalid configuration array length.");
    for (std::size_t i = 0; i < N; ++i)
    {
        const double value = node.at(static_cast<int>(i)).as(std::numeric_limits<double>::quiet_NaN());
        require(std::isfinite(value), L"Configuration array must contain finite numbers.");
        if constexpr (std::is_integral_v<T>)
            require(value > 0 && value == std::floor(value) && value <= 65536, L"Invalid image/volume size.");
        fallback[i] = static_cast<T>(value);
    }
    return fallback;
}
} // namespace

rg::String resolvePath(const rg::String& parent, const rg::String& path)
{
    if (path.empty())
        throw rg::Exception(L"An input/output path is missing.");
    if (rg::FilePath::isAbsolute(path))
        return rg::FilePath::getAbsolutePath(path);
    return rg::FilePath::getAbsolutePath(rg::String(rg::FilePath::addTrailingSlash(parent)) + path);
}

Config loadConfig(const rg::String& path, Method method, bool checkFiles)
{
    rg::JsonDocument document;
    require(document.load(path), L"Cannot read configuration JSON.");
    const auto root = document.root();
    require(root.isObject(), L"Configuration must be a JSON object.");
    const rg::String parent = rg::FilePath::getEnclosingDirectory(rg::FilePath::getAbsolutePath(path));
    Config config;
    config.executionMode = root.value(L"execution_mode", L"infer");
    config.modelPath = resolvePath(parent, root.value(L"model_path", L""));
    config.outputDirectory = resolvePath(parent, root.value(L"output_directory", L""));
    config.neuroDevice = root.value(L"neuro_device", 0);
    config.rigelDevice = root.value(L"rigel_device", 0);
    config.rigelGpu = root.value(L"rigel_gpu", true);
    config.inputChannels = root.value(L"input_channels", 3);
    config.inputMin = root.value(L"input_min", 0.0f);
    config.inputMax = root.value(L"input_max", 65535.0f);
    config.volumeThreshold = root.value(L"volume_threshold", 0.6f);
    config.anomalyScoreMax = root.value(L"anomaly_score_max", 100.0f);
    config.weightCamByScore = root.value(L"weight_cam_by_score", true);
    const auto detector = root.child(L"detector");
    const auto detectorSize = readArray<unsigned int, 2>(detector, L"size", {});
    config.width = detectorSize[0];
    config.height = detectorSize[1];
    config.pixelPitchMm = readArray<float, 2>(detector, L"pixel_pitch_mm", {});
    const auto volume = root.child(L"volume");
    config.volumeSize = readArray<unsigned int, 3>(volume, L"size", {});
    config.voxelSpacingMm = readArray<float, 3>(volume, L"spacing_mm", {});
    config.volumeCenterMm = readArray<float, 3>(volume, L"center_mm", {}, false);
    const auto geometry = root.child(L"geometry");
    config.sodMm = geometry.value(L"sod_mm", 0.0f);
    config.sddMm = geometry.value(L"sdd_mm", 0.0f);
    if (root.has(L"defect_class_ids"))
        require(root.child(L"defect_class_ids").isArray(), L"defect_class_ids must be an array.");
    for (const auto& node : root.child(L"defect_class_ids").children())
    {
        const double classId = node.as(-1.0);
        require(std::isfinite(classId) && classId >= 0 && classId == std::floor(classId) &&
                    classId <= std::numeric_limits<int>::max(),
                L"defect_class_ids must contain nonnegative integers.");
        config.defectClasses.push_back(static_cast<int>(classId));
    }
    const auto views = root.child(L"views");
    require(views.isArray(), L"views must be an array.");
    for (const auto& node : views.children())
    {
        View view;
        view.imagePath = resolvePath(parent, node.value(L"image", L""));
        view.gantryAngleDeg = readArray<float, 3>(node, L"gantry_angle_deg", {});
        view.detectorOffsetMm = readArray<float, 2>(node, L"detector_offset_mm", {}, false);
        view.sourceOffsetMm = readArray<float, 2>(node, L"source_offset_mm", {}, false);
        config.views.push_back(view);
    }
    validateConfig(config, method, checkFiles);
    return config;
}

void validateConfig(const Config& config, Method method, bool checkFiles)
{
    require(config.executionMode == L"infer" || config.executionMode == L"validate",
            L"execution_mode must be infer or validate.");
    require(config.width > 0 && config.height > 0, L"Detector dimensions must be positive.");
    require(config.views.size() >= 2, L"Multi-view detection requires at least two views.");
    require(config.neuroDevice >= 0 && config.rigelDevice >= 0, L"Device indices must be nonnegative.");
    require(std::isfinite(config.sodMm) && std::isfinite(config.sddMm) && config.sodMm > 0 &&
                config.sddMm > config.sodMm,
            L"Require 0 < SOD < SDD (millimetres).");
    require(config.inputChannels == 1 || config.inputChannels == 3, L"input_channels must be 1 or 3.");
    require(std::isfinite(config.inputMin) && std::isfinite(config.inputMax) && config.inputMax > config.inputMin,
            L"Invalid input intensity window.");
    require(std::isfinite(config.volumeThreshold) && config.volumeThreshold > 0 && config.volumeThreshold < 1,
            L"volume_threshold must be strictly between 0 and 1.");
    require(std::isfinite(config.anomalyScoreMax) && config.anomalyScoreMax > 0, L"Invalid anomaly_score_max.");
    for (float pitch : config.pixelPitchMm)
        require(std::isfinite(pitch) && pitch > 0, L"Pixel pitch must be positive.");
    for (std::size_t i = 0; i < 3; ++i)
        require(config.volumeSize[i] > 0 && std::isfinite(config.voxelSpacingMm[i]) && config.voxelSpacingMm[i] > 0 &&
                    std::isfinite(config.volumeCenterMm[i]),
                L"Invalid volume dimensions, spacing, or centre.");
    for (const auto& view : config.views)
    {
        for (float value : view.gantryAngleDeg)
            require(std::isfinite(value), L"Invalid gantry angle.");
        if (checkFiles)
            require(rg::File::exists(view.imagePath), L"An input X-ray image does not exist.");
    }
    if (method == Method::Segmentation)
    {
        require(!config.defectClasses.empty(), L"Specify defect_class_ids for the segmentation model.");
        for (int classId : config.defectClasses)
            require(classId >= 0, L"defect_class_ids must contain nonnegative integers.");
    }
    const auto modelExtension = rg::makeLower(rg::FilePath::getFileExt(config.modelPath));
    require(modelExtension == L"nrpd" || modelExtension == L".nrpd", L"model_path must name an .nrpd file.");
    if (checkFiles && config.executionMode == L"infer")
    {
        require(rg::File::exists(config.modelPath), L"The user-trained .nrpd predictor file does not exist.");
        require(rg::File(config.modelPath).getSize() > 0, L"The .nrpd predictor file is empty.");
    }
}

rg::String defaultConfigPath(Method method)
{
    return inputPath(projectName(method), L"config.json");
}
} // namespace xray
