#pragma once



namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRADEX_API SoftThreshold
		{
		public:
			static void execute(rg::Image<T, Dim>* src, float threshold, rg::Image<T, Dim>* dst, Stream* s = nullptr);
		};
	}
}



template <typename T, uint Dim>
void rgSoftThreshold(rg::Image<T, Dim>* src, float threshold, rg::Image<T, Dim>* dst, rg::Stream* s = nullptr)
{
	rg::rad::SoftThreshold<T, Dim>::execute(src, threshold, dst, s);
}