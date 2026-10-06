///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageHessianDeterminantOfGaussian.h

#pragma once
#include "RgImageConvolve.h"
#include "RigelCore/RgMaskImage.h"


namespace rg
{
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignHessianOfGaussianKernel
	{
	public:
		static ConvolutionKernel<Dim> create(float sigma, int axis1, int axis2, int size = 0, bool normalized = false);
	};


	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageHessianDeterminantOfGaussian
	{
	public:
		static void execute(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, float sigma, bool brightResponse, bool normalized = true, rg::MaskImage<Dim>* mask = nullptr);
	};
}


template <typename T, uint Dim>
void rgImageHessianDeterminantOfGaussian(rg::Image<T, Dim>* input, rg::Image<float, Dim>* output, float sigma, bool brightResponse = true, bool normalized = true, rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImageHessianDeterminantOfGaussian<T, Dim>::execute(input, output, sigma, brightResponse, normalized, mask);
}

template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageHessianDeterminantOfGaussian(rg::Image<T, Dim>* input, float sigma, bool brightResponse = true, bool normalized = true, rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageHessianDeterminantOfGaussian<T, Dim>::execute(input, output.get(), sigma, brightResponse, normalized, mask);
	return output;
}
