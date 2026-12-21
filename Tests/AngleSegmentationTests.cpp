#include "AngleInference.h"
#include "AngleTraining.h"
#include "TrainingData.h"
#include <map>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace
{
void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

using Memberships = std::map<rg::String, rg::String>;

Memberships memberships(const rg::String& path, int expectedSamples)
{
    rg::JsonDocument document;
    check(document.load(path), L"Missing angle SEG learning dataset.");
    const auto root = document.root();
    check(root.value(L"method", L"") == L"seg" && root.value(L"split_unit", L"") == L"whole_volume" &&
              root.value(L"independent_volume_holdout", false),
          L"Angle SEG did not prepare segmentation labels with independent volume holdouts.");
    check(root.child(L"samples").numChildren() == expectedSamples, L"Angle SEG omitted a source view.");
    Memberships result;
    for (const auto& sample : root.child(L"samples").children())
    {
        const auto inserted = result.emplace(sample.value(L"volume_id", L""), sample.value(L"split", L""));
        check(inserted.second || inserted.first->second == sample.value(L"split", L""),
              L"Angle SEG split the same volume between partitions.");
    }
    return result;
}

xray::Config fixture(const rg::String& root, unsigned int index)
{
    xray::Config config;
    config.executionMode = L"train_prepare";
    config.modelGrouping = L"gantry_angle";
    config.volumeId = rg::format(L"volume_%04u", index);
    config.width = config.height = 16;
    config.volumeSize = {21, 21, 21};
    config.voxelSpacingMm = {1, 1, 1};
    config.pixelPitchMm = {1, 1};
    config.inputMin = 0;
    config.inputMax = 1;
    config.sodMm = 100;
    config.sddMm = 150;
    config.photons = 100;
    config.defectClasses = {1};
    const auto directory = rg::String(rg::FilePath::join(root, config.volumeId));
    rg::Directory::ensureExists(directory);
    config.defectsPath = rg::FilePath::join(directory, L"defects.json");
    rg::JsonDocument defects;
    check(defects.parse(index < 50 ? L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[]}"
                                   : L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[{\"id\":\"d0\","
                                     L"\"shape\":\"sphere\",\"diameter_mm\":4,\"center_mm\":[0,0,0]}]}"),
          L"Cannot prepare angle SEG fixture annotations.");
    defects.save(config.defectsPath);
    auto image = RgImage2f::New(RgMemHost, rgSize2u(16, 16));
    image->fill(.5f);
    for (unsigned int viewIndex = 0; viewIndex < 2; ++viewIndex)
    {
        xray::View view;
        view.viewIndex = viewIndex;
        view.gantryAngleScalarDeg = viewIndex * 20.0f;
        view.hasDefectAnnotations = true;
        view.annotationsPath = config.defectsPath;
        view.imagePath = rg::FilePath::join(directory, rg::format(L"view_%u.tiff", viewIndex));
        rgSaveImage(view.imagePath, image);
        config.views.push_back(view);
    }
    return config;
}
} // namespace

void runAngleSegmentationTests(const rg::String& root)
{
    const auto directory = rg::String(rg::FilePath::join(root, L"angle_segmentation"));
    std::vector<xray::Config> configs;
    for (unsigned int index = 0; index < 100; ++index)
        configs.push_back(fixture(directory, index));
    xray::validateConfig(configs.front(), xray::Method::Segmentation);
    const auto baseline =
        xray::prepareTrainingData(configs, xray::Method::Segmentation, rg::FilePath::join(directory, L"all_views"));
    const auto reference = memberships(baseline.reportPath, 200);
    const auto runDirectory = rg::String(rg::FilePath::join(directory, L"by_angle"));
    const auto models = xray::trainAngleModels(configs, xray::Method::Segmentation, runDirectory, true);
    check(models.size() == 2, L"Angle SEG did not prepare one model per acquisition angle.");
    rg::JsonDocument manifest;
    check(manifest.load(rg::FilePath::join(runDirectory, L"training/angle_models.json")),
          L"Missing angle SEG model manifest.");
    const auto manifestRoot = manifest.root();
    check(manifestRoot.value(L"method", L"") == L"method2_segmentation" &&
              manifestRoot.value(L"status", L"") == L"prepared" && manifestRoot.value(L"source_views", 0) == 200 &&
              manifestRoot.value(L"models_prepared", 0) == 2 && manifestRoot.value(L"models_completed", -1) == 0,
          L"Angle SEG manifest has incorrect method, preparation state or total source coverage.");
    for (size_t index = 0; index < models.size(); ++index)
    {
        const auto path = rg::String(rg::FilePath::join(models[index].trainingDirectory, L"dataset.json"));
        check(memberships(path, 100) == reference, L"Angle SEG changed the original all-view whole-volume split.");
        rg::JsonDocument dataset;
        check(dataset.load(path), L"Missing prepared angle SEG dataset.");
        const auto splits = dataset.root().child(L"splits");
        check(splits.child(L"train").value(L"images", 0) == 60 && splits.child(L"valid").value(L"images", 0) == 20 &&
                  splits.child(L"test").value(L"images", 0) == 20 &&
                  splits.child(L"train").value(L"clean_volume_images", 0) == 30 &&
                  splits.child(L"train").value(L"defective_volume_images", 0) == 30,
              L"Angle SEG did not preserve the balanced 60/20/20 volume split.");
        for (const auto& sample : dataset.root().child(L"samples").children())
            check(sample.value(L"gantry_angle_deg", -1.0) == models[index].angleDeg,
                  L"Angle SEG assigned a view to the wrong angle model.");
        rg::JsonDocument labels;
        check(labels.load(rg::FilePath::join(models[index].trainingDirectory, L"task/label_train.json")) &&
                  labels.root().child(L"info").value(L"labelset_type", -1) == 2,
              L"Angle SEG generated an ANC labelset.");
    }

    auto duplicate = configs.front();
    duplicate.views.push_back(duplicate.views.front());
    const std::vector<xray::AngleModel> fakeModels{{0, duplicate.views.front().imagePath, L""},
                                                   {20, duplicate.views.back().imagePath, L""}};
    bool rejectedBeforePredictor = false;
    try
    {
        xray::prepareAnglePredictions({duplicate}, xray::Method::Segmentation, fakeModels);
    }
    catch (const rg::Exception& error)
    {
        rejectedBeforePredictor =
            error.getDescription() == L"Angle inference source views have duplicate volume/photon/view identities.";
    }
    check(rejectedBeforePredictor,
          L"Angle SEG prediction did not reject duplicate acquisitions before predictor load.");
}
