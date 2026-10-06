///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageDivergence.h

#pragma once


namespace rg
{
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageDivergence
	{
	public:
		static void execute(Image<Vector<float,Dim>, Dim>* inputImage, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing, Image<float, Dim>* output);
	};
}

template <uint Dim>
void rgImageDivergence(rg::Image<rg::Vector<float, Dim>, Dim>* inputImage, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing, rg::Image<float, Dim>* output)
{
	return rg::ImageDivergence<Dim>::execute(inputImage, diffMethod, useImageSpacing, output);
}

template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageDivergence(rg::Image<rg::Vector<float, Dim>, Dim>* inputImage, RgFiniteDifferenceMethod diffMethod, bool useImageSpacing)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(inputImage->getMemType(), inputImage->getSize(), inputImage->getDeviceID());
	rgImageDivergence(inputImage, diffMethod, useImageSpacing, output.get());
	return output;
}