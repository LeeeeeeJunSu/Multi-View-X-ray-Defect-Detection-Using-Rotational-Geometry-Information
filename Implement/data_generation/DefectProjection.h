#pragma once
#include "Defect.h"
#include <array>
#include <vector>

namespace xray::generation
{
// Canonical RigelSim GGEMS scene: source (0,-SOD,0), detector
// (0,SDD-SOD,0), normal (0,-1,0), up (0,0,1). Angles are those
// supplied to XrayImageSimulation::run. The current adapter uses volume Z as the
// rotation axis. Pixel centers have integer indices in the SDK detector frame.
struct ProjectionGeometry
{
    double sodMm = 0;
    double sddMm = 0;
    std::array<unsigned int, 2> detectorSize{};
    std::array<float, 2> detectorPitchMm{};
    // SDD locates the detector solid center. GGEMS entrance-plane scoring is
    // at SDD - thickness/2. Zero selects an ideal infinitesimally thin plane.
    double detectorThicknessMm = 1;
    rg::String rotationAxis = L"z";
    double scanZMm = 0;
};

struct ProjectedDefect
{
    rg::String id;
    std::array<double, 3> centerMm{};
    double diameterMm = 0;
    rg::String shape = L"sphere";
    std::array<double, 3> axisDiametersMm{};
    std::array<double, 3> rotationDeg{};
    // Detector coordinates follow the saved TIFF: columns increase along
    // gantry-local +X and rows along gantry-local +Z.
    std::array<double, 2> centerDetectorMm{};
    std::array<double, 2> centerPixels{};
    // [min column, min row, max column, max row], continuous pixel coordinates.
    // Exact tangent bounds of the nominal rotated ellipsoid (including spheres),
    // not a diameter times center magnification approximation. Bounds remain unclipped.
    std::array<double, 4> boundingBoxPixels{};
    bool projectable = false;
    bool centerInsideDetector = false;
    bool visible = false;
    bool clipped = false;
    rg::String status;
    rg::String boundingBoxModel = L"exact_ellipsoid_tangents";
};

ProjectedDefect projectDefect(const Defect& defect, const ProjectionGeometry& geometry, double angleDeg);
std::vector<ProjectedDefect> projectDefects(const std::vector<Defect>& defects, const ProjectionGeometry& geometry,
                                            double angleDeg);
void writeDefectProjection(const rg::String& path, const std::vector<Defect>& defects,
                           const ProjectionGeometry& geometry, double angleDeg);
} // namespace xray::generation
