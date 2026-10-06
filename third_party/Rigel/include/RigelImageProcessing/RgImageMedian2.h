#pragma once

namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageMedian2
	{
	public:
		static void execute(rg::Image<T, Dim>* img, const rg::Size<uint, Dim>& kernelSize, RgBorderPaddingMode borderMode, rg::Image<T, Dim>* dst, T constVal = T(0));
	};
}

template <typename T, uint Dim>
typename void rgImageMedian2(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& kernelSize, RgBorderPaddingMode borderMode, rg::Image<T, Dim>* output, T constVal = T(0))
{
	rg::ImageMedian2<T, Dim>::execute(input, kernelSize, borderMode, output, constVal);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer	rgImageMedian2(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& kernelSize, RgBorderPaddingMode borderMode, T constVal = T(0))
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageMedian2<T, Dim>::execute(input, kernelSize, borderMode, output.get(), constVal);
	return output;
}
