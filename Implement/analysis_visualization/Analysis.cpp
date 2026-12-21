#include "Analysis.h"
#include "DataGeneration.h"
#include "DefectProjection.h"
#include "DatasetPaths.h"
#include "AcquisitionGeometry.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <tuple>
#include <type_traits>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace xray::analysis
{
namespace
{
struct ConfusionCounts
{
    uint64_t truePositive = 0, falsePositive = 0, falseNegative = 0, trueNegative = 0;
    ConfusionCounts& operator+=(const ConfusionCounts& other);
};
struct Metrics
{
    std::optional<double> precision, recall, f1, dice, iou;
};
struct VolumeGrid
{
    std::array<unsigned int, 3> size{};
    std::array<double, 3> spacingMm{};
    std::array<double, 3> originMm{};
    // Each row is the world direction of one voxel-grid axis.
    DefectMatrix3 directions{{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}};
};
ConfusionCounts evaluateMasks(const std::vector<unsigned char>& truth, const std::vector<unsigned char>& prediction);
Metrics calculateMetrics(const ConfusionCounts& counts);
std::vector<unsigned char> projectedGroundTruth(const std::vector<Defect>& defects,
                                                const generation::ProjectionGeometry& geometry, double angleDeg);
std::vector<unsigned char> volumeGroundTruth(const std::vector<Defect>& defects, const VolumeGrid& grid);

void require(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}
double number(const rg::JsonNode& node)
{
    const double value = node.as(std::numeric_limits<double>::quiet_NaN());
    require(std::isfinite(value), L"Analysis requires finite numeric input.");
    return value;
}
uint64_t integer(const rg::JsonNode& node)
{
    const double value = number(node);
    require(value >= 0 && value <= 9007199254740991.0 && std::floor(value) == value,
            L"Analysis requires an exact nonnegative integer.");
    return static_cast<uint64_t>(value);
}
rg::String resolve(const rg::String& parent, const rg::String& path)
{
    require(!path.empty(), L"Analysis input path is missing.");
    return rg::FilePath::getAbsolutePath(rg::FilePath::isAbsolute(path) ? path
                                                                        : rg::String(rg::FilePath::join(parent, path)));
}
std::wstring pathKey(const rg::String& path)
{
    std::wstring key = rg::FilePath::getAbsolutePath(path).c_str();
    for (auto& character : key)
        character = character == L'/' ? L'\\' : static_cast<wchar_t>(std::towlower(character));
    while (!key.empty() && key.back() == L'\\')
        key.pop_back();
    return key;
}
rg::JsonDocument loadJson(const rg::String& path)
{
    rg::JsonDocument document;
    require(document.load(path) && document.root().isObject(), L"Cannot load an analysis input JSON object.");
    return document;
}
template <typename T, size_t N> std::array<T, N> array(const rg::JsonNode& node)
{
    require(node.isArray() && node.numChildren() == N, L"Analysis geometry array has an invalid length.");
    std::array<T, N> values{};
    for (size_t axis = 0; axis < N; ++axis)
    {
        if constexpr (std::is_integral_v<T>)
        {
            const auto value = integer(node.at(static_cast<int>(axis)));
            require(value <= std::numeric_limits<T>::max(), L"Analysis geometry dimension is too large.");
            values[axis] = static_cast<T>(value);
        }
        else
            values[axis] = static_cast<T>(number(node.at(static_cast<int>(axis))));
    }
    return values;
}
VolumeGrid readGrid(const rg::JsonNode& node)
{
    VolumeGrid grid;
    grid.size = array<unsigned int, 3>(node.child(L"size"));
    grid.spacingMm = array<double, 3>(node.child(L"spacing_mm"));
    grid.originMm = array<double, 3>(node.child(L"origin_mm"));
    const auto directions = node.child(L"direction_vectors");
    require(directions.isArray() && directions.numChildren() == 3, L"Volume directions are missing.");
    for (int axis = 0; axis < 3; ++axis)
        grid.directions[axis] = array<double, 3>(directions.at(axis));
    return grid;
}
size_t voxelCount(const VolumeGrid& grid)
{
    size_t count = 1;
    for (int axis = 0; axis < 3; ++axis)
    {
        require(grid.size[axis] > 0 && std::isfinite(grid.spacingMm[axis]) && grid.spacingMm[axis] > 0 &&
                    std::isfinite(grid.originMm[axis]),
                L"Analysis volume geometry must be finite and positive.");
        require(count <= std::numeric_limits<size_t>::max() / grid.size[axis], L"Analysis volume is too large.");
        count *= grid.size[axis];
        for (int other = 0; other < 3; ++other)
        {
            double dot = 0;
            for (int component = 0; component < 3; ++component)
            {
                require(std::isfinite(grid.directions[axis][component]), L"Volume directions must be finite.");
                dot += grid.directions[axis][component] * grid.directions[other][component];
            }
            require(std::abs(dot - (axis == other ? 1.0 : 0.0)) <= 1e-5,
                    L"Volume direction vectors must be orthonormal.");
        }
    }
    return count;
}
void sameGrid(const VolumeGrid& left, const VolumeGrid& right)
{
    require(left.size == right.size, L"Fused volume dimensions differ from the ground-truth volume.");
    for (int axis = 0; axis < 3; ++axis)
    {
        for (const auto pair : {std::pair<double, double>{left.spacingMm[axis], right.spacingMm[axis]},
                                {left.originMm[axis], right.originMm[axis]}})
            require(std::abs(pair.first - pair.second) <= 1e-5 * std::max(1.0, std::abs(pair.first)),
                    L"Fused volume spacing/origin differs from the source world geometry.");
        for (int component = 0; component < 3; ++component)
            require(std::abs(left.directions[axis][component] - right.directions[axis][component]) <= 1e-5,
                    L"Fused volume direction vectors differ from the source world geometry.");
    }
}
std::vector<float> loadRaw(const rg::String& path, const VolumeGrid& grid)
{
    const auto count = voxelCount(grid);
    require(count <= std::numeric_limits<size_t>::max() / sizeof(float) &&
                rg::File::sizeOf(path) == count * sizeof(float),
            L"Fused float32 RAW byte count is incorrect.");
    const auto image = RgImage3f::New(RgMemHost, rgSize3u(grid.size[0], grid.size[1], grid.size[2]));
    image->load(L"%ls", path.c_str());
    auto values = image->download();
    require(values.size() == count, L"Fused float32 RAW has an incorrect sample count.");
    for (const auto value : values)
        require(std::isfinite(value), L"A fused result contains a nonfinite value.");
    return values;
}
std::vector<float> loadImage(const rg::String& path, const std::array<unsigned int, 2>& size)
{
    require(rg::File::exists(path), L"A method/source projection image is missing.");
    const auto loaded = rgLoadImage(path, RgMemHost);
    require(loaded != nullptr, L"Cannot read a method/source projection image.");
    switch (loaded->getImageFormat())
    {
    case rg::ImageFormat::UnsignedChar:
    case rg::ImageFormat::UnsignedShort:
    case rg::ImageFormat::Short:
    case rg::ImageFormat::Float:
        break;
    default:
        throw rg::Exception(L"Analysis requires scalar uint8, uint16, int16, or float32 images.");
    }
    const auto image = RgImage2f::New(RgMemHost, loaded->getImageInfo());
    image->castFrom(loaded.get());
    require(image->Size == rgSize2u(size[0], size[1]), L"A projection result has the wrong detector dimensions.");
    auto values = image->download();
    for (const auto value : values)
        require(std::isfinite(value), L"A projection result contains a nonfinite value.");
    return values;
}
std::vector<unsigned char> binary(const std::vector<float>& values, double threshold, bool strictPositive)
{
    std::vector<unsigned char> mask(values.size());
    for (size_t index = 0; index < values.size(); ++index)
    {
        require(std::isfinite(values[index]), L"A prediction contains nonfinite values.");
        if (strictPositive)
            require(values[index] >= 0, L"Final detection masks must contain nonnegative values.");
        mask[index] = static_cast<unsigned char>(strictPositive ? values[index] > 0 : values[index] >= threshold);
    }
    return mask;
}
struct Ellipsoid
{
    std::array<double, 3> center;
    std::array<double, 3> halfExtents;
    DefectMatrix3 inverse;
    explicit Ellipsoid(const Defect& defect)
        : center(defect.centerMm), halfExtents(defectHalfExtents(defect)), inverse{}
    {
        validateDefectGeometry(defect);
        const auto rotation = defectRotation(defect);
        const auto axes = defectAxisDiameters(defect);
        for (int row = 0; row < 3; ++row)
            for (int column = 0; column < 3; ++column)
                for (int axis = 0; axis < 3; ++axis)
                    inverse[row][column] +=
                        rotation[row][axis] * rotation[column][axis] * 4 / (axes[axis] * axes[axis]);
    }
    bool contains(const std::array<double, 3>& point) const
    {
        for (int axis = 0; axis < 3; ++axis)
            if (std::abs(point[axis] - center[axis]) > halfExtents[axis])
                return false;
        double squared = 0;
        for (int row = 0; row < 3; ++row)
            for (int column = 0; column < 3; ++column)
                squared += (point[row] - center[row]) * inverse[row][column] * (point[column] - center[column]);
        return squared <= 1;
    }
};
using ViewKey = std::tuple<std::wstring, uint64_t, uint64_t>;
using GroupKey = std::pair<std::wstring, uint64_t>;
struct SourceVolume
{
    generation::Settings settings;
    VolumeGrid grid;
};
struct SourceView
{
    rg::String image, normalizedImage, defectsPath;
    double angle = 0;
};
struct Source
{
    rg::String directory, projectionsManifestPath;
    std::map<std::wstring, SourceVolume> volumes;
    std::map<ViewKey, SourceView> views;
    std::map<GroupKey, std::set<uint64_t>> groups;
};
Source readSource(const Settings& settings)
{
    Source source;
    source.directory = resolveRunDirectory(settings.dataGenerationDirectory);
    auto manifest = loadJson(rg::FilePath::join(source.directory, L"dataset.json"));
    require(manifest.root().value(L"status", L"") == L"complete", L"Source data_generation dataset must be complete.");
    const auto volumes = manifest.root().child(L"volumes");
    require(volumes.isArray() && volumes.numChildren() > 0, L"Source dataset has no volumes.");
    for (const auto& entry : volumes.children())
    {
        const auto id = entry.value(L"id", L"");
        require(!id.empty(), L"Source volume ID is missing.");
        const auto inputs = generation::loadSettings(resolve(source.directory, entry.value(L"configuration", L"")));
        require(inputs.volumes.size() == 1, L"Source volume configuration must describe exactly one volume.");
        auto selected = generation::selectVolume(inputs, 0);
        require(selected.id == id && selected.hasDefectAnnotations && !selected.defectsPath.empty(),
                L"Analysis requires explicit 3D defect annotations, including explicit empty lists for clean volumes.");
        const auto metadataPath = resolve(source.directory, entry.value(L"metadata_path", L""));
        require(pathKey(resolve(source.directory, entry.value(L"volume_path", L""))) == pathKey(selected.volumePath) &&
                    pathKey(metadataPath) == pathKey(selected.metadataPath) &&
                    pathKey(resolve(source.directory, entry.value(L"defects_path", L""))) ==
                        pathKey(selected.defectsPath),
                L"Source volume manifest paths do not match its archived configuration.");
        auto metadata = loadJson(metadataPath);
        SourceVolume volume{selected, readGrid(metadata.root())};
        voxelCount(volume.grid);
        VolumeGrid expected;
        expected.size = selected.volumeSize;
        for (int axis = 0; axis < 3; ++axis)
        {
            expected.spacingMm[axis] = selected.voxelSpacingMm[axis];
            expected.originMm[axis] = -(selected.volumeSize[axis] - 1.0) * selected.voxelSpacingMm[axis] / 2;
        }
        sameGrid(volume.grid, expected);
        generation::validateInputs(selected);
        require(source.volumes.emplace(std::wstring(id.c_str()), std::move(volume)).second,
                L"Duplicate source volume ID.");
    }
    const auto projectionsPath = resolve(source.directory, manifest.root().value(L"projections_manifest", L""));
    source.projectionsManifestPath = projectionsPath;
    const auto projectionsParent = rg::FilePath::getEnclosingDirectory(projectionsPath);
    auto projections = loadJson(projectionsPath);
    require(projections.root().value(L"status", L"") == L"complete", L"Source projection manifest is incomplete.");
    const auto entries = projections.root().child(L"projections");
    require(entries.isArray() && entries.numChildren() > 0, L"Source projection list is empty.");
    for (const auto& entry : entries.children())
    {
        require(entry.value(L"status", L"") == L"complete", L"An original projection is incomplete.");
        const std::wstring id = entry.value(L"volume_id", L"").c_str();
        require(source.volumes.count(id) == 1, L"A projection references an unknown source volume.");
        const auto photons = integer(entry.child(L"photons")), view = integer(entry.child(L"view_index"));
        const auto& selected = source.volumes.at(id).settings;
        require(entry.value(L"rotation_axis", L"z") == selected.rotationAxis,
                L"Source projection rotation axis differs from its acquisition configuration.");
        require(photons > 0 &&
                    std::find(selected.photonCounts.begin(), selected.photonCounts.end(), photons) !=
                        selected.photonCounts.end() &&
                    view < generation::projectionViewCount(selected),
                L"Source projection pairing does not match its acquisition configuration.");
        const double angle = number(entry.child(L"gantry_angle_deg"));
        require(std::abs(angle - generation::viewAngle(selected, static_cast<unsigned int>(view))) < 1e-5,
                L"Source projection angle differs from its acquisition configuration.");
        const auto scanZ = generation::viewZPosition(selected, static_cast<unsigned int>(view));
        require(std::abs(entry.value(L"scan_z_mm", 0.0) - scanZ) < 1e-6, L"Source projection has the wrong scan Z.");
        SourceView item{resolve(projectionsParent, entry.value(L"image_path", L"")),
                        resolve(projectionsParent, entry.value(L"normalized_image_path", L"")),
                        resolve(projectionsParent, entry.value(L"defects_path", L"")), angle};
        loadImage(item.image, selected.detectorSize);
        loadImage(item.normalizedImage, selected.detectorSize);
        auto annotations = loadJson(item.defectsPath);
        require(annotations.root().value(L"rotation_axis", L"z") == selected.rotationAxis,
                L"Source annotation rotation axis differs from its acquisition configuration.");
        require(std::abs(annotations.root().value(L"scan_z_mm", 0.0) - scanZ) < 1e-6,
                L"Source annotation has the wrong scan Z.");
        require(annotations.root().child(L"defects").isArray() &&
                    annotations.root().child(L"defects").numChildren() == selected.defects.size(),
                L"Source projection annotations are absent or inconsistent with 3D defects.");
        for (size_t defectIndex = 0; defectIndex < selected.defects.size(); ++defectIndex)
        {
            const auto annotation = annotations.root().child(L"defects").at(static_cast<int>(defectIndex));
            const auto& defect = selected.defects[defectIndex];
            require(annotation.value(L"id", L"") == defect.id && annotation.value(L"shape", L"") == defect.shape &&
                        array<double, 3>(annotation.child(L"center_volume_mm")) == defect.centerMm &&
                        array<double, 3>(annotation.child(L"axis_diameters_mm")) == defectAxisDiameters(defect) &&
                        array<double, 3>(annotation.child(L"rotation_deg")) == defect.rotationDeg,
                    L"Source 2D annotation identities and nominal shapes differ from the 3D ground truth.");
        }
        require(source.views.emplace(ViewKey{id, photons, view}, item).second, L"Duplicate source projection pairing.");
        source.groups[{id, photons}].insert(view);
    }
    for (const auto& volume : source.volumes)
        for (const auto photons : volume.second.settings.photonCounts)
        {
            const auto group = source.groups.find({volume.first, photons});
            require(group != source.groups.end() &&
                        group->second.size() == generation::projectionViewCount(volume.second.settings),
                    L"Source dataset is missing requested volume/photon/view combinations.");
        }
    require(integer(manifest.root().child(L"acquisitions_expected")) == source.views.size() &&
                integer(manifest.root().child(L"acquisitions_completed")) == source.views.size() &&
                manifest.root().child(L"acquisitions").isArray() &&
                manifest.root().child(L"acquisitions").numChildren() == source.views.size(),
            L"Source acquisition totals disagree with the completed projection list.");
    for (const auto& acquisition : manifest.root().child(L"acquisitions").children())
        require(acquisition.value(L"status", L"") == L"complete", L"A source acquisition is incomplete.");
    return source;
}
struct MethodInputs
{
    std::map<ViewKey, rg::String> images;
    rg::String preprocessingDirectory, preprocessingDataset, preprocessingProjections;
};
MethodInputs readMethodInputs(const rg::String& configurationPath, const Source& source)
{
    const auto parent = rg::FilePath::getEnclosingDirectory(configurationPath);
    auto configuration = loadJson(configurationPath);
    const auto config = configuration.root();
    require(pathKey(resolveRunDirectory(resolve(parent, config.value(L"data_generation_directory", L"")))) ==
                pathKey(source.directory),
            L"A method configuration refers to a different data-generation run.");
    MethodInputs inputs;
    const bool preprocessed = config.has(L"preprocessing_directory");
    const auto projectionField =
        config.value(L"projection_image", preprocessed ? L"preprocessed_image_path" : L"normalized_image_path");
    if (!preprocessed)
    {
        require(projectionField == L"image_path" || projectionField == L"normalized_image_path",
                L"A method without preprocessing must select image_path or normalized_image_path.");
        for (const auto& entry : source.views)
            inputs.images.emplace(entry.first,
                                  projectionField == L"image_path" ? entry.second.image : entry.second.normalizedImage);
        return inputs;
    }
    require(projectionField == L"preprocessed_image_path",
            L"A method with preprocessing must select preprocessed_image_path.");
    inputs.preprocessingDirectory = resolveRunDirectory(resolve(parent, config.value(L"preprocessing_directory", L"")));
    inputs.preprocessingDataset = rg::FilePath::join(inputs.preprocessingDirectory, L"dataset.json");
    auto dataset = loadJson(inputs.preprocessingDataset);
    const auto prepared = dataset.root();
    require(prepared.value(L"status", L"") == L"complete" && prepared.value(L"stage", L"") == L"preprocessing" &&
                prepared.value(L"filter", L"") == L"Rigel.AIE" && prepared.value(L"geometry_preserved", false),
            L"Analysis requires completed, geometry-preserving Rigel AIE preprocessing inputs.");
    require(pathKey(resolve(inputs.preprocessingDirectory, prepared.value(L"source_data_generation_directory", L""))) ==
                    pathKey(source.directory) &&
                pathKey(resolve(inputs.preprocessingDirectory, prepared.value(L"source_dataset_manifest", L""))) ==
                    pathKey(rg::FilePath::join(source.directory, L"dataset.json")) &&
                pathKey(resolve(inputs.preprocessingDirectory, prepared.value(L"source_projections_manifest", L""))) ==
                    pathKey(source.projectionsManifestPath),
            L"Preprocessing provenance differs from the validated original capture.");
    const auto sourceField = prepared.value(L"source_projection_image", L"");
    require(sourceField == L"image_path" || sourceField == L"normalized_image_path",
            L"Preprocessing must identify its original source projection image field.");
    inputs.preprocessingProjections =
        resolve(inputs.preprocessingDirectory, prepared.value(L"projections_manifest", L""));
    const auto projectionsParent = rg::FilePath::getEnclosingDirectory(inputs.preprocessingProjections);
    auto projections = loadJson(inputs.preprocessingProjections);
    require(projections.root().value(L"status", L"") == L"complete" &&
                projections.root().value(L"stage", L"") == L"preprocessing" &&
                pathKey(resolve(projectionsParent, projections.root().value(L"source_data_generation_directory",
                                                                            L""))) == pathKey(source.directory),
            L"The preprocessing projection index is incomplete or names another capture.");
    const auto entries = projections.root().child(L"projections");
    require(entries.isArray() && entries.numChildren() == source.views.size() &&
                integer(prepared.child(L"images_expected")) == source.views.size() &&
                integer(prepared.child(L"images_completed")) == source.views.size(),
            L"Preprocessing image totals differ from the complete original capture.");
    // Match the same identity/geometry/provenance contract used by Config.cpp's
    // selectPreprocessedImages; original images remain the source of GT geometry.
    auto originals = loadJson(source.projectionsManifestPath);
    const auto originalParent = rg::FilePath::getEnclosingDirectory(source.projectionsManifestPath);
    std::map<ViewKey, rg::JsonNode> originalByView;
    for (const auto& entry : originals.root().child(L"projections").children())
    {
        const ViewKey key{std::wstring(entry.value(L"volume_id", L"").c_str()), integer(entry.child(L"photons")),
                          integer(entry.child(L"view_index"))};
        require(source.views.count(key) == 1 && originalByView.emplace(key, entry).second,
                L"Original capture projection identities changed during analysis.");
    }
    require(originalByView.size() == source.views.size(), L"Original capture projection identities are incomplete.");
    std::set<std::wstring> uniqueOutputs;
    const auto prefix = pathKey(inputs.preprocessingDirectory) + L"\\";
    for (const auto& entry : entries.children())
    {
        const ViewKey key{std::wstring(entry.value(L"volume_id", L"").c_str()), integer(entry.child(L"photons")),
                          integer(entry.child(L"view_index"))};
        require(entry.isObject() && source.views.count(key) == 1,
                L"A preprocessing projection references an unknown original volume/photon/view.");
        const auto& original = source.views.at(key);
        const auto originalEntry = originalByView.at(key);
        const auto& volume = source.volumes.at(std::get<0>(key)).settings;
        const auto& sourceImage = sourceField == L"image_path" ? original.image : original.normalizedImage;
        require(
            entry.value(L"status", L"") == L"complete" && entry.value(L"preprocessing_filter", L"") == L"Rigel.AIE" &&
                pathKey(resolve(projectionsParent, entry.value(L"source_image_path", L""))) == pathKey(sourceImage) &&
                pathKey(resolve(projectionsParent, entry.value(L"defects_path", L""))) == pathKey(original.defectsPath),
            L"A preprocessing image is incomplete or names a different source image/annotations.");
        const auto annotated = entry.child(L"has_defect_annotations");
        require(annotated.valid() && annotated.as(false) == annotated.as(true) && annotated.as(false) &&
                    entry.value(L"rotation_axis", L"") == volume.rotationAxis &&
                    std::abs(number(entry.child(L"gantry_angle_deg")) - original.angle) < 1e-5 &&
                    std::abs(number(entry.child(L"scan_z_mm")) -
                             generation::viewZPosition(volume, static_cast<unsigned int>(std::get<2>(key)))) < 1e-6,
                L"Preprocessing changed source acquisition geometry or annotation availability.");
        for (const auto* field : {L"volume_index", L"angle_index", L"z_position_index", L"random_seed"})
            require(integer(entry.child(field)) == integer(originalEntry.child(field)),
                    L"Preprocessing changed a source acquisition index or seed.");
        for (const auto* field : {L"job", L"result"})
            require(pathKey(resolve(projectionsParent, entry.value(field, L""))) ==
                        pathKey(resolve(originalParent, originalEntry.value(field, L""))),
                    L"Preprocessing names a different source acquisition job/result.");
        const auto image = resolve(projectionsParent, entry.value(L"preprocessed_image_path", L""));
        const auto imageKey = pathKey(image);
        require(imageKey.compare(0, prefix.size(), prefix) == 0 && rg::File::exists(image) &&
                    uniqueOutputs.insert(imageKey).second && inputs.images.emplace(key, image).second,
                L"Preprocessed images must exist uniquely inside their run and have unique capture identities.");
    }
    return inputs;
}
struct ViewResult
{
    uint64_t view = 0;
    double angle = 0;
    ConfusionCounts counts, scoreCounts;
    uint64_t eligible = 0, detected = 0, excluded = 0;
    rg::String preview;
};
struct GroupResult
{
    rg::String volumeId;
    uint64_t photons = 0;
    std::vector<ViewResult> views;
    ConfusionCounts counts2D, counts3D, scores2D, scores3D;
    uint64_t eligible3D = 0, detected3D = 0, excluded3D = 0;
    std::map<rg::String, double> reportedTimings;
};
struct MethodAnalysis
{
    MethodResult method;
    rg::String implementation;
    rg::String evaluationScope;
    std::vector<GroupResult> groups;
};
std::pair<uint64_t, bool> overlap(const std::vector<unsigned char>& truth, const std::vector<unsigned char>& prediction)
{
    uint64_t count = 0;
    bool hit = false;
    for (size_t index = 0; index < truth.size(); ++index)
        if (truth[index])
        {
            ++count;
            hit = hit || prediction[index] != 0;
        }
    return {count, hit};
}
void savePreview(const rg::String& path, const std::array<unsigned int, 2>& size, const std::vector<float>& image,
                 const std::vector<unsigned char>& truth, const std::vector<unsigned char>& prediction)
{
    require(size[0] <= std::numeric_limits<unsigned int>::max() / 3, L"Preview is too wide.");
    const auto limits = std::minmax_element(image.begin(), image.end());
    const double low = *limits.first, span = std::max(1e-20, static_cast<double>(*limits.second) - low);
    std::vector<rg::rgb> pixels(static_cast<size_t>(size[0]) * 3 * size[1]);
    for (unsigned int row = 0; row < size[1]; ++row)
        for (unsigned int column = 0; column < size[0]; ++column)
        {
            const auto index = static_cast<size_t>(row) * size[0] + column;
            const auto gray = static_cast<unsigned char>(std::clamp((image[index] - low) / span * 255, 0.0, 255.0));
            const auto offset = static_cast<size_t>(row) * size[0] * 3 + column;
            pixels[offset] = rg::rgb(gray, gray, gray);
            pixels[offset + size[0]] = truth[index] ? rg::rgb(240, 240, 240) : rg::rgb(12, 18, 25);
            pixels[offset + 2 * size[0]] =
                truth[index] ? (prediction[index] ? rg::rgb(47, 194, 133) : rg::rgb(246, 194, 76))
                             : (prediction[index] ? rg::rgb(235, 85, 104) : rg::rgb(gray / 3, gray / 3, gray / 3));
        }
    const auto preview = RgImage2rgb::New(RgMemHost, rgSize2u(size[0] * 3, size[1]));
    preview->upload(pixels.data());
    require(rg::Directory::ensureExists(rg::FilePath::getEnclosingDirectory(path)),
            L"Cannot create preview directory.");
    rgSaveImage(path, preview);
}
std::vector<MethodAnalysis> inspect(const Settings& settings, const rg::String& previewDirectory)
{
    require(settings.executionMode == L"analyze" || settings.executionMode == L"validate",
            L"Analysis mode must be analyze or validate.");
    require(std::isfinite(settings.scoreThreshold) && settings.scoreThreshold >= 0 && settings.scoreThreshold <= 1,
            L"Secondary score threshold must lie in [0,1].");
    require(!settings.methodResults.empty() && !settings.outputDirectory.empty(),
            L"Analysis methods/output directory are required.");
    const auto source = readSource(settings);
    std::set<rg::String> names;
    std::vector<MethodAnalysis> output;
    size_t previewIndex = 0;
    for (const auto& method : settings.methodResults)
    {
        require(!method.name.empty() && names.insert(method.name).second,
                L"Analysis method names must be unique and nonempty.");
        const auto directory = resolveRunDirectory(method.directory);
        auto manifest = loadJson(rg::FilePath::join(directory, L"dataset.json"));
        const auto root = manifest.root();
        require(root.value(L"status", L"") == L"complete", L"Only complete method result datasets can be analyzed.");
        require(pathKey(resolve(directory, root.value(L"source_data_generation_directory", L""))) ==
                    pathKey(source.directory),
                L"Method results refer to a different data-generation run.");
        const auto groups = root.child(L"groups");
        require(groups.isArray() && groups.numChildren() == source.groups.size(),
                L"Method result groups are incomplete or extra.");
        require(integer(root.child(L"groups_expected")) == source.groups.size() &&
                    integer(root.child(L"groups_completed")) == source.groups.size(),
                L"Method completion totals are inconsistent.");
        MethodAnalysis result{{method.name, directory},
                              root.value(L"method", L""),
                              root.value(L"evaluation_scope", L"training overlap is unspecified for this model"),
                              {}};
        require(result.implementation == L"method1_anomaly" || result.implementation == L"method2_segmentation",
                L"Method result implementation identifier is unsupported.");
        std::map<std::wstring, MethodInputs> inputCache;
        std::set<GroupKey> seen;
        for (const auto& group : groups.children())
        {
            require(group.value(L"status", L"") == L"complete", L"A method group is not complete.");
            const rg::String volumeId = group.value(L"volume_id", L"");
            const uint64_t photons = integer(group.child(L"photons"));
            const GroupKey key{std::wstring(volumeId.c_str()), photons};
            require(source.groups.count(key) == 1 && seen.insert(key).second,
                    L"Method group pairing is unknown or duplicated.");
            const auto& volume = source.volumes.at(key.first);
            const auto& selected = volume.settings;
            require(pathKey(resolve(directory, group.value(L"source_volume_metadata", L""))) ==
                            pathKey(selected.metadataPath) &&
                        pathKey(resolve(directory, group.value(L"source_defects", L""))) ==
                            pathKey(selected.defectsPath),
                    L"Method group ground-truth metadata/defect paths do not match its source volume.");
            generation::ProjectionGeometry geometry{selected.sodMm,
                                                    selected.sddMm,
                                                    selected.detectorSize,
                                                    selected.detectorPitchMm,
                                                    selected.detectorThicknessMm,
                                                    selected.rotationAxis};
            const auto reportPath = resolve(directory, group.value(L"run_report", L""));
            const auto reportParent = rg::FilePath::getEnclosingDirectory(reportPath);
            auto report = loadJson(reportPath);
            require(report.root().value(L"status", L"") == L"complete" &&
                        report.root().value(L"volume_id", L"") == volumeId &&
                        integer(report.root().child(L"photons")) == photons &&
                        report.root().value(L"method", L"") == result.implementation &&
                        pathKey(resolve(reportParent, report.root().value(L"source_data_generation_directory", L""))) ==
                            pathKey(source.directory),
                    L"A method group run report is incomplete or refers to a different source/group/method.");
            const auto configurationPath = resolve(directory, group.value(L"configuration", L""));
            const auto configurationKey = pathKey(configurationPath);
            auto cached = inputCache.find(configurationKey);
            if (cached == inputCache.end())
                cached = inputCache.emplace(configurationKey, readMethodInputs(configurationPath, source)).first;
            const auto& inputs = cached->second;
            if (!inputs.preprocessingDirectory.empty())
            {
                require(
                    pathKey(resolve(directory, root.value(L"source_preprocessing_directory", L""))) ==
                            pathKey(inputs.preprocessingDirectory) &&
                        pathKey(resolve(directory, root.value(L"source_preprocessing_dataset", L""))) ==
                            pathKey(inputs.preprocessingDataset) &&
                        pathKey(resolve(directory, root.value(L"source_preprocessing_projections", L""))) ==
                            pathKey(inputs.preprocessingProjections) &&
                        pathKey(resolve(reportParent, report.root().value(L"source_preprocessing_directory", L""))) ==
                            pathKey(inputs.preprocessingDirectory),
                    L"Method result preprocessing provenance differs from its validated configuration.");
            }
            auto fusedMetadata = loadJson(resolve(directory, group.value(L"fused_volume_metadata", L"")));
            require(fusedMetadata.root().value(L"dtype", L"") == L"float32" &&
                        fusedMetadata.root().value(L"byte_order", L"") == L"little_endian",
                    L"Fused volume format must be headerless float32 little_endian.");
            const auto grid = readGrid(fusedMetadata.root());
            sameGrid(volume.grid, grid);
            // Grid tolerance allows native float round-off, not a different ground truth.
            // Anchor labels to the original source voxel centers for every method.
            const auto truth3D = volumeGroundTruth(selected.defects, volume.grid);
            const auto prediction3D =
                binary(loadRaw(resolve(directory, group.value(L"fused_mask", L"")), grid), 0, true);
            const auto scores3D = binary(loadRaw(resolve(directory, group.value(L"fused_score", L"")), grid),
                                         settings.scoreThreshold, false);
            GroupResult groupResult{
                volumeId, photons, {}, {}, evaluateMasks(truth3D, prediction3D), {}, evaluateMasks(truth3D, scores3D)};
            for (const auto* timing :
                 {L"model_load_ms", L"inference_total_ms", L"inference_mean_ms", L"fusion_and_projection_total_ms"})
                if (report.root().has(timing))
                {
                    const auto value = number(report.root().child(timing));
                    require(value >= 0, L"Reported inference/fusion timing must be nonnegative.");
                    groupResult.reportedTimings.emplace(timing, value);
                }
            for (const auto& defect : selected.defects)
            {
                const auto sampled = overlap(volumeGroundTruth({defect}, volume.grid), prediction3D);
                if (sampled.first)
                {
                    ++groupResult.eligible3D;
                    groupResult.detected3D += sampled.second ? 1 : 0;
                }
                else
                    ++groupResult.excluded3D;
            }
            const auto views = group.child(L"views");
            require(views.isArray() && views.numChildren() == source.groups.at(key).size(),
                    L"Method views are incomplete or extra.");
            std::set<uint64_t> seenViews;
            for (const auto& view : views.children())
            {
                const auto index = integer(view.child(L"view_index"));
                require(source.groups.at(key).count(index) == 1 && seenViews.insert(index).second,
                        L"Method view pairing is unknown or duplicated.");
                geometry.scanZMm = generation::viewZPosition(selected, static_cast<unsigned int>(index));
                const auto& original = source.views.at({key.first, photons, index});
                const auto& sourceImage = inputs.images.at({key.first, photons, index});
                const double angle = number(view.child(L"gantry_angle_deg"));
                require(std::abs(angle - original.angle) < 1e-5 &&
                            pathKey(resolve(directory, view.value(L"image", L""))) == pathKey(sourceImage) &&
                            pathKey(resolve(directory, view.value(L"defects_path", L""))) ==
                                pathKey(original.defectsPath),
                        L"Method view source image, annotations or angle does not match the original projection.");
                const auto image = loadImage(sourceImage, geometry.detectorSize);
                const auto prediction = binary(
                    loadImage(resolve(directory, view.value(L"detection_mask", L"")), geometry.detectorSize), 0, true);
                const auto scores =
                    binary(loadImage(resolve(directory, view.value(L"score_image", L"")), geometry.detectorSize),
                           settings.scoreThreshold, false);
                const auto truth = projectedGroundTruth(selected.defects, geometry, angle);
                ViewResult viewResult{index, angle, evaluateMasks(truth, prediction), evaluateMasks(truth, scores)};
                for (const auto& defect : selected.defects)
                {
                    const auto projected = generation::projectDefect(defect, geometry, angle);
                    if (!projected.visible || projected.clipped)
                    {
                        ++viewResult.excluded;
                        continue;
                    }
                    const auto sampled = overlap(projectedGroundTruth({defect}, geometry, angle), prediction);
                    if (!sampled.first)
                        ++viewResult.excluded;
                    else
                    {
                        ++viewResult.eligible;
                        viewResult.detected += sampled.second ? 1 : 0;
                    }
                }
                if (!previewDirectory.empty())
                {
                    viewResult.preview = rg::format(L"previews/view_%06zu.png", previewIndex++);
                    savePreview(rg::FilePath::join(previewDirectory, viewResult.preview), geometry.detectorSize, image,
                                truth, prediction);
                }
                groupResult.counts2D += viewResult.counts;
                groupResult.scores2D += viewResult.scoreCounts;
                groupResult.views.push_back(viewResult);
            }
            result.groups.push_back(std::move(groupResult));
        }
        output.push_back(std::move(result));
    }
    return output;
}
void writeValue(rg::JsonNode node, const wchar_t* key, const std::optional<double>& value)
{
    auto child = node.touch(key);
    if (value)
        child.assign(*value);
}
void writeMetrics(rg::JsonNode node, const ConfusionCounts& counts)
{
    node.set(L"true_positive", static_cast<INT64>(counts.truePositive));
    node.set(L"false_positive", static_cast<INT64>(counts.falsePositive));
    node.set(L"false_negative", static_cast<INT64>(counts.falseNegative));
    node.set(L"true_negative", static_cast<INT64>(counts.trueNegative));
    const auto metrics = calculateMetrics(counts);
    writeValue(node, L"precision", metrics.precision);
    writeValue(node, L"recall", metrics.recall);
    writeValue(node, L"f1", metrics.f1);
    writeValue(node, L"dice", metrics.dice);
    writeValue(node, L"iou", metrics.iou);
}
void writeObject(rg::JsonNode node, uint64_t eligible, uint64_t detected, uint64_t excluded)
{
    node.set(L"eligible", static_cast<INT64>(eligible));
    node.set(L"detected", static_cast<INT64>(detected));
    node.set(L"excluded", static_cast<INT64>(excluded));
    writeValue(node, L"recall",
               eligible ? std::optional<double>(static_cast<double>(detected) / eligible) : std::nullopt);
}
void writeMacro(rg::JsonNode node, const std::vector<ConfusionCounts>& rows)
{
    const std::array<const wchar_t*, 5> names{L"precision", L"recall", L"f1", L"dice", L"iou"};
    std::array<double, 5> sums{};
    std::array<uint64_t, 5> counts{};
    for (const auto& row : rows)
    {
        const auto metrics = calculateMetrics(row);
        const std::array<std::optional<double>, 5> values{metrics.precision, metrics.recall, metrics.f1, metrics.dice,
                                                          metrics.iou};
        for (size_t index = 0; index < values.size(); ++index)
            if (values[index])
            {
                sums[index] += *values[index];
                ++counts[index];
            }
    }
    for (size_t index = 0; index < names.size(); ++index)
    {
        writeValue(node, names[index],
                   counts[index] ? std::optional<double>(sums[index] / counts[index]) : std::nullopt);
        node.touch(L"defined_samples").set(names[index], static_cast<INT64>(counts[index]));
    }
    node.set(L"sample_count", static_cast<INT64>(rows.size()));
}
std::wstring textValue(const std::optional<double>& value)
{
    if (!value)
        return L"";
    std::wostringstream stream;
    stream.precision(8);
    stream << *value;
    return stream.str();
}
std::wstring escape(const rg::String& value, bool html)
{
    std::wstring result;
    for (const wchar_t character : std::wstring(value.c_str()))
    {
        if (html && character == L'&')
            result += L"&amp;";
        else if (html && character == L'<')
            result += L"&lt;";
        else if (html && character == L'>')
            result += L"&gt;";
        else if (html && character == L'\"')
            result += L"&quot;";
        else if (!html && character == L'\"')
            result += L"\"\"";
        else
            result += character;
    }
    return html ? result : L"\"" + result + L"\"";
}
void writeText(const rg::String& path, const std::wstring& value)
{
    require(value.size() <= std::numeric_limits<int>::max(), L"Analysis text report is too large.");
    const int length =
        WideCharToMultiByte(CP_UTF8, 0, value.c_str(), static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    require(length > 0, L"Cannot encode analysis report as UTF-8.");
    std::string bytes(static_cast<size_t>(length), '\0');
    require(WideCharToMultiByte(CP_UTF8, 0, value.c_str(), static_cast<int>(value.size()), bytes.data(), length,
                                nullptr, nullptr) == length,
            L"Cannot encode analysis report as UTF-8.");
    require(rg::File::write(path, bytes.data(), bytes.size()) == bytes.size(), L"Cannot write analysis report.");
}
void csvRow(std::wostringstream& stream, const rg::String& name, const GroupResult& group, const wchar_t* scope,
            const std::optional<uint64_t>& view, const ConfusionCounts& counts)
{
    const auto metrics = calculateMetrics(counts);
    stream << escape(name, false) << ',' << escape(group.volumeId, false) << ',' << group.photons << ',' << scope
           << ',';
    if (view)
        stream << *view;
    stream << ',' << counts.truePositive << ',' << counts.falsePositive << ',' << counts.falseNegative << ','
           << counts.trueNegative << ',' << textValue(metrics.precision) << ',' << textValue(metrics.recall) << ','
           << textValue(metrics.f1) << ',' << textValue(metrics.dice) << ',' << textValue(metrics.iou) << '\n';
}
ConfusionCounts& ConfusionCounts::operator+=(const ConfusionCounts& other)
{
    truePositive += other.truePositive;
    falsePositive += other.falsePositive;
    falseNegative += other.falseNegative;
    trueNegative += other.trueNegative;
    return *this;
}
ConfusionCounts evaluateMasks(const std::vector<unsigned char>& truth, const std::vector<unsigned char>& prediction)
{
    require(truth.size() == prediction.size(), L"Truth and prediction masks must have identical sizes.");
    ConfusionCounts counts;
    for (size_t index = 0; index < truth.size(); ++index)
        if (truth[index])
        {
            if (prediction[index])
                ++counts.truePositive;
            else
                ++counts.falseNegative;
        }
        else if (prediction[index])
            ++counts.falsePositive;
        else
            ++counts.trueNegative;
    return counts;
}
Metrics calculateMetrics(const ConfusionCounts& counts)
{
    const double tp = static_cast<double>(counts.truePositive), fp = static_cast<double>(counts.falsePositive),
                 fn = static_cast<double>(counts.falseNegative);
    const auto ratio = [](double numerator, double denominator) -> std::optional<double> {
        return denominator > 0 ? std::optional<double>(numerator / denominator) : std::nullopt;
    };
    return {ratio(tp, tp + fp), ratio(tp, tp + fn), ratio(2 * tp, 2 * tp + fp + fn), ratio(2 * tp, 2 * tp + fp + fn),
            ratio(tp, tp + fp + fn)};
}
std::vector<unsigned char> volumeGroundTruth(const std::vector<Defect>& defects, const VolumeGrid& grid)
{
    std::vector<unsigned char> mask(voxelCount(grid), 0);
    std::vector<Ellipsoid> ellipsoids;
    for (const auto& defect : defects)
        ellipsoids.emplace_back(defect);
    if (ellipsoids.empty())
        return mask;
    for (unsigned int z = 0; z < grid.size[2]; ++z)
        for (unsigned int y = 0; y < grid.size[1]; ++y)
            for (unsigned int x = 0; x < grid.size[0]; ++x)
            {
                const std::array<unsigned int, 3> index{x, y, z};
                auto point = grid.originMm;
                for (int axis = 0; axis < 3; ++axis)
                    for (int component = 0; component < 3; ++component)
                        point[component] += index[axis] * grid.spacingMm[axis] * grid.directions[axis][component];
                const auto offset = (static_cast<size_t>(z) * grid.size[1] + y) * grid.size[0] + x;
                for (const auto& ellipsoid : ellipsoids)
                    if (ellipsoid.contains(point))
                    {
                        mask[offset] = 1;
                        break;
                    }
            }
    return mask;
}
std::vector<unsigned char> projectedGroundTruth(const std::vector<Defect>& defects,
                                                const generation::ProjectionGeometry& geometry, double angleDeg)
{
    const auto projected = generation::projectDefects(defects, geometry, angleDeg);
    const size_t count = static_cast<size_t>(geometry.detectorSize[0]) * geometry.detectorSize[1];
    std::vector<unsigned char> mask(count, 0);
    const auto camera = acquisitionRotation(geometry.rotationAxis, -angleDeg);
    const double sdd = geometry.sddMm - geometry.detectorThicknessMm / 2;
    for (size_t index = 0; index < defects.size(); ++index)
    {
        const auto& projection = projected[index];
        require(projection.status != L"intersects_source_plane" && projection.status != L"intersects_detector_plane",
                L"A defect crossing a source/detector plane cannot be scored with a bounded silhouette.");
        if (!projection.projectable || !projection.visible)
            continue;
        const Ellipsoid ellipsoid(defects[index]);
        DefectMatrix3 inverse{};
        for (int row = 0; row < 3; ++row)
            for (int column = 0; column < 3; ++column)
                for (int left = 0; left < 3; ++left)
                    for (int right = 0; right < 3; ++right)
                        inverse[row][column] +=
                            camera[row][left] * ellipsoid.inverse[left][right] * camera[column][right];
        auto scanCenter = ellipsoid.center;
        scanCenter[2] -= geometry.scanZMm;
        auto center = rotateAcquisitionPoint(camera, scanCenter);
        center[1] += geometry.sodMm;
        std::array<double, 3> bc{};
        double constant = -1;
        for (int row = 0; row < 3; ++row)
        {
            for (int column = 0; column < 3; ++column)
                bc[row] += inverse[row][column] * center[column];
            constant += center[row] * bc[row];
        }
        const int minX = static_cast<int>(std::ceil(std::max(0.0, projection.boundingBoxPixels[0])));
        const int maxX =
            static_cast<int>(std::floor(std::min(geometry.detectorSize[0] - 1.0, projection.boundingBoxPixels[2])));
        const int minY = static_cast<int>(std::ceil(std::max(0.0, projection.boundingBoxPixels[1])));
        const int maxY =
            static_cast<int>(std::floor(std::min(geometry.detectorSize[1] - 1.0, projection.boundingBoxPixels[3])));
        for (int row = minY; row <= maxY; ++row)
            for (int column = minX; column <= maxX; ++column)
            {
                const std::array<double, 3> ray{
                    (column - (geometry.detectorSize[0] - 1.0) / 2) * geometry.detectorPitchMm[0], sdd,
                    (row - (geometry.detectorSize[1] - 1.0) / 2) * geometry.detectorPitchMm[1]};
                double quadratic = 0, linear = 0;
                for (int left = 0; left < 3; ++left)
                {
                    linear += ray[left] * bc[left];
                    for (int right = 0; right < 3; ++right)
                        quadratic += ray[left] * inverse[left][right] * ray[right];
                }
                const double discriminant = linear * linear - quadratic * constant;
                const double tolerance = 1e-12 * std::max(std::abs(linear * linear), std::abs(quadratic * constant));
                if (linear > 0 && discriminant >= -tolerance)
                    mask[static_cast<size_t>(row) * geometry.detectorSize[0] + column] = 1;
            }
    }
    return mask;
}
} // namespace

Settings loadSettings(const rg::String& configPath)
{
    auto document = loadJson(configPath);
    const auto root = document.root();
    Settings settings;
    const auto parent = rg::FilePath::getEnclosingDirectory(rg::FilePath::getAbsolutePath(configPath));
    settings.dataGenerationDirectory = resolve(parent, root.value(L"data_generation_directory", L""));
    settings.outputDirectory = resolve(parent, root.value(L"output_directory", L""));
    settings.executionMode = root.value(L"execution_mode", L"analyze");
    if (root.has(L"score_threshold"))
        settings.scoreThreshold = number(root.child(L"score_threshold"));
    const auto methods = root.child(L"method_results");
    require(methods.isArray() && methods.numChildren() > 0, L"Analysis requires method_results entries.");
    for (const auto& method : methods.children())
        settings.methodResults.push_back(
            {method.value(L"name", L""), resolve(parent, method.value(L"directory", L""))});
    return settings;
}
void validateInputs(const Settings& settings)
{
    inspect(settings, L"");
}
rg::String analyzeDataset(const Settings& settings)
{
    // Resolve latest pointers once: a concurrently published run must not change
    // either the inputs being analyzed or the provenance written after analysis.
    auto frozenSettings = settings;
    frozenSettings.dataGenerationDirectory = resolveRunDirectory(settings.dataGenerationDirectory);
    for (auto& method : frozenSettings.methodResults)
        method.directory = resolveRunDirectory(method.directory);
    // Validate everything before publishing or creating any successful result.
    validateInputs(frozenSettings);
    const auto directory = createRunDirectory(frozenSettings.outputDirectory);
    const auto methods = inspect(frozenSettings, directory);
    rg::JsonDocument report;
    report.parse(L"{\"methods\":[]}");
    auto root = report.root();
    root.set(L"status", L"complete");
    root.set(L"source_data_generation_directory", frozenSettings.dataGenerationDirectory);
    root.set(L"primary_prediction", L"positive values in final detection_mask and fused_mask");
    root.set(L"score_threshold", frozenSettings.scoreThreshold);
    root.set(L"score_metrics_convention",
             L"secondary thresholded score_image/fused_score; Method1 CAM is an uncalibrated heatmap, not a "
             L"probability; primary metrics use final method masks");
    root.set(L"ground_truth_2d",
             L"nominal ideal point-source perspective ray intersections with rotated ellipsoids at TIFF pixel centers");
    root.set(L"ground_truth_3d", L"union of explicitly annotated ellipsoids at world-coordinate voxel centers; "
                                 L"material background is not a defect label");
    root.set(L"object_recall_convention", L"at least one positive prediction sample overlaps a defect; 2D excludes "
                                          L"clipped/outside/unsampled defects; 3D excludes unsampled defects");
    root.set(
        L"undefined_metrics",
        L"JSON null and blank CSV cells; macro averages include only defined values with per-metric sample counts");
    std::wostringstream csv, html;
    csv << L"method,volume_id,photons,scope,view_index,true_positive,false_positive,false_negative,true_negative,"
           L"precision,recall,f1,dice,iou\n";
    html << L"<!doctype html><html lang='en'><meta charset='utf-8'><meta name='viewport' "
            L"content='width=device-width,initial-scale=1'>"
            L"<title>X-ray defect analysis</title><style>body{font:16px system-ui;margin:36px "
            L"auto;max-width:1200px;background:#111923;color:#e4edf5;padding:0 20px}"
            L"table{width:100%;border-collapse:collapse}th,td{padding:10px;border-bottom:1px solid "
            L"#344252;text-align:left}"
            L"img{max-width:100%;image-rendering:auto}details{margin:16px "
            L"0;padding:16px;background:#1c2936;border-radius:10px}a{color:#80c9ff}"
            L"small{color:#b0c3d3}.tp{color:#2fc285}.fn{color:#f6c24c}.fp{color:#eb5568}</style><h1>X-ray defect "
            L"analysis</h1>"
            L"<p>Primary metrics evaluate the final method masks. Ground truth uses nominal rotated ellipsoid "
            L"geometry. Undefined values are shown as —.</p>"
            L"<p><a href='metrics.json'>Metrics JSON</a> · <a href='metrics.csv'>Metrics CSV</a></p>";
    for (const auto& method : methods)
        html << L"<p><strong>" << escape(method.method.name, true) << L" evaluation:</strong> "
             << escape(method.evaluationScope, true) << L".</p>";
    html << L"<h2>Volume and photon series</h2>"
            L"<table><tr><th>Method</th><th>Volume</th><th>Photons</th><th>2D Dice</th><th>2D IoU</th><th>3D "
            L"Dice</th><th>3D IoU</th></tr>";
    std::wostringstream previews;
    for (const auto& method : methods)
    {
        auto node = root.child(L"methods").append();
        node.set(L"name", method.method.name);
        node.set(L"directory", method.method.directory);
        node.set(L"implementation", method.implementation);
        node.set(L"evaluation_scope", method.evaluationScope);
        ConfusionCounts total2D, total3D, scoreTotal2D, scoreTotal3D;
        std::vector<ConfusionCounts> rows2D, rows3D;
        for (const auto& group : method.groups)
        {
            auto groupNode = node.touch(L"groups").append();
            groupNode.set(L"volume_id", group.volumeId);
            groupNode.set(L"photons", static_cast<INT64>(group.photons));
            for (const auto& timing : group.reportedTimings)
                groupNode.touch(L"reported_timings_ms").set(timing.first, timing.second);
            writeMetrics(groupNode.touch(L"metrics_2d").touch(L"micro"), group.counts2D);
            writeMetrics(groupNode.touch(L"metrics_3d"), group.counts3D);
            writeMetrics(groupNode.touch(L"score_metrics_2d"), group.scores2D);
            writeMetrics(groupNode.touch(L"score_metrics_3d"), group.scores3D);
            writeObject(groupNode.touch(L"object_metrics_3d"), group.eligible3D, group.detected3D, group.excluded3D);
            std::vector<ConfusionCounts> groupRows;
            for (const auto& view : group.views)
            {
                auto viewNode = groupNode.touch(L"views").append();
                viewNode.set(L"view_index", static_cast<INT64>(view.view));
                viewNode.set(L"gantry_angle_deg", view.angle);
                viewNode.set(L"preview", view.preview);
                writeMetrics(viewNode.touch(L"metrics"), view.counts);
                writeMetrics(viewNode.touch(L"score_metrics"), view.scoreCounts);
                writeObject(viewNode.touch(L"object_metrics"), view.eligible, view.detected, view.excluded);
                groupRows.push_back(view.counts);
                rows2D.push_back(view.counts);
                csvRow(csv, method.method.name, group, L"2d_view", view.view, view.counts);
                csvRow(csv, method.method.name, group, L"2d_score_view", view.view, view.scoreCounts);
                previews << L"<details><summary>" << escape(method.method.name, true) << L" · "
                         << escape(group.volumeId, true) << L" · " << group.photons << L" photons · view " << view.view
                         << L"</summary><p>Left: projection. Middle: ground truth. Right: prediction overlay. "
                            L"<span class='tp'>Green = true positive</span>; <span class='fn'>yellow = missed "
                            L"defect</span>; <span class='fp'>red = false positive</span>.</p>"
                         << L"<img alt='Projection, ground truth and prediction comparison' loading='lazy' src='"
                         << view.preview.c_str() << L"'></details>";
            }
            writeMacro(groupNode.touch(L"metrics_2d").touch(L"macro"), groupRows);
            total2D += group.counts2D;
            total3D += group.counts3D;
            scoreTotal2D += group.scores2D;
            scoreTotal3D += group.scores3D;
            rows3D.push_back(group.counts3D);
            csvRow(csv, method.method.name, group, L"2d_micro", std::nullopt, group.counts2D);
            csvRow(csv, method.method.name, group, L"3d_voxel", std::nullopt, group.counts3D);
            csvRow(csv, method.method.name, group, L"3d_score_voxel", std::nullopt, group.scores3D);
            const auto two = calculateMetrics(group.counts2D), three = calculateMetrics(group.counts3D);
            const auto display = [](const std::optional<double>& value) { return value ? textValue(value) : L"—"; };
            html << L"<tr><td>" << escape(method.method.name, true) << L"</td><td>" << escape(group.volumeId, true)
                 << L"</td><td>" << group.photons << L"</td><td>" << display(two.dice) << L"</td><td>"
                 << display(two.iou) << L"</td><td>" << display(three.dice) << L"</td><td>" << display(three.iou)
                 << L"</td></tr>";
        }
        writeMetrics(node.touch(L"metrics_2d").touch(L"micro"), total2D);
        writeMacro(node.touch(L"metrics_2d").touch(L"macro"), rows2D);
        writeMetrics(node.touch(L"metrics_3d").touch(L"micro"), total3D);
        writeMacro(node.touch(L"metrics_3d").touch(L"macro"), rows3D);
        writeMetrics(node.touch(L"score_metrics_2d"), scoreTotal2D);
        writeMetrics(node.touch(L"score_metrics_3d"), scoreTotal3D);
    }
    html << L"</table><h2>Projection comparisons</h2>" << previews.str()
         << L"<p><small>Object recall requires at least one overlapping positive sample. "
            L"2D objects crossing the detector boundary or having no sampled pixels are excluded. 3D objects having no "
            L"sampled voxels are excluded. "
            L"Macro means omit undefined samples; micro totals combine confusion counts across resolutions. Secondary "
            L"score metrics are available in JSON/CSV.</small></p></html>";
    report.save(rg::FilePath::join(directory, L"metrics.json"));
    writeText(rg::FilePath::join(directory, L"metrics.csv"), csv.str());
    writeText(rg::FilePath::join(directory, L"dashboard.html"), html.str());
    // Common latest-run resolver uses a completed dataset.json marker.
    rg::JsonDocument manifest;
    manifest.root().set(L"status", L"complete");
    manifest.root().set(L"metrics", L"metrics.json");
    manifest.root().set(L"dashboard", L"dashboard.html");
    manifest.root().set(L"source_data_generation_directory", frozenSettings.dataGenerationDirectory);
    manifest.save(rg::FilePath::join(directory, L"dataset.json"));
    publishLatestRun(frozenSettings.outputDirectory, directory);
    return directory;
}
} // namespace xray::analysis
