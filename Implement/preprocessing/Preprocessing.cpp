#include "Preprocessing.h"
#include "DatasetPaths.h"
#include "RuntimePaths.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <tuple>
#include <vector>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelImageProcessing/RigelImageProcessing.h>
#include <RigelImageProcessing/RgImageAIE.h>

namespace xray::preprocessing
{
namespace
{
void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

rg::String resolve(const rg::String& parent, const rg::String& path)
{
    require(!path.empty(), L"A preprocessing input/output path is missing.");
    return rg::FilePath::getAbsolutePath(rg::FilePath::isAbsolute(path) ? path
                                                                        : rg::String(rg::FilePath::join(parent, path)));
}

rg::String pathKey(const rg::String& path)
{
    std::wstring value(rg::FilePath::getAbsolutePath(path).c_str());
    std::replace(value.begin(), value.end(), L'/', L'\\');
    if (value.rfind(L"\\\\?\\UNC\\", 0) == 0)
        value = L"\\\\" + value.substr(8);
    else if (value.rfind(L"\\\\?\\", 0) == 0)
        value = value.substr(4);
    while (value.size() > 3 && value.back() == L'\\')
        value.pop_back();
    return rg::makeLower(rg::String(value.c_str()));
}

bool samePath(const rg::String& a, const rg::String& b)
{
    return pathKey(a) == pathKey(b);
}

rg::JsonDocument readJson(const rg::String& path)
{
    rg::JsonDocument document;
    require(document.load(path) && document.root().isObject(), L"Cannot read a preprocessing/capture JSON document.");
    return document;
}

rg::String memberPath(const rg::JsonNode& node, const wchar_t* key, const rg::String& parent)
{
    return resolve(parent, node.value(key, L""));
}

INT64 integer(const rg::JsonNode& node, const wchar_t* key, INT64 minimum = 0)
{
    const auto value = node.value(key, static_cast<INT64>(-1));
    const double number = node.value(key, std::numeric_limits<double>::quiet_NaN());
    require(value >= minimum && std::isfinite(number) && number == static_cast<double>(value),
            L"Capture counts and indices must be valid integers.");
    return value;
}

double finite(const rg::JsonNode& node, const wchar_t* key)
{
    const auto value = node.value(key, std::numeric_limits<double>::quiet_NaN());
    require(std::isfinite(value), L"Capture/preprocessing parameters must contain finite numbers.");
    return value;
}

std::array<unsigned int, 2> dimensions(const rg::JsonNode& node, const wchar_t* key)
{
    const auto values = node.child(key);
    require(values.isArray() && values.numChildren() == 2, L"Detector dimensions must contain two integers.");
    std::array<unsigned int, 2> result{};
    for (int axis = 0; axis < 2; ++axis)
    {
        const double value = values.at(axis).as(std::numeric_limits<double>::quiet_NaN());
        require(std::isfinite(value) && value >= 1 && value <= 65536 && value == std::floor(value),
                L"Detector dimensions are invalid.");
        result[axis] = static_cast<unsigned int>(value);
    }
    return result;
}

std::array<double, 2> pitch(const rg::JsonNode& node)
{
    const auto values = node.child(L"pixel_pitch_mm");
    require(values.isArray() && values.numChildren() == 2, L"Detector pixel pitch is missing.");
    std::array<double, 2> result{};
    for (int axis = 0; axis < 2; ++axis)
    {
        result[axis] = values.at(axis).as(std::numeric_limits<double>::quiet_NaN());
        require(std::isfinite(result[axis]) && result[axis] > 0, L"Detector pixel pitch must be positive.");
    }
    return result;
}

bool close(double a, double b)
{
    return std::isfinite(a) && std::isfinite(b) && std::abs(a - b) <= 1e-6 * std::max({1.0, std::abs(a), std::abs(b)});
}

void setRange(rg::JsonNode node, const wchar_t* key, const std::array<double, 2>& range)
{
    node.removeChild(key);
    node.touch(key).append().assign(range[0]);
    node.touch(key).append().assign(range[1]);
}

void writeAie(rg::JsonNode node, const Settings& settings)
{
    node.set(L"gaussian_sigma", settings.gaussianSigma);
    node.set(L"contrast", settings.contrast);
    node.set(L"image_details", settings.imageDetails);
    node.set(L"contrast_enhance", settings.contrastEnhance);
}

void saveJson(const rg::JsonDocument& document, const rg::String& path)
{
    require(rg::Directory::ensureExists(rg::FilePath::getEnclosingDirectory(path)),
            L"Cannot create the preprocessing checkpoint directory.");
    const auto temporary = path + L".tmp";
    document.save(temporary);
    const auto file = CreateFileW(temporary.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                  FILE_ATTRIBUTE_NORMAL, nullptr);
    require(file != INVALID_HANDLE_VALUE, L"Cannot open the preprocessing checkpoint for durable commit.");
    const bool flushed = FlushFileBuffers(file) != FALSE;
    CloseHandle(file);
    require(flushed, L"Cannot flush the preprocessing checkpoint before committing it.");
    const auto deadline = GetTickCount64() + 3000;
    DWORD delay = 10;
    for (;;)
    {
        if (MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            return;
        const auto error = GetLastError();
        const auto now = GetTickCount64();
        if ((error != ERROR_ACCESS_DENIED && error != ERROR_SHARING_VIOLATION && error != ERROR_LOCK_VIOLATION) ||
            now >= deadline)
            throw rg::Exception(L"Cannot commit a preprocessing checkpoint after retrying temporary readers.");
        const auto remaining = deadline - now;
        Sleep(remaining < delay ? static_cast<DWORD>(remaining) : delay);
        delay = delay < 100 ? delay + 10 : 100;
    }
}

struct Volume
{
    rg::String id;
    rg::String configurationPath;
    rg::String volumePath;
    std::array<unsigned int, 2> size{};
    std::array<double, 2> pixelPitch{};
    bool annotated = false;
    unsigned int index = 0;
};

struct Projection
{
    rg::String imagePath;
    std::array<unsigned int, 2> size{};
    unsigned int volumeIndex = 0;
    unsigned int viewIndex = 0;
    INT64 photons = 0;
};

struct Dataset
{
    rg::String directory;
    rg::String manifestPath;
    rg::String projectionsPath;
    rg::JsonDocument manifest;
    rg::JsonDocument projections;
    std::vector<Projection> images;
};

Dataset loadDataset(const Settings& settings)
{
    Dataset dataset;
    dataset.directory = xray::resolveRunDirectory(settings.dataGenerationDirectory);
    require(!samePath(settings.outputRoot, dataset.directory) &&
                !samePath(settings.outputRoot, rg::FilePath::getEnclosingDirectory(dataset.directory)),
            L"Preprocessing output must use its own stage folder, separate from the capture dataset.");
    dataset.manifestPath = rg::FilePath::join(dataset.directory, L"dataset.json");
    dataset.manifest = readJson(dataset.manifestPath);
    const auto root = dataset.manifest.root();
    require(root.value(L"status", L"") == L"complete" && root.value(L"engine", L"") == L"RigelSim.GGEMS" &&
                root.value(L"stage", L"data_generation") == L"data_generation",
            L"Preprocessing requires a completed data_generation GGEMS run.");
    const auto expected = integer(root, L"acquisitions_expected", 1);
    require(integer(root, L"acquisitions_completed", 1) == expected, L"The capture dataset is incomplete.");
    dataset.projectionsPath = memberPath(root, L"projections_manifest", dataset.directory);
    dataset.projections = readJson(dataset.projectionsPath);
    require(dataset.projections.root().value(L"status", L"") == L"complete",
            L"The capture projection manifest is incomplete.");
    const auto images = dataset.projections.root().child(L"projections");
    const auto acquisitions = root.child(L"acquisitions");
    const auto volumeEntries = root.child(L"volumes");
    require(images.isArray() && acquisitions.isArray() && volumeEntries.isArray() && images.numChildren() == expected &&
                acquisitions.numChildren() == expected && volumeEntries.numChildren() > 0,
            L"Capture manifest counts disagree.");
    std::map<rg::String, Volume> volumes;
    unsigned int volumeIndex = 0;
    for (auto entry : volumeEntries.children())
    {
        Volume volume;
        volume.id = entry.value(L"id", L"");
        volume.index = volumeIndex++;
        require(!volume.id.empty(), L"A capture volume id is missing.");
        volume.configurationPath = memberPath(entry, L"configuration", dataset.directory);
        volume.volumePath = memberPath(entry, L"volume_path", dataset.directory);
        require(rg::File::exists(volume.volumePath), L"A captured RAW volume is missing.");
        const auto metadataPath = memberPath(entry, L"metadata_path", dataset.directory);
        readJson(metadataPath);
        auto config = readJson(volume.configurationPath);
        volume.size = dimensions(config.root().child(L"detector"), L"size");
        volume.pixelPitch = pitch(config.root().child(L"detector"));
        require(entry.has(L"has_defect_annotations"), L"Capture annotation availability is missing.");
        volume.annotated = entry.value(L"has_defect_annotations", false);
        if (volume.annotated)
            readJson(memberPath(entry, L"defects_path", dataset.directory));
        require(volumes.emplace(volume.id, volume).second, L"Duplicate capture volume id.");
    }
    std::map<rg::String, rg::JsonNode> acquisitionByJob;
    for (auto acquisition : acquisitions.children())
    {
        require(acquisition.value(L"status", L"") == L"complete", L"A source capture acquisition is incomplete.");
        require(
            acquisitionByJob.emplace(pathKey(memberPath(acquisition, L"job", dataset.directory)), acquisition).second,
            L"Duplicate capture acquisition job.");
    }
    const auto projectionParent = rg::FilePath::getEnclosingDirectory(dataset.projectionsPath);
    std::set<rg::String> sourceImages;
    std::set<rg::String> usedJobs;
    std::set<std::tuple<unsigned int, INT64, unsigned int>> scheduled;
    for (auto image : images.children())
    {
        require(image.value(L"status", L"") == L"complete", L"A capture projection is incomplete.");
        const auto volumeId = image.value(L"volume_id", L"");
        const auto found = volumes.find(volumeId);
        require(found != volumes.end(), L"A projection refers to an unknown capture volume.");
        const auto& volume = found->second;
        Projection projection;
        projection.volumeIndex = static_cast<unsigned int>(integer(image, L"volume_index"));
        projection.viewIndex = static_cast<unsigned int>(integer(image, L"view_index"));
        projection.photons = integer(image, L"photons", 1);
        require(projection.volumeIndex == volume.index &&
                    scheduled.emplace(projection.volumeIndex, projection.photons, projection.viewIndex).second,
                L"Capture projection indices are duplicated or inconsistent.");
        projection.size = volume.size;
        projection.imagePath = memberPath(image, settings.projectionImage.c_str(), projectionParent);
        require(sourceImages.insert(pathKey(projection.imagePath)).second, L"Two projections share one source image.");
        const auto jobPath = memberPath(image, L"job", projectionParent);
        const auto resultPath = memberPath(image, L"result", projectionParent);
        const auto jobKey = pathKey(jobPath);
        const auto acquisition = acquisitionByJob.find(jobKey);
        require(acquisition != acquisitionByJob.end() && usedJobs.insert(jobKey).second,
                L"The projection/acquisition job schedule disagrees.");
        require(acquisition->second.value(L"volume_id", L"") == volumeId &&
                    samePath(memberPath(acquisition->second, L"result", dataset.directory), resultPath),
                L"The projection and capture result provenance disagree.");
        require(image.has(L"has_defect_annotations") &&
                    image.value(L"has_defect_annotations", false) == volume.annotated,
                L"The projection annotation availability differs from its volume.");
        auto job = readJson(jobPath);
        auto result = readJson(resultPath);
        for (auto* document : {&job, &result})
        {
            const auto node = document->root();
            const auto parent = rg::FilePath::getEnclosingDirectory(document == &job ? jobPath : resultPath);
            require(node.value(L"volume_id", L"") == volumeId && integer(node, L"view_index") == projection.viewIndex &&
                        integer(node, L"photons", 1) == projection.photons &&
                        integer(node, L"random_seed") == integer(image, L"random_seed") &&
                        close(finite(node, L"gantry_angle_deg"), finite(image, L"gantry_angle_deg")) &&
                        close(node.value(L"scan_z_mm", 0.0), image.value(L"scan_z_mm", 0.0)) &&
                        node.value(L"rotation_axis", L"z") == image.value(L"rotation_axis", L"z") &&
                        samePath(memberPath(node, L"configuration", parent), volume.configurationPath) &&
                        samePath(memberPath(node, L"volume", parent), volume.volumePath),
                    L"The capture job/result differs from its projection metadata.");
            require(node.has(L"has_defect_annotations") &&
                        node.value(L"has_defect_annotations", false) == volume.annotated,
                    L"The job/result annotation availability differs from the capture volume.");
            if (volume.annotated)
                require(samePath(memberPath(node, L"defects_2d", parent),
                                 memberPath(image, L"defects_path", projectionParent)),
                        L"The source defect annotation paths disagree.");
        }
        const auto resultRoot = result.root();
        require(resultRoot.value(L"status", L"") == L"complete" &&
                    integer(resultRoot, L"actual_photons", 1) == projection.photons &&
                    dimensions(resultRoot, L"detector_size") == volume.size,
                L"The capture result is incomplete or detector dimensions differ.");
        const auto resultPitch = pitch(resultRoot);
        require(close(resultPitch[0], volume.pixelPitch[0]) && close(resultPitch[1], volume.pixelPitch[1]),
                L"The capture result pixel pitch differs from its configuration.");
        require(samePath(memberPath(resultRoot,
                                    settings.projectionImage == L"normalized_image_path" ? L"normalized_image"
                                                                                         : L"energy_image",
                                    rg::FilePath::getEnclosingDirectory(resultPath)),
                         projection.imagePath),
                L"The selected image path differs from the completed capture result.");
        if (volume.annotated)
        {
            auto annotations = readJson(memberPath(image, L"defects_path", projectionParent));
            require(annotations.root().child(L"defects").isArray(), L"Source 2D defect annotations are invalid.");
        }
        dataset.images.push_back(projection);
    }
    return dataset;
}

std::array<double, 2> imageRange(RgImage2f* image, bool nonnegative)
{
    require(image != nullptr, L"A preprocessing image is missing.");
    std::array<double, 2> range{std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity()};
    const auto pixels = image->download();
    require(!pixels.empty(), L"A preprocessing image is empty.");
    for (auto value : pixels)
    {
        require(std::isfinite(value) && (!nonnegative || value >= 0),
                L"A preprocessing image contains nonfinite or invalid energy values.");
        range[0] = std::min(range[0], static_cast<double>(value));
        range[1] = std::max(range[1], static_cast<double>(value));
    }
    return range;
}

RgImage2fPtr loadImage(const Projection& projection)
{
    const auto loaded = rgLoadImage(projection.imagePath, RgMemHost);
    require(loaded && loaded->Size[0] == projection.size[0] && loaded->Size[1] == projection.size[1],
            L"Capture image dimensions differ from the detector; preprocessing does not resize/crop.");
    switch (loaded->getImageFormat())
    {
    case rg::ImageFormat::UnsignedChar:
    case rg::ImageFormat::UnsignedShort:
    case rg::ImageFormat::Short:
    case rg::ImageFormat::Float:
        break;
    default:
        throw rg::Exception(L"Preprocessing requires scalar uint8, uint16, int16 or float32 images.");
    }
    auto result = RgImage2f::New(RgMemHost, loaded->getImageInfo());
    result->castFrom(loaded.get());
    return result;
}

void validateSettings(const Settings& settings)
{
    require(settings.executionMode == L"process" || settings.executionMode == L"validate",
            L"Preprocessing execution_mode must be process or validate.");
    require(settings.projectionImage == L"normalized_image_path" || settings.projectionImage == L"image_path",
            L"Preprocessing projection_image must select normalized_image_path or image_path.");
    require(settings.rigelDevice >= 0, L"rigel_device must be nonnegative.");
    require(std::isfinite(settings.gaussianSigma) && settings.gaussianSigma >= 0.5f && settings.gaussianSigma <= 3.0f &&
                std::isfinite(settings.contrast) && settings.contrast >= -1 && settings.contrast <= 1 &&
                std::isfinite(settings.imageDetails) && settings.imageDetails >= 0 && settings.imageDetails <= 1 &&
                std::isfinite(settings.contrastEnhance) && settings.contrastEnhance >= 0 &&
                settings.contrastEnhance <= 1,
            L"AIE parameters are outside their public SDK ranges.");
}
} // namespace

rg::String defaultConfigPath()
{
    return xray::inputPath(L"preprocessing", L"config.json");
}

Settings loadSettings(const rg::String& configPath)
{
    Settings settings;
    settings.configPath = rg::FilePath::getAbsolutePath(configPath);
    settings.configuration = readJson(settings.configPath);
    const auto root = settings.configuration.root();
    const auto parent = rg::FilePath::getEnclosingDirectory(settings.configPath);
    settings.executionMode = root.value(L"execution_mode", L"process");
    settings.dataGenerationDirectory = resolve(parent, root.value(L"data_generation_directory", L""));
    settings.outputRoot = resolve(parent, root.value(L"output_directory", L""));
    settings.projectionImage = root.value(L"projection_image", L"image_path");
    settings.rigelGpu = root.value(L"rigel_gpu", true);
    const auto device = integer(root, L"rigel_device");
    require(device <= std::numeric_limits<int>::max(), L"rigel_device is outside its integer range.");
    settings.rigelDevice = static_cast<int>(device);
    const auto aie = root.child(L"aie");
    require(aie.isObject(), L"An aie parameter object is required.");
    settings.gaussianSigma = static_cast<float>(finite(aie, L"gaussian_sigma"));
    settings.contrast = static_cast<float>(finite(aie, L"contrast"));
    settings.imageDetails = static_cast<float>(finite(aie, L"image_details"));
    settings.contrastEnhance = static_cast<float>(finite(aie, L"contrast_enhance"));
    validateSettings(settings);
    return settings;
}

RgImage2fPtr applyAie(RgImage2f* image, const Settings& settings)
{
    validateSettings(settings);
    imageRange(image, false);
    const auto input = image->copy(settings.rigelGpu ? RgMemGpu : RgMemHost, settings.rigelDevice);
    auto output = rgImageAIE(input.get(), settings.gaussianSigma, settings.contrast, settings.imageDetails,
                             settings.contrastEnhance);
    require(output != nullptr, L"Rigel AIE did not produce an image.");
    auto host = output->copy(RgMemHost, 0);
    imageRange(host.get(), false);
    return host;
}

rg::String processDataset(const Settings& settings, bool validateOnly)
{
    validateSettings(settings);
    auto source = loadDataset(settings);
    std::array<double, 2> sourceRange{std::numeric_limits<double>::infinity(),
                                      -std::numeric_limits<double>::infinity()};
    for (const auto& projection : source.images)
    {
        const auto image = loadImage(projection);
        const auto range = imageRange(image.get(), true);
        sourceRange[0] = std::min(sourceRange[0], range[0]);
        sourceRange[1] = std::max(sourceRange[1], range[1]);
    }
    if (validateOnly || settings.executionMode == L"validate")
    {
        std::wcout << L"Validated preprocessing inputs: " << source.images.size() << L" complete projections.\n";
        return source.directory;
    }
    const auto directory = xray::createRunDirectory(settings.outputRoot);
    const auto manifestPath = rg::FilePath::join(directory, L"dataset.json");
    const auto projectionsPath = rg::FilePath::join(directory, L"projections.json");
    auto manifest = source.manifest;
    auto projections = source.projections;
    auto root = manifest.root();
    root.set(L"stage", L"preprocessing");
    root.set(L"filter", L"Rigel.AIE");
    root.set(L"status", L"running");
    root.set(L"source_data_generation_directory", source.directory);
    root.set(L"source_dataset_manifest", source.manifestPath);
    root.set(L"source_projections_manifest", source.projectionsPath);
    root.set(L"source_projection_image", settings.projectionImage);
    root.set(L"projections_manifest", projectionsPath);
    root.set(L"images_expected", static_cast<INT64>(source.images.size()));
    root.set(L"images_completed", static_cast<INT64>(0));
    root.set(L"pixel_type", L"float32");
    root.set(L"rigel_gpu", settings.rigelGpu);
    root.set(L"rigel_device", static_cast<INT32>(settings.rigelDevice));
    root.set(L"geometry_preserved", true);
    root.set(L"intensity_transform",
             L"direct Rigel AIE on source float values; no extra windowing, normalization or clipping");
    writeAie(root.touch(L"aie"), settings);
    setRange(root, L"input_range", sourceRange);
    auto configuration = settings.configuration;
    configuration.root().set(L"data_generation_directory", source.directory);
    configuration.root().set(L"source_data_generation_directory", source.directory);
    configuration.root().set(L"output_directory", directory);
    saveJson(configuration, rg::FilePath::join(directory, L"configuration.json"));
    projections.root().set(L"stage", L"preprocessing");
    projections.root().set(L"status", L"running");
    projections.root().set(L"source_data_generation_directory", source.directory);
    for (auto entry : projections.root().child(L"projections").children())
        entry.set(L"status", L"pending");
    saveJson(manifest, manifestPath);
    saveJson(projections, projectionsPath);
    std::array<double, 2> outputRange{std::numeric_limits<double>::infinity(),
                                      -std::numeric_limits<double>::infinity()};
    int active = -1;
    try
    {
        for (size_t index = 0; index < source.images.size(); ++index)
        {
            active = static_cast<int>(index);
            const auto& projection = source.images[index];
            auto entry = projections.root().child(L"projections").at(active);
            const auto path = rg::FilePath::join(
                directory, rg::format(L"volume_%04u/photons_%lld/view_%04u/aie.tiff", projection.volumeIndex,
                                      static_cast<long long>(projection.photons), projection.viewIndex));
            const auto input = loadImage(projection);
            const auto inputRange = imageRange(input.get(), true);
            const auto output = applyAie(input.get(), settings);
            const auto range = imageRange(output.get(), false);
            require(rg::Directory::ensureExists(rg::FilePath::getEnclosingDirectory(path)),
                    L"Cannot create the AIE output folder.");
            rgSaveImage(path, output);
            entry.set(L"source_image_path", projection.imagePath);
            entry.set(L"preprocessed_image_path", path);
            entry.set(L"preprocessing_filter", L"Rigel.AIE");
            setRange(entry, L"input_range", inputRange);
            setRange(entry, L"output_range", range);
            entry.set(L"status", L"complete");
            outputRange[0] = std::min(outputRange[0], range[0]);
            outputRange[1] = std::max(outputRange[1], range[1]);
            root.set(L"images_completed", static_cast<INT64>(index + 1));
            setRange(root, L"output_range", outputRange);
            saveJson(projections, projectionsPath);
            saveJson(manifest, manifestPath);
            std::wcout << L"AIE " << (index + 1) << L"/" << source.images.size() << L"\n" << std::flush;
            active = -1;
        }
        root.set(L"status", L"complete");
        projections.root().set(L"status", L"complete");
        saveJson(projections, projectionsPath);
        saveJson(manifest, manifestPath);
        xray::publishLatestRun(settings.outputRoot, directory);
        return directory;
    }
    catch (const rg::Exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        projections.root().set(L"status", L"failed");
        projections.root().set(L"error", error.getDescription());
        if (active >= 0)
            projections.root().child(L"projections").at(active).set(L"status", L"failed");
        saveJson(projections, projectionsPath);
        saveJson(manifest, manifestPath);
        throw;
    }
    catch (const std::exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", rg::String(error.what()));
        projections.root().set(L"status", L"failed");
        projections.root().set(L"error", rg::String(error.what()));
        if (active >= 0)
            projections.root().child(L"projections").at(active).set(L"status", L"failed");
        saveJson(projections, projectionsPath);
        saveJson(manifest, manifestPath);
        throw;
    }
}
} // namespace xray::preprocessing
