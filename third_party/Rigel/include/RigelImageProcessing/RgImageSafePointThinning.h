///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageSafePointThinning.h

#pragma once


namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API RgImageSafePointThinning
	{
	public:
		static void execute(Image<T, Dim>* image, T backgroundValue, Image<T, Dim>* dst);
	};
}


template <typename T, uint Dim>
void rgImageSafePointThinning(rg::Image<T, Dim>* input, T backgroundValue, rg::Image<T, Dim>* dst)
{
	rg::RgImageSafePointThinning<T, Dim>::execute(input, backgroundValue, dst);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageSafePointThinning(rg::Image<T, Dim>* input, T backgroundValue)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::RgImageSafePointThinning<T, Dim>::execute(input, backgroundValue, output.get());
	return output;
}
