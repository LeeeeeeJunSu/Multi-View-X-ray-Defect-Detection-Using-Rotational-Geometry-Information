#include "TrainingData.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <vector>
#include <RigelCore/RgDirectory.h>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgImageIO.h>
#include <RigelCore/RgJson.h>

namespace
{
using Point = std::array<double, 3>;
constexpr double pi = 3.14159265358979323846;

void check(bool condition, const wchar_t* message)
{
    if (!condition)
        throw rg::Exception(message);
}

struct Solid
{
    Point center{};
    Point diameters{4, 4, 4};
    Point rotation{};
    bool sector = false;
    double inner = 2, outer = 3, angle = 0, span = 90, length = 2;
};

// This reference deliberately uses explicit elementary rotations and closest
// approach in a unit sphere, independent of the production quadratic solver.
Point rotate(Point point, const rg::String& axis, double angle)
{
    const double c = std::cos(angle * pi / 180), s = std::sin(angle * pi / 180);
    if (axis == L"z")
        return {c * point[0] - s * point[1], s * point[0] + c * point[1], point[2]};
    return {point[0], c * point[1] - s * point[2], s * point[1] + c * point[2]};
}

Point local(Point point, const Solid& solid)
{
    for (size_t index = 0; index < 3; ++index)
        point[index] -= solid.center[index];
    point = rotate(point, L"z", -solid.rotation[2]);
    const double c = std::cos(solid.rotation[1] * pi / 180), s = std::sin(solid.rotation[1] * pi / 180);
    point = {c * point[0] - s * point[2], point[1], s * point[0] + c * point[2]};
    point = rotate(point, L"x", -solid.rotation[0]);
    for (size_t index = 0; index < 3; ++index)
        point[index] *= 2 / solid.diameters[index];
    return point;
}

bool referenceHit(const Solid& solid, Point source, Point detector)
{
    if (!solid.sector)
    {
        source = local(source, solid);
        detector = local(detector, solid);
        Point delta{};
        double lengthSquared = 0, dot = 0;
        for (size_t index = 0; index < 3; ++index)
        {
            delta[index] = detector[index] - source[index];
            lengthSquared += delta[index] * delta[index];
            dot += source[index] * delta[index];
        }
        const double t = std::clamp(-dot / lengthSquared, 0.0, 1.0);
        double distanceSquared = 0;
        for (size_t index = 0; index < 3; ++index)
            distanceSquared += std::pow(source[index] + t * delta[index], 2);
        return distanceSquared <= 1 + 1e-11;
    }
    // Dense independent reference is sufficient for these non-tangent sector
    // fixtures: <=0.003 mm ray steps, versus >=1 mm radial/axial thickness.
    for (unsigned int step = 0; step <= 32768; ++step)
    {
        const double t = static_cast<double>(step) / 32768;
        const double x = source[0] + t * (detector[0] - source[0]);
        const double y = source[1] + t * (detector[1] - source[1]);
        const double z = source[2] + t * (detector[2] - source[2]);
        if (std::abs(z - solid.center[2]) > solid.length / 2)
            continue;
        const double radiusSquared = x * x + y * y;
        if (radiusSquared < solid.inner * solid.inner || radiusSquared > solid.outer * solid.outer)
            continue;
        const double angle = std::atan2(y, x) * 180 / pi;
        if (std::abs(std::remainder(angle - solid.angle, 360.0)) <= solid.span / 2)
            return true;
    }
    return false;
}

void array(rg::JsonNode node, const Point& values)
{
    for (const auto value : values)
        node.append().assign(value);
}

xray::Config makeFixture(const rg::String& root, const wchar_t* name, const std::vector<Solid>& solids,
                         const rg::String& axis = L"z", float angle = 0, double scanZ = 0, size_t photons = 100)
{
    xray::Config config;
    config.volumeId = name;
    config.width = config.height = 25;
    config.pixelPitchMm = {0.5f, 0.5f};
    config.sodMm = 60;
    config.sddMm = 90;
    config.inputMin = 0;
    config.inputMax = 1;
    config.defectClasses = {1};
    config.rotationAxis = axis;
    config.photons = photons;
    const auto directory = rg::FilePath::join(root, rg::format(L"%ls_%zu", name, photons));
    rg::Directory::ensureExists(directory);
    config.defectsPath = rg::FilePath::join(directory, L"defects.json");
    rg::JsonDocument defects;
    defects.parse(L"{\"coordinate_system\":\"volume_centered_mm\",\"defects\":[]}");
    for (size_t index = 0; index < solids.size(); ++index)
    {
        const auto& solid = solids[index];
        auto defect = defects.root().child(L"defects").append();
        defect.set(L"id", rg::format(L"solid_%zu", index));
        const bool spherical = solid.diameters[0] == solid.diameters[1] && solid.diameters[1] == solid.diameters[2];
        defect.set(L"shape", solid.sector ? L"cylindrical_sector" : spherical ? L"sphere" : L"ellipsoid");
        auto center = solid.center;
        auto diameters = solid.diameters;
        if (solid.sector)
        {
            center[0] = (solid.inner + solid.outer) / 2 * std::cos(solid.angle * pi / 180);
            center[1] = (solid.inner + solid.outer) / 2 * std::sin(solid.angle * pi / 180);
            const double arc = (solid.inner + solid.outer) / 2 * solid.span * pi / 180;
            diameters = {solid.outer - solid.inner, arc, solid.length};
            defect.set(L"inner_radius_mm", solid.inner);
            defect.set(L"outer_radius_mm", solid.outer);
            defect.set(L"interface_radius_mm", (solid.inner + solid.outer) / 2);
            defect.set(L"angle_deg", solid.angle);
            defect.set(L"angular_span_deg", solid.span);
            defect.set(L"length_mm", solid.length);
            defect.set(L"arc_length_mm", arc);
        }
        array(defect.touch(L"center_mm"), center);
        array(defect.touch(L"axis_diameters_mm"), diameters);
        array(defect.touch(L"rotation_deg"), solid.rotation);
        defect.set(L"diameter_mm", *std::max_element(diameters.begin(), diameters.end()));
    }
    defects.save(config.defectsPath);
    auto image = RgImage2f::New(RgMemHost, rgSize2u(config.width, config.height));
    image->fill(0.5f);
    for (unsigned int index = 0; index < 30; ++index)
    {
        xray::View view;
        view.viewIndex = index;
        view.gantryAngleScalarDeg = angle;
        view.scanZMm = scanZ;
        view.hasDefectAnnotations = true;
        view.annotationsPath = config.defectsPath;
        view.imagePath = rg::FilePath::join(directory, rg::format(L"view_%02u.tiff", index));
        rgSaveImage(view.imagePath, image);
        config.views.push_back(view);
    }
    return config;
}

std::vector<unsigned char> expectedMask(const xray::Config& config, const std::vector<Solid>& solids)
{
    const auto& view = config.views.front();
    const auto source = rotate({0, -config.sodMm, view.scanZMm}, config.rotationAxis, view.gantryAngleScalarDeg);
    std::vector<unsigned char> result(static_cast<size_t>(config.width) * config.height);
    for (unsigned int y = 0; y < config.height; ++y)
        for (unsigned int x = 0; x < config.width; ++x)
        {
            const double u = (x - (config.width - 1.0) / 2) * config.pixelPitchMm[0];
            const double v = (y - (config.height - 1.0) / 2) * config.pixelPitchMm[1];
            const auto detector =
                rotate({u, config.sddMm - config.detectorThicknessMm / 2.0 - config.sodMm, v + view.scanZMm},
                       config.rotationAxis, view.gantryAngleScalarDeg);
            for (const auto& solid : solids)
                if (referenceHit(solid, source, detector))
                {
                    result[static_cast<size_t>(y) * config.width + x] = 1;
                    break;
                }
        }
    return result;
}

void verifyFixture(const rg::String& root, const wchar_t* name, const std::vector<Solid>& solids,
                   const rg::String& axis = L"z", float angle = 0, double scanZ = 0)
{
    const auto config = makeFixture(root, name, solids, axis, angle, scanZ);
    const auto prepared = xray::prepareTrainingData({config}, xray::Method::Segmentation,
                                                    rg::FilePath::join(root, rg::String(name) + L"_training"));
    const auto expected = expectedMask(config, solids);
    const auto expectedCount = static_cast<INT64>(std::count(expected.begin(), expected.end(), 1));
    rg::JsonDocument report;
    check(report.load(prepared.reportPath), L"Missing geometry fixture provenance.");
    for (const auto& sample : report.root().child(L"samples").children())
    {
        const auto actualCount = sample.value(L"foreground_pixels", static_cast<INT64>(-1));
        if (actualCount != expectedCount)
            throw rg::Exception(rg::format(L"Geometry fixture %ls: expected %lld foreground pixels, got %lld.", name,
                                           expectedCount, actualCount)
                                    .c_str());
    }
    rg::JsonDocument labels;
    check(labels.load(rg::FilePath::join(prepared.taskDirectory, L"label_train.json")), L"Missing geometry labels.");
    std::vector<unsigned char> actual(expected.size());
    const auto annotation = labels.root().child(L"annotations").at(0);
    for (const auto& polygon : annotation.child(L"segmentation").children())
    {
        check(polygon.numChildren() == 8, L"Unexpected pixel-run polygon representation.");
        const auto left = polygon.at(0).as(-1), top = polygon.at(1).as(-1);
        const auto right = polygon.at(4).as(-1), bottom = polygon.at(5).as(-1);
        check(left >= 0 && top >= 0 && right <= static_cast<int>(config.width) &&
                  bottom <= static_cast<int>(config.height) && right > left && bottom > top,
              L"Pixel-cell polygon is outside the detector.");
        for (int y = top; y < bottom; ++y)
            for (int x = left; x < right; ++x)
                actual[static_cast<size_t>(y) * config.width + x] = 1;
    }
    for (size_t index = 0; index < actual.size(); ++index)
        if (actual[index] != expected[index])
            throw rg::Exception(rg::format(L"Geometry fixture %ls: polygon pixel (%zu,%zu) expected %u, got %u.", name,
                                           index % config.width, index / config.width,
                                           static_cast<unsigned int>(expected[index]),
                                           static_cast<unsigned int>(actual[index]))
                                    .c_str());
    if (rg::String(name) == L"annular_hole")
        check(actual[12 * config.width + 12] == 0 && expectedCount > 0,
              L"Axial annular-sector silhouette lost its interior hole.");
}

std::map<unsigned int, rg::String> readAssignments(const xray::TrainingData& prepared)
{
    rg::JsonDocument report;
    check(report.load(prepared.reportPath), L"Missing split report.");
    std::map<unsigned int, rg::String> assignments;
    for (const auto& sample : report.root().child(L"samples").children())
    {
        const auto view = static_cast<unsigned int>(sample.value(L"view_index", 0));
        const auto split = sample.value(L"split", L"");
        const auto inserted = assignments.emplace(view, split);
        check(inserted.second || inserted.first->second == split,
              L"Photon variants of the same volume/view leaked across splits.");
    }
    check(!report.root().value(L"independent_volume_holdout", true),
          L"Single-volume split is incorrectly described as independent-volume generalization.");
    return assignments;
}
} // namespace

