#pragma once





namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API NMAR
		{
		public:
			static void execute(rg::Image<T, 2>* inputProjection, rg::Image<T, 2>* priorProjection, rg::Image<T, 2>* metalTrace, float normEpsilon, rg::Image<T, 2>* outProjection, rg::Stream* s);
		};
	}
}

template <typename T>
void rgNMAR(rg::Image<T, 2>* inputProjection, rg::Image<T, 2>* priorProjection, rg::Image<T, 2>* metalTrace, float normEpsilon, rg::Image<T, 2>* outProjection, rg::Stream* s = nullptr)
{
	rg::rad::NMAR<T>::execute(inputProjection, priorProjection, metalTrace, normEpsilon, outProjection, s);
}