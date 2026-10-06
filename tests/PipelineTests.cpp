#include "Config.h"
#include "Fusion.h"
#include "Inference.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <RigelCore/RgFilePath.h>

namespace
{
bool useGpu = false;
void check(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

template <typename F> void mustFail(F action)
{
    bool failed = false;
    try
    {
        action();
    }
    catch (const rg::Exception&)
    {
        failed = true;
    }
    check(failed, "Expected validation failure.");
}

xray::Config fixture()
{
    xray::Config config;
    config.modelPath = L"unused.nrpd";
    config.outputDirectory = L"unused";
    config.rigelGpu = useGpu;
    config.width = 32;
    config.height = 32;
    config.pixelPitchMm = {1, 1};
    config.volumeSize = {8, 8, 8};
    config.voxelSpacingMm = {1, 1, 1};
    config.sodMm = 100;
    config.sddMm = 200;
    config.defectClasses = {1};
    config.views = {{L"view0.tiff", {0, 0, 0}, {}, {}}, {L"view1.tiff", {0, 0, 90}, {}, {}}};
    return config;
}

void testConfig()
{
    const auto source = rg::String(XRAY_SOURCE_DIR);
    const auto anomaly =
        xray::loadConfig(source + L"/input/02_method_1/config.example.json", xray::Method::Anomaly, false);
    const auto segmentation =
        xray::loadConfig(source + L"/input/03_method_2/config.example.json", xray::Method::Segmentation, false);
    check(anomaly.views.size() == 3 && segmentation.defectClasses == std::vector<int>{1},
          "Example JSON configuration parsing failed.");
    auto config = fixture();
    xray::validateConfig(config, xray::Method::Segmentation, false);
    config.volumeThreshold = 0;
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly, false); });
    config = fixture();
    config.views.pop_back();
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly, false); });
    config = fixture();
    config.sddMm = 50;
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly, false); });
    config = fixture();
    config.defectClasses.clear();
    mustFail([&] { xray::validateConfig(config, xray::Method::Segmentation, false); });
    config = fixture();
    config.modelPath = L"model.net";
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly, false); });
    config = fixture();
    config.executionMode = L"unknown";
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly, false); });
    // Input validation can run with real example images before a predictor has been trained.
    config = fixture();
    config.executionMode = L"validate";
    config.views[0].imagePath = source + L"/input/02_method_1/view_0000.tiff";
    config.views[1].imagePath = source + L"/input/02_method_1/view_0001.tiff";
    xray::validateConfig(config, xray::Method::Anomaly);
    config.executionMode = L"infer";
    mustFail([&] { xray::validateConfig(config, xray::Method::Anomaly); });
    check(rg::FilePath::getAbsolutePath(xray::defaultConfigPath(xray::Method::Anomaly)) ==
              rg::FilePath::getAbsolutePath(source + L"/input/02_method_1/config.json"),
          "Method1 default config path changed.");
    check(rg::FilePath::getAbsolutePath(xray::defaultConfigPath(xray::Method::Segmentation)) ==
              rg::FilePath::getAbsolutePath(source + L"/input/03_method_2/config.json"),
          "Method2 default config path changed.");
}

void testCam()
{
    const unsigned char bgr[] = {255, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0};
    const auto score = xray::camToScoreMap(bgr, 4, 1, 0.8f)->download();
    check(std::abs(score[0]) < 0.001f, "Blue CAM must be cold.");
    check(std::abs(score[1] - 0.4f) < 0.001f, "Green CAM must be intermediate.");
    check(std::abs(score[2] - 0.8f) < 0.001f, "Red CAM must be hot and score-weighted.");
    check(score[3] == 0, "Black CAM must not create a false positive.");
}

void testContours()
{
    xray::Polygon outer;
    outer.contour = {rgPoint2f(1, 1), rgPoint2f(8, 1), rgPoint2f(8, 8), rgPoint2f(1, 8)};
    outer.holes = {{rgPoint2f(3, 3), rgPoint2f(6, 3), rgPoint2f(6, 6), rgPoint2f(3, 6)}};
    auto mask = xray::polygonsToMask(10, 10, {outer})->download();
    check(mask[2 * 10 + 2] == 1, "Contour interior must be filled.");
    check(mask[4 * 10 + 4] == 0, "Contour hole must remain empty.");
    check(mask[0] == 0 && mask[1 * 10 + 1] == 1, "Contour boundary or exterior incorrect.");
    xray::Polygon island;
    island.contour = {rgPoint2f(4, 4)};
    mask = xray::polygonsToMask(10, 10, {island, outer})->download();
    check(mask[4 * 10 + 4] == 1, "A hole must not erase another object.");
    mask = xray::polygonsToMask(10, 10, {})->download();
    check(std::all_of(mask.begin(), mask.end(), [](float value) { return value == 0; }),
          "No detected contours must yield an empty mask.");
}

void testFusion(float first, float second, float expected, bool positive)
{
    const auto config = fixture();
    xray::Fusion fusion(config);
    mustFail([&] { fusion.finalize(); });
    for (unsigned int view = 0; view < 2; ++view)
    {
        auto projection = fusion.createProjection(view);
        projection->fill(view == 0 ? first : second);
        fusion.accumulate(projection.get(), view);
    }
    fusion.finalize();
    const auto values = fusion.scoreVolume()->download();
    for (float value : values)
        check(std::isfinite(value) && std::abs(value - expected) < 0.03f,
              "Backprojection accumulation/normalization incorrect.");
    for (unsigned int view = 0; view < 2; ++view)
    {
        const auto projected = fusion.reproject(view)->download();
        check(std::all_of(projected.begin(), projected.end(),
                          [](unsigned char value) { return value == 0 || value == 255; }),
              "Exported binary detection masks must contain 0/255.");
        const bool any = std::any_of(projected.begin(), projected.end(), [](unsigned char value) { return value > 0; });
        check(any == positive, "Forward-projected detection mask incorrect.");
    }
    mustFail([&] { fusion.accumulate(fusion.createProjection(0).get(), 0); });
}

void testUncoveredVoxels()
{
    auto config = fixture();
    config.volumeCenterMm = {1000, 1000, 1000};
    xray::Fusion fusion(config);
    for (unsigned int view = 0; view < 2; ++view)
    {
        auto projection = fusion.createProjection(view);
        projection->fill(1);
        fusion.accumulate(projection.get(), view);
    }
    fusion.finalize();
    const auto values = fusion.scoreVolume()->download();
    check(std::all_of(values.begin(), values.end(), [](float value) { return std::isfinite(value) && value == 0; }),
          "Uncovered voxels must be finite zero.");
}
} // namespace

int main(int argc, char** argv)
{
    useGpu = argc == 2 && std::string(argv[1]) == "--gpu";
    bool initialized = false;
    try
    {
        rg::InitOptions options;
        options.interactiveSession = false;
        options.logDirectory = xray::outputPath(L"02_method_1", L"tests/logs").c_str();
        rgInit(options);
        initialized = true;
        testConfig();
        testCam();
        testContours();
        testFusion(0, 0, 0, false);
        testFusion(1, 1, 1, true);
        testFusion(0, 1, 0.5f, false);
        testUncoveredVoxels();
        rgExit();
        std::cout << "Config, CAM, contour holes/union, fusion, reprojection and uncovered-voxel tests passed.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        if (initialized)
            rgExit();
        std::cerr << error.what() << '\n';
        return 1;
    }
}
