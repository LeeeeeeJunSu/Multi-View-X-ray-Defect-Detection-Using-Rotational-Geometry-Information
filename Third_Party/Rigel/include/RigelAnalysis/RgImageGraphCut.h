#pragma once
#include "RgAnalysisDef.h"
#include <stdexcept>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageGraphCut.h
/// @brief	Graph Cut(Boykov-Jolly 2001) seed 기반 이진 분할 — Graph Based 분할.
///
/// 최소절단(min-cut)/최대유량(max-flow)으로 전경/배경 이진 분할을 수행한다. 인접 화소의
/// 강도차 기반 n-link(경계 항)와 시드/데이터 항 t-link 로 그래프 에너지를 만들고 그 전역
/// 최소를 정확히(다항시간) 구한다. Random Walker 와 edge 가중치식·마커 규약을 공유한다.
///
/// ### 규약 (중요)
/// - @c markerImage / @c labelImage 는 @c unsigned @c char 영상이다. marker 값 비0 은 seed
///   라벨, 0 은 미지정 화소이다(RandomWalker/RegionGrowing 과 같은 포맷).
/// - **seed 라벨은 정확히 2종만 허용한다(이진 분할).** 서로 다른 비0 라벨이 2종이 아니면
///   @c std::invalid_argument 를 던진다. 낮은 라벨 값 = 전경(소스), 높은 값 = 배경(싱크).
///   (RandomWalker 의 멀티라벨 마커를 그대로 넣으면 예외가 발생하는 것이 의도된 동작이다.)
/// - **seed 는 하드 제약이다.** seed 화소는 데이터 항 대신 큰 상수 t-link(K)로 소스/싱크에
///   고정되므로 출력에서 반드시 자기 seed 라벨을 유지한다. 경계를 침범한 seed 는 그대로
///   오분할로 확정되므로 seed 는 실제 영역 안쪽에만 보수적으로 둔다.
/// - **배경(background)도 하나의 seed 로 반드시 찍어야 한다.** 그렇지 않으면 라벨이 2종
///   미만이 되어 예외가 발생한다.
/// - 미지정 화소는 그래프 최소절단으로 소스측(전경)/싱크측(배경)이 결정된다. 소스에서
///   잔여그래프로 도달 가능한 노드(및 어느 쪽에도 도달 못 한 free 노드)는 전경, 싱크 트리
///   노드는 배경이다(PyMaxflow @c get_grid_segments 규약과 동일).
/// - n-link 가중치: w = exp(-beta * ((I_i - I_j) * invRange)^2) / h^2 + eps
///   (RandomWalker 와 완전히 동일한 식). invRange = 1/(Imax-Imin), 균질 영상(Imax==Imin)이면
///   invRange=0 → 균일 가중치. 강도 범위로 정규화하므로 beta 는 입력 dynamic range 와 무관.
/// - 축별 화소 간격 h(비등방 대응)는 별도 파라미터 없이 **입력 영상의 spacing** 을 사용한다.
///   spacing 이 0 이하인 축은 1 로 대체한다.
/// - 가중치 정규화가 실측 min/max 를 사용하므로 극단 outlier 화소가 있으면 유효 대비가
///   낮아져 분할 품질이 저하될 수 있다 — 필요 시 입력을 사전 클램프/전처리할 것.
/// - min-cut 이 비유일할 수 있으나(동일 에너지의 절단이 여러 개) max-flow 값(절단 에너지)은
///   1차 불변량이다. 라벨은 위 규약으로 결정론적으로 정한다.
/// - GPU 입력도 지원한다: 내부적으로 host 로 내려받아(download) 계산하고 결과 라벨만 다시
///   올린다(upload). max-flow 코어는 host 전용이다.
/// - 출력 @c labelImage 는 입력과 크기/메모리타입/디바이스가 같아야 하며 입력/marker 버퍼와
///   공유(inplace)할 수 없다.
///
/// ### 메모리/성능 주의
/// - max-flow 코어는 노드당 이웃 arc(2*Dim float) + 터미널/트리 메타를 host 에 유지한다.
///   3D 는 노드당 약 53 바이트(잔여용량 24B + 터미널 8B + 트리 메타 21B, 전처리 피크 ~57B,
///   입출력 사본 별도)로 512^3 ≈ 7GB 이상이 되므로 대형 3D 는 ROI 를 권장한다.
/// - lambda>0 데이터 항은 시드 밝기 히스토그램(histogramBins)으로 만든다. 시드 화소가 수십
///   개뿐이면 64-bin 히스토그램이 매우 희소해지므로 bin 수를 줄이거나 lambda 를 낮춘다.

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Graph Cut(Boykov-Jolly) 이진 분할.
	///
	/// @tparam	TImage	입력 영상 화소 타입(uchar/short/unsigned short/unsigned int/int/float).
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// auto image  = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, pixels);
	/// auto marker = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, seeds); // 1=전경, 2=배경
	///
	/// rg::ImageGraphCut<uchar, 2>::Param param;
	/// param.beta = 90.0;
	/// double energy = 0.0;
	/// param.outputMaxFlow = &energy;
	///
	/// auto label = rgImageGraphCut(image.get(), marker.get(), param);
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageGraphCut
	{
	public:
		/// @brief Graph Cut 파라미터.
		struct Param
		{
			double beta = 90.0;			///< n-link 가중치 강도 계수(정규화 강도차 기준, RW 와 동일 규약).
			double lambda = 0.0;		///< 데이터 항 가중치. 0 = 하드 시드 + 경계 항만.
			uint histogramBins = 64;	///< lambda>0 데이터 항 시드 밝기 히스토그램 bin 수.
			/// 선택: min-cut 에너지(= max-flow 값)를 받을 포인터. nullptr 이면 미출력.
			double* outputMaxFlow = nullptr;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Graph Cut 이진 분할을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	seed 라벨 영상(비0 라벨 정확히 2종 = seed, 0 = 미지정).
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar). 각 화소가 두 seed 라벨 중 하나로 배정된다.
		/// @param 		   	param      	파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};
}

/// @ingroup AnalFunction
/// @brief Graph Cut 이진 분할을 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageGraphCut
template <typename TImage, uint Dim>
inline void rgImageGraphCut(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageGraphCut<TImage, Dim>::Param& param)
{
	rg::ImageGraphCut<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief Graph Cut 이진 분할을 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageGraphCut
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageGraphCut(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageGraphCut<TImage, Dim>::Param& param)
{
	if (image == nullptr || markerImage == nullptr)
		throw std::invalid_argument("rgImageGraphCut input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageGraphCut<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}
