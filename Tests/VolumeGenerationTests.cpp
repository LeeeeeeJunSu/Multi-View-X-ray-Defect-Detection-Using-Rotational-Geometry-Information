#include "VolumeGeneration.h"
#include "FieldOfView.h"
#include "DatasetPaths.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFile.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgJson.h>

namespace
{
namespace vg = xray::volume_generation;

void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

bool close(double first, double second)
{
    return std::abs(first - second) <= 1e-10 * std::max({1.0, std::abs(first), std::abs(second)});
}

std::vector<unsigned char> readRaw(const rg::String& path, size_t byteCount)
{
    std::ifstream file(std::filesystem::path(path.c_str()), std::ios::binary);
    check(file.is_open(), L"Cannot open generated RAW for verification.");
    std::vector<unsigned char> bytes(byteCount);
    file.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    check(file.gcount() == static_cast<std::streamsize>(byteCount) && !file.bad(),
          L"Cannot read the complete generated RAW for verification.");
    return bytes;
}

vg::Settings layeredFixture(const rg::String& root)
{
    vg::Settings settings;
    settings.outputRoot = root;
    settings.physicalSizeMm = {48, 48, 48};
    settings.volumeSize = {48, 48, 48};
    settings.objectShape = L"layered_cylinder";
    settings.objectAxis = L"z";
    settings.objectLengthMm = 40;
    settings.objectDiameterMm = 40;
    settings.materials = {L"Galactic", L"Al", L"Polyethylene", L"Nylon", L"Water", L"Fe"};
    settings.materialDensitiesGcm3 = {0, 2.7, 0.95, 1.14, 1, 7.8};
    settings.hostMaterialIndex = 4;
    settings.layers = {{L"case", 0.1, 1}, {L"insulation", 0.01, 2}, {L"liner", 0.1, 3}};
    settings.centralVoidDiameterMm = 4;
    settings.centralVoidLengthMm = 30;
    settings.minimumFeatureMm = 0.01;
    settings.slabDepth = 7;
    settings.randomSeed = 1729;

    vg::DefectRule voidRule;
    voidRule.type = L"void";
    voidRule.diameterMmRange = {0.01, 0.01};
    settings.defectRules.push_back(voidRule);

    vg::DefectRule debondRule;
    debondRule.type = L"debonding";
    debondRule.thicknessMmRange = {0.01, 0.01};
    debondRule.lengthMmRange = {0.1, 0.1};
    debondRule.aspectRatio = 0.25;
    debondRule.interfaces = {L"liner-filler"};
    settings.defectRules.push_back(debondRule);

    vg::DefectRule crackRule;
    crackRule.type = L"crack";
    crackRule.thicknessMmRange = {0.01, 0.01};
    crackRule.lengthMmRange = {0.1, 0.1};
    crackRule.aspectRatio = 0.5;
    settings.defectRules.push_back(crackRule);

    vg::DefectRule inclusionRule;
    inclusionRule.type = L"inclusion";
    inclusionRule.diameterMmRange = {0.1, 0.1};
    inclusionRule.materialIndex = 5;
    settings.defectRules.push_back(inclusionRule);
    return settings;
}

vg::Settings fovFixture(const rg::String& root)
{
    auto settings = layeredFixture(root);
    settings.defectPlacement.enabled = true;
    settings.defectPlacement.sodMm = 100;
    settings.defectPlacement.sddMm = 140;
    settings.defectPlacement.detectorSize = {64, 32};
    settings.defectPlacement.detectorPitchMm = {1, 1};
    for (auto& rule : settings.defectRules)
        rule.countRange = {1, 1};
    return settings;
}

// Independently intersect source-to-corner rays with the rotated detector plane.
// This does not call the production FOV or acquisition-rotation helpers.
bool referenceFovContains(const vg::Settings& settings, const xray::Defect& defect, bool requireAllViews = false)
{
    constexpr double radians = 0.017453292519943295769;
    const auto& scan = settings.defectPlacement;
    auto extent = xray::defectHalfExtents(defect);
    for (size_t axis = 0; axis < 3; ++axis)
        extent[axis] += settings.physicalSizeMm[axis] / settings.volumeSize[axis] / 2;
    const double detectorDistance = scan.sddMm - scan.detectorThicknessMm / 2;
    const double halfWidth = scan.detectorSize[0] * scan.detectorPitchMm[0] / 2;
    const double halfHeight = scan.detectorSize[1] * scan.detectorPitchMm[1] / 2;
    unsigned int containingViews = 0;
    for (unsigned int view = 0; view < scan.viewCount; ++view)
    {
        const float angleDeg = scan.startAngleDeg + scan.angleSpanDeg * static_cast<float>(view) / scan.viewCount;
        const double cosine = std::cos(angleDeg * radians), sine = std::sin(angleDeg * radians);
        const std::array<double, 3> source{sine * scan.sodMm, -cosine * scan.sodMm, 0};
        const std::array<double, 3> detectorNormal{-sine, cosine, 0};
        const std::array<double, 3> detectorRight{cosine, sine, 0};
        bool contains = true;
        for (unsigned int corner = 0; corner < 8 && contains; ++corner)
        {
            std::array<double, 3> ray{};
            for (size_t axis = 0; axis < 3; ++axis)
                ray[axis] =
                    defect.centerMm[axis] + ((corner & (1u << axis)) ? extent[axis] : -extent[axis]) - source[axis];
            const double depth = std::inner_product(ray.begin(), ray.end(), detectorNormal.begin(), 0.0);
            if (depth <= 0)
            {
                contains = false;
                continue;
            }
            const double rayParameter = detectorDistance / depth;
            const double u = rayParameter * std::inner_product(ray.begin(), ray.end(), detectorRight.begin(), 0.0);
            const double v = rayParameter * ray[2];
            contains = rayParameter >= 1 && std::abs(u) <= halfWidth && std::abs(v) <= halfHeight;
        }
        containingViews += contains;
    }
    return requireAllViews ? containingViews == scan.viewCount : containingViews > 0;
}

rg::String writeAcquisitionFixture(const rg::String& root)
{
    rg::JsonDocument acquisition;
    check(acquisition.parse(LR"({
        "acquisition":{"view_count":18,"rotation_axis":"z","start_angle_deg":0,"angle_span_deg":360,
                       "z_scan":{"mode":"manual","positions_mm":[0]}},
        "geometry":{"sdo_mm":100,"sdd_mm":140},
        "detector":{"size":[64,32],"pixel_pitch_mm":[1,1],"thickness_mm":0.25}
    })"),
          L"Cannot create the acquisition-only fixture.");
    const auto path = rg::FilePath::join(root, L"acquisition_fixture.json");
    acquisition.save(path);
    return path;
}

