#include "Pipeline.h"
#include "Fusion.h"
#include "Inference.h"
#include "RuntimePaths.h"
#include <iostream>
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
    explicit Runtime(Method method)
    {
        rg::InitOptions options;
        options.interactiveSession = false;
        options.logDirectory = xray::outputPath(projectName(method), L"logs").c_str();
        rgInit(options);
    }
    ~Runtime()
    {
        rgExit();
    }
};

RgImage2fPtr loadXray(const rg::String& path, const Config& config)
{
    rg::BufferedImage2Ptr loaded;
    const auto extension = rg::makeLower(rg::FilePath::getFileExt(path));
    if (extension == L"dcm" || extension == L".dcm")
        loaded = rgLoadDicom(path, RgMemHost);
    else
        loaded = rgLoadImage(path, RgMemHost);
    if (!loaded || loaded->Size[0] != config.width || loaded->Size[1] != config.height)
        throw rg::Exception(
            L"Input image size does not match the detector. Cropping/resizing requires corrected geometry.");
    switch (loaded->getImageFormat())
    {
    case rg::ImageFormat::UnsignedChar:
    case rg::ImageFormat::UnsignedShort:
    case rg::ImageFormat::Short:
    case rg::ImageFormat::Float:
        break;
    default:
        throw rg::Exception(L"Use scalar uint8, uint16, int16, or float32 X-ray images.");
    }
    auto image = RgImage2f::New(RgMemHost, loaded->getImageInfo());
    image->castFrom(loaded.get());
    return image;
}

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
} // namespace

int run(int argc, wchar_t** argv, Method method)
{
    if (argc == 2 && rg::String(argv[1]) == L"--help")
    {
        std::wcout << L"Usage: " << (method == Method::Anomaly ? L"method1" : L"method2")
                   << L" [config.json] [--validate]\n"
                      L"No arguments: use input/<project>/config.json and its execution_mode.\n"
                      L"--validate checks images/geometry without requiring a trained predictor.\n";
        return 0;
    }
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
        auto config = loadConfig(configPath, method, false);
        if (validateOnly)
            config.executionMode = L"validate";
        validateConfig(config, method);
        std::wcout << L"Config: " << configPath.c_str() << L"\nMode: " << config.executionMode.c_str() << L"\n";
        if (config.executionMode == L"validate")
        {
            for (const auto& view : config.views)
                loadXray(view.imagePath, config);
            std::wcout << L"Configuration and detector image dimensions are valid.\n"
                          L"Predictor loading and inference were not performed. Set execution_mode to infer\n"
                          L"and provide a trained .nrpd model to run detection.\n";
            return 0;
        }
        rg::Stopwatch loadTimer(true);
        Inference inference(config, method);
        const double modelLoadMs = loadTimer.getElapsedMilliSeconds();
        Fusion fusion(config);
        rg::JsonDocument report;
        auto root = report.root();
        root.set(L"method", method == Method::Anomaly ? L"method1_anomaly" : L"method2_segmentation");
        root.set(L"model_path", config.modelPath);
        root.set(L"model_load_ms", modelLoadMs);
        root.set(L"volume_threshold", config.volumeThreshold);
        root.set(L"normalization", L"backprojection sum / backprojection of ones; uncovered voxels = 0");
        rg::JsonDocument configCopy;
        if (configCopy.load(configPath))
        {
            configCopy.root().set(L"model_path", config.modelPath);
            configCopy.root().set(L"output_directory", config.outputDirectory);
            for (int i = 0; i < static_cast<int>(config.views.size()); ++i)
                configCopy.root().child(L"views").at(i).set(L"image", config.views[i].imagePath);
            configCopy.save(outputPath(config, L"config.json"));
        }
        double inferenceTotal = 0, integrationTotal = 0;
        for (unsigned int i = 0; i < config.views.size(); ++i)
        {
            const auto image = loadXray(config.views[i].imagePath, config);
            double inferenceMs = 0;
            float imageScore = -1;
            const auto score = inference.predict(image.get(), inferenceMs, imageScore);
            rg::Stopwatch integrationTimer(true);
            fusion.accumulate(score.get(), i);
            const double integrationMs = integrationTimer.getElapsedMilliSeconds();
            integrationTotal += integrationMs;
            inferenceTotal += inferenceMs;
            const auto scorePath = outputPath(config, rg::format(L"view_%04u/score.tiff", i));
            rgSaveImage(scorePath, score);
            auto entry = root.touch(L"views").append();
            entry.set(L"index", static_cast<INT32>(i));
            entry.set(L"image", config.views[i].imagePath);
            entry.set(L"score_image", scorePath);
            entry.set(L"inference_ms", inferenceMs);
            entry.set(L"backprojection_ms", integrationMs);
            if (imageScore >= 0)
                entry.set(L"anomaly_score", imageScore);
            std::wcout << L"View " << (i + 1) << L"/" << config.views.size() << L" inferred and accumulated.\n";
        }
        rg::Stopwatch finalizeTimer(true);
        fusion.finalize();
        integrationTotal += finalizeTimer.getElapsedMilliSeconds();
        writeVolume(config, fusion.scoreVolume().get(), L"fused_score");
        writeVolume(config, fusion.maskVolume().get(), L"fused_mask");
        for (unsigned int i = 0; i < config.views.size(); ++i)
        {
            rg::Stopwatch projectionTimer(true);
            const auto mask = fusion.reproject(i);
            const double projectionMs = projectionTimer.getElapsedMilliSeconds();
            integrationTotal += projectionMs;
            // Fusion normalizes CPU/GPU binary output to 0/255.
            const auto maskPath = outputPath(config, rg::format(L"view_%04u/detection.png", i));
            rgSaveImage(maskPath, mask);
            auto entry = root.child(L"views").at(static_cast<int>(i));
            entry.set(L"detection_mask", maskPath);
            entry.set(L"forward_projection_ms", projectionMs);
        }
        root.set(L"inference_total_ms", inferenceTotal);
        root.set(L"inference_mean_ms", inferenceTotal / config.views.size());
        root.set(L"fusion_and_projection_total_ms", integrationTotal);
        report.save(outputPath(config, L"run.json"));
        std::wcout << L"Saved results: " << config.outputDirectory.c_str() << L"\n";
        return 0;
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << L"Error: " << error.getDescription().c_str() << L"\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << '\n';
    }
    return 1;
}
} // namespace xray
