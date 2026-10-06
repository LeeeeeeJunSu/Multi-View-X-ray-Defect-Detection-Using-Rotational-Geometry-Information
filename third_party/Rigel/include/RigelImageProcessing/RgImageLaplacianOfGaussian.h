///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLaplacianOfGaussian.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgImageConvolve.h"
#include "RigelCore/RgMaskImage.h"



namespace rg
{
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignLaplacianOfGaussianKernel
	{
	public:
		static ConvolutionKernel<Dim> create(float sigma, bool negate = false, int size = 0, bool normalized = false);
	};



	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageLaplacianOfGaussian
	{
	public:
		static void execute(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, float sigma, bool negate, bool normalized, ScratchBufferN<float, Dim, 2>* buffer, rg::MaskImage<Dim>* mask = nullptr);
	};
}

template <typename T, uint Dim>
void rgImageLaplacianOfGaussian(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, float sigma, bool negate = false, bool normalized = false, rg::ScratchBufferN<float, Dim, 2>* buffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageLaplacianOfGaussian<T, Dim>::execute(input, output, sigma, negate, normalized, buffer, mask);
}

template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageLaplacianOfGaussian(rg::Image<T, Dim>* input, float sigma, bool negate = false, bool normalized = false, rg::ScratchBufferN<float, Dim, 2>* buffer = nullptr, rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageLaplacianOfGaussian<T, Dim>::execute(input, output.get(), sigma, negate, normalized, buffer, mask);
	return output;
}