void acquisitionReferenceTests(const rg::String& root)
{
    const auto path = writeAcquisitionFixture(root);
    rg::JsonDocument reference;
    check(reference.parse(LR"({"defect_placement":{"enabled":true,"acquisition_config":"acquisition_fixture.json"}})"),
          L"Cannot create the FOV reference fixture.");
    auto settings = layeredFixture(root);
    vg::readDefectPlacement(settings, reference.root(), root);
    check(settings.defectPlacement.enabled && !settings.defectPlacement.requireAllViews &&
              close(settings.defectPlacement.sodMm, 100) && close(settings.defectPlacement.sddMm, 140) &&
              settings.defectPlacement.detectorSize[1] == 32,
          L"Acquisition FOV settings cannot load independently of a generated volume manifest.");

    reference.root().child(L"defect_placement").set(L"visibility", L"all_views");
    vg::readDefectPlacement(settings, reference.root(), root);
    check(settings.defectPlacement.requireAllViews, L"The all_views visibility policy did not load.");
    reference.root().child(L"defect_placement").set(L"visibility", L"invalid_visibility");
    bool rejected = false;
    try
    {
        vg::readDefectPlacement(settings, reference.root(), root);
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"An unknown FOV visibility policy was silently accepted.");
    reference.root().child(L"defect_placement").set(L"visibility", L"any_view");
    vg::readDefectPlacement(settings, reference.root(), root);
    check(!settings.defectPlacement.requireAllViews, L"The any_view visibility policy did not load.");

    rg::JsonDocument acquisition;
    check(acquisition.load(path), L"Cannot reload the acquisition-only fixture.");
    auto positions = acquisition.root().child(L"acquisition").child(L"z_scan").child(L"positions_mm");
    positions.at(0).assign(1.0);
    acquisition.save(path);
    rejected = false;
    try
    {
        vg::readDefectPlacement(settings, reference.root(), root);
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"A noncentral acquisition was silently treated as the central FOV.");
    positions.at(0).assign(0.0);
    auto sourcePosition = acquisition.root().touch(L"source").touch(L"position_mm");
    for (double value : {1.0, -100.0, 0.0})
        sourcePosition.append().assign(value);
    acquisition.save(path);
    rejected = false;
    try
    {
        vg::readDefectPlacement(settings, reference.root(), root);
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"A displaced source was silently treated as canonical acquisition geometry.");
}

