///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarpDeformationField.h

#pragma once
#include "RigelCore/RgImage.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Warp an image using a dense displacement field.
	///
	/// The deformation field stores forward displacement vectors in physical space, not absolute source
	/// coordinates. Image resampling uses inverse sampling internally, so each output position samples
	/// the input at source = output - displacement. Use rgImageWarp when the input is already an
	/// absolute source-coordinate map.
	///
	/// @tparam	T	Image pixel type.
	/// @tparam	Dim	Image dimension.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageWarpDeformationField
	{
	public:
		using ImageType = Image<T, Dim>;
		using DeformationFieldType = Image<Vector<float, Dim>, Dim>;

	public:
		static void execute(ImageType* input, DeformationFieldType* deformationField, ImageType* output);
	};
}


template <typename T, uint Dim>
void rgImageWarpDeformationField(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* deformationField,
	rg::Image<T, Dim>* output)
{
	rg::ImageWarpDeformationField<T, Dim>::execute(input, deformationField, output);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageWarpDeformationField(
	rg::Image<T, Dim>* input,
	rg::Image<rg::Vector<float, Dim>, Dim>* deformationField)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageWarpDeformationField<T, Dim>::execute(input, deformationField, output.get());
	return output;
}
