#pragma once


namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRADEX_API SoftThresholdTotalVariation
		{
		public:
			using Self = SoftThresholdTotalVariation<T, Dim>;
			using VectorType = rg::Vector<T, Dim>;
			using VectorImageType = rg::Image<VectorType, Dim>;

			static void execute(VectorImageType* src, float threshold, VectorImageType* dst, Stream* s = nullptr);
		};
	}
}


template <typename T, uint Dim>
void rgSoftThresholdTotalVariation(rg::Image<rg::Vector<T, Dim>, Dim>* src, float threshold, rg::Image<rg::Vector<T, Dim>, Dim>* dst, rg::Stream* s = nullptr)
{
	rg::rad::SoftThresholdTotalVariation<T, Dim>::execute(src, threshold, dst, s);
}
