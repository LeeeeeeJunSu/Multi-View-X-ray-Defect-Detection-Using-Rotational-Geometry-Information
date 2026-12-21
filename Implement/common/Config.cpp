#include "Config.h"
#include "DatasetPaths.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <set>
#include <tuple>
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

template <typename T, std::size_t N> std::array<T, N> readArray(const rg::JsonNode& parent, const wchar_t* key)
{
    const auto node = parent.child(key);
    require(node.isArray() && node.numChildren() == static_cast<int>(N), L"Invalid dataset array length.");
    std::array<T, N> values{};
    for (std::size_t i = 0; i < N; ++i)
    {
        const double value = node.at(static_cast<int>(i)).as(std::numeric_limits<double>::quiet_NaN());
        require(std::isfinite(value), L"Dataset arrays must contain finite numbers.");
        if constexpr (std::is_integral_v<T>)
            require(value > 0 && value == std::floor(value) && value <= 65536, L"Invalid image/volume size.");
        values[i] = static_cast<T>(value);
        require(std::isfinite(static_cast<double>(values[i])), L"Dataset numeric value exceeds its supported range.");
    }
    return values;
}

std::size_t count(const rg::JsonNode& node, const wchar_t* key, bool allowZero = false)
{
    const double number = node.value(key, std::numeric_limits<double>::quiet_NaN());
    const auto integer = node.value(key, static_cast<INT64>(-1));
    require(std::isfinite(number) && number == std::floor(number) && integer >= (allowZero ? 0 : 1) &&
                number == static_cast<double>(integer) &&
                static_cast<unsigned long long>(integer) <= std::numeric_limits<std::size_t>::max(),
            L"Dataset counts and indices must be valid integers.");
    return static_cast<std::size_t>(integer);
}

float finiteNumber(const rg::JsonNode& node, const wchar_t* key)
{
    const float value = node.value(key, std::numeric_limits<float>::quiet_NaN());
    require(std::isfinite(value), L"A required dataset geometry number is missing or invalid.");
    return value;
}

bool close(double first, double second)
{
    return std::abs(first - second) <= 1e-5 * std::max({1.0, std::abs(first), std::abs(second)});
}

rg::String pathKey(const rg::String& path)
{
    auto absolute = rg::FilePath::getAbsolutePath(path);
    if (absolute.rfind(L"\\\\?\\UNC\\", 0) == 0)
        absolute = L"\\\\" + absolute.substr(8);
    else if (absolute.rfind(L"\\\\?\\", 0) == 0)
        absolute = absolute.substr(4);
    for (auto& character : absolute)
        if (character == L'/')
            character = L'\\';
    while (absolute.size() > 3 && absolute.back() == L'\\')
        absolute.pop_back();
    return rg::makeLower(absolute);
}

bool samePath(const rg::String& first, const rg::String& second)
{
    return pathKey(first) == pathKey(second);
}

rg::String pathFrom(const rg::JsonNode& node, const wchar_t* key, const rg::String& parent)
{
    return resolvePath(parent, node.value(key, L""));
}

void loadDocument(rg::JsonDocument& document, const rg::String& path)
{
    if (!document.load(path) || !document.root().isObject())
        throw rg::Exception(rg::String(L"Cannot read dataset JSON object: ") + path);
}

bool annotationAvailability(const rg::JsonNode& node)
{
    const auto value = node.child(L"has_defect_annotations");
    require(value.valid() && value.as(false) == value.as(true), L"has_defect_annotations must be a JSON boolean.");
    return value.as(false);
}

void checkVector(const rg::JsonNode& root, const wchar_t* key, const std::array<double, 3>& expected,
                 bool required = true)
{
    if (!required && !root.has(key))
        return;
    const auto values = readArray<double, 3>(root, key);
    for (std::size_t i = 0; i < 3; ++i)
        require(close(values[i], expected[i]),
                L"Dataset source/detector pose must match the GGEMS world-Y convention.");
}

INT64 trainingInteger(const rg::JsonNode& node, INT64 minimum, INT64 maximum, const wchar_t* field)
{
    const double value = node.as(std::numeric_limits<double>::quiet_NaN());
    if (!std::isfinite(value) || value != std::floor(value) || value < static_cast<double>(minimum) ||
        value > static_cast<double>(maximum))
        throw rg::Exception(rg::format(L"training.%ls must be an integer in [%lld, %lld].", field, minimum, maximum));
    return static_cast<INT64>(value);
}

void validateTrainingSettings(const TrainingSettings& training)
{
    require(!training.engineHost.empty(), L"training.engine_host must be a nonempty string.");
    require(training.enginePort >= 1 && training.enginePort <= 65535, L"training.engine_port must be in [1, 65535].");
    require(training.epochs >= 1 && training.epochs <= 100000, L"training.epochs must be in [1, 100000].");
    require(!training.networkType.empty(), L"training.network_type must be a nonempty string.");
    for (int size : training.inputSize)
        require(size >= 1 && size <= 65536, L"training.input_size dimensions must be in [1, 65536].");
    require(std::isfinite(training.validationFraction) && training.validationFraction > 0 &&
                training.validationFraction < 0.5,
            L"training.validation_fraction must be finite and strictly between 0 and 0.5.");
    require(training.timeoutSeconds >= 1 && training.timeoutSeconds <= 604800,
            L"training.timeout_seconds must be in [1, 604800].");
    require(training.pollIntervalMs >= 1 && training.pollIntervalMs <= 60000,
            L"training.poll_interval_ms must be in [1, 60000].");
}