void checkMaterials(const vg::GeneratedVolume& volume, const vg::Settings& settings)
{
    std::vector<size_t> counts(settings.materials.size());
    for (const auto value : volume.pixels)
    {
        check(value < counts.size(), L"Generated RAW contains an unknown material index.");
        ++counts[value];
    }
    check(counts[settings.backgroundMaterialIndex] > 0 && counts[settings.hostMaterialIndex] > 0,
          L"The background or filler disappeared from the generated volume.");
    for (const auto& layer : settings.layers)
        check(counts[layer.materialIndex] > 0, L"A thin radial layer disappeared from the generated volume.");
}

void checkDefects(const vg::GeneratedVolume& volume, const vg::Settings& settings)
{
    const auto transversePitch = std::max(volume.spacingMm[0], volume.spacingMm[1]);
    const auto longestPitch = *std::max_element(volume.spacingMm.begin(), volume.spacingMm.end());
    check(volume.defects.size() == 4, L"A requested tiny defect was discarded.");
    for (const auto& defect : volume.defects)
    {
        check(defect.voxelCount > 0, L"A tiny defect has no changed voxel.");
        const auto axes = xray::defectAxisDiameters(defect);
        if (defect.shape == L"cylindrical_sector")
        {
            check(axes[0] >= transversePitch && axes[1] >= transversePitch && axes[2] >= volume.spacingMm[2],
                  L"Debonding dimensions were not rounded to their relevant voxel pitches.");
            check(close(axes[0] / transversePitch, std::round(axes[0] / transversePitch)) &&
                      close(axes[1] / transversePitch, std::round(axes[1] / transversePitch)) &&
                      close(axes[2] / volume.spacingMm[2], std::round(axes[2] / volume.spacingMm[2])),
                  L"Debonding dimensions are not integer voxel-pitch multiples.");
        }
        else
            for (const auto axis : axes)
                check(axis >= longestPitch && close(axis / longestPitch, std::round(axis / longestPitch)),
                      L"A sphere or rotated crack axis remains below one voxel pitch.");
    }

    auto normalSettings = settings;
    normalSettings.normalSampleRatio = 1;
    const auto normal = vg::generateLayeredVolume(normalSettings, 0);
    check(normal.normalSample && normal.defects.empty(), L"A normal sample unexpectedly contains defects.");
    checkMaterials(normal, settings);
    size_t changed = 0;
    for (size_t index = 0; index < volume.pixels.size(); ++index)
        changed += volume.pixels[index] != normal.pixels[index];
    const auto annotated =
        std::accumulate(volume.defects.begin(), volume.defects.end(), size_t{0},
                        [](size_t count, const xray::Defect& defect) { return count + defect.voxelCount; });
    check(changed == annotated && changed >= 4,
          L"The saved material changes disagree with the nonempty defect voxel counts.");
}

