#pragma once



namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageInverseDeconvolution
	{
	public:
		static void execute(rg::Image<rg::complex<T>, Dim>* input, rg::Image<float, Dim>* filter, float zeroMagThreshold, rg::Image<rg::complex<T>, Dim>* output, Stream*s = nullptr);
	};
}


template <typename T, uint Dim>
void rgImageInverseDeconvolution(rg::Image<rg::complex<T>, Dim>* input, rg::Image<float, Dim>* filter, float zeroMagThreshold, rg::Image<rg::complex<T>, Dim>* output, rg::Stream*s = nullptr){
	rg::ImageInverseDeconvolution<T, Dim>::execute(input, filter, zeroMagThreshold, output, s);
}

template <typename T, uint Dim>
typename rg::Image<rg::complex<T>, Dim>::Pointer rgImageInverseDeconvolution(rg::Image<rg::complex<T>, Dim>* input, rg::Image<float, Dim>* filter, float zeroMagThreshold, rg::Stream*s = nullptr) {
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageInverseDeconvolution<T, Dim>::execute(input, filter, zeroMagThreshold, output.get(), s);
	return output;
}