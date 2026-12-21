#include "AngleTraining.h"
#include "Inference.h"
#include "TrainingData.h"
#include "TrainingEngine.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <map>
#include <set>
#include <tuple>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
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

rg::String utcNow()
{
    SYSTEMTIME time{};
    GetSystemTime(&time);
    return rg::format(L"%04u-%02u-%02uT%02u:%02u:%02u.%03uZ", time.wYear, time.wMonth, time.wDay, time.wHour,
                      time.wMinute, time.wSecond, time.wMilliseconds);
}

void saveManifest(const rg::JsonDocument& document, const rg::String& path)
{
    const auto temporary = path + L".tmp";
    document.save(temporary);
    require(MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0,
            L"Cannot atomically save the angle-model manifest.");
}

using VolumeSplits = std::map<rg::String, rg::String>;

VolumeSplits readVolumeSplits(const rg::String& datasetPath, Method method)
{
    rg::JsonDocument document;
    require(document.load(datasetPath), L"Cannot inspect an angle learning dataset.");
    const auto root = document.root();
    require(root.value(L"status", L"") == L"complete" &&
                root.value(L"method", L"") == (method == Method::Anomaly ? L"anc" : L"seg") &&
                root.value(L"split_unit", L"") == L"whole_volume" && root.value(L"independent_volume_holdout", false),
            L"Angle-specific models require method-matched independent whole-volume training/validation/test splits.");
    const auto samples = root.child(L"samples");
    require(samples.isArray() && samples.numChildren() > 0, L"An angle learning dataset has no samples.");
    VolumeSplits memberships;
    for (const auto& sample : samples.children())
    {
        const auto volume = sample.value(L"volume_id", L"");
        const auto split = sample.value(L"split", L"");
        require(!volume.empty() && (split == L"train" || split == L"valid" || split == L"test"),
                L"An angle learning sample has an invalid volume/split identity.");
        const auto inserted = memberships.emplace(volume, split);
        require(inserted.second || inserted.first->second == split,
                L"An angle learning dataset leaks a volume between learning and held-out splits.");
    }
    return memberships;
}

void savePreparationReport(const rg::String& path, const rg::String& datasetPath, double angle, double periodDeg,
                           const wchar_t* status)
{
    rg::JsonDocument report;
    report.root().set(L"status", status);
    report.root().set(L"model_grouping", L"gantry_angle");
    report.root().set(L"angle_group_period_deg", periodDeg);
    report.root().set(L"gantry_angle_deg", angle);
    report.root().set(L"training_dataset", datasetPath);
    report.save(path);
}

void markPreparationFailed(const rg::String& path, const rg::String& error)
{
    rg::JsonDocument report;
    if (report.load(path) && report.root().value(L"status", L"") == L"preparing")
    {
        report.root().set(L"status", L"failed");
        report.root().set(L"error", error);
        report.save(path);
    }
}
} // namespace