void roundingTests(const rg::String& root)
{
    check(close(vg::ceilVoxelLength(0.01, 1), 1), L"Subvoxel lengths must round up to one voxel.");
    check(close(vg::ceilVoxelLength(1.01, 1), 2), L"A fractional voxel length must round upward.");
    check(close(vg::ceilVoxelLength(2, 1), 2), L"Exact voxel multiples gained an unwanted voxel.");
    check(close(vg::ceilVoxelLength(0.3, 0.1), 0.3), L"Floating-point integer multiples gained a voxel.");
    check(close(vg::ceilVoxelLength(1.0000001, 1), 2), L"A resolvable fraction above an integer was rounded down.");

    auto requested = layeredFixture(root);
    requested.normalSampleRatio = 1;
    const auto effective = vg::voxelizedSettings(requested);
    for (size_t index = 0; index < requested.layers.size(); ++index)
    {
        check(close(effective.layers[index].thicknessMm, 1), L"A subvoxel layer was not expanded to one voxel.");
        check(close(effective.layers[index].requestedThicknessMm, requested.layers[index].thicknessMm),
              L"Voxel normalization lost the requested layer thickness.");
    }
    check(close(requested.layers[1].thicknessMm, 0.01), L"Voxel normalization mutated caller settings.");
    const auto twice = vg::voxelizedSettings(effective);
    for (size_t index = 0; index < requested.layers.size(); ++index)
        check(close(twice.layers[index].thicknessMm, effective.layers[index].thicknessMm) &&
                  close(twice.layers[index].requestedThicknessMm, requested.layers[index].thicknessMm),
              L"Repeated normalization enlarged a layer or lost its requested thickness.");

    const auto automatic = vg::generateVolume(requested, 0);
    const auto explicitSettings = vg::generateLayeredVolume(effective, 0);
    check(automatic.pixels == explicitSettings.pixels,
          L"Programmatic generation did not use the same normalized shell geometry.");
    checkMaterials(automatic, effective);

    auto coarse = requested;
    coarse.volumeSize = {4, 4, 4};
    bool rejected = false;
    try
    {
        vg::generateLayeredVolume(coarse, 0);
    }
    catch (const rg::Exception&)
    {
        rejected = true;
    }
    check(rejected, L"An impossible shell stack was accepted after rounding on a coarse grid.");
}

void generationTests(const rg::String& root, bool anisotropic)
{
    auto settings = layeredFixture(root);
    if (anisotropic)
        settings.volumeSize = {48, 24, 32};
    for (auto& rule : settings.defectRules)
        rule.countRange = {1, 1};
    const auto dense = vg::generateLayeredVolume(settings, 0);
    const size_t byteCount =
        static_cast<size_t>(settings.volumeSize[0]) * settings.volumeSize[1] * settings.volumeSize[2];
    check(dense.size == settings.volumeSize && dense.pixels.size() == byteCount,
          L"A uint8 volume must contain exactly one byte per requested voxel.");
    checkMaterials(dense, settings);
    checkDefects(dense, settings);

    const auto rawPath = rg::FilePath::join(root, anisotropic ? L"anisotropic.raw" : L"isotropic.raw");
    const auto streamed = vg::generateLayeredVolume(settings, 0, rawPath);
    check(streamed.pixels.empty() && streamed.defects.size() == dense.defects.size(),
          L"Streamed generation changed the defect set or allocated a dense output.");
    check(rg::File::sizeOf(rawPath) == dense.pixels.size(), L"Streamed RAW has the wrong byte count.");
    const auto readback = readRaw(rawPath, dense.pixels.size());
    check(readback == dense.pixels, L"Streamed and dense generation disagree for thin features.");
}

