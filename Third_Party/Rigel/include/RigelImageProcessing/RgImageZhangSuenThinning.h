#pragma once



namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API RgImageZhangSuenThinning
	{
	public:
		static void execute(Image<T, Dim>* image, Image<T, Dim>* dst);
	};
}


template <typename T, uint Dim>
void rgImageZhangSuenThinning(rg::Image<T, Dim>* input, rg::Image<T, Dim>* dst)
{
	rg::RgImageZhangSuenThinning<T, Dim>::execute(input, dst);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageZhangSuenThinning(rg::Image<T, Dim>* input)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::RgImageZhangSuenThinning<T, Dim>::execute(input, output.get());
	return output;
}
