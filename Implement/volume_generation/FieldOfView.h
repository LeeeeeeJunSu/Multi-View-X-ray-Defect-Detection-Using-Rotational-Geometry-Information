#pragma once
#include "VolumeGeneration.h"
#include <RigelCore/RgJson.h>

namespace xray::volume_generation
{
// Reads only acquisition geometry; generated volume manifests are not needed.
void readDefectPlacement(Settings& settings, const rg::JsonNode& root, const rg::String& configParent);
void validateDefectPlacement(const Settings& settings);
void writeDefectPlacement(rg::JsonNode root, const Settings& settings);
// Negative means the sampled geometry cannot fit the centered axial window.
double defectAxialHalfRange(const Settings& settings, const xray::Defect& defect);
// Requires the entire padded defect AABB in any or all configured cones, as selected by requireAllViews.
bool defectInsideAcquisitionFov(const Settings& settings, const xray::Defect& defect);
} // namespace xray::volume_generation