void fieldOfViewTests(const rg::String& root)
{
    auto settings = fovFixture(root);
    xray::Defect sphere;
    sphere.diameterMm = 2;
    check(referenceFovContains(settings, sphere) && vg::defectInsideAcquisitionFov(settings, sphere),
          L"A centered defect was rejected from the acquisition FOV.");
    settings.defectPlacement.requireAllViews = true;
    check(referenceFovContains(settings, sphere, true) && vg::defectInsideAcquisitionFov(settings, sphere),
          L"A centered defect was rejected despite being fully visible in every configured view.");
    settings.defectPlacement.requireAllViews = false;
    for (double axialOffset : {-20.0, 20.0})
    {
        sphere.centerMm[2] = axialOffset;
        check(!referenceFovContains(settings, sphere) && !vg::defectInsideAcquisitionFov(settings, sphere),
              L"A defect outside the central acquisition FOV was accepted.");
    }
    // Its center projects inside the detector, but the full defect and voxel support do not.
    sphere.centerMm[2] = 11;
    check(!referenceFovContains(settings, sphere) && !vg::defectInsideAcquisitionFov(settings, sphere),
          L"FOV containment checked only the defect center and accepted clipped geometry.");
    sphere.centerMm = {17, 0, 0};
    settings.defectPlacement.detectorSize[0] = 16;
    settings.defectPlacement.viewCount = 1;
    check(!referenceFovContains(settings, sphere) && !vg::defectInsideAcquisitionFov(settings, sphere),
          L"A defect outside the only configured view was accepted.");
    settings.defectPlacement.viewCount = 2;
    settings.defectPlacement.angleSpanDeg = 180;
    check(referenceFovContains(settings, sphere) && vg::defectInsideAcquisitionFov(settings, sphere),
          L"A defect fully contained in the second configured view was rejected.");
    settings.defectPlacement.requireAllViews = true;
    check(!referenceFovContains(settings, sphere, true) && !vg::defectInsideAcquisitionFov(settings, sphere),
          L"The all_views policy accepted a defect that is clipped in the first configured view.");
    settings.defectPlacement.requireAllViews = false;

    sphere.diameterMm = 24;
    check(vg::defectAxialHalfRange(settings, sphere) < 0,
          L"A defect too tall for the central acquisition window was given a valid sampling range.");

    settings = fovFixture(root);
    settings.volumeCount = 100;
    settings.normalSampleRatio = 0.5;
    check(vg::normalSampleCount(settings) == 50, L"A 100-volume balanced run must schedule exactly 50 normal samples.");
    auto normalSettings = settings;
    normalSettings.normalSampleRatio = 1;
    const auto normalPixels = vg::generateLayeredVolume(normalSettings, 0).pixels;
    unsigned int normalCount = 0, defectiveCount = 0;
    std::array<unsigned int, 4> typeCounts{};
    for (unsigned int index = 0; index < settings.volumeCount; ++index)
    {
        const auto generated = vg::generateLayeredVolume(settings, index);
        check(generated.normalSample == vg::isNormalSample(settings, index),
              L"The generated class differs from the deterministic dataset schedule.");
        if (generated.normalSample)
        {
            ++normalCount;
            check(generated.defects.empty() && generated.pixels == normalPixels,
                  L"A scheduled normal volume contains a defect or changed material voxel.");
            continue;
        }
        ++defectiveCount;
        check(generated.defects.size() == settings.defectRules.size(),
              L"FOV-constrained generation discarded a requested defect type.");
        size_t annotated = 0, changed = 0;
        for (size_t defectIndex = 0; defectIndex < generated.defects.size(); ++defectIndex)
        {
            const auto& defect = generated.defects[defectIndex];
            check(defect.type == settings.defectRules[defectIndex].type && defect.voxelCount > 0,
                  L"A FOV-constrained defect has the wrong type or an empty voxel mask.");
            check(referenceFovContains(settings, defect),
                  L"A generated defect or its voxel support extends outside every configured detector view.");
            ++typeCounts[defectIndex];
            annotated += defect.voxelCount;
        }
        for (size_t voxel = 0; voxel < generated.pixels.size(); ++voxel)
            changed += generated.pixels[voxel] != normalPixels[voxel];
        check(changed == annotated && changed > 0,
              L"A scheduled defective volume does not match its nonempty defect annotations.");
    }
    check(normalCount == 50 && defectiveCount == 50,
          L"A balanced run did not generate exactly 50 normal and 50 defective volumes.");
    check(std::all_of(typeCounts.begin(), typeCounts.end(), [](unsigned int count) { return count == 50; }),
          L"A requested defect type was lost from a balanced FOV-constrained run.");
}

