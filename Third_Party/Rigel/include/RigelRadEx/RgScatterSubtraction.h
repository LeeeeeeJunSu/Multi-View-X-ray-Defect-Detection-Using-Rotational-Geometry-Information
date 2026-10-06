#pragma once


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ScatterSubtraction
		{
		public:
			static void subtract(rg::Image<T, 2>* rawImg, rg::Image<T, 2>* scatterImg, rg::Image<T, 2>* primaryImg);
			
			static void compensateByScatterFraction(rg::Image<T, 2>* rawImg, rg::Image<float, 2>* sf, rg::Image<T, 2>* primaryImg);
		};
	}
}


template <typename T>
void rgScatterSubtraction(rg::Image<T, 2>* rawImg, rg::Image<T, 2>* scatterImg, rg::Image<T, 2>* primaryImg)
{
	rg::rad::ScatterSubtraction<T>::subtract(rawImg, scatterImg, primaryImg);
}


template <typename T>
void rgScatterCompensationBySf(rg::Image<T, 2>* rawImg, rg::Image<float, 2>* sf, rg::Image<T, 2>* primaryImg)
{
	rg::rad::ScatterSubtraction<T>::compensateByScatterFraction(rawImg, sf, primaryImg);
}
