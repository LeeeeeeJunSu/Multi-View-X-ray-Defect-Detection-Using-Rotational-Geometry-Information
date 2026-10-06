///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBSplineDeformationField.h

#pragma once
#include "RigelCore/RgImage.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Generates a dense B-spline displacement field from control point displacements.
	///
	/// Both input and output vectors are forward displacement vectors in physical space.
	/// This filter is mainly useful for debugging, analysis, visualization, and comparison against
	/// direct B-spline warp results. Registration's normal B-spline image warp path should prefer
	/// ImageBSplineTransform to avoid allocating an intermediate dense field.
	///
	/// @tparam	Dim	Dimension of image.

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageBSplineDeformationField
	{
	public:
		using ControlPointDisplacementImageType = Image<Vector<float, Dim>, Dim>;
		using DeformationFieldType = Image<Vector<float, Dim>, Dim>;

	public:
		static void execute(ControlPointDisplacementImageType* controlPointDisplacements, DeformationFieldType* output);
	};
}

template <uint Dim>
void rgImageBSplineDeformationField(
	rg::Image<rg::Vector<float, Dim>, Dim>* controlPointDisplacements,
	rg::Image<rg::Vector<float, Dim>, Dim>* output)
{
	rg::ImageBSplineDeformationField<Dim>::execute(controlPointDisplacements, output);
}
