#pragma once

#include "RgImageProcessingScratchBuffer.h"
#include "RgImageHoughScratchBuffer.h"


namespace rg
{
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageHoughEdgeDetection
	{
	public:
		static void execute(Image<T, 2>* input, float cannythreshold, float sigma, int suppKernelRad, RgImage2bPtr maskImage, HoughScratchBuffer* buffer);
	};
}

template <typename T>
inline void rgImageHoughEdgeDetection(rg::Image<T, 2>* input, float cannythreshold, float sigma, int suppKernelRad, RgImage2bPtr maskImage, rg::HoughScratchBuffer* buffer)
{
	rg::ImageHoughEdgeDetection<T>::execute(input, cannythreshold, sigma, suppKernelRad, maskImage, buffer);
};

template <typename T>
inline rg::HoughScratchBuffer::Pointer rgImageHoughEdgeDetection(rg::Image<T, 2>* input, float cannythreshold, float sigma, int suppKernelRad, RgImage2bPtr maskImage)
{
	auto buffer = rg::HoughScratchBuffer::New(input);
	rg::ImageHoughEdgeDetection<T>::execute(input, cannythreshold, sigma, suppKernelRad, maskImage, buffer.get());
	return buffer;
};