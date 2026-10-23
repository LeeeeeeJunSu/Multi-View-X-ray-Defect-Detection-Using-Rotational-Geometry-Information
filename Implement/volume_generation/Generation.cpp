#include "VolumeGeneration.h"
#include "FieldOfView.h"
#include "DatasetPaths.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <iostream>
#include <Windows.h>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace xray::volume_generation
{
namespace
{
constexpr unsigned int placementAttempts = 10000;

template <typename T, size_t N> void writeArray(rg::JsonNode node, const std::array<T, N>& values)
{
    for (const auto value : values)
        node.append().assign(static_cast<double>(value));
}

void writeObject(rg::JsonNode root, const Settings& settings, bool metadata)
{
    root.set(L"background_material_index", static_cast<INT32>(settings.backgroundMaterialIndex));
    auto object = root.touch(L"object");
    object.set(L"shape", settings.objectShape);
    if (settings.objectShape == L"cylinder" || settings.objectShape == L"layered_cylinder")
    {
        object.set(L"axis", settings.objectAxis);
        object.set(L"length_mm", settings.objectLengthMm);
        object.set(L"diameter_mm", settings.objectDiameterMm);
    }
    if (settings.objectShape == L"layered_cylinder")
    {
        double radius = settings.objectDiameterMm / 2;
        for (const auto& layer : settings.layers)
        {
            auto node = object.touch(L"layers").append();
            node.set(L"name", layer.name);
            node.set(L"thickness_mm", layer.thicknessMm);
            node.set(L"requested_thickness_mm", layer.requestedThicknessMm);
            node.set(L"material_index", static_cast<INT32>(layer.materialIndex));
            if (metadata)
            {
                node.set(L"material", settings.materials[layer.materialIndex]);
                node.set(L"density_g_cm3", settings.materialDensitiesGcm3[layer.materialIndex]);
                node.set(L"outer_radius_mm", radius);
                node.set(L"inner_radius_mm", radius - layer.thicknessMm);
            }
            radius -= layer.thicknessMm;
        }
        auto bore = object.touch(L"central_void");
        bore.set(L"shape", settings.centralVoidShape);
        bore.set(L"diameter_mm", settings.centralVoidDiameterMm);
        bore.set(L"length_mm", settings.centralVoidLengthMm);
        if (settings.centralVoidShape == L"star")
        {
            bore.set(L"inner_diameter_mm", settings.centralVoidInnerDiameterMm);
            bore.set(L"point_count", static_cast<INT32>(settings.centralVoidPointCount));
            bore.set(L"rotation_deg", settings.centralVoidRotationDeg);
            if (metadata)
                bore.set(L"geometry_model",
                         L"alternating tip/valley vertices joined by straight edges and extruded along Z");
        }
        if (metadata)
        {
            bore.set(L"material_index", static_cast<INT32>(settings.backgroundMaterialIndex));
            writeArray(bore.touch(L"center_mm"), std::array<double, 3>{0, 0, 0});
            object.set(L"filler_radius_mm", radius);
            object.set(L"layer_geometry",
                       L"concentric radial shells spanning the full object length; no shell endcaps");
        }
    }
    if (metadata)
    {
        root.set(L"background_material", settings.materials[settings.backgroundMaterialIndex]);
        object.set(L"material_index", static_cast<INT32>(settings.hostMaterialIndex));
        object.set(L"material", settings.materials[settings.hostMaterialIndex]);
        writeArray(object.touch(L"center_mm"), std::array<double, 3>{0, 0, 0});
        if (settings.objectShape == L"layered_cylinder")
            object.set(L"defect_containment_model",
                       L"filler-only ellipsoids excluding finite bore; annular sectors on specified interfaces");
        else if (settings.objectShape == L"cylinder")
            object.set(L"defect_containment_model",
                       L"exact axial endcaps; conservative transverse ellipse spectral radius plus center radial norm");
        else
        {
            writeArray(object.touch(L"physical_size_mm"), settings.physicalSizeMm);
            object.set(L"defect_containment_model", L"oriented defect half-extents within the centered physical box");
        }
    }
}

void writeLayeredSettings(rg::JsonNode root, const Settings& settings)
{
    if (settings.objectShape != L"layered_cylinder")
        return;
    root.set(L"normal_sample_ratio", settings.normalSampleRatio);
    root.set(L"minimum_feature_mm", settings.minimumFeatureMm);
    root.set(L"slab_depth", static_cast<INT32>(settings.slabDepth));
    root.set(L"allow_boundary_contact", true);
    root.set(L"allow_defect_overlap", false);
    std::array<double, 3> spacing{};
    for (size_t axis = 0; axis < 3; ++axis)
        spacing[axis] = settings.physicalSizeMm[axis] / settings.volumeSize[axis];
    writeArray(root.touch(L"voxel_spacing_mm"), spacing);
    for (double density : settings.materialDensitiesGcm3)
    {
        auto node = root.touch(L"material_densities_g_cm3").append();
        if (density > 0)
            node.assign(density);
    }
    for (const auto& rule : settings.defectRules)
    {
        auto node = root.touch(L"defects").append();
        node.set(L"type", rule.type);
        node.set(L"material_index", static_cast<INT32>(rule.materialIndex));
        writeArray(node.touch(L"count_range"), rule.countRange);
        if (rule.type == L"void" || rule.type == L"inclusion")
            writeArray(node.touch(L"diameter_mm_range"), rule.diameterMmRange);
        else
        {
            writeArray(node.touch(rule.type == L"crack" ? L"width_mm_range" : L"thickness_mm_range"),
                       rule.thicknessMmRange);
            writeArray(node.touch(L"length_mm_range"), rule.lengthMmRange);
            node.set(rule.type == L"crack" ? L"in_plane_aspect_ratio" : L"arc_to_length_ratio", rule.aspectRatio);
            if (rule.type == L"debonding")
                for (const auto& name : rule.interfaces)
                    node.touch(L"interfaces").append().assign(name);
        }
    }
}

void initializeObject(GeneratedVolume& volume, const Settings& settings, size_t count)
{
    const auto host = static_cast<unsigned char>(settings.hostMaterialIndex);
    if (settings.objectShape == L"box")
    {
        volume.pixels.assign(count, host);
        return;
    }
    volume.pixels.assign(count, static_cast<unsigned char>(settings.backgroundMaterialIndex));
    const auto axis = xray::cylinderAxisIndex(settings.objectAxis);
    size_t objectVoxels = 0;
    for (unsigned int z = 0; z < volume.size[2]; ++z)
        for (unsigned int y = 0; y < volume.size[1]; ++y)
            for (unsigned int x = 0; x < volume.size[0]; ++x)
            {
                const std::array<double, 3> point{volume.originMm[0] + x * volume.spacingMm[0],
                                                  volume.originMm[1] + y * volume.spacingMm[1],
                                                  volume.originMm[2] + z * volume.spacingMm[2]};
                if (xray::cylinderContainsPoint(point, axis, settings.objectLengthMm, settings.objectDiameterMm))
                {
                    volume.pixels[(static_cast<size_t>(z) * volume.size[1] + y) * volume.size[0] + x] = host;
                    ++objectVoxels;
                }
            }
    if (objectVoxels == 0)
        throw rg::Exception(
            L"The cylinder contains no sampled host voxel centers. Increase object size or volume_size resolution.");
}

bool overlaps(const xray::Defect& candidate, const std::vector<xray::Defect>& placed)
{
    for (const auto& other : placed)
    {
        double distanceSquared = 0;
        for (size_t axis = 0; axis < 3; ++axis)
        {
            const auto delta = candidate.centerMm[axis] - other.centerMm[axis];
            distanceSquared += delta * delta;
        }
        const auto separation = (candidate.diameterMm + other.diameterMm) / 2;
        // Bounding spheres conservatively separate rotated ellipsoids as well as spheres.
        if (distanceSquared <= separation * separation)
            return true;
    }
    return false;
}

size_t voxelize(GeneratedVolume& volume, const xray::Defect& defect, unsigned char host, unsigned char defectMaterial,
                bool apply)
{
    std::array<int, 3> first{}, last{};
    const auto halfExtents = xray::defectHalfExtents(defect);
    const auto rotation = xray::defectRotation(defect);
    const auto diameters = xray::defectAxisDiameters(defect);
    for (size_t axis = 0; axis < 3; ++axis)
    {
        first[axis] =
            std::max(0, static_cast<int>(std::ceil((defect.centerMm[axis] - halfExtents[axis] - volume.originMm[axis]) /
                                                   volume.spacingMm[axis])));
        last[axis] =
            std::min(static_cast<int>(volume.size[axis]) - 1,
                     static_cast<int>(std::floor((defect.centerMm[axis] + halfExtents[axis] - volume.originMm[axis]) /
                                                 volume.spacingMm[axis])));
    }
    size_t count = 0;
    for (int z = first[2]; z <= last[2]; ++z)
        for (int y = first[1]; y <= last[1]; ++y)
            for (int x = first[0]; x <= last[0]; ++x)
            {
                const std::array<int, 3> index{x, y, z};
                std::array<double, 3> delta{};
                for (size_t axis = 0; axis < 3; ++axis)
                    delta[axis] = volume.originMm[axis] + index[axis] * volume.spacingMm[axis] - defect.centerMm[axis];
                double normalizedSquared = 0;
                for (size_t axis = 0; axis < 3; ++axis)
                {
                    double local = 0;
                    for (size_t component = 0; component < 3; ++component)
                        local += rotation[component][axis] * delta[component];
                    const auto normalized = local / (diameters[axis] / 2);
                    normalizedSquared += normalized * normalized;
                }
                if (normalizedSquared > 1)
                    continue;
                const auto offset = (static_cast<size_t>(z) * volume.size[1] + y) * volume.size[0] + x;
                if (volume.pixels[offset] != host)
                    return 0;
                ++count;
                if (apply)
                    volume.pixels[offset] = defectMaterial;
            }
    return count;
}

bool anchorToVoxel(xray::Defect& defect, const GeneratedVolume& volume, const Settings& settings,
                   std::mt19937_64& random)
{
    // Conditional fallback for subvoxel defects: pick a voxel center where the entire oriented defect fits.
    // Continuous placements are retained whenever they sample at least one voxel.
    const auto halfExtents = xray::defectHalfExtents(defect);
    std::array<double, 3> centerHalfBounds{};
    const auto cylinder = settings.objectShape == L"cylinder";
    const auto cylinderAxis = xray::cylinderAxisIndex(settings.objectAxis);
    if (cylinder)
    {
        const auto radialAvailable = settings.objectDiameterMm / 2 - xray::defectTransverseRadius(defect, cylinderAxis);
        centerHalfBounds = {radialAvailable, radialAvailable, radialAvailable};
        centerHalfBounds[cylinderAxis] = settings.objectLengthMm / 2 - halfExtents[cylinderAxis];
    }
    else
        for (size_t axis = 0; axis < 3; ++axis)
            centerHalfBounds[axis] = settings.physicalSizeMm[axis] / 2 - halfExtents[axis];
    for (size_t axis = 0; axis < 3; ++axis)
    {
        const auto lower = std::max(
            0, static_cast<int>(std::ceil((-centerHalfBounds[axis] - volume.originMm[axis]) / volume.spacingMm[axis])));
        const auto upper = std::min(
            static_cast<int>(volume.size[axis]) - 1,
            static_cast<int>(std::floor((centerHalfBounds[axis] - volume.originMm[axis]) / volume.spacingMm[axis])));
        if (lower > upper)
            return false;
        const auto index = std::uniform_int_distribution<int>(lower, upper)(random);
        defect.centerMm[axis] = volume.originMm[axis] + index * volume.spacingMm[axis];
    }
    return !cylinder ||
           xray::cylinderContainsDefect(defect, cylinderAxis, settings.objectLengthMm, settings.objectDiameterMm);
}

void writeSettings(const Settings& settings, const rg::String& path)
{
    rg::JsonDocument document;
    auto root = document.root();
    root.set(L"execution_mode", settings.executionMode);
    root.set(L"output_directory", settings.outputRoot);
    root.set(L"volume_count", static_cast<INT32>(settings.volumeCount));
    root.set(L"random_seed", static_cast<INT64>(settings.randomSeed));
    root.set(L"host_material_index", static_cast<INT32>(settings.hostMaterialIndex));
    root.set(L"defect_material_index", static_cast<INT32>(settings.defectMaterialIndex));
    root.set(L"feature_size_rounding",
             L"ceil to voxel spacing, minimum one voxel; sampled dimensions are rounded after ratios");
    writeObject(root, settings, false);
    writeLayeredSettings(root, settings);
    writeDefectPlacement(root, settings);
    if (settings.objectShape != L"layered_cylinder")
    {
        writeArray(root.touch(L"defect_count_range"), settings.defectCountRange);
        writeArray(root.touch(L"defect_diameter_mm_range"), settings.defectDiameterMmRange);
        root.set(L"defect_shape", settings.defectShape);
        root.set(L"defect_min_axis_ratio", settings.defectMinAxisRatio);
        for (const auto& range : settings.defectRotationDegRanges)
            writeArray(root.touch(L"defect_rotation_deg_ranges").append(), range);
    }
    writeArray(root.touch(L"physical_size_mm"), settings.physicalSizeMm);
    writeArray(root.touch(L"volume_size"), settings.volumeSize);
    for (const auto& material : settings.materials)
        root.touch(L"materials").append().assign(material);
    document.save(path);
}

void writeVolumeMetadata(const GeneratedVolume& volume, const Settings& settings, unsigned int index,
                         const rg::String& path)
{
    rg::JsonDocument document;
    auto root = document.root();
    root.set(L"pixel_type", L"uint8");
    root.set(L"byte_order", L"little");
    root.set(L"voxel_values", L"material_index");
    root.set(L"layout", L"X fastest, then Y, then Z; headerless RAW");
    root.set(L"coordinate_system", L"volume_centered_mm");
    root.set(L"random_seed", static_cast<INT64>(settings.randomSeed + index));
    root.set(L"host_material_index", static_cast<INT32>(settings.hostMaterialIndex));
    root.set(L"defect_material_index", static_cast<INT32>(settings.defectMaterialIndex));
    root.set(L"sample_class", volume.defects.empty() ? L"normal" : L"defective");
    root.set(L"defect_count", static_cast<INT32>(volume.defects.size()));
    root.set(L"feature_size_rounding",
             L"ceil to voxel spacing, minimum one voxel; sampled dimensions are rounded after ratios");
    writeObject(root, settings, true);
    writeDefectPlacement(root, settings);
    if (settings.objectShape == L"layered_cylinder")
    {
        root.set(L"minimum_feature_mm", settings.minimumFeatureMm);
        root.set(L"voxelization_model", L"voxel-center sampling; layers and sampled defect dimensions ceil to spacing, "
                                        L"minimum one voxel; empty masks are relocated");
        root.set(L"material_physics_status",
                 L"density metadata only; RigelSim resolves composition/density by material name");
        for (double density : settings.materialDensitiesGcm3)
        {
            auto node = root.touch(L"material_densities_g_cm3").append();
            if (density > 0)
                node.assign(density);
        }
    }
    writeArray(root.touch(L"size"), volume.size);
    writeArray(root.touch(L"spacing_mm"), volume.spacingMm);
    writeArray(root.touch(L"physical_size_mm"), settings.physicalSizeMm);
    writeArray(root.touch(L"origin_mm"), volume.originMm);
    for (size_t axis = 0; axis < 3; ++axis)
    {
        std::array<double, 3> direction{};
        direction[axis] = 1;
        writeArray(root.touch(L"direction_vectors").append(), direction);
    }
    for (const auto& material : settings.materials)
        root.touch(L"materials").append().assign(material);
    document.save(path);
}

void writeDefects(const GeneratedVolume& volume, const rg::String& path)
{
    rg::JsonDocument document;
    document.parse(L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[]}");
    document.root().set(L"rotation_convention", L"extrinsic_xyz_RzRyRx");
    document.root().set(
        L"nonoverlap_model",
        L"conservative spheres: ellipsoid longest axis / 2; sector symmetric AABB diagonal / 2; distinct voxel masks");
    auto entries = document.root().child(L"defects");
    for (const auto& defect : volume.defects)
    {
        auto entry = entries.append();
        entry.set(L"id", defect.id);
        entry.set(L"shape", defect.shape);
        if (!defect.type.empty())
        {
            entry.set(L"type", defect.type);
            entry.set(L"material_index", static_cast<INT32>(defect.materialIndex));
        }
        if (defect.shape == L"cylindrical_sector")
        {
            entry.set(L"interface", defect.interfaceName);
            entry.set(L"interface_radius_mm", defect.interfaceRadiusMm);
            entry.set(L"inner_radius_mm", defect.innerRadiusMm);
            entry.set(L"outer_radius_mm", defect.outerRadiusMm);
            entry.set(L"radial_boundary_model", L"inner_radius_mm < r <= outer_radius_mm");
            entry.set(L"angle_deg", defect.angleDeg);
            entry.set(L"angular_span_deg", defect.angularSpanDeg);
            entry.set(L"length_mm", defect.lengthMm);
            entry.set(L"arc_length_mm", defect.arcLengthMm);
            entry.set(L"thickness_mm", defect.outerRadiusMm - defect.innerRadiusMm);
        }
        entry.set(L"diameter_mm", defect.diameterMm);
        entry.set(L"voxel_count", static_cast<INT64>(defect.voxelCount));
        writeArray(entry.touch(L"center_mm"), defect.centerMm);
        writeArray(entry.touch(L"axis_diameters_mm"), xray::defectAxisDiameters(defect));
        writeArray(entry.touch(L"rotation_deg"), defect.rotationDeg);
        std::array<double, 3> centerVoxel{};
        for (size_t axis = 0; axis < 3; ++axis)
            centerVoxel[axis] = (defect.centerMm[axis] - volume.originMm[axis]) / volume.spacingMm[axis];
        writeArray(entry.touch(L"center_voxel"), centerVoxel);
    }
    document.save(path);
}

void addManifestEntry(rg::JsonNode list, const rg::String& id, const rg::String& prefix,
                      const rg::String& sampleClass = L"")
{
    auto entry = list.append();
    entry.set(L"id", id);
    entry.set(L"volume_path", prefix + id + L"/volume.raw");
    entry.set(L"metadata_path", prefix + id + L"/volume.json");
    entry.set(L"defects_path", prefix + id + L"/defects.json");
    if (!sampleClass.empty())
        entry.set(L"sample_class", sampleClass);
}
} // namespace

GeneratedVolume generateVolume(const Settings& requested, unsigned int volumeIndex)
{
    const auto settings = voxelizedSettings(requested);
    validateSettings(settings);
    if (volumeIndex >= settings.volumeCount)
        throw rg::Exception(L"Volume index is outside volume_count.");
    if (settings.objectShape == L"layered_cylinder")
        return generateLayeredVolume(settings, volumeIndex);
    GeneratedVolume volume;
    volume.size = settings.volumeSize;
    size_t count = 1;
    for (size_t axis = 0; axis < 3; ++axis)
    {
        count *= volume.size[axis];
        volume.spacingMm[axis] = settings.physicalSizeMm[axis] / volume.size[axis];
        volume.originMm[axis] = -static_cast<double>(volume.size[axis] - 1) * volume.spacingMm[axis] / 2;
    }
    const auto host = static_cast<unsigned char>(settings.hostMaterialIndex);
    const auto defectMaterial = static_cast<unsigned char>(settings.defectMaterialIndex);
    initializeObject(volume, settings, count);
    std::mt19937_64 random(settings.randomSeed + volumeIndex);
    const auto defectCount =
        std::uniform_int_distribution<unsigned int>(settings.defectCountRange[0], settings.defectCountRange[1])(random);
    volume.defects.resize(defectCount);
    for (unsigned int index = 0; index < defectCount; ++index)
    {
        volume.defects[index].id = rg::format(L"defect_%04u", index);
        volume.defects[index].diameterMm = std::uniform_real_distribution<double>(
            settings.defectDiameterMmRange[0], settings.defectDiameterMmRange[1])(random);
        auto& defect = volume.defects[index];
        defect.shape = settings.defectShape;
        defect.axisDiametersMm = {defect.diameterMm, defect.diameterMm, defect.diameterMm};
        if (defect.shape == L"ellipsoid")
        {
            const auto longestAxis = std::uniform_int_distribution<unsigned int>(0, 2)(random);
            for (size_t axis = 0; axis < 3; ++axis)
            {
                if (axis != longestAxis)
                    defect.axisDiametersMm[axis] *=
                        std::uniform_real_distribution<double>(settings.defectMinAxisRatio, 1.0)(random);
                const auto& range = settings.defectRotationDegRanges[axis];
                defect.rotationDeg[axis] = std::uniform_real_distribution<double>(range[0], range[1])(random);
            }
        }
        const double pitch = *std::max_element(volume.spacingMm.begin(), volume.spacingMm.end());
        for (auto& diameter : defect.axisDiametersMm)
            diameter = ceilVoxelLength(diameter, pitch);
        defect.diameterMm = *std::max_element(defect.axisDiametersMm.begin(), defect.axisDiametersMm.end());
        xray::validateDefectGeometry(defect);
    }
    std::vector<unsigned int> order(defectCount);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](unsigned int first, unsigned int second) {
        return volume.defects[first].diameterMm > volume.defects[second].diameterMm;
    });
    std::vector<xray::Defect> placed;
    placed.reserve(defectCount);
    const bool cylinder = settings.objectShape == L"cylinder";
    const auto cylinderAxis = xray::cylinderAxisIndex(settings.objectAxis);
    for (const auto index : order)
    {
        auto candidate = volume.defects[index];
        const auto halfExtents = xray::defectHalfExtents(candidate);
        for (size_t axis = 0; axis < 3; ++axis)
            if (halfExtents[axis] > settings.physicalSizeMm[axis] / 2)
                throw rg::Exception(rg::format(
                    L"Sampled %ls in volume %u cannot fit at its sampled orientation: axis %zu extent %.9g mm "
                    L"exceeds physical size %.9g mm. Reduce diameter or enlarge the block; no defect is discarded.",
                    candidate.id.c_str(), volumeIndex, axis, 2 * halfExtents[axis], settings.physicalSizeMm[axis]));
        const double axialAvailable = settings.objectLengthMm / 2 - halfExtents[cylinderAxis];
        const double radialAvailable =
            settings.objectDiameterMm / 2 - xray::defectTransverseRadius(candidate, cylinderAxis);
        if (cylinder && (axialAvailable < 0 || radialAvailable < 0))
            throw rg::Exception(
                rg::format(L"Sampled %ls in volume %u cannot fit in the cylinder at its sampled orientation: "
                           L"axial half-extent %.9g mm (limit %.9g mm), transverse radius %.9g mm (limit %.9g mm). "
                           L"Reduce defect size or enlarge the object; no defect is discarded.",
                           candidate.id.c_str(), volumeIndex, halfExtents[cylinderAxis], settings.objectLengthMm / 2,
                           settings.objectDiameterMm / 2 - radialAvailable, settings.objectDiameterMm / 2));
        bool accepted = false;
        for (unsigned int attempt = 0; attempt < placementAttempts; ++attempt)
        {
            if (cylinder)
            {
                // Erode the cylinder's radial disk by the transverse ellipse's circumradius.
                // This certifies containment without penalizing an ellipsoid's long axial dimension.
                constexpr double twoPi = 6.283185307179586476925;
                candidate.centerMm[cylinderAxis] =
                    std::uniform_real_distribution<double>(-axialAvailable, axialAvailable)(random);
                const auto angle = std::uniform_real_distribution<double>(0, twoPi)(random);
                const auto radialDistance =
                    radialAvailable * std::sqrt(std::uniform_real_distribution<double>(0, 1)(random));
                candidate.centerMm[(cylinderAxis + 1) % 3] = radialDistance * std::cos(angle);
                candidate.centerMm[(cylinderAxis + 2) % 3] = radialDistance * std::sin(angle);
                if (!xray::cylinderContainsDefect(candidate, cylinderAxis, settings.objectLengthMm,
                                                  settings.objectDiameterMm))
                    continue;
            }
            else
                for (size_t axis = 0; axis < 3; ++axis)
                {
                    const auto halfAvailable = settings.physicalSizeMm[axis] / 2 - halfExtents[axis];
                    candidate.centerMm[axis] =
                        std::uniform_real_distribution<double>(-halfAvailable, halfAvailable)(random);
                }
            if (overlaps(candidate, placed))
                continue;
            candidate.voxelCount = voxelize(volume, candidate, host, defectMaterial, false);
            if (candidate.voxelCount == 0)
            {
                if (!anchorToVoxel(candidate, volume, settings, random) || overlaps(candidate, placed))
                    continue;
                candidate.voxelCount = voxelize(volume, candidate, host, defectMaterial, false);
            }
            if (candidate.voxelCount == 0)
                continue;
            if (voxelize(volume, candidate, host, defectMaterial, true) != candidate.voxelCount)
                throw rg::Exception(L"Defect voxel assignment changed during placement.");
            volume.defects[index] = candidate;
            placed.push_back(candidate);
            accepted = true;
            break;
        }
        if (!accepted)
            throw rg::Exception(rg::format(
                L"Cannot place %ls in volume %u after %u attempts. The sampled %u non-overlapping defects "
                L"must fit entirely in the host object and change at least one voxel each; reduce count/diameter "
                L"or increase the object/volume resolution. No incomplete volume is published.",
                candidate.id.c_str(), volumeIndex, placementAttempts, defectCount));
    }
    return volume;
}

