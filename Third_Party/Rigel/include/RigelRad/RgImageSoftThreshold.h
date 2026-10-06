#pragma once


namespace rg
{
	template <typename T, uint Dim>
	class RIGELRAD_API ImageSoftThreshold
	{
	public:
		static void execute(Image<T, Dim>* input, Image<T, Dim>* output, float lowThreshold, float highThreshold, rg::Stream* s = nullptr);
	};
}


template <typename T, uint Dim>
void rgImageSoftThreshold(rg::Image<T, Dim>* input, rg::Image<T, Dim>* output, float lowThreshold, float highThreshold, rg::Stream* s = nullptr)
{
	rg::ImageSoftThreshold<T, Dim>::execute(input, output, lowThreshold, highThreshold, s);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageSoftThreshold(rg::Image<T, Dim>* input, float lowThreshold, float highThreshold, rg::Stream* s = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageSoftThreshold<T, Dim>::execute(input, output.get(), lowThreshold, highThreshold, s);
	return output;
}