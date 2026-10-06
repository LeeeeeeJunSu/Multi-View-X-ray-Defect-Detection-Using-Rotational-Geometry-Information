#ifndef __RIGELEX_LIMAR_FILTER__
#define __RIGELEX_LIMAR_FILTER__

namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API LIMAR
		{
		public:
			// anchorPixels: 보간 앵커로 첫 non-metal 픽셀부터 같은 방향 연속 non-metal 최대
			// K픽셀을 평균해 사용한다(앵커 단일픽셀 노이즈 확산 억제). 거리 가중은 첫 픽셀 기준.
			static void execute(rg::Image<T, 2>* projection, rg::Image<T, 2>* metalTrace, rg::Image<T, 2>* outProjection, rg::Stream* s, int anchorPixels = 3);
			static void execute(rg::Image<T, 3>* projection, rg::Image<T, 3>* metalTrace, rg::Image<T, 3>* outProjection, rg::Stream* s, int anchorPixels = 3);
		};
	}
}


template <typename T, uint Dim>
void rgLIMAR(rg::Image<T, Dim>* projection, rg::Image<T, Dim>* metalTrace, rg::Image<T, Dim>* outProjection, rg::Stream* s = nullptr, int anchorPixels = 3)
{rg::rad::LIMAR<T>::execute(projection, metalTrace, outProjection, s, anchorPixels);}


#endif