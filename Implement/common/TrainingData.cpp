#include "TrainingData.h"
#include "ImageInput.h"
#include "AcquisitionGeometry.h"
#include "../data_generation/DataGeneration.h"
#include "../data_generation/DefectProjection.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <set>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace xray
{
namespace
{
using Point = std::array<double, 3>;
enum Split
{
    Train,
    Valid,
    Test,
    Excluded
};
const wchar_t* splitName(Split split)
{
    return split == Train ? L"train" : split == Valid ? L"valid" : split == Test ? L"test" : L"excluded";
}

void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

double number(const rg::JsonNode& node)
{
    const double result = node.as(std::numeric_limits<double>::quiet_NaN());
    require(std::isfinite(result), L"Training ground truth requires finite numeric geometry.");
    return result;
}

Point array3(const rg::JsonNode& node)
{
    require(node.isArray() && node.numChildren() == 3, L"Training ground truth requires three geometry components.");
    return {number(node.at(0)), number(node.at(1)), number(node.at(2))};
}

std::vector<Defect> readDefectFile(const rg::String& path)
{
    rg::JsonDocument document;
    require(!path.empty() && document.load(path), L"Training requires explicit whole-volume defect annotations.");
    const auto root = document.root();
    require(
        root.value(L"coordinate_system", L"") == L"volume_centered_mm" && root.child(L"defects").isArray(),
        L"Training defects must declare volume_centered_mm and an explicit defects array (empty for clean volumes).");
    require(!root.has(L"rotation_convention") || root.value(L"rotation_convention", L"") == L"extrinsic_xyz_RzRyRx",
            L"Unsupported training defect rotation convention.");
    std::vector<Defect> result;
    for (const auto& node : root.child(L"defects").children())
    {
        Defect defect;
        defect.id = node.value(L"id", L"");
        defect.shape = node.value(L"shape", L"sphere");
        defect.centerMm = array3(node.child(L"center_mm"));
        if (defect.shape != L"sphere")
            defect.axisDiametersMm = array3(node.child(L"axis_diameters_mm"));
        defect.diameterMm = node.has(L"diameter_mm")
                                ? number(node.child(L"diameter_mm"))
                                : *std::max_element(defect.axisDiametersMm.begin(), defect.axisDiametersMm.end());
        if (node.has(L"rotation_deg"))
            defect.rotationDeg = array3(node.child(L"rotation_deg"));
        if (defect.shape == L"cylindrical_sector")
        {
            defect.interfaceRadiusMm = number(node.child(L"interface_radius_mm"));
            defect.innerRadiusMm = number(node.child(L"inner_radius_mm"));
            defect.outerRadiusMm = number(node.child(L"outer_radius_mm"));
            defect.angleDeg = number(node.child(L"angle_deg"));
            defect.angularSpanDeg = number(node.child(L"angular_span_deg"));
            defect.lengthMm = number(node.child(L"length_mm"));
            defect.arcLengthMm = number(node.child(L"arc_length_mm"));
        }
        require(!node.has(L"rotation_convention") || node.value(L"rotation_convention", L"") == L"extrinsic_xyz_RzRyRx",
                L"Unsupported training defect rotation convention.");
        validateDefectGeometry(defect);
        require(!defect.id.empty(), L"Each training defect requires an ID.");
        result.push_back(defect);
    }
    return result;
}

std::vector<Defect> loadDefects(const Config& config)
{
    if (!config.sourceConfigurationPath.empty() && rg::File::exists(config.sourceConfigurationPath))
    {
        const auto settings = generation::loadSettings(config.sourceConfigurationPath);
        for (size_t index = 0; index < generation::volumeCount(settings); ++index)
        {
            const auto volume = generation::selectVolume(settings, index);
            if (volume.id == config.volumeId)
            {
                require(volume.hasDefectAnnotations,
                        L"Training needs explicit whole-volume defects; use defects: [] for a genuinely clean volume.");
                return volume.defects;
            }
        }
        throw rg::Exception(L"Training volume ID is absent from its archived generation configuration.");
    }
    return readDefectFile(config.defectsPath);
}

Point rayPoint(const Point& source, const Point& direction, double t)
{
    return {source[0] + t * direction[0], source[1] + t * direction[1], source[2] + t * direction[2]};
}

bool intersectsEllipsoid(const Defect& defect, const Point& source, const Point& direction)
{
    const auto rotation = defectRotation(defect);
    const auto diameters = defectAxisDiameters(defect);
    double a = 0, b = 0, c = -1;
    for (size_t axis = 0; axis < 3; ++axis)
    {
        double origin = 0, delta = 0;
        for (size_t component = 0; component < 3; ++component)
        {
            origin += rotation[component][axis] * (source[component] - defect.centerMm[component]);
            delta += rotation[component][axis] * direction[component];
        }
        origin *= 2 / diameters[axis];
        delta *= 2 / diameters[axis];
        a += delta * delta;
        b += origin * delta;
        c += origin * origin;
    }
    if (a <= 0)
        return c <= 0;
    const double discriminant = b * b - a * c;
    // A tangent ray is part of the closed solid. Cancellation of the two
    // large quadratic terms must not remove its boundary pixel.
    const double tolerance = 32 * std::numeric_limits<double>::epsilon() * (std::abs(b * b) + std::abs(a * c));
    if (discriminant < -tolerance)
        return false;
    const double root = std::sqrt(std::max(0.0, discriminant));
    return (-b + root) / a >= 0 && (-b - root) / a <= 1;
}

bool intersectsSector(const Defect& defect, const Point& source, const Point& direction)
{
    // Membership changes only at either cylinder, either Z cap, or either
    // radial boundary plane. Testing the intervals gives an exact solid test,
    // including a wrapped or >180-degree angular span and disconnected chords.
    std::vector<double> cuts{0, 1};
    const auto include = [&](double t) {
        if (std::isfinite(t) && t > 0 && t < 1)
            cuts.push_back(t);
    };
    const double a = direction[0] * direction[0] + direction[1] * direction[1];
    const double b = source[0] * direction[0] + source[1] * direction[1];
    if (a > 0)
        for (double radius : {defect.innerRadiusMm, defect.outerRadiusMm})
        {
            const double c = source[0] * source[0] + source[1] * source[1] - radius * radius;
            const double discriminant = b * b - a * c;
            if (discriminant >= 0)
            {
                include((-b - std::sqrt(discriminant)) / a);
                include((-b + std::sqrt(discriminant)) / a);
            }
        }
    if (direction[2] != 0)
        for (double sign : {-1.0, 1.0})
            include((defect.centerMm[2] + sign * defect.lengthMm / 2 - source[2]) / direction[2]);
    if (defect.angularSpanDeg < 360)
        for (double sign : {-1.0, 1.0})
        {
            const double angle = (defect.angleDeg + sign * defect.angularSpanDeg / 2) * 0.017453292519943295769;
            const double nx = -std::sin(angle), ny = std::cos(angle);
            const double denominator = nx * direction[0] + ny * direction[1];
            if (denominator != 0)
                include(-(nx * source[0] + ny * source[1]) / denominator);
        }
    std::sort(cuts.begin(), cuts.end());
    for (size_t index = 0; index < cuts.size(); ++index)
    {
        if (defectContainsPoint(defect, rayPoint(source, direction, cuts[index])))
            return true;
        if (index && defectContainsPoint(defect, rayPoint(source, direction, (cuts[index - 1] + cuts[index]) / 2)))
            return true;
    }
    return false;
}

struct Rectangle
{
    unsigned int left, top, right, bottom;
};
struct Silhouette
{
    std::vector<Rectangle> rectangles;
    size_t pixels = 0;
};

Silhouette makeSilhouette(const Config& config, const View& view, const std::vector<Defect>& defects)
{
    std::vector<unsigned char> mask(static_cast<size_t>(config.width) * config.height, 0);
    const auto rotation = acquisitionRotation(config.rotationAxis, view.gantryAngleScalarDeg);
    const auto source = rotateAcquisitionPoint(rotation, {0, -config.sodMm, view.scanZMm});
    const double plane = config.sddMm - config.detectorThicknessMm / 2.0;
    const generation::ProjectionGeometry geometry{config.sodMm,
                                                  config.sddMm,
                                                  {config.width, config.height},
                                                  config.pixelPitchMm,
                                                  config.detectorThicknessMm,
                                                  config.rotationAxis,
                                                  view.scanZMm};
    for (const auto& defect : defects)
    {
        const auto bounds = generation::projectDefect(defect, geometry, view.gantryAngleScalarDeg);
        // Bounds only accelerate ray tests. Sector proxy bounds are never used as labels.
        int firstX = 0, firstY = 0, lastX = static_cast<int>(config.width) - 1,
            lastY = static_cast<int>(config.height) - 1;
        if (bounds.projectable)
        {
            if (!bounds.visible)
                continue;
            constexpr double boundTolerancePixels = 1e-9;
            firstX = std::max(0, static_cast<int>(std::ceil(bounds.boundingBoxPixels[0] - boundTolerancePixels)));
            firstY = std::max(0, static_cast<int>(std::ceil(bounds.boundingBoxPixels[1] - boundTolerancePixels)));
            lastX = std::min(lastX, static_cast<int>(std::floor(bounds.boundingBoxPixels[2] + boundTolerancePixels)));
            lastY = std::min(lastY, static_cast<int>(std::floor(bounds.boundingBoxPixels[3] + boundTolerancePixels)));
        }
        for (int y = firstY; y <= lastY; ++y)
            for (int x = firstX; x <= lastX; ++x)
            {
                const size_t index = static_cast<size_t>(y) * config.width + x;
                if (mask[index])
                    continue;
                const double u = (x - (config.width - 1.0) / 2) * config.pixelPitchMm[0];
                const double v = (y - (config.height - 1.0) / 2) * config.pixelPitchMm[1];
                const auto detector = rotateAcquisitionPoint(rotation, {u, plane - config.sodMm, v + view.scanZMm});
                const Point direction{detector[0] - source[0], detector[1] - source[1], detector[2] - source[2]};
                mask[index] = static_cast<unsigned char>(defect.shape == L"cylindrical_sector"
                                                             ? intersectsSector(defect, source, direction)
                                                             : intersectsEllipsoid(defect, source, direction));
            }
    }
    Silhouette result;
    // A union of foreground run rectangles preserves disconnected components
    // and interior holes without the lossy bounding-box or convex-hull shortcut.
    std::map<std::pair<unsigned int, unsigned int>, size_t> previous;
    for (unsigned int y = 0; y < config.height; ++y)
    {
        std::map<std::pair<unsigned int, unsigned int>, size_t> current;
        for (unsigned int x = 0; x < config.width;)
        {
            if (!mask[static_cast<size_t>(y) * config.width + x])
            {
                ++x;
                continue;
            }
            const auto first = x;
            while (x < config.width && mask[static_cast<size_t>(y) * config.width + x])
                ++x;
            result.pixels += x - first;
            const auto key = std::make_pair(first, x);
            const auto found = previous.find(key);
            if (found != previous.end())
            {
                result.rectangles[found->second].bottom = y + 1;
                current.emplace(key, found->second);
            }
            else
            {
                current.emplace(key, result.rectangles.size());
                result.rectangles.push_back({first, y, x, y + 1});
            }
        }
        previous = std::move(current);
    }
    return result;
}

struct Sample
{
    size_t configIndex = 0;
    size_t viewIndex = 0;
    size_t silhouetteIndex = 0;
    bool cleanVolume = false;
    Split split = Excluded;
};

struct Counts
{
    size_t total = 0, normal = 0, anomaly = 0, foreground = 0, background = 0;
};

Counts countSamples(const std::vector<Config>& configs, const std::vector<Sample>& samples,
                    const std::vector<Silhouette>& silhouettes, Split split)
{
    Counts result;
    for (const auto& sample : samples)
        if (sample.split == split)
        {
            ++result.total;
            result.normal += sample.cleanVolume;
            result.anomaly += !sample.cleanVolume;
            const auto& config = configs[sample.configIndex];
            const auto pixels = silhouettes[sample.silhouetteIndex].pixels;
            result.foreground += pixels > 0;
            result.background += pixels < static_cast<size_t>(config.width) * config.height;
        }
    return result;
}

bool sufficient(const std::vector<Config>& configs, const std::vector<Sample>& samples,
                const std::vector<Silhouette>& silhouettes, Method method)
{
    const auto train = countSamples(configs, samples, silhouettes, Train);
    const auto valid = countSamples(configs, samples, silhouettes, Valid);
    const auto test = countSamples(configs, samples, silhouettes, Test);
    if (method == Method::Anomaly)
        return train.normal >= 10 && train.anomaly == 0 && valid.normal >= 3 && test.normal >= 3 && test.anomaly >= 1;
    return train.foreground >= 10 && train.background >= 10 && valid.foreground >= 3 && valid.background >= 3 &&
           test.total >= 3;
}

bool assignSplits(const std::vector<Config>& configs, std::vector<Sample>& samples,
                  const std::vector<Silhouette>& silhouettes, Method method, bool byVolume)
{
    std::map<rg::String, std::vector<size_t>> units;
    for (size_t index = 0; index < samples.size(); ++index)
    {
        const auto& sample = samples[index];
        const auto& config = configs[sample.configIndex];
        auto key = config.volumeId;
        if (!byVolume)
            key += rg::format(L"/view_%u", config.views[sample.viewIndex].viewIndex);
        units[key].push_back(index);
    }
    std::mt19937 generator(static_cast<std::uint32_t>(configs.front().training.seed));
    for (size_t attempt = 0; attempt < 256; ++attempt)
    {
        std::vector<std::vector<size_t>> buckets[2];
        for (const auto& entry : units)
        {
            const auto& sample = samples[entry.second.front()];
            const bool category = method == Method::Anomaly
                                      ? !sample.cleanVolume
                                      : std::any_of(entry.second.begin(), entry.second.end(), [&](size_t index) {
                                            return silhouettes[samples[index].silhouetteIndex].pixels > 0;
                                        });
            buckets[category ? 1 : 0].push_back(entry.second);
        }
        for (auto& sample : samples)
            sample.split = Excluded;
        for (size_t category = 0; category < 2; ++category)
        {
            auto& bucket = buckets[category];
            std::shuffle(bucket.begin(), bucket.end(), generator);
            const size_t count = bucket.size();
            if (method == Method::Anomaly && category == 1)
            {
                // Defective volumes never enter normal-only ANC training.
                for (const auto& unit : bucket)
                    for (const auto index : unit)
                        samples[index].split = Test;
                continue;
            }
            size_t heldout = count > 2 ? std::max<size_t>(1, static_cast<size_t>(std::llround(
                                                                 count * configs.front().training.validationFraction)))
                                       : 0;
            heldout = std::min(heldout, count > 0 ? (count - 1) / 2 : 0);
            for (size_t index = 0; index < count; ++index)
            {
                const auto split = index < heldout ? Valid : index < 2 * heldout ? Test : Train;
                for (const auto sampleIndex : bucket[index])
                    samples[sampleIndex].split = split;
            }
        }
        if (sufficient(configs, samples, silhouettes, method))
            return true;
    }
    return false;
}

void initializeLabels(rg::JsonDocument& document, Method method)
{
    document.parse(
        L"{\"info\":{},\"user\":{\"id\":\"0\",\"group\":\"xray\"},\"categories\":[],\"images\":[],\"annotations\":[]}");
    auto root = document.root();
    root.child(L"info").set(L"description", L"Rotational X-ray training data with source provenance");
    root.child(L"info").set(L"labelset_type", method == Method::Anomaly ? 64 : 2);
    for (int id = 0; id < 2; ++id)
    {
        auto category = root.child(L"categories").append();
        const auto name =
            method == Method::Anomaly ? (id == 0 ? L"Normal" : L"Anomaly") : (id == 0 ? L"background" : L"defect");
        category.set(L"id", id);
        category.set(L"name", name);
        category.set(L"supercategory", name);
        for (int color : (id == 0 ? std::array<int, 3>{0, 0, 0} : std::array<int, 3>{244, 67, 54}))
            category.touch(L"color").append().assign(color);
    }
}

void writeCounts(rg::JsonNode node, const Counts& counts)
{
    node.set(L"images", static_cast<INT64>(counts.total));
    node.set(L"clean_volume_images", static_cast<INT64>(counts.normal));
    node.set(L"defective_volume_images", static_cast<INT64>(counts.anomaly));
    node.set(L"images_with_defect_pixels", static_cast<INT64>(counts.foreground));
    node.set(L"images_with_background_pixels", static_cast<INT64>(counts.background));
}
} // namespace

TrainingData prepareTrainingData(const std::vector<Config>& configs, Method method, const rg::String& trainingDirectory)
{
    require(!configs.empty(), L"Cannot prepare an empty training dataset.");
    const auto& first = configs.front();
    require(
        first.training.validationFraction > 0 && first.training.validationFraction < 0.5,
        L"training.validation_fraction must be greater than zero and less than 0.5 (used for each held-out split).");
    require(first.inputChannels == 1 || first.inputChannels == 3, L"Training input_channels must be 1 or 3.");
    TrainingData result{rg::FilePath::join(trainingDirectory, L"task"),
                        rg::FilePath::join(trainingDirectory, L"dataset.json")};
    rg::Directory::ensureExists(rg::FilePath::join(result.taskDirectory, L"images"));
    rg::JsonDocument report;
    report.parse(L"{\"samples\":[],\"volumes\":[]}");
    auto root = report.root();
    root.set(L"status", L"preparing");
    root.set(L"task_directory", result.taskDirectory);
    root.set(L"method", method == Method::Anomaly ? L"anc" : L"seg");
    root.set(L"seed", static_cast<INT64>(first.training.seed));
    root.set(L"validation_fraction", first.training.validationFraction);
    root.set(L"test_fraction", first.training.validationFraction);
    root.set(L"ground_truth",
             L"union of exact source-to-detector ray intersections with declared 3D defect solids at pixel centers");
    root.set(L"label_encoding",
             L"COCO polygon union of occupied pixel-cell rectangles; holes and disconnected components preserved");
    root.set(L"polygon_rasterization",
             L"pixel-cell edge coordinates; exact vendor polygon rasterization convention is undocumented");
    root.set(L"label_limitation",
             L"ideal point-source geometry; transport noise, scatter, focal spot and detector blur excluded");
    root.set(L"input_min", first.inputMin);
    root.set(L"input_max", first.inputMax);
    if (!first.preprocessingDirectory.empty())
    {
        root.set(L"source_preprocessing_directory", first.preprocessingDirectory);
        root.set(L"source_preprocessing_dataset", first.preprocessingManifestPath);
    }
    root.set(L"input_channels", first.inputChannels);
    root.set(L"preprocessing", L"shared clamped Rigel linear remap to [0,255], uint8 cast; grayscale repeated for RGB");
    report.save(result.reportPath);
    try
    {
        std::map<rg::String, std::vector<Defect>> volumes;
        std::map<std::pair<rg::String, unsigned int>, size_t> silhouetteLookup;
        std::vector<Silhouette> silhouettes;
        std::vector<Sample> samples;
        std::set<rg::String> sourceImages;
        for (size_t group = 0; group < configs.size(); ++group)
        {
            const auto& config = configs[group];
            require(config.width == first.width && config.height == first.height &&
                        config.inputChannels == first.inputChannels && config.inputMin == first.inputMin &&
                        config.inputMax == first.inputMax,
                    L"A training run requires identical dimensions, channels, and preprocessing across groups.");
            auto found = volumes.find(config.volumeId);
            if (found == volumes.end())
            {
                found = volumes.emplace(config.volumeId, loadDefects(config)).first;
                auto volume = root.child(L"volumes").append();
                volume.set(L"volume_id", config.volumeId);
                volume.set(L"source_configuration", config.sourceConfigurationPath);
                volume.set(L"source_defects", config.defectsPath);
                volume.set(L"explicit_clean_volume", found->second.empty());
                volume.set(L"defect_count", static_cast<INT64>(found->second.size()));
            }
            for (size_t index = 0; index < config.views.size(); ++index)
            {
                const auto& view = config.views[index];
                require(view.hasDefectAnnotations,
                        L"Every training view must explicitly declare has_defect_annotations: true; unknown labels "
                        L"cannot be treated as background or normal.");
                require(sourceImages.insert(rg::makeLower(rg::FilePath::getAbsolutePath(view.imagePath))).second,
                        L"The same source image occurs more than once in the training dataset.");
                const auto key = std::make_pair(config.volumeId, view.viewIndex);
                auto silhouette = silhouetteLookup.find(key);
                if (silhouette == silhouetteLookup.end())
                {
                    silhouette = silhouetteLookup.emplace(key, silhouettes.size()).first;
                    silhouettes.push_back(makeSilhouette(config, view, found->second));
                }
                const bool clean = found->second.empty();
                if (method == Method::Anomaly && !clean && silhouettes[silhouette->second].pixels == 0)
                {
                    auto skipped = root.touch(L"excluded_samples").append();
                    skipped.set(L"source_image", view.imagePath);
                    skipped.set(L"volume_id", config.volumeId);
                    skipped.set(L"view_index", static_cast<INT64>(view.viewIndex));
                    skipped.set(L"reason", L"Defective whole volume with no defect silhouette in this view; not a "
                                           L"certified normal sample");
                    continue;
                }
                samples.push_back({group, index, silhouette->second, clean});
            }
        }
        if (method == Method::Anomaly)
            require(
                std::any_of(samples.begin(), samples.end(), [](const Sample& sample) { return sample.cleanVolume; }),
                L"ANC requires genuinely clean whole volumes explicitly annotated with defects: []. This dataset has "
                L"none. Generate/acquire clean volumes; defect-free views of a defective volume are not certified "
                L"normals. Need train >=10 normal, valid >=3 normal, test >=3 normal and >=1 real anomalous image.");
        bool independent = assignSplits(configs, samples, silhouettes, method, true);
        if (!independent)
            require(assignSplits(configs, samples, silhouettes, method, false),
                    method == Method::Anomaly
                        ? L"Insufficient ANC data after grouped splitting: train >=10 certified normal images, valid "
                          L">=3 normal, test >=3 normal and >=1 visible anomalous image. Add real annotated clean and "
                          L"defective acquisitions."
                        : L"Insufficient SEG data after grouped splitting: train >=10 and valid >=3 images containing "
                          L"each class (background and visible defect), test >=3 images. Add more annotated views or "
                          L"volumes; photon variants of one view stay in one split.");
        root.set(L"split_unit", independent ? L"whole_volume" : L"volume_and_view");
        root.set(L"independent_volume_holdout", independent);
        root.set(L"photon_variants_grouped", true);
        root.set(L"evaluation_scope", independent ? L"held-out volumes"
                                                  : L"held-out views of shared volumes; correlated acquisition "
                                                    L"experiment, not independent-volume generalization");
        rg::JsonDocument labels[3];
        for (auto& document : labels)
            initializeLabels(document, method);
        for (Split split : {Train, Valid, Test})
            writeCounts(root.touch(L"splits").touch(splitName(split)),
                        countSamples(configs, samples, silhouettes, split));
        report.save(result.reportPath);
        for (size_t index = 0; index < samples.size(); ++index)
        {
            const auto& sample = samples[index];
            const auto& config = configs[sample.configIndex];
            const auto& view = config.views[sample.viewIndex];
            const auto fileName = rg::format(L"sample_%07zu.png", index);
            const auto imagePath = rg::FilePath::join(rg::FilePath::join(result.taskDirectory, L"images"), fileName);
            auto image = loadXray(view.imagePath, config);
            auto gray = prepareInputImage(image.get(), config);
            if (config.inputChannels == 1)
                rgSaveImage(imagePath, gray);
            else
            {
                auto rgb = RgImage2rgb::New(RgMemHost, gray->getImageInfo());
                const auto pixels = gray->download();
                for (size_t pixel = 0; pixel < pixels.size(); ++pixel)
                    rgb->getDataPtr()[pixel] = rg::rgb(pixels[pixel]);
                rgSaveImage(imagePath, rgb);
            }
            const auto id = static_cast<INT64>(index + 1);
            auto labelRoot = labels[sample.split].root();
            auto labelImage = labelRoot.child(L"images").append();
            labelImage.set(L"id", id);
            labelImage.set(L"file_name", fileName);
            labelImage.set(L"width", static_cast<INT64>(config.width));
            labelImage.set(L"height", static_cast<INT64>(config.height));
            const auto& silhouette = silhouettes[sample.silhouetteIndex];
            if (method == Method::Anomaly || silhouette.pixels)
            {
                auto annotation = labelRoot.child(L"annotations").append();
                annotation.set(L"id", id);
                annotation.set(L"image_id", id);
                annotation.set(L"category_id", method == Method::Anomaly && sample.cleanVolume ? 0 : 1);
                if (method == Method::Segmentation)
                {
                    annotation.set(L"is_crowd", 0);
                    for (const auto& rectangle : silhouette.rectangles)
                    {
                        auto polygon = annotation.touch(L"segmentation").append();
                        for (const auto coordinate :
                             {rectangle.left, rectangle.top, rectangle.right, rectangle.top, rectangle.right,
                              rectangle.bottom, rectangle.left, rectangle.bottom})
                            polygon.append().assign(static_cast<INT64>(coordinate));
                    }
                }
            }
            auto provenance = root.child(L"samples").append();
            provenance.set(L"id", id);
            provenance.set(L"split", splitName(sample.split));
            provenance.set(L"image", imagePath);
            provenance.set(L"source_image", view.imagePath);
            if (!config.preprocessingDirectory.empty())
                provenance.set(L"source_capture_image", view.sourceImagePath);
            provenance.set(L"volume_id", config.volumeId);
            provenance.set(L"source_volume", config.volumePath);
            provenance.set(L"source_configuration", config.sourceConfigurationPath);
            provenance.set(L"source_defects", config.defectsPath);
            provenance.set(L"source_view_annotations", view.annotationsPath);
            provenance.set(L"photons", static_cast<INT64>(config.photons));
            provenance.set(L"view_index", static_cast<INT64>(view.viewIndex));
            provenance.set(L"gantry_angle_deg", view.gantryAngleScalarDeg);
            provenance.set(L"scan_z_mm", view.scanZMm);
            provenance.set(L"explicit_clean_volume", sample.cleanVolume);
            provenance.set(L"foreground_pixels", static_cast<INT64>(silhouette.pixels));
        }
        for (Split split : {Train, Valid, Test})
        {
            const auto path =
                rg::FilePath::join(result.taskDirectory, rg::String(L"label_") + splitName(split) + L".json");
            labels[split].save(path);
            root.touch(L"labels").set(splitName(split), path);
        }
        root.set(L"status", L"complete");
        report.save(result.reportPath);
        return result;
    }
    catch (const rg::Exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        report.save(result.reportPath);
        throw;
    }
}
} // namespace xray
