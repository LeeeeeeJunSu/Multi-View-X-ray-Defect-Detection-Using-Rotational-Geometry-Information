#pragma once
#include "RgAnalysisDef.h"
#include "RigelCore/RgImageRegion.hpp"
#include <stdexcept>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageGrabCut.h
/// @brief	GrabCut(Rother et al. 2004) 박스 초기화 + 반복 정제 이진 분할 — Graph Based 분할.
///
/// Graph Cut(@ref rg::ImageGraphCut) 의 min-cut 코어 위에 "박스 하나로 초기화 + 밝기 모델과
/// 라벨링을 번갈아 갱신"을 얹은 필터다. 사용자는 전경/배경 시드를 둘 다 찍는 대신
/// **대상을 감싸는 박스 하나만** 주면 된다.
///
/// 원논문은 RGB 3차원 색분포를 GMM 으로 모델링하지만, 단채널(CT) 에서는 GMM 이 사실상
/// 히스토그램으로 퇴화하므로 본 구현은 **밝기 히스토그램 모델**을 쓴다. Graph Cut 의
/// @c lambda 데이터 항과 같은 형태이며, 차이는 히스토그램을 시드가 아니라
/// **현재 라벨링 전체**에서 매 반복 재추정한다는 점이다.
///
/// ### 규약 (중요)
/// - **박스는 필수다.** 박스 바깥은 확정 배경(하드), 박스 안은 미확정으로 시작한다.
///   빈 박스(어느 축 size==0)는 @c std::invalid_argument 다.
/// - **마커는 선택이다.** @c markerImage 가 @c nullptr 이면 박스만으로 동작한다.
///   마커를 주면 그 화소는 하드 제약이 되고 **박스보다 우선한다** — 박스 바깥에 찍은 전경
///   스트로크는 전경으로 승격된다(원논문대로 사용자 입력 우선).
/// - **마커 라벨 값은 추론하지 않고 @c Param 으로 명시받는다.** GrabCut 마커는 전경
///   스트로크만 있을 수도 있어 "가장 작은 비0 = 전경" 추론이 모호하기 때문이다.
///   Graph Cut 의 "비0 정확히 2종" 규약과 **의도적으로 다르다.** 마커에
///   @c foregroundLabel / @c backgroundLabel 이외의 비0 값이 있으면 예외다.
/// - 배경 모델을 추정할 수 없으면 진행할 수 없으므로, **하드 배경 화소가 0개면 예외**다
///   (박스가 영상 전체이고 배경 마커도 없는 경우). 대칭으로 하드 배경이 아닌 화소가
///   0개여도 예외다.
/// - **@c lambda 는 0 이하일 수 없다(예외).** Graph Cut 과 다른 지점이다 — Graph Cut 은
///   하드 시드가 있어 @c lambda=0 (경계 항만)이 정상이지만, GrabCut 은 전경 하드 제약이
///   없어서(박스 안은 전부 미확정) 데이터 항이 사라지면 박스 안 전체가 n-link 를 통해
///   하드 배경으로 흡수되어 **빈 전경**이 나온다. 측정상 @c lambda=0 은 모든 조건에서
///   Dice 0 이었다.
/// - @c lambda 하한은 **조건 의존적**이라 코드로 판정하지 않는다. 대비가 낮을수록 하한이
///   올라간다(측정: CNR 1.0 에서 0.01, CNR 1.4 에서 0.005, CNR 2.0 에서 0.002 부근에서 붕괴).
///   기본값 0.05 는 관측된 최악 붕괴점의 5배 위에 있다.
/// - n-link 가중치·강도 정규화·spacing 규약은 Graph Cut 과 **완전히 동일**하다
///   (@c implementation/GraphCutGrid.hpp 공유). @c beta 의미도 같다.
/// - 미도달 free 노드 = 전경(Graph Cut 과 동일, PyMaxflow @c get_grid_segments 규약).
/// - GPU 입력도 지원한다(내부 host 왕복). min-cut 코어는 host 전용이다.
///
/// ### 반복과 에너지
/// - 반복 = {현재 라벨링에서 밝기 모델 추정 → t-link 구성 → min-cut → 새 라벨}.
/// - **하드 화소에도 데이터 항을 건다.** 그래야 모델 추정이 낮추는 함수와 min-cut 이
///   낮추는 함수가 같아져 에너지가 이론적으로 단조 비증가한다. 대신 하드 제약이 데이터
///   항에 밀리지 않도록 하드 t-link 상수를 @c K 가 아니라
///   @c Khard @c = @c K @c + @c lambda*ln(1/eps) 로 키운다.
/// - 정지: 라벨 불변 / 상대 에너지 개선이 @c energyTolerance 이하 / @c shouldStop 콜백.
/// - 출력은 **에너지가 가장 낮았던 반복의 라벨링**이다(마지막 반복이 수치 잡음으로
///   악화된 경우의 퇴행 방지). @c outputMaxFlow 는 그 라벨링의 에너지다.
///
/// ### 메모리/성능 주의
/// - Graph Cut 과 동일하게 노드당 약 53 바이트(3D)를 host 에 유지하며, 여기에 **반복 횟수
///   만큼 min-cut 을 다시 푼다.** 대형 3D 는 ROI 를 권장하고 @c maxIterations 를 낮춘다.
/// - 반복 사이 취소가 필요하면 @c shouldStop 훅을 쓴다(반복 경계에서만 확인한다).

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	GrabCut(박스 초기화 + 반복 정제) 이진 분할.
	///
	/// @tparam	TImage	입력 영상 화소 타입(uchar/short/unsigned short/unsigned int/int/float).
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// auto image = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, pixels);
	///
	/// rg::ImageGrabCut<uchar, 2>::Param param;
	/// param.box = rg::ImageRegion<uint, 2>(rgIndex2u(14, 14), rgSize2u(100, 100));
	/// param.maxIterations = 5;
	/// double energy = 0.0;
	/// param.outputMaxFlow = &energy;
	///
	/// auto label = rgImageGrabCut(image.get(), nullptr, param);   // 마커 없이 박스만
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageGrabCut
	{
	public:
		/// @brief GrabCut 파라미터.
		struct Param
		{
			/// 대상을 감싸는 박스. 바깥 = 확정 배경, 안 = 미확정. **필수**(빈 박스는 예외).
			ImageRegion<uint, Dim> box;
			double beta = 90.0;			///< n-link 가중치 강도 계수(Graph Cut 과 동일 의미).
			/// 데이터 항 가중치. **0 이하는 예외다**(아래 규약 참조).
			/// 기본값 0.05 는 팬텀 13종 스윕으로 재보정한 값이다(구 기본값 1.0 은 과대했다).
			double lambda = 0.05;
			uint histogramBins = 64;	///< 밝기 히스토그램 bin 수.
			uint maxIterations = 5;		///< 반복 상한. 0 은 1 로 클램프.
			/// 상대 에너지 개선 임계. (prevFlow-flow) <= tol*max(1,|prevFlow|) 이면 정지.
			/// 0 이면 "1 ULP 라도 개선되면 계속"(라벨 불변 정지만 남는다).
			double energyTolerance = 1.0e-6;
			uchar foregroundLabel = 1;	///< 출력 전경 라벨 값이자 marker 의 전경 값.
			uchar backgroundLabel = 2;	///< 출력 배경 라벨 값이자 marker 의 배경 값.
			/// 선택: 출력 라벨링의 min-cut 에너지를 받을 포인터. nullptr 이면 미출력.
			/// 이 값은 **수행한 반복들 중 최소** 에너지다(출력 라벨링과 짝을 이룬다).
			double* outputMaxFlow = nullptr;
			/// 선택: **마지막 반복의 실제** min-cut 에너지를 받을 포인터. nullptr 이면 미출력.
			/// @c outputMaxFlow 는 running minimum 이라 반복에 따라 단조 비증가하는 것이
			/// 자명하므로, 에너지 단조성을 관측하려면 반드시 이 값을 써야 한다.
			double* outputLastFlow = nullptr;
			/// 선택: 실제 수행한 반복 수를 받을 포인터. nullptr 이면 미출력.
			uint* outputIterations = nullptr;
			/// 선택: 반복 경계에서 호출되는 취소 훅. true 를 반환하면 정지한다.
			bool (*shouldStop)(void* userData) = nullptr;
			void* shouldStopUserData = nullptr;	///< @c shouldStop 에 전달할 사용자 데이터.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	GrabCut 이진 분할을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	선택적 하드 정제 마커(@c nullptr 허용). 0 = 미지정,
		/// 							@c foregroundLabel / @c backgroundLabel = 하드 제약.
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar).
		/// @param 		   	param      	파라미터.
		///
		/// @exception	std::invalid_argument	다음 중 하나에 해당할 때:
		/// 	- 입력/출력이 null·미할당이거나 크기/메모리타입/디바이스가 불일치
		/// 	- 출력이 입력 또는 marker 버퍼를 공유(inplace)
		/// 	- @c Param::box 가 비었거나(어느 축 size==0) 영상 범위를 벗어남
		/// 	- @c Param::lambda 가 0 이하
		/// 	- @c foregroundLabel / @c backgroundLabel 이 같거나 어느 하나가 0
		/// 	- marker 에 위 두 라벨 이외의 비0 값이 존재
		/// 	- 하드 배경 화소가 0개(박스가 영상 전체이고 배경 마커도 없음)
		/// 	- 하드 배경이 아닌 화소가 0개(마커가 전 화소를 배경으로 지정)
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup AnalFunction
/// @brief	GrabCut 이진 분할을 수행해 결과를 @p labelImage 에 기록한다.
///
/// @tparam			TImage		입력 영상 화소 타입.
/// @tparam			Dim			영상 차원(2 또는 3).
/// @param 		   	image      	입력 영상.
/// @param 		   	markerImage	선택적 하드 정제 마커. @c nullptr 이면 박스만으로 동작한다.
/// @param [in,out]	labelImage 	출력 라벨 영상. 입력과 크기/메모리타입/디바이스가 같아야 한다.
/// @param 		   	param      	파라미터. @c Param::box 는 필수다.
///
/// @exception	std::invalid_argument	입력 검증 실패(@ref rg::ImageGrabCut 규약 참조).
/// @see rg::ImageGrabCut
template <typename TImage, uint Dim>
inline void rgImageGrabCut(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageGrabCut<TImage, Dim>::Param& param)
{
	rg::ImageGrabCut<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup AnalFunction
/// @brief	GrabCut 이진 분할을 수행해 라벨 영상을 새로 할당해 반환한다.
///
/// @tparam	TImage		입력 영상 화소 타입.
/// @tparam	Dim			영상 차원(2 또는 3).
/// @param 	image      	입력 영상.
/// @param 	markerImage	선택적 하드 정제 마커. @c nullptr 이면 박스만으로 동작한다.
/// @param 	param      	파라미터. @c Param::box 는 필수다.
///
/// @return	입력과 같은 크기/메모리타입/디바이스로 새로 할당한 라벨 영상.
///
/// @exception	std::invalid_argument	@p image 가 @c nullptr 이거나 입력 검증 실패.
/// @see rg::ImageGrabCut
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageGrabCut(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageGrabCut<TImage, Dim>::Param& param)
{
	if (image == nullptr)
		throw std::invalid_argument("rgImageGrabCut input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageGrabCut<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}