TrainingSettings readTrainingSettings(const rg::JsonNode& root)
{
    TrainingSettings training;
    if (!root.has(L"training"))
        return training;
    const auto node = root.child(L"training");
    require(node.isObject(), L"training must be a JSON object.");
    if (node.has(L"engine_host"))
        training.engineHost = node.value(L"engine_host", L"");
    if (node.has(L"engine_port"))
        training.enginePort = static_cast<int>(trainingInteger(node.child(L"engine_port"), 1, 65535, L"engine_port"));
    if (node.has(L"epochs"))
        training.epochs = static_cast<int>(trainingInteger(node.child(L"epochs"), 1, 100000, L"epochs"));
    if (node.has(L"network_type"))
        training.networkType = node.value(L"network_type", L"");
    if (node.has(L"input_size"))
    {
        const auto size = node.child(L"input_size");
        require(size.isArray() && size.numChildren() == 2, L"training.input_size must contain two dimensions.");
        for (int axis = 0; axis < 2; ++axis)
            training.inputSize[axis] = static_cast<int>(trainingInteger(size.at(axis), 1, 65536, L"input_size"));
    }
    if (node.has(L"validation_fraction"))
        training.validationFraction = node.value(L"validation_fraction", std::numeric_limits<double>::quiet_NaN());
    if (node.has(L"seed"))
        training.seed = static_cast<unsigned int>(
            trainingInteger(node.child(L"seed"), 0, std::numeric_limits<unsigned int>::max(), L"seed"));
    if (node.has(L"timeout_seconds"))
        training.timeoutSeconds =
            static_cast<int>(trainingInteger(node.child(L"timeout_seconds"), 1, 604800, L"timeout_seconds"));
    if (node.has(L"poll_interval_ms"))
        training.pollIntervalMs =
            static_cast<int>(trainingInteger(node.child(L"poll_interval_ms"), 1, 60000, L"poll_interval_ms"));
    if (node.has(L"no_augmentation"))
    {
        const auto value = node.child(L"no_augmentation");
        require(value.as(false) == value.as(true), L"training.no_augmentation must be a JSON boolean.");
        training.noAugmentation = value.as(false);
    }
    validateTrainingSettings(training);
    return training;
}

