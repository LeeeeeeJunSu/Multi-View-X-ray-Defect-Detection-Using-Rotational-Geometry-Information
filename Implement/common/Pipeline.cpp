#include "Pipeline.h"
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

void writeVolume(const Config& config, RgImage3f* volume, const wchar_t* name)
{
    const auto rawPath = outputPath(config, rg::String(name) + L".raw");
    volume->save(L"%ls", rawPath.c_str());
    rg::JsonDocument metadata;
    auto root = metadata.root();
    root.set(L"dtype", L"float32");
    root.set(L"byte_order", L"little_endian");
    root.set(L"axis_order", L"x-fastest, then y, then z");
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
        dataset.save(datasetPath);
        rg::JsonDocument configCopy;
        if (!configCopy.load(configPath))
            throw rg::Exception(L"Cannot archive the method configuration.");
        configCopy.root().set(L"data_generation_directory", configs.front().dataGenerationDirectory);
        configCopy.root().set(L"model_path", configs.front().modelPath);
        configCopy.root().set(L"output_directory", outputRoot);
        configCopy.root().set(L"execution_mode", configs.front().executionMode);
        configCopy.root().set(L"projection_image", configs.front().projectionImage);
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
        if (training)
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
        if (configs.front().executionMode == L"infer" || configs.front().executionMode == L"train_infer")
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
            root.set(L"normalization", L"backprojection sum / backprojection of ones; uncovered voxels = 0");
            report.save(reportPath);
            dataset.save(datasetPath);
            std::unique_ptr<Fusion> fusion;
            if (inference)
                fusion = std::make_unique<Fusion>(config);
            double inferenceTotal = 0, integrationTotal = 0;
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
                if (inference)
                {
                    double inferenceMs = 0;
                    float imageScore = -1;
                    const auto score = inference->predict(image.get(), inferenceMs, imageScore);
                    rg::Stopwatch timer(true);
                    fusion->accumulate(score.get(), index);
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
            }
            if (fusion)
            {
                rg::Stopwatch timer(true);
                fusion->finalize();
                integrationTotal += timer.getElapsedMilliSeconds();
                writeVolume(config, fusion->scoreVolume().get(), L"fused_score");
                writeVolume(config, fusion->maskVolume().get(), L"fused_mask");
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
                root.set(L"inference_total_ms", inferenceTotal);
                root.set(L"inference_mean_ms", inferenceTotal / config.views.size());
                root.set(L"fusion_and_projection_total_ms", integrationTotal);
            }
            root.set(L"status", inference ? L"complete" : L"validated");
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
            }
            group.set(L"status", inference ? L"complete" : L"validated");
            datasetRoot.set(L"groups_completed", static_cast<INT64>(groupIndex + 1));
            dataset.save(datasetPath);
            activeGroup = -1;
            std::wcout << L"Group " << (groupIndex + 1) << L"/" << configs.size() << L": " << config.volumeId.c_str()
                       << L", " << config.photons << L" photons\n";
        }
        datasetRoot.set(L"status", inference ? L"complete" : L"validated");
        dataset.save(datasetPath);
        if (inference)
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