rg::String generateDataset(const Settings& requested)
{
    const auto settings = voxelizedSettings(requested);
    validateSettings(settings);
    const auto directory = xray::createRunDirectory(settings.outputRoot);
    const auto manifestPath = rg::FilePath::join(directory, L"dataset.json");
    rg::JsonDocument manifest;
    manifest.parse(L"{\"status\":\"generating\",\"volumes\":[]}");
    auto root = manifest.root();
    root.set(L"volumes_expected", static_cast<INT32>(settings.volumeCount));
    root.set(L"volumes_completed", 0);
    root.set(L"configuration_path", L"configuration.json");
    if (settings.objectShape == L"layered_cylinder")
    {
        root.set(L"normal_samples_expected", static_cast<INT32>(normalSampleCount(settings)));
        root.set(L"defective_samples_expected", static_cast<INT32>(settings.volumeCount - normalSampleCount(settings)));
    }
    manifest.save(manifestPath);
    try
    {
        writeSettings(settings, rg::FilePath::join(directory, L"configuration.json"));
        for (unsigned int index = 0; index < settings.volumeCount; ++index)
        {
            const auto id = rg::format(L"volume_%04u", index);
            const auto volumeDirectory = rg::FilePath::join(directory, id);
            if (!rg::Directory::ensureExists(volumeDirectory))
                throw rg::Exception(L"Cannot create a generated volume directory.");
            const auto rawPath = rg::FilePath::join(volumeDirectory, L"volume.raw");
            std::wcout << L"Generating " << id.c_str() << L" (" << index + 1 << L"/" << settings.volumeCount << L")\n";
            auto volume = settings.objectShape == L"layered_cylinder" ? generateLayeredVolume(settings, index, rawPath)
                                                                      : generateVolume(settings, index);
            if (settings.objectShape != L"layered_cylinder" &&
                (rg::File::write(rawPath, volume.pixels.data(), volume.pixels.size()) != volume.pixels.size() ||
                 rg::File::sizeOf(rawPath) != volume.pixels.size()))
                throw rg::Exception(L"Cannot save the complete generated RAW volume.");
            writeVolumeMetadata(volume, settings, index, rg::FilePath::join(volumeDirectory, L"volume.json"));
            writeDefects(volume, rg::FilePath::join(volumeDirectory, L"defects.json"));
            addManifestEntry(root.child(L"volumes"), id, L"", volume.defects.empty() ? L"normal" : L"defective");
            root.set(L"volumes_completed", static_cast<INT32>(index + 1));
            manifest.save(manifestPath);
        }
        root.set(L"status", L"complete");
        manifest.save(manifestPath);
        rg::JsonDocument latest;
        latest.parse(L"{\"status\":\"complete\",\"volumes\":[]}");
        const auto runName = rg::FilePath::getFileName(directory);
        latest.root().set(L"dataset_path", runName + L"/dataset.json");
        if (settings.objectShape == L"layered_cylinder")
        {
            latest.root().set(L"normal_samples_expected", static_cast<INT32>(normalSampleCount(settings)));
            latest.root().set(L"defective_samples_expected",
                              static_cast<INT32>(settings.volumeCount - normalSampleCount(settings)));
        }
        for (unsigned int index = 0; index < settings.volumeCount; ++index)
            addManifestEntry(latest.root().child(L"volumes"), rg::format(L"volume_%04u", index), runName + L"/",
                             settings.objectShape == L"layered_cylinder"
                                 ? (isNormalSample(settings, index) ? L"normal" : L"defective")
                                 : L"");
        const auto temporaryPath = rg::FilePath::join(settings.outputRoot, runName + L".latest.tmp");
        latest.save(temporaryPath);
        // Rigel does not expose an atomic replace operation; publish the fully written pointer with Windows.
        if (!MoveFileExW(temporaryPath.c_str(), rg::FilePath::join(settings.outputRoot, L"latest.json").c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        {
            rg::File::remove(temporaryPath);
            throw rg::Exception(L"Cannot atomically publish the completed volume dataset as latest.json.");
        }
        return directory;
    }
    catch (const rg::Exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", error.getDescription());
        manifest.save(manifestPath);
        throw;
    }
    catch (const std::exception& error)
    {
        root.set(L"status", L"failed");
        root.set(L"error", rg::String(error.what()));
        manifest.save(manifestPath);
        throw;
    }
}
} // namespace xray::volume_generation