Config readMethodSettings(const rg::String& path, const rg::JsonNode& root)
{
    const auto parent = rg::FilePath::getEnclosingDirectory(path);
    Config config;
    config.executionMode = root.value(L"execution_mode", L"train_infer");
    config.training = readTrainingSettings(root);
    config.modelGrouping = root.value(L"model_grouping", L"all_views");
    if (root.has(L"angle_group_period_deg"))
        config.angleGroupPeriodDeg = finiteNumber(root, L"angle_group_period_deg");
    if (root.has(L"reconstruction_grid"))
        config.reconstructionGrid = root.value(L"reconstruction_grid", L"");
    if (root.has(L"reconstruction_output"))
        config.reconstructionOutput = root.value(L"reconstruction_output", L"");
    if (root.has(L"angle_models"))
        require(root.child(L"angle_models").isArray(), L"angle_models must be an array.");
    for (const auto& entry : root.child(L"angle_models").children())
    {
        require(entry.isObject(), L"Each angle_models entry must be an object.");
        const auto angle = finiteNumber(entry, L"gantry_angle_deg");
        config.angleModels.push_back({normalizedModelAngle(angle, config.angleGroupPeriodDeg),
                                      pathFrom(entry, L"model_path", parent), L""});
    }
    const auto model = root.value(L"model_path", L"");
    if (!model.empty())
        config.modelPath = resolvePath(parent, model);
    config.outputDirectory = pathFrom(root, L"output_directory", parent);
    rg::JsonDocument preprocessing;
    if (root.has(L"preprocessing_directory"))
    {
        config.preprocessingDirectory = resolveRunDirectory(pathFrom(root, L"preprocessing_directory", parent));
        config.preprocessingManifestPath = resolvePath(config.preprocessingDirectory, L"dataset.json");
        loadDocument(preprocessing, config.preprocessingManifestPath);
        const auto prepared = preprocessing.root();
        require(prepared.value(L"status", L"") == L"complete" && prepared.value(L"stage", L"") == L"preprocessing" &&
                    prepared.value(L"filter", L"") == L"Rigel.AIE" && prepared.value(L"geometry_preserved", false),
                L"Methods require a completed, geometry-preserving Rigel AIE preprocessing run.");
        require(root.value(L"projection_image", L"preprocessed_image_path") == L"preprocessed_image_path",
                L"A preprocessing input must select preprocessed_image_path.");
        config.dataGenerationDirectory =
            resolveRunDirectory(pathFrom(prepared, L"source_data_generation_directory", config.preprocessingDirectory));
        if (root.has(L"data_generation_directory"))
            require(samePath(config.dataGenerationDirectory,
                             resolveRunDirectory(pathFrom(root, L"data_generation_directory", parent))),
                    L"Configured source capture differs from the preprocessing provenance.");
        config.preprocessingProjectionsManifestPath =
            pathFrom(prepared, L"projections_manifest", config.preprocessingDirectory);
        // Validate the original capture first, then replace only its image inputs below.
        config.projectionImage = prepared.value(L"source_projection_image", L"");
    }
    else
    {
        config.dataGenerationDirectory = resolveRunDirectory(pathFrom(root, L"data_generation_directory", parent));
        config.projectionImage = root.value(L"projection_image", L"normalized_image_path");
    }
    require(config.projectionImage == L"normalized_image_path" || config.projectionImage == L"image_path",
            L"The source projection image must be normalized_image_path or image_path.");
    config.neuroDevice = root.value(L"neuro_device", 0);
    config.rigelDevice = root.value(L"rigel_device", 0);
    config.rigelGpu = root.value(L"rigel_gpu", true);
    config.inputChannels = root.value(L"input_channels", 3);
    config.inputMin = root.value(L"input_min", 0.0f);
    config.inputMax = root.value(L"input_max", 65535.0f);
    if (!config.preprocessingDirectory.empty())
    {
        require(root.has(L"input_min") == root.has(L"input_max"),
                L"Specify both input_min and input_max, or omit both to use the AIE output range.");
        if (!root.has(L"input_min"))
        {
            const auto range = readArray<double, 2>(preprocessing.root(), L"output_range");
            config.inputMin = static_cast<float>(range[0]);
            config.inputMax = static_cast<float>(range[1]);
        }
        require(std::isfinite(config.inputMin) && std::isfinite(config.inputMax) && config.inputMin < config.inputMax,
                L"AIE training requires a finite input window; a constant output needs an explicit window.");
    }
    config.volumeThreshold = root.value(L"volume_threshold", 0.6f);
    require(!root.value(L"weight_cam_by_score", false),
            L"Anomaly-score CAM weighting was removed. Remove weight_cam_by_score/anomaly_score_max from the config.");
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
    return config;
}

struct VolumeSeries
{
    Config config;
    std::size_t viewCount = 0;
    std::size_t anglesPerPosition = 0;
    std::vector<double> zPositions{0};
    std::vector<std::size_t> photonCounts;
    float startAngle = 0;
    float angleSpan = 0;
    bool annotated = false;
    std::map<std::size_t, std::map<unsigned int, View>> views;
};

