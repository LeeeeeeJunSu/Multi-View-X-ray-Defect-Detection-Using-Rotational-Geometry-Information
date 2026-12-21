#include "Pipeline.h"
#include "AngleInference.h"
#include "AngleTraining.h"
#include "DatasetPaths.h"
#include "Fusion.h"
#include "Inference.h"
#include "ImageInput.h"
#include "TrainingData.h"
#include "TrainingEngine.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace xray
{
namespace
{
constexpr const wchar_t* normalizationFormula = L"backprojection sum / backprojection of ones; uncovered voxels = 0";

struct Runtime
{
    bool neuroInitialized = false;

    explicit Runtime(Method method)
    {
        rg::InitOptions options;
        options.interactiveSession = false;
        const auto logs = xray::outputPath(projectName(method), L"logs");
        options.logDirectory = logs.c_str();
        rgInit(options);
    }
    ~Runtime()
    {
        if (neuroInitialized)
            nrt::cleanup();
        rgExit();
    }
};

rg::String outputPath(const Config& config, const rg::String& relative)
{
    const auto result = resolvePath(config.outputDirectory, relative);
    rg::Directory::ensureExists(rg::FilePath::getEnclosingDirectory(result));
    return result;
}

void recordReconstructionSettings(rg::JsonNode node, const Config& config)
{
    node.set(L"reconstruction_grid", config.reconstructionGrid);
    node.set(L"reconstruction_output", config.reconstructionOutput);
    if (config.reconstructionGrid == L"detector_fov")
    {
        const float detectorEntranceSdd = config.sddMm - config.detectorThicknessMm / 2;
        const float pitch =
            std::min(config.pixelPitchMm[0], config.pixelPitchMm[1]) * config.sodMm / detectorEntranceSdd;
        node.set(L"reconstruction_grid_policy",
                 L"isotropic object-plane detector pitch; voxel centers within Rigel reconstruction FOV bounds");
        node.set(L"reconstruction_grid_size_policy", L"floor(FOV extent / object_plane_pitch_mm + 1e-5) + 1");
        node.set(L"object_plane_pitch_mm", pitch);
        node.set(L"detector_entrance_sdd_mm", detectorEntranceSdd);
        node.set(L"reconstruction_fov_provider", L"rg::rad::getReconstructionFov(ConebeamGeometryISO, projection)");
        node.set(L"reconstruction_fov_include_cone_region", true);
        node.set(L"reconstruction_fov_displaced_detector", false);
    }
}

void writeVolume(const Config& config, RgImage3f* volume, const wchar_t* name, const wchar_t* resultStage,
                 bool thresholdApplied, bool clampApplied)
{
    const auto rawPath = outputPath(config, rg::String(name) + L".raw");
    volume->save(L"%ls", rawPath.c_str());
    rg::JsonDocument metadata;
    auto root = metadata.root();
    root.set(L"dtype", L"float32");
    root.set(L"byte_order", L"little_endian");
    root.set(L"axis_order", L"x-fastest, then y, then z");
    recordReconstructionSettings(root, config);
    root.set(L"result_stage", resultStage);
    root.set(L"threshold_applied", thresholdApplied);
    root.set(L"clamp_applied", clampApplied);
    root.set(L"normalization",
             rg::String(name) == L"normalization_coverage" ? L"backprojection sum of ones" : normalizationFormula);
    for (int axis = 0; axis < 3; ++axis)
    {
        root.touch(L"size").append().assign(static_cast<INT32>(volume->Size[axis]));
        root.touch(L"spacing_mm").append().assign(volume->Spacing[axis]);
        root.touch(L"origin_mm").append().assign(volume->Origin[axis]);
        auto direction = root.touch(L"direction_vectors").append();
        const auto vector = volume->getDirectionVector(axis);
        for (int component = 0; component < 3; ++component)
            direction.append().assign(vector[component]);
    }
    metadata.save(outputPath(config, rg::String(name) + L".json"));
}

void saveFailure(rg::JsonDocument& dataset, const rg::String& path, int activeGroup, const rg::String& error)
{
    if (path.empty())
        return;
    auto root = dataset.root();
    root.set(L"status", L"failed");
    root.set(L"error", error);
    const auto trainingReportPath = root.value(L"training_report", L"");
    if (!trainingReportPath.empty())
    {
        rg::JsonDocument trainingReport;
        if (trainingReport.load(trainingReportPath) && trainingReport.root().value(L"status", L"") == L"preparing")
        {
            trainingReport.root().set(L"status", L"failed");
            trainingReport.root().set(L"error", error);
            trainingReport.save(trainingReportPath);
        }
    }
    if (activeGroup >= 0)
    {
        auto group = root.child(L"groups").at(activeGroup);
        group.set(L"status", L"failed");
        const auto reportPath = group.value(L"run_report", L"");
        if (!reportPath.empty())
        {
            rg::JsonDocument report;
            report.load(reportPath);
            report.root().set(L"status", L"failed");
            report.root().set(L"error", error);
            report.save(reportPath);
        }
    }
    dataset.save(path);
}
} // namespace

int run(int argc, wchar_t** argv, Method method)
{
    if (argc == 2 && rg::String(argv[1]) == L"--help")
    {
        std::wcout << L"Usage: " << (method == Method::Anomaly ? L"method1" : L"method2")
                   << L" [config.json] [--validate]\n"
                      L"No arguments: use Data/input/<stage>/config.json and its execution_mode.\n"
                      L"Config preprocessing_directory selects a completed AIE run or its output root.\n"
                      L"train_infer prepares labels, trains Neuro-T, exports .nrpd, and runs detection.\n"
                      L"train_prepare saves the learning dataset without contacting the engine.\n"
                      L"reconstruction_grid: detector_fov uses the detector reconstruction field of view.\n"
                      L"reconstruction_output: normalized_volume saves coverage-normalized RAW before detection.\n"
                      L"--validate saves input validation results without requiring a trained predictor.\n";
        return 0;
    }
    rg::JsonDocument dataset;
    rg::String datasetPath;
    int activeGroup = -1;
    try
    {
        Runtime runtime(method);
        auto configPath = defaultConfigPath(method);
        int next = 1;
        if (argc > next && argv[next][0] != L'-')
            configPath = argv[next++];
        bool validateOnly = false;
        if (argc > next)
        {
            if (rg::String(argv[next++]) != L"--validate")
                throw rg::Exception(L"Expected [config.json] [--validate]. Use --help for usage.");
            validateOnly = true;
        }
        if (argc != next)
            throw rg::Exception(L"Too many arguments. Use --help for usage.");
        auto configs = loadDatasetConfigs(configPath);
        if (configs.empty())
            throw rg::Exception(L"The source dataset has no acquisition groups.");
        for (auto& config : configs)
        {
            if (validateOnly)
                config.executionMode = L"validate";
            validateConfig(config, method);
        }
        std::wcout << L"Config: " << configPath.c_str() << L"\nMode: " << configs.front().executionMode.c_str()
                   << L"\nSource dataset: " << configs.front().dataGenerationDirectory.c_str() << L"\nGroups: "
                   << configs.size() << L"\n";
        if (!configs.front().preprocessingDirectory.empty())
            std::wcout << L"AIE preprocessing: " << configs.front().preprocessingDirectory.c_str() << L"\n";
        const auto outputRoot = configs.front().outputDirectory;
        const auto directory = createRunDirectory(outputRoot);
        datasetPath = rg::FilePath::join(directory, L"dataset.json");
        dataset.parse(L"{\"groups\":[]}");
        auto datasetRoot = dataset.root();
        const auto methodName = method == Method::Anomaly ? L"method1_anomaly" : L"method2_segmentation";
        datasetRoot.set(L"status", L"running");
        datasetRoot.set(L"method", methodName);
        datasetRoot.set(L"execution_mode", configs.front().executionMode);
        datasetRoot.set(L"model_grouping", configs.front().modelGrouping);
        if (configs.front().modelGrouping == L"gantry_angle")
            datasetRoot.set(L"angle_group_period_deg", configs.front().angleGroupPeriodDeg);
        recordReconstructionSettings(datasetRoot, configs.front());
        if (method == Method::Anomaly)
            datasetRoot.set(L"cam_score_weighting", L"none");
        datasetRoot.set(L"source_data_generation_directory", configs.front().dataGenerationDirectory);
        datasetRoot.set(L"source_dataset", configs.front().datasetManifestPath);
        datasetRoot.set(L"source_projections", configs.front().projectionsManifestPath);
        if (!configs.front().preprocessingDirectory.empty())
        {
            datasetRoot.set(L"source_preprocessing_directory", configs.front().preprocessingDirectory);
            datasetRoot.set(L"source_preprocessing_dataset", configs.front().preprocessingManifestPath);
            datasetRoot.set(L"source_preprocessing_projections", configs.front().preprocessingProjectionsManifestPath);
        }
        datasetRoot.set(L"groups_expected", static_cast<INT64>(configs.size()));
        datasetRoot.set(L"groups_completed", static_cast<INT64>(0));
        size_t sourceViews = 0, inferredViews = 0, backprojectedViews = 0, zeroScoreViews = 0;
        for (const auto& config : configs)
            sourceViews += config.views.size();
        datasetRoot.set(L"source_views_expected", static_cast<INT64>(sourceViews));
        datasetRoot.set(L"inferred_views", static_cast<INT64>(0));
        datasetRoot.set(L"backprojected_views", static_cast<INT64>(0));
        datasetRoot.set(L"backprojection_policy", L"every inferred source view, including normal and zero-score views");
        datasetRoot.set(L"additional_2d_threshold_applied", false);
        datasetRoot.set(L"binarization_stage", L"final 3D mask after coverage normalization");
        if (method == Method::Segmentation)
            datasetRoot.set(L"score_semantics",
                            L"NeuroR foreground contour regions rasterized to 0/1; all source views backprojected");
        dataset.save(datasetPath);
        rg::JsonDocument configCopy;
        if (!configCopy.load(configPath))
            throw rg::Exception(L"Cannot archive the method configuration.");
        configCopy.root().set(L"data_generation_directory", configs.front().dataGenerationDirectory);
        configCopy.root().set(L"model_path", configs.front().modelPath);
        configCopy.root().set(L"output_directory", outputRoot);
        configCopy.root().set(L"execution_mode", configs.front().executionMode);
        configCopy.root().set(L"projection_image", configs.front().projectionImage);
        configCopy.root().set(L"model_grouping", configs.front().modelGrouping);
        if (configs.front().modelGrouping == L"gantry_angle")
            configCopy.root().set(L"angle_group_period_deg", configs.front().angleGroupPeriodDeg);
        recordReconstructionSettings(configCopy.root(), configs.front());
        if (method == Method::Anomaly)
            configCopy.root().set(L"cam_score_weighting", L"none");
        configCopy.root().set(L"input_min", configs.front().inputMin);
        configCopy.root().set(L"input_max", configs.front().inputMax);
        if (!configs.front().preprocessingDirectory.empty())
            configCopy.root().set(L"preprocessing_directory", configs.front().preprocessingDirectory);
        const auto configurationPath = rg::FilePath::join(directory, L"configuration.json");
        configCopy.save(configurationPath);
        datasetRoot.set(L"configuration", configurationPath);
        std::unique_ptr<Inference> inference;
        double modelLoadMs = 0;
        const bool training =
            configs.front().executionMode == L"train_infer" || configs.front().executionMode == L"train_prepare";
        const bool detecting =
            configs.front().executionMode == L"infer" || configs.front().executionMode == L"train_infer";
        const bool byAngle = configs.front().modelGrouping == L"gantry_angle";
        auto angleModels = configs.front().angleModels;
        AnglePredictions anglePredictions;
        if (training && byAngle)
        {
            const bool prepareOnly = configs.front().executionMode == L"train_prepare";
            datasetRoot.set(L"training_report", rg::FilePath::join(directory, L"training/angle_models.json"));
            datasetRoot.set(L"evaluation_scope",
                            L"all source acquisitions, including learning images; not an independent test");
            dataset.save(datasetPath);
            runtime.neuroInitialized = !prepareOnly;
            angleModels = trainAngleModels(configs, method, directory, prepareOnly);
            datasetRoot.set(L"angle_models_count", static_cast<INT64>(angleModels.size()));
            if (prepareOnly)
            {
                datasetRoot.set(L"status", L"prepared");
                dataset.save(datasetPath);
                std::wcout << L"Saved angle learning datasets: " << directory.c_str() << L"\n";
                return 0;
            }
            for (const auto& model : angleModels)
            {
                auto node = configCopy.root().touch(L"angle_models").append();
                node.set(L"gantry_angle_deg", model.angleDeg);
                node.set(L"model_path", model.modelPath);
                node.set(L"training_directory", model.trainingDirectory);
            }
            configCopy.save(configurationPath);
            dataset.save(datasetPath);
        }
        if (training && !byAngle)
        {
            const auto trainingDirectory = rg::FilePath::join(directory, L"training");
            const auto trainingReport = rg::FilePath::join(trainingDirectory, L"training.json");
            datasetRoot.set(L"training_report", trainingReport);
            datasetRoot.set(L"training_dataset", rg::FilePath::join(trainingDirectory, L"dataset.json"));
            datasetRoot.set(L"evaluation_scope",
                            L"all source acquisitions, including learning images; not an independent test");
            dataset.save(datasetPath);
            rg::JsonDocument preparation;
            preparation.root().set(L"status", L"preparing");
            preparation.root().set(L"training_dataset", rg::FilePath::join(trainingDirectory, L"dataset.json"));
            preparation.save(trainingReport);
            std::wcout << L"Preparing Neuro-T learning dataset...\n";
            const auto prepared = prepareTrainingData(configs, method, trainingDirectory);
            if (configs.front().executionMode == L"train_prepare")
            {
                datasetRoot.set(L"status", L"prepared");
                preparation.root().set(L"status", L"prepared");
                preparation.save(trainingReport);
                dataset.save(datasetPath);
                std::wcout << L"Saved learning dataset: " << prepared.taskDirectory.c_str() << L"\n";
                return 0;
            }
            const auto model = trainModel(configs.front(), method, prepared.taskDirectory, trainingDirectory);
            for (auto& config : configs)
                config.modelPath = model;
            configCopy.root().set(L"trained_model_path", model);
            configCopy.save(configurationPath);
        }
        if (detecting && byAngle)
        {
            runtime.neuroInitialized = true;
            anglePredictions = prepareAnglePredictions(configs, method, angleModels);
            inferredViews = anglePredictions.inferredViews;
            if (inferredViews != sourceViews)
                throw rg::Exception(L"Angle inference did not produce an output for every source view.");
            datasetRoot.set(L"inferred_views", static_cast<INT64>(inferredViews));
            dataset.save(datasetPath);
            for (const auto elapsed : anglePredictions.modelLoadMs)
                modelLoadMs += elapsed;
        }
        if (detecting && !byAngle)
        {
            rg::Stopwatch timer(true);
            runtime.neuroInitialized = true;
            inference = std::make_unique<Inference>(configs.front(), method);
            modelLoadMs = timer.getElapsedMilliSeconds();
            if (training)
            {
                const auto predictorPath = rg::FilePath::join(directory, L"training/model.nrpd");
                inference->savePredictor(predictorPath);
                for (auto& config : configs)
                    config.modelPath = predictorPath;
                configCopy.root().set(L"model_path", predictorPath);
                configCopy.save(configurationPath);
                rg::JsonDocument trainingReport;
                const auto reportPath = rg::FilePath::join(directory, L"training/training.json");
                if (!trainingReport.load(reportPath))
                    throw rg::Exception(L"Cannot update trained predictor artifact report.");
                trainingReport.root().touch(L"artifacts").set(L"predictor", predictorPath);
                trainingReport.save(reportPath);
                datasetRoot.set(L"model_path", predictorPath);
                dataset.save(datasetPath);
            }
        }
        std::vector<rg::String> volumeIds;
        for (size_t groupIndex = 0; groupIndex < configs.size(); ++groupIndex)
        {
            auto config = configs[groupIndex];
            auto volumePosition = std::find(volumeIds.begin(), volumeIds.end(), config.volumeId);
            if (volumePosition == volumeIds.end())
            {
                volumeIds.push_back(config.volumeId);
                volumePosition = volumeIds.end() - 1;
            }
            const auto volumeIndex = static_cast<size_t>(volumePosition - volumeIds.begin());
            config.outputDirectory =
                rg::FilePath::join(directory, rg::format(L"volume_%04zu/photons_%zu", volumeIndex, config.photons));
            std::wcout << L"Processing group " << (groupIndex + 1) << L"/" << configs.size() << L": "
                       << config.volumeId.c_str() << L", " << config.photons << L" photons, grid "
                       << config.reconstructionGrid.c_str() << L", output " << config.reconstructionOutput.c_str()
                       << L"\n"
                       << std::flush;
            auto group = datasetRoot.child(L"groups").append();
            activeGroup = static_cast<int>(groupIndex);
            group.set(L"status", L"running");
            group.set(L"volume_id", config.volumeId);
            group.set(L"photons", static_cast<INT64>(config.photons));
            group.set(L"configuration", configurationPath);
            group.set(L"source_volume_metadata", config.volumeMetadataPath);
            group.set(L"source_defects", config.defectsPath);
            const auto reportPath = outputPath(config, L"run.json");
            group.set(L"run_report", reportPath);
            rg::JsonDocument report;
            report.parse(L"{\"views\":[]}");
            auto root = report.root();
            root.set(L"status", L"running");
            root.set(L"method", methodName);
            root.set(L"volume_id", config.volumeId);
            root.set(L"rotation_axis", config.rotationAxis);
            root.set(L"photons", static_cast<INT64>(config.photons));
            root.set(L"source_data_generation_directory", config.dataGenerationDirectory);
            if (!config.preprocessingDirectory.empty())
                root.set(L"source_preprocessing_directory", config.preprocessingDirectory);
            root.set(L"model_path", config.modelPath);
            root.set(L"model_load_ms", modelLoadMs);
            root.set(L"volume_threshold", config.volumeThreshold);
            recordReconstructionSettings(root, config);
            root.set(L"normalization", normalizationFormula);
            report.save(reportPath);
            dataset.save(datasetPath);
            std::unique_ptr<Fusion> fusion;
            if (detecting)
                fusion = std::make_unique<Fusion>(config);
            double inferenceTotal = 0, integrationTotal = 0;
            size_t groupInferredViews = 0, groupZeroScoreViews = 0;
            for (unsigned int index = 0; index < config.views.size(); ++index)
            {
                const auto& view = config.views[index];
                const auto image = loadXray(view.imagePath, config);
                auto entry = root.child(L"views").append();
                entry.set(L"view_index", static_cast<INT32>(view.viewIndex));
                entry.set(L"image", view.imagePath);
                if (!config.preprocessingDirectory.empty())
                    entry.set(L"source_capture_image", view.sourceImagePath);
                entry.set(L"gantry_angle_deg", view.gantryAngleScalarDeg);
                entry.set(L"scan_z_mm", view.scanZMm);
                entry.set(L"rotation_axis", config.rotationAxis);
                entry.set(L"has_defect_annotations", view.hasDefectAnnotations);
                if (view.hasDefectAnnotations)
                    entry.set(L"defects_path", view.annotationsPath);
                if (detecting)
                {
                    double inferenceMs = 0;
                    float imageScore = -1;
                    RgImage2fPtr score;
                    if (byAngle)
                    {
                        const auto& cached = anglePredictions.groups.at(groupIndex).at(index);
                        score = cached.score;
                        inferenceMs = cached.inferenceMs;
                        imageScore = cached.imageScore;
                        const auto& model = angleModels.at(cached.modelIndex);
                        entry.set(L"model_path", model.modelPath);
                        entry.set(L"model_angle_deg", model.angleDeg);
                    }
                    else
                        score = inference->predict(image.get(), inferenceMs, imageScore);
                    if (!byAngle)
                        ++inferredViews;
                    ++groupInferredViews;
                    rg::Stopwatch timer(true);
                    fusion->accumulate(score.get(), index);
                    ++backprojectedViews;
                    entry.set(L"backprojection_included", true);
                    entry.set(L"additional_2d_threshold_applied", false);
                    const auto pixels = score->download();
                    const auto nonzero =
                        std::count_if(pixels.begin(), pixels.end(), [](float value) { return value > 0; });
                    entry.set(L"foreground_pixels", static_cast<INT64>(nonzero));
                    if (nonzero == 0)
                    {
                        ++zeroScoreViews;
                        ++groupZeroScoreViews;
                    }
                    const double integrationMs = timer.getElapsedMilliSeconds();
                    integrationTotal += integrationMs;
                    inferenceTotal += inferenceMs;
                    const auto scorePath = outputPath(config, rg::format(L"view_%04u/score.tiff", view.viewIndex));
                    rgSaveImage(scorePath, score);
                    entry.set(L"score_image", scorePath);
                    entry.set(L"inference_ms", inferenceMs);
                    entry.set(L"backprojection_ms", integrationMs);
                    if (imageScore >= 0)
                        entry.set(L"anomaly_score", imageScore);
                }
                report.save(reportPath);
                if (detecting && ((index + 1) % 6 == 0 || index + 1 == config.views.size()))
                    std::wcout << L"  Backprojected " << (index + 1) << L"/" << config.views.size() << L" views\n"
                               << std::flush;
            }
            if (fusion)
            {
                if (groupInferredViews != config.views.size() || fusion->accumulatedViews() != groupInferredViews)
                    throw rg::Exception(L"Every inferred source view must be backprojected exactly once.");
                group.set(L"inferred_views", static_cast<INT64>(groupInferredViews));
                group.set(L"source_views_expected", static_cast<INT64>(config.views.size()));
                group.set(L"zero_score_views_backprojected", static_cast<INT64>(groupZeroScoreViews));
                group.set(L"backprojected_views", static_cast<INT64>(fusion->accumulatedViews()));
                group.set(L"signal_backprojection_calls", static_cast<INT64>(fusion->accumulatedViews()));
                group.set(L"coverage_backprojection_calls", static_cast<INT64>(fusion->accumulatedViews()));
                group.set(L"additional_2d_threshold_applied", false);
                root.set(L"inferred_views", static_cast<INT64>(groupInferredViews));
                root.set(L"backprojected_views", static_cast<INT64>(fusion->accumulatedViews()));
                root.set(L"additional_2d_threshold_applied", false);
                const bool normalizedOnly = config.reconstructionOutput == L"normalized_volume";
                rg::Stopwatch timer(true);
                fusion->finalize(!normalizedOnly);
                integrationTotal += timer.getElapsedMilliSeconds();
                recordReconstructionSettings(group, config);
                group.set(L"result_stage", config.reconstructionOutput);
                group.set(L"threshold_applied", !normalizedOnly);
                group.set(L"clamp_applied", !normalizedOnly);
                group.set(L"normalization", normalizationFormula);
                root.set(L"result_stage", config.reconstructionOutput);
                root.set(L"threshold_applied", !normalizedOnly);
                root.set(L"clamp_applied", !normalizedOnly);
                if (normalizedOnly)
                {
                    writeVolume(config, fusion->scoreVolume().get(), L"normalized_volume", L"normalized_volume", false,
                                false);
                    writeVolume(config, fusion->coverageVolume().get(), L"normalization_coverage",
                                L"normalization_coverage", false, false);
                    for (auto node : {root, group})
                    {
                        node.set(L"normalized_volume", outputPath(config, L"normalized_volume.raw"));
                        node.set(L"normalized_volume_metadata", outputPath(config, L"normalized_volume.json"));
                        node.set(L"normalization_coverage", outputPath(config, L"normalization_coverage.raw"));
                        node.set(L"normalization_coverage_metadata",
                                 outputPath(config, L"normalization_coverage.json"));
                    }
                }
                else
                {
                    writeVolume(config, fusion->scoreVolume().get(), L"fused_score", L"clamped_normalized_volume",
                                false, true);
                    writeVolume(config, fusion->maskVolume().get(), L"fused_mask", L"detection_mask", true, true);
                    group.set(L"fused_score", outputPath(config, L"fused_score.raw"));
                    group.set(L"fused_mask", outputPath(config, L"fused_mask.raw"));
                    group.set(L"fused_volume_metadata", outputPath(config, L"fused_mask.json"));
                    for (unsigned int index = 0; index < config.views.size(); ++index)
                    {
                        rg::Stopwatch projectionTimer(true);
                        const auto mask = fusion->reproject(index);
                        const double projectionMs = projectionTimer.getElapsedMilliSeconds();
                        integrationTotal += projectionMs;
                        const auto maskPath =
                            outputPath(config, rg::format(L"view_%04u/detection.png", config.views[index].viewIndex));
                        rgSaveImage(maskPath, mask);
                        auto entry = root.child(L"views").at(static_cast<int>(index));
                        entry.set(L"detection_mask", maskPath);
                        entry.set(L"forward_projection_ms", projectionMs);
                    }
                }
                root.set(L"inference_total_ms", inferenceTotal);
                root.set(L"inference_mean_ms", inferenceTotal / config.views.size());
                root.set(L"fusion_and_projection_total_ms", integrationTotal);
            }
            root.set(L"model_grouping", config.modelGrouping);
            if (byAngle)
                root.set(L"angle_group_period_deg", config.angleGroupPeriodDeg);
            root.set(L"status", detecting ? L"complete" : L"validated");
            report.save(reportPath);
            for (const auto& view : root.child(L"views").children())
            {
                auto entry = group.touch(L"views").append();
                entry.set(L"view_index", view.value(L"view_index", 0));
                entry.set(L"gantry_angle_deg", view.value(L"gantry_angle_deg", 0.0f));
                entry.set(L"scan_z_mm", view.value(L"scan_z_mm", 0.0));
                entry.set(L"image", view.value(L"image", L""));
                entry.set(L"has_defect_annotations", view.value(L"has_defect_annotations", false));
                for (const auto* key : {L"score_image", L"detection_mask", L"defects_path"})
                    if (view.has(key))
                        entry.set(key, view.value(key, L""));
                if (detecting)
                {
                    entry.set(L"backprojection_included", view.value(L"backprojection_included", false));
                    entry.set(L"additional_2d_threshold_applied", false);
                    entry.set(L"foreground_pixels", view.value(L"foreground_pixels", static_cast<INT64>(0)));
                }
                if (view.has(L"model_path"))
                {
                    entry.set(L"model_path", view.value(L"model_path", L""));
                    entry.set(L"model_angle_deg", view.value(L"model_angle_deg", 0.0));
                }
            }
            group.set(L"status", detecting ? L"complete" : L"validated");
            datasetRoot.set(L"groups_completed", static_cast<INT64>(groupIndex + 1));
            datasetRoot.set(L"inferred_views", static_cast<INT64>(inferredViews));
            datasetRoot.set(L"backprojected_views", static_cast<INT64>(backprojectedViews));
            datasetRoot.set(L"zero_score_views_backprojected", static_cast<INT64>(zeroScoreViews));
            dataset.save(datasetPath);
            activeGroup = -1;
            std::wcout << L"Group " << (groupIndex + 1) << L"/" << configs.size() << L": " << config.volumeId.c_str()
                       << L", " << config.photons << L" photons\n";
        }
        if (detecting && (inferredViews != sourceViews || backprojectedViews != sourceViews))
            throw rg::Exception(L"Inference/backprojection counts do not match the complete source dataset.");
        datasetRoot.set(L"status", detecting ? L"complete" : L"validated");
        dataset.save(datasetPath);
        if (detecting)
            publishLatestRun(outputRoot, directory);
        else
            std::wcout << L"Input validation completed. Use execution_mode: train_infer to train and detect.\n";
        std::wcout << L"Saved results: " << directory.c_str() << L"\n";
        return 0;
    }
    catch (const rg::Exception& error)
    {
        saveFailure(dataset, datasetPath, activeGroup, error.getDescription());
        std::wcerr << L"Error: " << error.getDescription().c_str() << L"\n";
    }
    catch (const std::exception& error)
    {
        saveFailure(dataset, datasetPath, activeGroup, rg::String(error.what()));
        std::cerr << "Error: " << error.what() << '\n';
    }
    return 1;
}
} // namespace xray
