///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageKNNDenoising.h

#pragma once




namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageKNNDenoising
	{
	public:
		static void execute(Image<T, Dim>* inputImage, float noise, float filterStrength, Image<T, Dim>* outputImage);
	};
}


template <typename T, uint Dim>
void rgImageKNNDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrength, rg::Image<T, Dim>* outputImage)
{
	rg::ImageKNNDenoising<T, Dim>::execute(inputImage, noise, filterStrength, outputImage);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageKNNDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrength)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageKNNDenoising<T, Dim>::execute(inputImage, noise, filterStrength, output.get());
	return output;
}