VolumeSeries readVolume(const Config& base, const rg::JsonNode& entry, const rg::JsonNode& dataset)
{
    require(entry.isObject(), L"Dataset volume entries must be objects.");
    VolumeSeries series;
    auto& config = series.config;
    config = base;
    config.volumeId = entry.value(L"id", L"");
    require(!config.volumeId.empty(), L"Every dataset volume requires a unique id.");
    const auto& run = config.dataGenerationDirectory;
    config.volumePath = pathFrom(entry, L"volume_path", run);
    config.volumeMetadataPath = pathFrom(entry, L"metadata_path", run);
    config.sourceConfigurationPath = pathFrom(entry, L"configuration", run);
    series.annotated = annotationAvailability(entry);
    if (series.annotated)
        config.defectsPath = pathFrom(entry, L"defects_path", run);
    rg::JsonDocument snapshot;
    loadDocument(snapshot, config.sourceConfigurationPath);
    const auto settings = snapshot.root();
    const auto snapshotParent = rg::FilePath::getEnclosingDirectory(config.sourceConfigurationPath);
    const auto volumes = settings.child(L"volumes");
    require(volumes.isArray() && volumes.numChildren() == 1,
            L"Each acquisition configuration requires exactly one volume.");
    const auto volume = volumes.at(0);
    require(volume.value(L"id", L"") == config.volumeId &&
                samePath(pathFrom(volume, L"volume_path", snapshotParent), config.volumePath) &&
                samePath(pathFrom(volume, L"metadata_path", snapshotParent), config.volumeMetadataPath),
            L"Archived configuration and dataset volume provenance disagree.");
    if (series.annotated)
        require(samePath(pathFrom(volume, L"defects_path", snapshotParent), config.defectsPath),
                L"Archived defect paths disagree.");
    const auto detector = settings.child(L"detector");
    const auto size = readArray<unsigned int, 2>(detector, L"size");
    config.width = size[0];
    config.height = size[1];
    config.pixelPitchMm = readArray<float, 2>(detector, L"pixel_pitch_mm");
    config.detectorThicknessMm = detector.value(L"thickness_mm", 1.0f);
    const auto geometry = settings.child(L"geometry");
    config.sodMm = finiteNumber(geometry, L"sdo_mm");
    config.sddMm = finiteNumber(geometry, L"sdd_mm");
    checkVector(dataset, L"rotation_center_mm", {0, 0, 0});
    checkVector(dataset, L"initial_source_position_mm", {0, -config.sodMm, 0});
    checkVector(dataset, L"initial_detector_position_mm", {0, config.sddMm - config.sodMm, 0});
    checkVector(dataset, L"initial_detector_normal", {0, -1, 0});
    checkVector(dataset, L"initial_detector_up", {0, 0, 1});
    checkVector(settings.child(L"source"), L"position_mm", {0, -config.sodMm, 0}, false);
    checkVector(settings.child(L"source"), L"mean_direction", {0, 1, 0}, false);
    checkVector(detector, L"position_mm", {0, config.sddMm - config.sodMm, 0}, false);
    checkVector(detector, L"normal_direction", {0, -1, 0}, false);
    checkVector(detector, L"up_direction", {0, 0, 1}, false);
    rg::JsonDocument metadata;
    loadDocument(metadata, config.volumeMetadataPath);
    config.volumeSize = readArray<unsigned int, 3>(metadata.root(), L"size");
    config.voxelSpacingMm = readArray<float, 3>(metadata.root(), L"spacing_mm");
    const auto origin = readArray<double, 3>(metadata.root(), L"origin_mm");
    const auto physical = readArray<double, 3>(metadata.root(), L"physical_size_mm");
    const auto directions = metadata.root().child(L"direction_vectors");
    require(directions.isArray() && directions.numChildren() == 3, L"Volume direction_vectors must be a 3x3 array.");
    for (int axis = 0; axis < 3; ++axis)
    {
        require(directions.at(axis).isArray() && directions.at(axis).numChildren() == 3,
                L"Volume direction_vectors must be a 3x3 array.");
        for (int component = 0; component < 3; ++component)
            require(close(directions.at(axis).at(component).as(std::numeric_limits<double>::quiet_NaN()),
                          axis == component ? 1.0 : 0.0),
                    L"Method fusion requires the saved GGEMS +X/+Y/+Z volume axes.");
        require(close(origin[axis], -(config.volumeSize[axis] - 1.0) * config.voxelSpacingMm[axis] / 2) &&
                    close(physical[axis], config.volumeSize[axis] * config.voxelSpacingMm[axis]),
                L"Archived volume must be centered at the GGEMS rotation origin with consistent physical size.");
    }
    const auto acquisition = settings.child(L"acquisition");
    config.rotationAxis = acquisition.value(L"rotation_axis", L"z");
    require((config.rotationAxis == L"x" || config.rotationAxis == L"z") &&
                dataset.value(L"rotation_axis", L"z") == config.rotationAxis,
            L"Dataset rotation axis is invalid or differs from the archived configuration.");
    series.anglesPerPosition = count(acquisition, L"view_count");
    if (acquisition.has(L"z_scan"))
    {
        const auto scan = acquisition.child(L"z_scan");
        require(scan.value(L"mode", L"") == L"manual" && scan.child(L"positions_mm").isArray(),
                L"Archived Z scan must contain resolved manual positions.");
        series.zPositions.clear();
        std::set<double> unique;
        for (const auto& position : scan.child(L"positions_mm").children())
        {
            const double z = position.as(std::numeric_limits<double>::quiet_NaN());
            require(std::isfinite(z) && unique.insert(z).second, L"Invalid archived Z positions.");
            series.zPositions.push_back(z);
        }
        require(!series.zPositions.empty(), L"Archived Z scan is empty.");
    }
    series.viewCount = series.anglesPerPosition * series.zPositions.size();
    require(series.viewCount <= std::numeric_limits<unsigned int>::max() &&
                series.viewCount == count(entry, L"view_count"),
            L"Volume view counts disagree.");
    series.startAngle = finiteNumber(acquisition, L"start_angle_deg");
    series.angleSpan = finiteNumber(acquisition, L"angle_span_deg");
    require(series.angleSpan > 0 && series.angleSpan <= 360, L"Invalid acquisition angle span.");
    const auto photons = acquisition.child(L"photon_counts");
    require(photons.isArray() && photons.numChildren() > 0, L"Acquisition photon_counts must be a nonempty array.");
    std::set<std::size_t> uniquePhotons;
    for (const auto& node : photons.children())
    {
        const double number = node.as(-1.0);
        const auto integer = node.as(static_cast<INT64>(-1));
        require(number > 0 && std::isfinite(number) && number == std::floor(number) && integer > 0 &&
                    number == static_cast<double>(integer) &&
                    static_cast<unsigned long long>(integer) <= std::numeric_limits<std::size_t>::max(),
                L"Photon counts must be positive integers.");
        const auto value = static_cast<std::size_t>(integer);
        require(uniquePhotons.insert(value).second, L"Duplicate photon count in the archived acquisition schedule.");
        series.photonCounts.push_back(value);
    }
    require(rg::File::exists(config.volumePath), L"Archived source volume is missing.");
    if (series.annotated)
        require(rg::File::exists(config.defectsPath), L"Archived volume defect annotations are missing.");
    return series;
}

