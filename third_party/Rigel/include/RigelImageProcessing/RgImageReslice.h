#pragma once


namespace rg
{
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageReslice
	{
	public:
		// 2->2, 3->3, 3->2
		static void execute(rg::Image<T, 2>* in, rg::Image<T, 2>* out);
		//static void execute(rg::Image<T, 3>* in, rg::Image<T, 2>* out);
		static void execute(rg::Image<T, 3>* in, rg::Image<T, 3>* out);

	};
}

template <typename T, uint Dim>
void rgImageReslice(typename rg::Image<T, Dim>* in, typename rg::Image<T, Dim>* out)
{
	rg::ImageReslice<T>::execute(in, out);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageReslice(typename rg::Image<T, Dim>* in, const rg::ImageInfo<Dim>* info)
{
	rg::Image<T, Dim>::Pointer out = rg::Image<T, Dim>::New(in->MemType, info, in->DeviceID);
	rg::ImageReslice<T>::execute(in, out.get());
	return out;
}
