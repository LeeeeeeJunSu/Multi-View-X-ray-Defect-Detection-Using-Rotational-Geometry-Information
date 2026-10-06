#pragma once


namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRAD_API ImageLUT
		{
		public:
			static void execute(rg::Image<uchar, Dim>* index, Image<T, 1>* LUT, Image<T, Dim>* output);
		};
	}
}

template <typename T, uint Dim>
inline void rgImageLUT(rg::Image<uchar, Dim>* index, rg::Image<T, 1>* LUT, rg::Image<T, Dim>* output)
{
	rg::rad::ImageLUT<T, Dim>::execute(index, LUT, output);
}