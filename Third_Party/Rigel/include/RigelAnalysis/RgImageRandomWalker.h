#pragma once
#include "RgAnalysisDef.h"
#include <stdexcept>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageRandomWalker.h
/// @brief	Random Walker(Grady 2006) seed 기반 다중 라벨 분할 — Graph Based 분할.
///
/// edge 가중치(이웃 강도차) 그래프 위 전역 계산(Dirichlet 선형계)으로 seed 로부터 모든
/// 화소의 영역 소속을 결정한다. Graph Cut 과 같은 Graph Based 계열이다.
///
/// ### 규약 (중요)
/// - @c markerImage / @c labelImage 는 @c unsigned @c char 영상이다. marker 값 1..N 은 seed 라벨,
///   0 은 미지정 화소이다(RegionGrowing 과 같은 포맷).
/// - 같은 라벨 값 = 같은 클래스. seed 의 연결요소 개수는 무관하다 — 떨어진 객체 여러 개에
///   같은 값을 찍으면 한 클래스로, 객체별 분할을 원하면 값을 다르게 부여한다.
/// - **seed 는 반드시 실제 영역 안쪽에만(작게) 둔다.** seed 는 하드 제약이라(해당 라벨 확률 1 로
///   고정) 경계를 침범한 seed 는 그대로 오분할로 확정된다. 실전 레시피: 보수적 임계값 +
///   필요 시 erosion 으로 경계 주변에 미지정 띠(0)를 남긴다.
/// - **배경(background)도 하나의 라벨로 seed 를 반드시 찍어야 한다.** Random Walker 는 모든
///   미지정 화소를 반드시 어떤 라벨에 배정하므로, 배경 seed 가 없으면 배경 화소도 전경
///   라벨로 흡수된다. 서로 다른 라벨이 2종 미만이면 예외를 던진다.
/// - 각 미지정 화소는 "그 화소에서 출발한 random walk 가 어느 라벨 seed 에 먼저 도달할
///   확률이 가장 큰가"로 라벨이 정해진다. 확률은 조합 Dirichlet 문제(가중 그래프 Laplacian
///   선형계)를 라벨별로 풀어 얻으며, 노이즈와 약한 경계에 강하다.
/// - edge 가중치: w = exp(-beta * ((I_i - I_j)/(Imax - Imin))^2) / h^2 + eps.
///   강도 범위(Imax-Imin)로 정규화하므로 beta 는 입력 dynamic range 와 무관하게 동작한다.
/// - 축별 화소 간격 h(비등방 대응)는 별도 파라미터 없이 **입력 영상의 spacing** 을 사용한다.
///   spacing 이 0 이하인 축은 1 로 대체한다.
/// - 가중치 정규화가 입력의 실측 min/max 를 사용하므로 극단 outlier 화소가 있으면 유효 대비
///   (유효 beta)가 낮아져 분할 품질이 저하될 수 있다 — 필요 시 입력을 사전 클램프/전처리할 것.
/// - 선형계는 Jacobi 전처리 CG(rg::ConjugateGradientImageFilter)로 푼다.
/// - 입력 이미지의 memType(host/GPU)에 따라 host/GPU 경로가 자동 선택된다.
/// - 출력 @c labelImage 는 입력과 크기/메모리타입/디바이스가 같아야 하며 입력/marker 버퍼와
///   공유(inplace)할 수 없다.

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Random Walker 분할.
	///
	/// @tparam	TImage	입력 영상 화소 타입(uchar/short/unsigned short/unsigned int/int/float).
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// auto image  = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, pixels);
	/// auto marker = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, seeds); // 1=전경, 2=배경
	///
	/// rg::ImageRandomWalker<uchar, 2>::Param param;
	/// param.beta = 90.0;
	///
	/// auto label = rgImageRandomWalker(image.get(), marker.get(), param);
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageRandomWalker
	{
	public:
		/// @brief Random Walker 파라미터.
		struct Param
		{
			double beta = 90.0;				///< edge 가중치 강도 계수(정규화 강도차 기준).
			double cgTolerance = 1.0e-3;	///< CG 상대 잔차 수렴 허용오차. 0 이면 고정 반복.
			uint cgMaxIterations = 0;		///< CG 반복 상한. 0 이면 화소 수로 자동 설정.
			/// 선택: 승자(argmax) 라벨의 확률맵 출력([0,1] 클램프, float).
			/// 입력과 크기/메모리타입/디바이스가 같아야 한다. nullptr 이면 미출력.
			/// 최종 분할은 labelImage 가 담고 있고(내부 argmax 결과), 이 확률은 "배정받은
			/// 라벨의 확률" 즉 판정 신뢰도다 — 재임계화로 전경을 만드는 용도가 아니라
			/// (label==k && prob>=t) 식의 신뢰도 필터링에 쓴다.
			Image<float, Dim>* outputProbability = nullptr;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Random Walker 분할을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	seed 라벨 영상(1..N = seed, 0 = 미지정). 배경 seed 필수.
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar). 모든 화소가 seed 라벨 중 하나로 배정된다.
		/// @param 		   	param      	파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};
}

/// @ingroup AnalFunction
/// @brief Random Walker 분할을 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageRandomWalker
template <typename TImage, uint Dim>
inline void rgImageRandomWalker(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageRandomWalker<TImage, Dim>::Param& param)
{
	rg::ImageRandomWalker<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief Random Walker 분할을 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageRandomWalker
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageRandomWalker(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageRandomWalker<TImage, Dim>::Param& param)
{
	if (image == nullptr || markerImage == nullptr)
		throw std::invalid_argument("rgImageRandomWalker input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageRandomWalker<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}
