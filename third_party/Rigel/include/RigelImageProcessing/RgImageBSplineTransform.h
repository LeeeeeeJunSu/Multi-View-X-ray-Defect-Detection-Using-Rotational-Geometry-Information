///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBSplineTransform.h

#pragma once
#include "RigelCore/RgImage.h"
#include "RigelCore/RgMatrix.hpp"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Warp an image directly from B-spline control point displacements.
	///
	/// The control point displacement image stores forward displacement vectors in physical space.
	/// Image resampling uses inverse sampling internally, so each output position samples the input at
	/// source = output - interpolated_displacement. This filter avoids creating an intermediate dense field.
	///
	/// @tparam	T	Image pixel type.
	/// @tparam	Dim	Image dimension.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageBSplineTransform
	{
	public:
		using ImageType = Image<T, Dim>;
		using ControlPointDisplacementImageType = Image<Vector<float, Dim>, Dim>;

	public:
		static void execute(ImageType* input, ControlPointDisplacementImageType* controlPointDisplacements, ImageType* output);
		static void execute(
			ImageType* input,
			ControlPointDisplacementImageType* controlPointDisplacements,
			const Matrix<float, Dim + 1, Dim + 1>& samplingPhysicalTransform,
			ImageType* output);
	};
}


template <typename T, uint Dim>
void rgImageBSplineTransform(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* controlPointDisplacements,
	const rg::Matrix<float, Dim + 1, Dim + 1>& samplingPhysicalTransform,
	rg::Image<T, Dim>* output)
{
	rg::ImageBSplineTransform<T, Dim>::execute(input, controlPointDisplacements, samplingPhysicalTransform, output);
}


template <typename T, uint Dim>
void rgImageBSplineTransform(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* controlPointDisplacements,
	rg::Image<T, Dim>* output)
{
	rg::ImageBSplineTransform<T, Dim>::execute(input, controlPointDisplacements, output);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageBSplineTransform(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* controlPointDisplacements,
	const rg::Matrix<float, Dim + 1, Dim + 1>& samplingPhysicalTransform)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageBSplineTransform<T, Dim>::execute(input, controlPointDisplacements, samplingPhysicalTransform, output.get());
	return output;
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageBSplineTransform(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* controlPointDisplacements)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageBSplineTransform<T, Dim>::execute(input, controlPointDisplacements, output.get());
	return output;
}