void poreOnlyAllViewsTests(const rg::String& root)
{
    auto settings = fovFixture(root);
    settings.volumeCount = 100;
    settings.normalSampleRatio = 0.5;
    settings.defectPlacement.requireAllViews = true;
    settings.defectRules.resize(1);
    settings.defectRules.front().countRange = {4, 7};
    settings.defectRules.front().diameterMmRange = {0.625, 5};
    vg::validateSettings(settings);
    auto normalSettings = settings;
    normalSettings.normalSampleRatio = 1;
    const auto normalPixels = vg::generateLayeredVolume(normalSettings, 0).pixels;
    unsigned int normalCount = 0, defectiveCount = 0;
    for (unsigned int index = 0; index < settings.volumeCount; ++index)
    {
        const auto generated = vg::generateLayeredVolume(settings, index);
        check(generated.normalSample == vg::isNormalSample(settings, index),
              L"The pore-only generation class differs from the deterministic dataset schedule.");
        if (generated.normalSample)
        {
            ++normalCount;
            check(generated.defects.empty() && generated.pixels == normalPixels,
                  L"A pore-only normal volume contains an annotated or material defect.");
            continue;
        }
        ++defectiveCount;
        check(generated.defects.size() >= 4 && generated.defects.size() <= 7,
              L"A pore-only defective volume does not contain four through seven pores.");
        size_t annotated = 0, changed = 0;
        for (size_t defectIndex = 0; defectIndex < generated.defects.size(); ++defectIndex)
        {
            const auto& pore = generated.defects[defectIndex];
            check(pore.type == L"void" && pore.shape == L"sphere" && pore.materialIndex == 0 && pore.voxelCount > 0,
                  L"A pore-only sample contains another defect type or an empty pore.");
            check(pore.diameterMm >= 1 && pore.diameterMm <= 5,
                  L"A pore diameter escaped its voxel-rounded physical range.");
            check(referenceFovContains(settings, pore, true),
                  L"A pore or its voxel support is clipped in at least one configured detector view.");
            for (size_t otherIndex = 0; otherIndex < defectIndex; ++otherIndex)
            {
                const auto& other = generated.defects[otherIndex];
                const double centerDistance =
                    std::hypot(pore.centerMm[0] - other.centerMm[0], pore.centerMm[1] - other.centerMm[1],
                               pore.centerMm[2] - other.centerMm[2]);
                check(centerDistance + 1e-10 >= (pore.diameterMm + other.diameterMm) / 2,
                      L"Two generated pores overlap geometrically.");
            }
            annotated += pore.voxelCount;
        }
        for (size_t voxel = 0; voxel < generated.pixels.size(); ++voxel)
            changed += generated.pixels[voxel] != normalPixels[voxel];
        check(changed == annotated && changed > 0,
              L"A pore-only defective volume does not match its changed material voxel annotations.");
    }
    check(normalCount == 50 && defectiveCount == 50,
          L"A pore-only all-views run did not generate exactly 50 normal and 50 defective volumes.");
}

void sectorBoundaryTests(const rg::String& root)
{
    auto settings = layeredFixture(root);
    // Odd dimensions put voxel centers exactly on the integer-radius shell boundaries.
    settings.physicalSizeMm = {47, 47, 47};
    settings.volumeSize = {47, 47, 47};
    settings.layers = {{L"case", 2, 1}, {L"insulation", 1, 2}, {L"liner", 1, 3}};
    auto normalSettings = settings;
    normalSettings.normalSampleRatio = 1;
    const auto normal = vg::generateLayeredVolume(normalSettings, 0);
    const std::array<rg::String, 3> interfaces{L"case-insulation", L"insulation-liner", L"liner-filler"};
    const std::array<double, 3> thicknesses{2, 2, 15};
    const std::array<std::array<unsigned int, 2>, 3> adjacentMaterials{{{1, 2}, {2, 3}, {3, 4}}};
    for (size_t index = 0; index < interfaces.size(); ++index)
    {
        auto& debond = settings.defectRules[1];
        debond.countRange = {1, 1};
        debond.interfaces = {interfaces[index]};
        debond.thicknessMmRange = {thicknesses[index], thicknesses[index]};
        // The wide arc necessarily intersects an integer-radius axis voxel for every sampled angle.
        debond.lengthMmRange = {40, 40};
        debond.aspectRatio = 1;
        vg::GeneratedVolume generated;
        try
        {
            generated = vg::generateLayeredVolume(settings, 0);
        }
        catch (const rg::Exception& error)
        {
            throw rg::Exception(rg::format(L"Boundary-contact debonding failed on %ls: %ls", interfaces[index].c_str(),
                                           error.getDescription().c_str()));
        }
        check(generated.defects.size() == 1 && generated.defects.front().voxelCount > 0,
              L"Boundary-contact debonding was discarded instead of preserving its material mask.");
        const auto& defect = generated.defects.front();
        auto inclusiveInnerBoundary = defect;
        inclusiveInnerBoundary.innerRadiusMm = std::nextafter(defect.innerRadiusMm, 0.0);
        size_t changedCount = 0, retainedInnerBoundaryCount = 0, voxel = 0;
        for (unsigned int z = 0; z < generated.size[2]; ++z)
            for (unsigned int y = 0; y < generated.size[1]; ++y)
                for (unsigned int x = 0; x < generated.size[0]; ++x, ++voxel)
                {
                    const std::array<double, 3> point{generated.originMm[0] + x * generated.spacingMm[0],
                                                      generated.originMm[1] + y * generated.spacingMm[1],
                                                      generated.originMm[2] + z * generated.spacingMm[2]};
                    const bool changed = generated.pixels[voxel] != normal.pixels[voxel];
                    const bool contained = xray::defectContainsPoint(defect, point);
                    check(changed == contained,
                          L"The generated debonding mask disagrees with shared defect geometry at a voxel center.");
                    if (changed)
                    {
                        ++changedCount;
                        check(normal.pixels[voxel] == adjacentMaterials[index][0] ||
                                  normal.pixels[voxel] == adjacentMaterials[index][1],
                              L"Boundary-contact debonding modified a third material outside its adjacent layers.");
                    }
                    if (close(std::hypot(point[0], point[1]), defect.innerRadiusMm) &&
                        xray::defectContainsPoint(inclusiveInnerBoundary, point))
                    {
                        check(!contained && !changed, L"Debonding must leave inner radial boundary voxels unchanged.");
                        ++retainedInnerBoundaryCount;
                    }
                }
        check(changedCount == defect.voxelCount, L"Debonding geometry and saved voxel count disagree.");
        check(retainedInnerBoundaryCount > 0,
              L"The integer-grid regression fixture did not retain its inner radial boundary voxels.");
    }
}

