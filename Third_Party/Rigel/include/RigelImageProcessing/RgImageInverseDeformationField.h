///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageInverseDeformationField.h

#pragma once
#include "RigelCore/RgImage.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Computes an inverse dense displacement field from a forward displacement field.
	///
	/// The input displacement field is a forward field in physical space: y = x + u(x).
	/// The output inverse field v is iteratively estimated by v(y) = -u(y + v(y)).
	///
	/// @tparam	Dim	Image dimension.

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageInverseDeformationField
	{
	public:
		using DeformationFieldType = Image<Vector<float, Dim>, Dim>;

	public:
		static void execute(DeformationFieldType* input, DeformationFieldType* output, uint numIterations = 3);
	};
}


template <uint Dim>
void rgImageInverseDeformationField(
	rg::Image<rg::Vector<float, Dim>, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* output,
	uint numIterations = 3)
{
	rg::ImageInverseDeformationField<Dim>::execute(input, output, numIterations);
}


template <uint Dim>
typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer rgImageInverseDeformationField(
	rg::Image<rg::Vector<float, Dim>, Dim>* input,
	uint numIterations = 3)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageInverseDeformationField<Dim>::execute(input, output.get(), numIterations);
	return output;
}
