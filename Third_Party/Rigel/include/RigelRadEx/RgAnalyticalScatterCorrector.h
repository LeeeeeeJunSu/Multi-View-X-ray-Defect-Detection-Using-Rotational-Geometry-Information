#pragma once




namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		//	해석적, 경험적 산란 보정 클래스
		template <typename T>
		class RIGELRADEX_API AnalyticalScatterCorrector
		{
		public:
			static void execute(Image<T, 2>* rawImage, float maximumScatterVal, Image<T, 2>* outputPrimaryImg);
		};
	}
}




template <typename T>
void rgAnalyticalScatterCorrector(rg::Image<T, 2>* rawImg, float scatterVal, rg::Image<T, 2>* primaryImg)
{
	rg::rad::AnalyticalScatterCorrector<T>::execute(rawImg, scatterVal, primaryImg);
}
