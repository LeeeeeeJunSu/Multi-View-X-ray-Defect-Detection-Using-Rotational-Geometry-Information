///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageTransform.h

#pragma once





namespace rg
{
	template <typename T, uint Dim, template<typename T> class Function>
	class RIGELIMAGEPROCESSING_API ImageUnaryTransform
	{
	public:
		static void execute(Image<T, Dim>* input, Function<T> transform, Image<T, Dim>* output, MaskImage<Dim>* mask, rg::Stream* stream = nullptr);
	};

	template <typename T, uint Dim, template<typename T> class Function>
	class RIGELIMAGEPROCESSING_API ImageBinaryTransform
	{
	public:
		static void execute(Image<T, Dim>* input1, Image<T, Dim>* input2, Function<T> transform, Image<T, Dim>* output, MaskImage<Dim>* mask, rg::Stream* stream = nullptr);
	};




	template <typename T, uint Dim, template<typename T> class  Function>
	void transform(Image<T, Dim>* input, Function<T> transform, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
	{
		ImageUnaryTransform<T, Dim, Function>::execute(input, transform, output, mask, stream);
	}

	template <typename T, uint Dim, template<typename T> class Function>
	typename Image<T, Dim>::Pointer transform(Image<T, Dim>* input, Function<T> transform, MaskImage<Dim>* mask = nullptr)
	{
		typename Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
		ImageUnaryTransform<T, Dim, Function>::execute(input, transform, output.get(), mask);
		return output;
	}

	template <typename T, uint Dim, template<typename T> class  Function>
	void transform(Image<T, Dim>* input1, Image<T, Dim>* input2, Function<T> transform, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
	{
		ImageBinaryTransform<T, Dim, Function>::execute(input1, input2, transform, output, mask, stream);
	}

	template <typename T, uint Dim, template<typename T> class Function>
	typename Image<T, Dim>::Pointer transform(Image<T, Dim>* input1, Image<T, Dim>* input2, Function<T> transform, MaskImage<Dim>* mask = nullptr)
	{
		typename Image<T, Dim>::Pointer output = input1->copy(RgCopyNoPixels);
		ImageBinaryTransform<T, Dim, Function>::execute(input1, input2, transform, output.get(), mask);
		return output;
	}
}




template <typename T, uint Dim, template<typename T> class  Function>
void rgImageTransform(rg::Image<T, Dim>* input, Function<T> transform, rg::Image<T, Dim>* output, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
{rg::transform(input, transform, output, mask, stream);}

template <typename T, uint Dim, template<typename T> class Function>
typename rg::Image<T, Dim>::Pointer rgImageTransform(rg::Image<T, Dim>* input, Function<T> transform, rg::MaskImage<Dim>* mask = nullptr)
{return rg::transform(input, transform, mask);}

template <typename T, uint Dim, template<typename T> class  Function>
void rgImageTransform(rg::Image<T, Dim>* input1, rg::Image<T, Dim>* input2, Function<T> transform, rg::Image<T, Dim>* output, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
{ rg::transform(input1, input2, transform, output, mask, stream); }

template <typename T, uint Dim, template<typename T> class Function>
typename rg::Image<T, Dim>::Pointer rgImageTransform(rg::Image<T, Dim>* input1, rg::Image<T, Dim>* input2, Function<T> transform, rg::MaskImage<Dim>* mask = nullptr)
{ return rg::transform(input1, input2, transform, mask); }