void runTrainingGeometryTests(const rg::String& root)
{
    Solid sphere;
    verifyFixture(root, L"sphere", {sphere});
    Solid tangent = sphere;
    const double tangentRadius = 1.5 * 60 / std::sqrt(89.5 * 89.5 + 1.5 * 1.5);
    tangent.diameters = {2 * tangentRadius, 2 * tangentRadius, 2 * tangentRadius};
    verifyFixture(root, L"sphere_pixel_tangency", {tangent});
    Solid ellipsoid;
    ellipsoid.diameters = {5, 2, 3};
    ellipsoid.rotation = {23, -31, 67};
    ellipsoid.center = {0.75, -0.5, 1};
    verifyFixture(root, L"ellipsoid_pose_zscan", {ellipsoid}, L"z", 37, 1.75);
    verifyFixture(root, L"ellipsoid_xrotation", {ellipsoid}, L"x", 53);
    Solid sector;
    sector.sector = true;
    sector.angle = 45;
    verifyFixture(root, L"sector_quarter", {sector}, L"z", 17);
    sector.angle = 355;
    sector.span = 100;
    verifyFixture(root, L"sector_wrapped", {sector}, L"z", 41, 0.25);
    sector.span = 360;
    verifyFixture(root, L"annular_hole", {sector}, L"x", 90);
    Solid invisible = sphere;
    invisible.center = {40, 0, 0};
    verifyFixture(root, L"invisible_defect_union", {sphere, invisible});

    const auto first = makeFixture(root, L"photon_grouping", {sphere}, L"z", 11, 0, 100);
    const auto second = makeFixture(root, L"photon_grouping", {sphere}, L"z", 11, 0, 1000);
    const auto prepared =
        xray::prepareTrainingData({first, second}, xray::Method::Segmentation, rg::FilePath::join(root, L"split_a"));
    const auto repeated =
        xray::prepareTrainingData({first, second}, xray::Method::Segmentation, rg::FilePath::join(root, L"split_b"));
    check(readAssignments(prepared) == readAssignments(repeated), L"Training split is not deterministic for its seed.");
}