void checkAcquisitionFile(const rg::String& path, const Config& config, const View& view, bool result)
{
    rg::JsonDocument document;
    loadDocument(document, path);
    const auto root = document.root();
    const auto parent = rg::FilePath::getEnclosingDirectory(path);
    require(root.value(L"volume_id", L"") == config.volumeId && count(root, L"photons") == config.photons &&
                count(root, L"view_index", true) == view.viewIndex &&
                close(finiteNumber(root, L"gantry_angle_deg"), view.gantryAngleScalarDeg) &&
                samePath(pathFrom(root, L"configuration", parent), config.sourceConfigurationPath) &&
                samePath(pathFrom(root, L"volume", parent), config.volumePath),
            L"Projection job/result disagrees with its dataset provenance.");
    require(close(root.value(L"scan_z_mm", 0.0), view.scanZMm), L"Projection job/result has the wrong scan Z.");
    require(annotationAvailability(root) == view.hasDefectAnnotations,
            L"Projection job/result annotation availability disagrees with its volume.");
    require(root.value(L"rotation_axis", L"z") == config.rotationAxis,
            L"Projection job/result rotation axis differs from its archived configuration.");
    if (view.hasDefectAnnotations)
        require(samePath(pathFrom(root, L"defects_2d", parent), view.annotationsPath),
                L"Projection job/result defect annotation paths disagree.");
    if (result)
    {
        require(root.value(L"status", L"") == L"complete" && count(root, L"actual_photons") == config.photons,
                L"Projection result is incomplete or has an unexpected photon count.");
        require(samePath(
                    pathFrom(root,
                             config.projectionImage == L"normalized_image_path" ? L"normalized_image" : L"energy_image",
                             parent),
                    view.imagePath),
                L"Projection image path differs from the actual GGEMS result image.");
        require(readArray<unsigned int, 2>(root, L"detector_size") ==
                    std::array<unsigned int, 2>{config.width, config.height},
                L"Projection result detector dimensions differ from the archived configuration.");
        const auto pitch = readArray<float, 2>(root, L"pixel_pitch_mm");
        require(close(pitch[0], config.pixelPitchMm[0]) && close(pitch[1], config.pixelPitchMm[1]),
                L"Projection result pixel pitch differs from the archived configuration.");
    }
}