void normalSinglePlaneTests(const rg::String& root)
{
    auto settings = layeredFixture(root);
    settings.volumeSize = {48, 48, 1};
    settings.normalSampleRatio = 1;
    // No defect is sampled in an all-normal dataset, even when nominal rule counts are nonzero.
    for (const unsigned int count : {0u, 1u})
    {
        for (auto& rule : settings.defectRules)
            rule.countRange = {count, count};
        vg::validateSettings(settings);
        const auto generated = vg::generateLayeredVolume(settings, 0);
        check(generated.normalSample && generated.defects.empty(),
              L"A single-plane normal sample unexpectedly contains a defect.");
        check(generated.size == settings.volumeSize && generated.pixels.size() == 48 * 48 &&
                  close(generated.spacingMm[2], 48),
              L"Single-plane normal generation did not preserve its anisotropic voxel grid.");
        checkMaterials(generated, settings);
    }
}

void nonlayeredTests(const rg::String& root)
{
    vg::Settings settings;
    settings.outputRoot = root;
    settings.objectShape = L"box";
    settings.physicalSizeMm = {12, 12, 12};
    settings.volumeSize = {12, 6, 12};
    settings.defectCountRange = {1, 1};
    settings.defectDiameterMmRange = {0.1, 0.1};
    settings.defectMinAxisRatio = 0.1;
    for (const auto* shape : {L"sphere", L"ellipsoid"})
    {
        settings.defectShape = shape;
        const auto generated = vg::generateVolume(settings, 0);
        check(generated.defects.size() == 1 && generated.defects.front().voxelCount > 0,
              L"Nonlayered generation lost a subvoxel defect.");
        for (const auto axis : xray::defectAxisDiameters(generated.defects.front()))
            check(close(axis, 2), L"Nonlayered defect axes were not expanded to the maximum voxel pitch.");
    }
}

