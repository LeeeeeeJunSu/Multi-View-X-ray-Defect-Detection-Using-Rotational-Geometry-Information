#include "Config.h"
#include "DatasetPaths.h"
#include "ImageInput.h"
#include "Inference.h"
#include "TrainingData.h"
#include "TrainingEngine.h"
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

void runTrainingGeometryTests(const rg::String& root);
void runAngleModelTests();
void runAngleSegmentationTests(const rg::String& root);

namespace
{
void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

xray::Config makeConfig(const rg::String& root, const wchar_t* id, bool normal)
{
    xray::Config config;
    config.volumeId = id;
    config.width = config.height = 16;
    config.inputMin = 0;
    config.inputMax = 1;
    config.pixelPitchMm = {1, 1};
    config.sodMm = 100;
    config.sddMm = 150;
    config.defectClasses = {1};
    config.photons = 100;
    const auto directory = rg::FilePath::join(root, id);
    rg::Directory::ensureExists(directory);
    config.defectsPath = rg::FilePath::join(directory, L"defects.json");
    rg::JsonDocument defects;
    check(defects.parse(normal ? L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[]}"
                               : L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[{\"id\":\"d0\","
                                 L"\"shape\":\"sphere\",\"diameter_mm\":4,\"center_mm\":[0,0,0]}]}"),
          L"Cannot build fixture annotations.");
    defects.save(config.defectsPath);
    auto image = RgImage2f::New(RgMemHost, rgSize2u(16, 16));
    for (unsigned int index = 0; index < 256; ++index)
        image->getDataPtr()[index] = static_cast<float>(index) / 255;
    for (unsigned int index = 0; index < 30; ++index)
    {
        xray::View view;
        view.imagePath = rg::FilePath::join(directory, rg::format(L"view_%u.tiff", index));
        view.viewIndex = index;
        view.gantryAngleScalarDeg = static_cast<float>(index * 12);
        view.hasDefectAnnotations = true;
        view.annotationsPath = config.defectsPath;
        rgSaveImage(view.imagePath, image);
        config.views.push_back(view);
    }
    return config;
}

void checkLabels(const xray::TrainingData& prepared, bool anomaly)
{
    std::set<int> seen;
    for (const auto* filename : {L"label_train.json", L"label_valid.json", L"label_test.json"})
    {
        rg::JsonDocument labels;
        check(labels.load(rg::FilePath::join(prepared.taskDirectory, filename)), L"Missing learning split.");
        check(labels.root().child(L"images").numChildren() >= 3, L"A learning split is too small.");
        for (const auto& image : labels.root().child(L"images").children())
            check(seen.insert(image.value(L"id", -1)).second, L"An image leaked across learning splits.");
        if (anomaly && rg::String(filename) == L"label_train.json")
            for (const auto& annotation : labels.root().child(L"annotations").children())
                check(annotation.value(L"category_id", -1) == 0, L"Anomaly training contains defective images.");
    }
}

void dataTests(const rg::String& root)
{
    const auto normal = makeConfig(root, L"normal", true);
    const auto defective = makeConfig(root, L"defective", false);
    auto image = RgImage2f::New(RgMemHost, rgSize2u(4, 1));
    const float values[]{-1, 0, 1, 2};
    image->upload(values);
    const auto bytes = xray::prepareInputImage(image.get(), normal)->download();
    check(bytes.size() == 4 && bytes[0] == 0 && bytes[1] == 0 && bytes[2] == 255 && bytes[3] == 255,
          L"Shared learning/inference preprocessing does not clamp correctly.");

    // Actual 1e9-photon normalized GGEMS images have this micro-energy scale.
    const float normalizedEnergy[]{6.7925e-7f, 1.2e-6f, 2.0e-6f, 3.18333e-6f};
    image->upload(normalizedEnergy);
    auto energyWindow = normal;
    energyWindow.inputMax = 6.4e-6f;
    const auto energyBytes = xray::prepareInputImage(image.get(), energyWindow)->download();
    check(energyBytes.size() == 4, L"Normalized GGEMS preprocessing changed the pixel count.");
    for (size_t index = 0; index < energyBytes.size(); ++index)
    {
        check(energyBytes[index] > 0 && energyBytes[index] < 255,
              L"Normalized GGEMS energy window erased or saturated the actual image range.");
        if (index)
            check(energyBytes[index - 1] < energyBytes[index],
                  L"Normalized GGEMS preprocessing lost distinct increasing energy values.");
    }
    energyWindow.inputMax = 0.02f;
    const auto erasedBytes = xray::prepareInputImage(image.get(), energyWindow)->download();
    check(erasedBytes.size() == 4, L"Legacy GGEMS preprocessing changed the pixel count.");
    for (const auto value : erasedBytes)
        check(value == 0, L"Legacy GGEMS energy window no longer reproduces the all-zero input regression.");

    bool rejected = false;
    try
    {
        xray::prepareTrainingData({defective}, xray::Method::Anomaly, rg::FilePath::join(root, L"no_normals"));
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"Anomaly learning accepted a dataset with no known normal volumes.");
    const auto anc =
        xray::prepareTrainingData({normal, defective}, xray::Method::Anomaly, rg::FilePath::join(root, L"anc"));
    checkLabels(anc, true);
    const auto seg =
        xray::prepareTrainingData({defective}, xray::Method::Segmentation, rg::FilePath::join(root, L"seg"));
    checkLabels(seg, false);
    auto unknown = normal;
    unknown.views.front().hasDefectAnnotations = false;
    rejected = false;
    try
    {
        xray::prepareTrainingData({unknown, defective}, xray::Method::Segmentation,
                                  rg::FilePath::join(root, L"unknown"));
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"Learning accepted an image with unknown annotation availability.");
}
} // namespace

int wmain(int argc, wchar_t** argv)
{
    const auto logDirectory = rg::FilePath::join(argc >= 2 ? argv[1] : L".", L"logs");
    rg::Directory::ensureExists(logDirectory);
    rg::InitOptions options;
    options.interactiveSession = false;
    options.logDirectory = logDirectory.c_str();
    rgInit(options);
    int result = 0;
    bool neuroInitialized = false;
    try
    {
        check(argc >= 2, L"Expected output directory.");
        if (argc == 4 && rg::String(argv[2]) == L"--predictor")
        {
            xray::Config config;
            config.modelPath = argv[3];
            config.defectClasses = {1};
            neuroInitialized = true;
            xray::Inference inference(config, xray::Method::Segmentation);
        }
        else if (argc == 4)
        {
            xray::Config config;
            config.training.enginePort = std::stoi(argv[2]);
            config.training.pollIntervalMs = 10;
            config.training.timeoutSeconds = 2;
            config.training.epochs = 1;
            const auto model = xray::trainModel(config, xray::Method::Segmentation, argv[3], argv[1]);
            check(rg::File::exists(model), L"Engine did not return the trained artifact.");
        }
        else
        {
            runAngleModelTests();
            const auto root = xray::createRunDirectory(argv[1]);
            dataTests(root);
            runTrainingGeometryTests(root);
            runAngleSegmentationTests(root);
        }
        std::wcout << L"Training checks passed.\n";
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L"\n";
        result = 1;
    }
    if (neuroInitialized)
        nrt::cleanup();
    rgExit();
    return result;
}