void selectPreprocessedImages(std::vector<Config>& configs)
{
    if (configs.empty() || configs.front().preprocessingDirectory.empty())
        return;
    const auto& base = configs.front();
    rg::JsonDocument dataset, processed, original;
    loadDocument(dataset, base.preprocessingManifestPath);
    loadDocument(processed, base.preprocessingProjectionsManifestPath);
    loadDocument(original, base.projectionsManifestPath);
    const auto root = dataset.root();
    require(
        samePath(pathFrom(root, L"source_dataset_manifest", base.preprocessingDirectory), base.datasetManifestPath) &&
            samePath(pathFrom(root, L"source_projections_manifest", base.preprocessingDirectory),
                     base.projectionsManifestPath),
        L"Preprocessing source manifests differ from the validated capture.");
    require(processed.root().value(L"status", L"") == L"complete" &&
                processed.root().value(L"stage", L"") == L"preprocessing" &&
                samePath(pathFrom(processed.root(), L"source_data_generation_directory",
                                  rg::FilePath::getEnclosingDirectory(base.preprocessingProjectionsManifestPath)),
                         base.dataGenerationDirectory),
            L"The preprocessing projection index is incomplete or names another capture.");
    const auto images = processed.root().child(L"projections");
    const auto sourceImages = original.root().child(L"projections");
    const auto expected = count(root, L"images_expected");
    require(images.isArray() && sourceImages.isArray() && expected == count(root, L"images_completed") &&
                expected == static_cast<std::size_t>(images.numChildren()) &&
                expected == static_cast<std::size_t>(sourceImages.numChildren()),
            L"The preprocessing image count differs from its completed source capture.");
    using Key = std::tuple<rg::String, std::size_t, std::size_t>;
    auto key = [](const rg::JsonNode& node) {
        const auto id = node.value(L"volume_id", L"");
        require(!id.empty(), L"Every preprocessing projection needs a volume id.");
        return Key{id, count(node, L"photons"), count(node, L"view_index", true)};
    };
    std::map<Key, rg::JsonNode> preparedByView, originalByView;
    for (const auto& image : images.children())
        require(image.isObject() && preparedByView.emplace(key(image), image).second,
                L"Duplicate preprocessing projection identity.");
    for (const auto& image : sourceImages.children())
        require(image.isObject() && originalByView.emplace(key(image), image).second,
                L"Duplicate source capture projection identity.");
    const auto parent = rg::FilePath::getEnclosingDirectory(base.preprocessingProjectionsManifestPath);
    const auto sourceParent = rg::FilePath::getEnclosingDirectory(base.projectionsManifestPath);
    const std::wstring prefix = std::wstring(pathKey(base.preprocessingDirectory).c_str()) + L"\\";
    std::set<rg::String> uniqueOutputs;
    std::size_t selected = 0;
    for (auto& config : configs)
    {
        for (auto& view : config.views)
        {
            const Key identity{config.volumeId, config.photons, view.viewIndex};
            const auto prepared = preparedByView.find(identity), source = originalByView.find(identity);
            require(prepared != preparedByView.end() && source != originalByView.end(),
                    L"An AIE image is missing from its capture view series.");
            const auto image = prepared->second;
            const auto originalImage = source->second;
            require(image.value(L"status", L"") == L"complete" &&
                        image.value(L"preprocessing_filter", L"") == L"Rigel.AIE" &&
                        samePath(pathFrom(image, L"source_image_path", parent), view.imagePath),
                    L"An AIE image names a different source projection or is incomplete.");
            require(close(finiteNumber(image, L"gantry_angle_deg"), view.gantryAngleScalarDeg) &&
                        close(image.value(L"scan_z_mm", 0.0), view.scanZMm) &&
                        image.value(L"rotation_axis", L"") == config.rotationAxis &&
                        annotationAvailability(image) == view.hasDefectAnnotations,
                    L"AIE processing changed the source acquisition geometry or annotation availability.");
            for (const auto* field : {L"volume_index", L"angle_index", L"z_position_index", L"random_seed"})
                require(count(image, field, true) == count(originalImage, field, true),
                        L"AIE processing changed a source acquisition index or seed.");
            for (const auto* field : {L"job", L"result"})
                require(samePath(pathFrom(image, field, parent), pathFrom(originalImage, field, sourceParent)),
                        L"AIE processing names a different source job/result.");
            if (view.hasDefectAnnotations)
                require(samePath(pathFrom(image, L"defects_path", parent), view.annotationsPath),
                        L"AIE processing changed source ground-truth annotations.");
            const auto output = pathFrom(image, L"preprocessed_image_path", parent);
            const std::wstring outputKey(pathKey(output).c_str());
            require(outputKey.compare(0, prefix.size(), prefix) == 0 && rg::File::exists(output) &&
                        uniqueOutputs.insert(pathKey(output)).second,
                    L"AIE outputs must exist uniquely inside their preprocessing run folder.");
            view.sourceImagePath = view.imagePath;
            view.imagePath = output;
            preparedByView.erase(prepared);
            ++selected;
        }
        config.projectionImage = L"preprocessed_image_path";
    }
    require(selected == expected && preparedByView.empty(),
            L"Preprocessing contains missing or additional capture projections.");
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

std::vector<Config> loadDatasetConfigs(const rg::String& path)
{
    const auto configPath = rg::FilePath::getAbsolutePath(path);
    rg::JsonDocument methodDocument;
    loadDocument(methodDocument, configPath);
    Config base = readMethodSettings(configPath, methodDocument.root());
    base.datasetManifestPath = resolvePath(base.dataGenerationDirectory, L"dataset.json");
    rg::JsonDocument dataset;
    loadDocument(dataset, base.datasetManifestPath);
    const auto root = dataset.root();
    require(root.value(L"status", L"") == L"complete" && root.value(L"engine", L"") == L"RigelSim.GGEMS",
            L"Methods require a completed data_generation GGEMS dataset.");
    base.projectionsManifestPath = pathFrom(root, L"projections_manifest", base.dataGenerationDirectory);
    rg::JsonDocument projections;
    loadDocument(projections, base.projectionsManifestPath);
    require(projections.root().value(L"status", L"") == L"complete", L"The projection manifest is incomplete.");
    const auto volumes = root.child(L"volumes");
    const auto acquisitions = root.child(L"acquisitions");
    const auto images = projections.root().child(L"projections");
    require(volumes.isArray() && volumes.numChildren() > 0 && acquisitions.isArray() && images.isArray(),
            L"Dataset volumes/acquisitions/projections arrays are required.");
    const auto expected = count(root, L"acquisitions_expected");
    require(expected == count(root, L"acquisitions_completed") &&
                expected == static_cast<std::size_t>(images.numChildren()) &&
                expected == static_cast<std::size_t>(acquisitions.numChildren()),
            L"Completed acquisition counts do not match the dataset manifests.");
    std::vector<VolumeSeries> series;
    std::map<rg::String, std::size_t> byId;
    std::size_t scheduled = 0;
    for (const auto& entry : volumes.children())
    {
        auto volume = readVolume(base, entry, root);
        require(byId.emplace(volume.config.volumeId, series.size()).second, L"Duplicate dataset volume id.");
        require(volume.viewCount <= expected / volume.photonCounts.size(),
                L"Dataset acquisition schedule exceeds its manifest.");
        scheduled += volume.viewCount * volume.photonCounts.size();
        require(scheduled <= expected, L"Dataset acquisition schedule exceeds its manifest.");
        series.push_back(std::move(volume));
    }
    require(scheduled == expected, L"Dataset acquisition schedule and manifest count disagree.");
    std::map<rg::String, rg::JsonNode> byJob;
    for (const auto& acquisition : acquisitions.children())
    {
        require(acquisition.isObject() && acquisition.value(L"status", L"") == L"complete",
                L"Every dataset acquisition must be complete.");
        const auto job = pathKey(pathFrom(acquisition, L"job", base.dataGenerationDirectory));
        require(byJob.emplace(job, acquisition).second, L"Duplicate dataset acquisition job.");
    }
    const auto projectionsParent = rg::FilePath::getEnclosingDirectory(base.projectionsManifestPath);
    std::set<rg::String> usedImages;
    std::set<rg::String> usedResults;
    for (const auto& image : images.children())
    {
        require(image.isObject() && image.value(L"status", L"") == L"complete", L"Every projection must be complete.");
        const auto volumeId = image.value(L"volume_id", L"");
        const auto match = byId.find(volumeId);
        require(match != byId.end(), L"A projection names an unknown volume.");
        auto& volume = series[match->second];
        require(count(image, L"volume_index", true) == match->second,
                L"Projection volume_index and volume_id disagree.");
        const auto photons = count(image, L"photons");
        require(std::find(volume.photonCounts.begin(), volume.photonCounts.end(), photons) != volume.photonCounts.end(),
                L"Projection photon count is outside its volume acquisition schedule.");
        const auto viewIndex = count(image, L"view_index", true);
        require(viewIndex < volume.viewCount, L"Projection view_index is outside its acquisition schedule.");
        View view;
        view.viewIndex = static_cast<unsigned int>(viewIndex);
        view.gantryAngleScalarDeg = finiteNumber(image, L"gantry_angle_deg");
        require(image.value(L"rotation_axis", L"z") == volume.config.rotationAxis,
                L"Projection rotation axis differs from its volume configuration.");
        const float expectedAngle = volume.startAngle + volume.angleSpan *
                                                            static_cast<float>(viewIndex % volume.anglesPerPosition) /
                                                            static_cast<float>(volume.anglesPerPosition);
        require(close(view.gantryAngleScalarDeg, expectedAngle),
                L"Projection angle differs from its volume view schedule.");
        view.scanZMm = volume.zPositions[viewIndex / volume.anglesPerPosition];
        require(close(image.value(L"scan_z_mm", 0.0), view.scanZMm), L"Projection Z differs from its volume schedule.");
        view.imagePath = pathFrom(image, base.projectionImage.c_str(), projectionsParent);
        view.sourceImagePath = view.imagePath;
        const auto jobPath = pathFrom(image, L"job", projectionsParent);
        const auto resultPath = pathFrom(image, L"result", projectionsParent);
        require(annotationAvailability(image) == volume.annotated,
                L"Projection and volume annotation availability disagree.");
        view.hasDefectAnnotations = volume.annotated;
        if (volume.annotated)
            view.annotationsPath = pathFrom(image, L"defects_path", projectionsParent);
        require(usedImages.insert(pathKey(view.imagePath)).second && usedResults.insert(pathKey(resultPath)).second,
                L"Projection images and results must be unique per acquisition.");
        const auto acquisition = byJob.find(pathKey(jobPath));
        require(acquisition != byJob.end(), L"A projection job is missing from the dataset acquisition manifest.");
        require(acquisition->second.value(L"volume_id", L"") == volumeId &&
                    samePath(pathFrom(acquisition->second, L"result", base.dataGenerationDirectory), resultPath),
                L"Projection and acquisition provenance disagree.");
        byJob.erase(acquisition);
        Config acquisitionConfig = volume.config;
        acquisitionConfig.photons = photons;
        checkAcquisitionFile(jobPath, acquisitionConfig, view, false);
        checkAcquisitionFile(resultPath, acquisitionConfig, view, true);
        if (view.hasDefectAnnotations)
            require(rg::File::exists(view.annotationsPath), L"Projection defect annotations are missing.");
        require(volume.views[photons].emplace(view.viewIndex, view).second,
                L"Duplicate view_index within a volume/photon series.");
    }
    require(byJob.empty(), L"An acquisition is absent from the projection manifest.");
    std::vector<Config> configurations;
    for (auto& volume : series)
        for (const auto photons : volume.photonCounts)
        {
            Config config = volume.config;
            config.photons = photons;
            const auto& views = volume.views[photons];
            require(views.size() == volume.viewCount, L"A volume/photon series is missing projections.");
            for (const auto& entry : views)
                config.views.push_back(entry.second);
            configurations.push_back(std::move(config));
        }
    selectPreprocessedImages(configurations);
    return configurations;
}

void validateConfig(const Config& config, Method method)
{
    require(config.rotationAxis == L"x" || config.rotationAxis == L"z", L"Invalid acquisition rotation axis.");
    const bool training = config.executionMode == L"train_infer" || config.executionMode == L"train_prepare";
    require(training || config.executionMode == L"infer" || config.executionMode == L"validate",
            L"execution_mode must be train_infer, train_prepare, infer, or validate.");
    if (training)
        validateTrainingSettings(config.training);
    require(config.modelGrouping == L"all_views" || config.modelGrouping == L"gantry_angle",
            L"model_grouping must be all_views or gantry_angle.");
    require(config.reconstructionGrid == L"source_grid" || config.reconstructionGrid == L"detector_fov",
            L"reconstruction_grid must be source_grid or detector_fov.");
    require(config.reconstructionOutput == L"detection" || config.reconstructionOutput == L"normalized_volume",
            L"reconstruction_output must be detection or normalized_volume.");
    if (config.modelGrouping == L"gantry_angle")
    {
        require(config.angleGroupPeriodDeg >= 1e-3 && config.angleGroupPeriodDeg <= 360.0 &&
                    std::abs(std::remainder(360.0, config.angleGroupPeriodDeg)) <= 1e-6,
                L"angle_group_period_deg must divide 360 degrees and be at least 0.001 degrees.");
        if (training)
            require(config.angleModels.empty(), L"Training creates new angle models; omit angle_models.");
    }
    else
    {
        require(config.angleModels.empty(), L"angle_models requires model_grouping: gantry_angle.");
        require(config.angleGroupPeriodDeg == 360.0, L"A different angle period requires model_grouping: gantry_angle.");
    }
    require(config.width > 0 && config.height > 0, L"Detector dimensions must be positive.");
    require(config.views.size() >= 2, L"Multi-view detection requires at least two views.");
    require(config.neuroDevice >= 0 && config.rigelDevice >= 0, L"Device indices must be nonnegative.");
    require(std::isfinite(config.sodMm) && std::isfinite(config.sddMm) && config.sodMm > 0 &&
                config.sddMm > config.sodMm && std::isfinite(config.detectorThicknessMm) &&
                config.detectorThicknessMm > 0 && config.sddMm - config.detectorThicknessMm / 2 > config.sodMm,
            L"Require 0 < SOD < detector entrance SDD-thickness/2, with positive detector thickness (millimetres).");
    require(config.inputChannels == 1 || config.inputChannels == 3, L"input_channels must be 1 or 3.");
    require(std::isfinite(config.inputMin) && std::isfinite(config.inputMax) && config.inputMax > config.inputMin,
            L"Invalid input intensity window.");
    require(std::isfinite(config.volumeThreshold) && config.volumeThreshold > 0 && config.volumeThreshold < 1,
            L"volume_threshold must be strictly between 0 and 1.");
    for (float pitch : config.pixelPitchMm)
        require(std::isfinite(pitch) && pitch > 0, L"Pixel pitch must be positive.");
    for (std::size_t i = 0; i < 3; ++i)
        require(config.volumeSize[i] > 0 && std::isfinite(config.voxelSpacingMm[i]) && config.voxelSpacingMm[i] > 0,
                L"Invalid volume dimensions or spacing.");
    for (const auto& view : config.views)
    {
        require(std::isfinite(view.gantryAngleScalarDeg), L"Invalid gantry angle.");
        require(rg::File::exists(view.imagePath), L"An input X-ray image does not exist.");
        if (view.hasDefectAnnotations)
            require(rg::File::exists(view.annotationsPath), L"Projection defect annotations are missing.");
    }
    if (!config.volumePath.empty())
    {
        require(rg::File::exists(config.volumePath), L"Archived source volume is missing.");
        if (!config.defectsPath.empty())
            require(rg::File::exists(config.defectsPath), L"Archived volume defect annotations are missing.");
    }
    if (method == Method::Segmentation)
    {
        require(!config.defectClasses.empty(), L"Specify defect_class_ids for the segmentation model.");
        for (int classId : config.defectClasses)
            require(classId >= 0, L"defect_class_ids must contain nonnegative integers.");
        if (training)
            require(config.defectClasses.size() == 1 && config.defectClasses.front() == 1,
                    L"Segmentation training generates binary labels; defect_class_ids must be [1].");
    }
    if (config.executionMode == L"infer")
    {
        const auto checkModel = [](const rg::String& path) {
            const auto extension = rg::makeLower(rg::FilePath::getFileExt(path));
            require(extension == L"nrpd" || extension == L".nrpd" || extension == L"net" || extension == L".net",
                    L"Inference models must name .net or .nrpd files.");
            require(rg::File::exists(path) && rg::File(path).getSize() > 0,
                    L"A trained model file is missing or empty.");
        };
        if (config.modelGrouping == L"gantry_angle")
        {
            require(!config.angleModels.empty(), L"Angle inference requires angle_models.");
            for (const auto& model : config.angleModels)
            {
                checkModel(model.modelPath);
                selectAngleModel(config.angleModels, model.angleDeg, config.angleGroupPeriodDeg);
            }
            for (const auto& view : config.views)
                selectAngleModel(config.angleModels, view.gantryAngleScalarDeg, config.angleGroupPeriodDeg);
        }
        else
            checkModel(config.modelPath);
    }
}

rg::String defaultConfigPath(Method method)
{
    return inputPath(projectName(method), L"config.json");
}
} // namespace xray
