///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLocalContrast.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	/// @ingroup IPClass
	/// @brief	이미지의 모든 픽셀 위치에서의 Local Contrast 를 계산한다.
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageLocalContrast
	{
	public:
		static void execute(Image<T, 2>* input, uint kernelRadius, Image<float, 2>* output, ScratchBufferN<float, 2, 3>* scratchBuffer = nullptr);
	};
}





template <typename T, uint Dim>
void rgImageLocalContrast(rg::Image<T, Dim>* input, uint kernelRadius, rg::Image<float, Dim>* output, rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr)
{
	rg::ImageLocalContrast<T>::execute(input, kernelRadius, output, scratchBuffer);
}


template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageLocalContrast(rg::Image<T, Dim>* input, uint kernelRadius, rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
	rg::ImageLocalContrast<T>::execute(input, kernelRadius, output.get(), scratchBuffer);
	return output;
}