std::vector<AngleModel> trainAngleModels(const std::vector<Config>& configs, Method method,
                                         const rg::String& runDirectory, bool prepareOnly)
{
    require(!configs.empty(), L"Cannot prepare angle models from an empty acquisition dataset.");
    const auto periodDeg = configs.front().angleGroupPeriodDeg;
    const auto trainingDirectory = rg::String(rg::FilePath::join(runDirectory, L"training"));
    require(rg::Directory::ensureExists(trainingDirectory), L"Cannot create the angle training directory.");
    const auto manifestPath = rg::String(rg::FilePath::join(trainingDirectory, L"angle_models.json"));
    rg::JsonDocument manifest;
    manifest.parse(L"{\"models\":[]}");
    auto root = manifest.root();
    root.set(L"status", L"running");
    root.set(L"method", method == Method::Anomaly ? L"method1_anomaly" : L"method2_segmentation");
    root.set(L"model_grouping", L"gantry_angle");
    root.set(L"angle_group_period_deg", periodDeg);
    root.set(L"execution_mode", prepareOnly ? L"train_prepare" : L"train_infer");
    root.set(L"source_data_generation_directory", configs.front().dataGenerationDirectory);
    root.set(L"source_dataset", configs.front().datasetManifestPath);
    if (!configs.front().preprocessingDirectory.empty())
    {
        root.set(L"source_preprocessing_directory", configs.front().preprocessingDirectory);
        root.set(L"source_preprocessing_dataset", configs.front().preprocessingManifestPath);
    }
    root.set(L"seed", static_cast<INT64>(configs.front().training.seed));
    root.set(L"volume_split_policy", L"identical whole-volume memberships across all angle learning datasets");
    root.set(L"started_at", utcNow());
    root.set(L"models_prepared", static_cast<INT64>(0));
    root.set(L"models_completed", static_cast<INT64>(0));
    const auto started = std::chrono::steady_clock::now();
    int activeModel = -1;
    auto save = [&]() {
        root.set(L"updated_at", utcNow());
        root.set(L"elapsed_seconds", std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count());
        saveManifest(manifest, manifestPath);
    };
    save();

    std::vector<AngleModel> models;
    try
    {
        std::set<double> angles;
        std::set<std::tuple<rg::String, size_t, unsigned int>> identities;
        size_t sourceViews = 0;
        for (const auto& config : configs)
        {
            require(config.training.seed == configs.front().training.seed,
                    L"Angle learning groups must use the same volume-split seed.");
            require(config.angleGroupPeriodDeg == periodDeg, L"Angle learning groups must use the same angle period.");
            for (const auto& view : config.views)
            {
                require(identities.emplace(config.volumeId, config.photons, view.viewIndex).second,
                        L"Angle training source views have duplicate volume/photon/view identities.");
                angles.insert(normalizedModelAngle(view.gantryAngleScalarDeg, periodDeg));
                ++sourceViews;
            }
        }
        require(!angles.empty(), L"The acquisition dataset has no angles for angle-specific training.");
        for (const auto angle : angles)
        {
            const auto directory =
                rg::String(rg::FilePath::join(trainingDirectory, rg::format(L"angle_%04zu", models.size())));
            models.push_back({angle, L"", directory});
        }
        root.set(L"source_views", static_cast<INT64>(sourceViews));
        root.set(L"models_expected", static_cast<INT64>(models.size()));
        std::vector<std::vector<Config>> selected(models.size());
        size_t assignedViews = 0;
        for (const auto& config : configs)
        {
            std::vector<std::vector<View>> angleViews(models.size());
            for (const auto& view : config.views)
            {
                const auto model = selectAngleModel(models, view.gantryAngleScalarDeg, periodDeg);
                require(model < models.size(), L"An acquisition view has no angle model.");
                angleViews[model].push_back(view);
                ++assignedViews;
            }
            for (size_t model = 0; model < models.size(); ++model)
                if (!angleViews[model].empty())
                {
                    auto angleConfig = config;
                    angleConfig.views = std::move(angleViews[model]);
                    selected[model].push_back(std::move(angleConfig));
                }
        }
        require(assignedViews == sourceViews, L"Angle training did not assign every source view exactly once.");
        for (size_t model = 0; model < models.size(); ++model)
        {
            require(!selected[model].empty(), L"An angle model has no source acquisitions.");
            const auto& directory = models[model].trainingDirectory;
            auto entry = root.child(L"models").append();
            entry.set(L"status", L"pending");
            entry.set(L"gantry_angle_deg", models[model].angleDeg);
            entry.set(L"training_directory", directory);
            entry.set(L"training_dataset", rg::FilePath::join(directory, L"dataset.json"));
            entry.set(L"training_report", rg::FilePath::join(directory, L"training.json"));
            entry.set(L"task_directory", rg::FilePath::join(directory, L"task"));
            entry.set(L"model_path", L"");
            entry.set(L"predictor_path", rg::FilePath::join(directory, L"model.nrpd"));
            size_t count = 0;
            for (const auto& config : selected[model])
                count += config.views.size();
            entry.set(L"source_views", static_cast<INT64>(count));
        }
        save();

        VolumeSplits referenceSplits;
        std::vector<TrainingData> preparedDatasets;
        preparedDatasets.reserve(models.size());
        for (size_t model = 0; model < models.size(); ++model)
        {
            activeModel = static_cast<int>(model);
            auto entry = root.child(L"models").at(activeModel);
            const auto& directory = models[model].trainingDirectory;
            require(rg::Directory::ensureExists(directory), L"Cannot create an angle model training directory.");
            const auto reportPath = rg::String(rg::FilePath::join(directory, L"training.json"));
            const auto datasetPath = rg::String(rg::FilePath::join(directory, L"dataset.json"));
            std::wcout << L"Angle model " << model + 1 << L"/" << models.size() << L": " << models[model].angleDeg
                       << L" deg\n";
            entry.set(L"status", L"preparing");
            savePreparationReport(reportPath, datasetPath, models[model].angleDeg, periodDeg, L"preparing");
            save();
            const auto prepared = prepareTrainingData(selected[model], method, directory);
            const auto splits = readVolumeSplits(prepared.reportPath, method);
            if (model == 0)
                referenceSplits = splits;
            else
                require(splits == referenceSplits,
                        L"Angle learning datasets have different volume holdouts; use complete matching angle series.");
            entry.set(L"independent_volume_holdout", true);
            entry.set(L"same_volume_splits", true);
            preparedDatasets.push_back(prepared);
            root.set(L"models_prepared", static_cast<INT64>(model + 1));
            entry.set(L"status", L"prepared");
            savePreparationReport(reportPath, prepared.reportPath, models[model].angleDeg, periodDeg, L"prepared");
            save();
        }

        // Validate every angle and its holdouts before submitting any training task.
        if (!prepareOnly)
            for (size_t model = 0; model < models.size(); ++model)
            {
                activeModel = static_cast<int>(model);
                auto entry = root.child(L"models").at(activeModel);
                const auto& directory = models[model].trainingDirectory;
                const auto reportPath = rg::String(rg::FilePath::join(directory, L"training.json"));
                entry.set(L"status", L"training");
                std::wcout << L"Training angle model " << model + 1 << L"/" << models.size() << L": "
                           << models[model].angleDeg << L" deg\n";
                save();
                const auto trained =
                    trainModel(selected[model].front(), method, preparedDatasets[model].taskDirectory, directory);
                entry.set(L"trained_model_path", trained);
                entry.set(L"status", L"exporting_predictor");
                save();
                const auto predictorPath = rg::String(rg::FilePath::join(directory, L"model.nrpd"));
                auto predictorConfig = selected[model].front();
                predictorConfig.modelPath = trained;
                {
                    Inference predictor(predictorConfig, method);
                    predictor.savePredictor(predictorPath);
                }
                rg::JsonDocument trainingReport;
                require(trainingReport.load(reportPath) && trainingReport.root().value(L"status", L"") == L"complete",
                        L"Cannot update a completed angle training report after predictor export.");
                trainingReport.root().touch(L"artifacts").set(L"predictor", predictorPath);
                trainingReport.root().set(L"model_grouping", L"gantry_angle");
                trainingReport.root().set(L"angle_group_period_deg", periodDeg);
                trainingReport.root().set(L"gantry_angle_deg", models[model].angleDeg);
                trainingReport.save(reportPath);
                models[model].modelPath = predictorPath;
                entry.set(L"model_path", predictorPath);
                entry.set(L"status", L"complete");
                root.set(L"models_completed", static_cast<INT64>(model + 1));
                save();
            }
        activeModel = -1;
        root.set(L"status", prepareOnly ? L"prepared" : L"complete");
        root.set(L"same_volume_splits", true);
        root.set(L"independent_volume_holdout", true);
        root.set(L"finished_at", utcNow());
        save();
        return models;
    }
    catch (const rg::Exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        root.set(L"finished_at", utcNow());
        if (activeModel >= 0)
        {
            auto entry = root.child(L"models").at(activeModel);
            entry.set(L"status", L"failed");
            entry.set(L"error", error.getDescription());
            markPreparationFailed(
                rg::FilePath::join(models[static_cast<size_t>(activeModel)].trainingDirectory, L"training.json"),
                error.getDescription());
        }
        save();
        throw;
    }
    catch (const std::exception& error)
    {
        const auto description = rg::String(error.what());
        root.set(L"status", L"failed");
        root.set(L"error", description);
        root.set(L"finished_at", utcNow());
        if (activeModel >= 0)
        {
            auto entry = root.child(L"models").at(activeModel);
            entry.set(L"status", L"failed");
            entry.set(L"error", description);
            markPreparationFailed(
                rg::FilePath::join(models[static_cast<size_t>(activeModel)].trainingDirectory, L"training.json"),
                description);
        }
        save();
        throw;
    }
}
} // namespace xray
