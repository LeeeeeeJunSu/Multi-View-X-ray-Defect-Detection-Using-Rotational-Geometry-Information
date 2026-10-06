///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageDeformationTransform.h

#pragma once

// Convenience aggregation for deformation-based image transform filters.
// - RgImageBSplineTransform: image + control point displacements -> warped image
// - RgImageBSplineDeformationField: control point displacements -> dense displacement field
// - RgImageWarpDeformationField: image + dense displacement field -> warped image
// Displacement vectors are forward physical-space vectors. Warp filters use inverse sampling.

#include "RgImageBSplineTransform.h"
#include "RgImageBSplineDeformationField.h"
#include "RgImageWarpDeformationField.h"
