#include "AngleInference.h"
#include "ImageInput.h"
#include "Inference.h"
#include <iostream>
#include <set>
#include <tuple>
#include <utility>
#include <RigelCore/RgFile.h>

namespace xray
{
namespace
{
void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

bool sameInferenceSettings(const Config& left, const Config& right)
{
    return left.neuroDevice == right.neuroDevice && left.inputChannels == right.inputChannels &&
           left.inputMin == right.inputMin && left.inputMax == right.inputMax &&
           left.defectClasses == right.defectClasses;
}
} // namespace

AnglePredictions prepareAnglePredictions(const std::vector<Config>& configs, Method method,
                                         const std::vector<AngleModel>& models)
{
    require(!configs.empty() && !models.empty(), L"Angle prediction requires source groups and angle models.");
    const auto periodDeg = configs.front().angleGroupPeriodDeg;

    // Resolve every acquisition before loading any predictor. The reverse lookup also
    // rejects model lists with duplicate/equivalent angles, including unused models.
    for (size_t index = 0; index < models.size(); ++index)
    {
        require(selectAngleModel(models, models[index].angleDeg, periodDeg) == index,
                L"Angle model definitions are duplicated or ambiguous.");
        require(!models[index].modelPath.empty() && rg::File::exists(models[index].modelPath),
                L"An angle model file is missing.");
    }

    using Acquisition = std::pair<size_t, size_t>;
    std::vector<std::vector<Acquisition>> byModel(models.size());
    AnglePredictions result;
    result.groups.resize(configs.size());
    result.modelLoadMs.resize(models.size(), 0);
    size_t totalViews = 0;
    std::set<std::tuple<rg::String, size_t, unsigned int>> identities;
    for (size_t groupIndex = 0; groupIndex < configs.size(); ++groupIndex)
    {
        const auto& config = configs[groupIndex];
        require(!config.views.empty(), L"Angle prediction received an empty source view group.");
        require(sameInferenceSettings(configs.front(), config) && config.angleGroupPeriodDeg == periodDeg,
                L"Angle source groups must share NeuroR device, preprocessing settings, and model angle period.");
        result.groups[groupIndex].resize(config.views.size());
        for (size_t viewIndex = 0; viewIndex < config.views.size(); ++viewIndex)
        {
            require(identities.emplace(config.volumeId, config.photons, config.views[viewIndex].viewIndex).second,
                    L"Angle inference source views have duplicate volume/photon/view identities.");
            const auto modelIndex = selectAngleModel(models, config.views[viewIndex].gantryAngleScalarDeg, periodDeg);
            require(modelIndex < models.size(), L"Angle model selection returned an invalid model index.");
            byModel[modelIndex].emplace_back(groupIndex, viewIndex);
            result.groups[groupIndex][viewIndex].modelIndex = modelIndex;
            ++totalViews;
        }
    }

    size_t completedViews = 0;
    for (size_t modelIndex = 0; modelIndex < models.size(); ++modelIndex)
    {
        const auto& acquisitions = byModel[modelIndex];
        if (acquisitions.empty())
            continue;
        std::wcout << L"Angle inference " << modelIndex + 1 << L"/" << models.size() << L": "
                   << normalizedModelAngle(models[modelIndex].angleDeg, periodDeg) << L" deg, " << acquisitions.size()
                   << L" source views" << std::endl;
        auto modelConfig = configs[acquisitions.front().first];
        modelConfig.modelPath = models[modelIndex].modelPath;
        // This scope releases the predictor before the next model is loaded.
        {
            rg::Stopwatch timer(true);
            Inference inference(modelConfig, method);
            result.modelLoadMs[modelIndex] = timer.getElapsedMilliSeconds();
            for (const auto& acquisition : acquisitions)
            {
                const auto groupIndex = acquisition.first, viewIndex = acquisition.second;
                const auto& config = configs[groupIndex];
                auto& cached = result.groups[groupIndex][viewIndex];
                require(!cached.score, L"A source view was selected for angle inference more than once.");
                const auto image = loadXray(config.views[viewIndex].imagePath, config);
                auto score = inference.predict(image.get(), cached.inferenceMs, cached.imageScore);
                require(score && score->Size[0] == config.width && score->Size[1] == config.height,
                        L"An angle predictor returned a score map with incorrect detector dimensions.");
                if (score->getMemType() != RgMemHost)
                {
                    auto host = RgImage2f::New(RgMemHost, score->getImageInfo());
                    const auto pixels = score->download();
                    host->upload(pixels.data());
                    score = host;
                }
                cached.score = score;
                ++completedViews;
            }
        }
        std::wcout << L"Angle inference cached " << completedViews << L"/" << totalViews << L" source views"
                   << std::endl;
    }

    require(completedViews == totalViews, L"Angle inference did not cover every source view.");
    for (const auto& group : result.groups)
        for (const auto& cached : group)
            require(cached.score && cached.score->getMemType() == RgMemHost,
                    L"Angle inference left a missing or non-host score map.");
    result.inferredViews = completedViews;
    return result;
}
} // namespace xray
