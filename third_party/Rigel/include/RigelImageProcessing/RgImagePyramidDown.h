///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImagePyramidDown.h

#pragma once
#include "RgConvolutionKernel.h"





namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImagePyramidDown
	{
	public:
		static void execute(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, ConvolutionKernel<Dim>& kernel, uint shrinkFactor = 2);
	};

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGaussianPyramidDown
	{
	public:
		static void execute(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, float sigma, uint shrinkFactor = 2);
	};
}


template <typename T, uint Dim>
void rgImagePyramidDown(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, rg::ConvolutionKernel<Dim>& kernel, uint shrinkFactor = 2)
{
	rg::ImagePyramidDown<T, Dim>::execute(input, output, kernel, shrinkFactor);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImagePyramidDown(rg::Image<T, Dim>* input, rg::ConvolutionKernel<Dim>& kernel, uint shrinkFactor = 2)
{
	typename rg::Image<T, Dim>::Pointer output = rg::Image<T, Dim>::New(input->getMemType(), input->getSize() / shrinkFactor, input->getDeviceID());
	rg::ImagePyramidDown<T, Dim>::execute(input, output.get(), kernel, shrinkFactor);
	return output;
}






template <typename T, uint Dim>
void rgImageGaussianPyramidDown(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, float sigma, uint shrinkFactor = 2)
{
	rg::ImageGaussianPyramidDown<T, Dim>::execute(input, output, sigma, shrinkFactor);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageGaussianPyramidDown(rg::Image<T, Dim>* input, float sigma, uint shrinkFactor = 2)
{
	typename rg::Image<T, Dim>::Pointer output = rg::Image<T, Dim>::New(input->getMemType(), input->getSize() / shrinkFactor, input->getDeviceID());
	rg::ImageGaussianPyramidDown<T, Dim>::execute(input, output.get(), sigma, shrinkFactor);
	return output;
}