void datasetTests(const rg::String& root)
{
    auto settings = fovFixture(rg::FilePath::join(root, L"dataset"));
    settings.defectPlacement.requireAllViews = true;
    settings.defectPlacement.configPath = writeAcquisitionFixture(root);
    const auto expected = vg::generateLayeredVolume(settings, 0);
    const auto directory = vg::generateDataset(settings);
    const auto volumeDirectory = rg::FilePath::join(directory, L"volume_0000");
    rg::JsonDocument metadata, configuration, annotations, manifest;
    check(metadata.load(rg::FilePath::join(volumeDirectory, L"volume.json")) &&
              configuration.load(rg::FilePath::join(directory, L"configuration.json")) &&
              annotations.load(rg::FilePath::join(volumeDirectory, L"defects.json")) &&
              manifest.load(rg::FilePath::join(directory, L"dataset.json")),
          L"A generated dataset is missing its geometry metadata.");
    check(manifest.root().value(L"status", L"") == L"complete", L"The generated dataset was not completed.");
    check(metadata.root().value(L"pixel_type", L"") == L"uint8", L"Material-index RAW must be labelled uint8.");
    check(configuration.root().child(L"defect_placement").value(L"enabled", false) &&
              metadata.root().child(L"defect_placement").value(L"enabled", false) &&
              configuration.root().child(L"defect_placement").value(L"visibility", L"") == L"all_views" &&
              metadata.root().child(L"defect_placement").value(L"visibility", L"") == L"all_views" &&
              close(configuration.root().child(L"defect_placement").child(L"resolved_geometry").value(L"sdd_mm", -1.0),
                    settings.defectPlacement.sddMm),
          L"Saved configuration or volume metadata lost the resolved acquisition FOV.");
    double radius = settings.objectDiameterMm / 2;
    for (int index = 0; index < 3; ++index)
    {
        const auto layer = metadata.root().child(L"object").child(L"layers").at(index);
        const auto configured = configuration.root().child(L"object").child(L"layers").at(index);
        check(close(layer.value(L"thickness_mm", -1.0), 1) && close(configured.value(L"thickness_mm", -1.0), 1) &&
                  close(layer.value(L"requested_thickness_mm", -1.0), settings.layers[index].thicknessMm) &&
                  close(configured.value(L"requested_thickness_mm", -1.0), settings.layers[index].thicknessMm),
              L"Saved layer dimensions disagree with the requested and effective geometry.");
        check(close(layer.value(L"outer_radius_mm", -1.0), radius) &&
                  close(layer.value(L"inner_radius_mm", -1.0), radius - 1),
              L"Saved radial shell boundaries disagree with the voxelized layers.");
        radius -= 1;
    }
    check(close(metadata.root().child(L"object").value(L"filler_radius_mm", -1.0), radius),
          L"Saved filler radius does not include the rounded shell widths.");
    const auto savedDefects = annotations.root().child(L"defects");
    check(savedDefects.numChildren() == static_cast<int>(expected.defects.size()),
          L"Saved annotation count differs from the generated defect count.");
    for (int index = 0; index < savedDefects.numChildren(); ++index)
    {
        const auto saved = savedDefects.at(index);
        const auto axes = xray::defectAxisDiameters(expected.defects[index]);
        check(saved.value(L"voxel_count", INT64{-1}) == static_cast<INT64>(expected.defects[index].voxelCount),
              L"Saved defect voxel count differs from the generated mask.");
        for (int axis = 0; axis < 3; ++axis)
            check(close(saved.child(L"axis_diameters_mm").at(axis).as(-1.0), axes[axis]),
                  L"Saved defect dimensions differ from the rounded physical geometry.");
    }
    const auto raw = readRaw(rg::FilePath::join(volumeDirectory, L"volume.raw"), expected.pixels.size());
    check(raw == expected.pixels, L"Dataset streaming did not preserve the same effective layer and defect geometry.");
    rg::JsonDocument changedSource;
    check(changedSource.parse(L"{}"), L"Cannot create the source acquisition replacement for the snapshot regression.");
    changedSource.save(settings.defectPlacement.configPath);
    const auto reloaded = vg::loadSettings(rg::FilePath::join(directory, L"configuration.json"));
    check(reloaded.defectPlacement.enabled && reloaded.defectPlacement.requireAllViews &&
              close(reloaded.defectPlacement.sddMm, settings.defectPlacement.sddMm) &&
              reloaded.defectPlacement.detectorSize == settings.defectPlacement.detectorSize,
          L"Reloading a saved FOV configuration used the changed source instead of the archived geometry.");
    check(vg::generateLayeredVolume(reloaded, 0).pixels == expected.pixels,
          L"Saved effective settings do not reproduce the generated voxel geometry.");
    for (size_t index = 0; index < reloaded.layers.size(); ++index)
        check(close(reloaded.layers[index].requestedThicknessMm, settings.layers[index].thicknessMm),
              L"Reloading the effective configuration lost the requested shell dimensions.");
    check(xray::resolveRunDirectory(settings.outputRoot) == directory,
          L"The completed dataset was not published to latest.json.");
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
    try
    {
        check(argc >= 2, L"Expected output directory.");
        const auto root = xray::createRunDirectory(argv[1]);
        roundingTests(root);
        sectorBoundaryTests(root);
        normalSinglePlaneTests(root);
        generationTests(root, false);
        generationTests(root, true);
        acquisitionReferenceTests(root);
        fieldOfViewTests(root);
        poreOnlyAllViewsTests(root);
        nonlayeredTests(root);
        datasetTests(root);
        std::wcout << L"Volume generation checks passed.\n";
    }
    catch (const rg::Exception& error)
    {
        std::wcerr << error.getDescription().c_str() << L"\n";
        result = 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << "\n";
        result = 1;
    }
    rgExit();
    return result;
}
