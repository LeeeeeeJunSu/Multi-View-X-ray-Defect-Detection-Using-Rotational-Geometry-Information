#pragma once
#include "RgAnalysisDef.h"
#include "RigelCore/RgMaskImage.h"
#include <stdexcept>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageRegionGrowing.h
/// @brief	ITK 계열 acceptance criterion 기반 Seeded Region Growing 모음.
///
/// 거친(부정확한) 분할 결과를 seed(@c markerImage)로 삼아, 화소값 기반 수용 기준
/// (acceptance criterion)에 따라 정밀 경계까지 영역을 확장한다.
///
/// ### 공통 규약
/// - @c markerImage / @c labelImage 는 @c unsigned @c char 영상이다(메모리 절감, 특히 3D).
/// - @c markerImage 값 1..255 는 seed 라벨, 0 은 비-seed 이다. 내부 전파용 sentinel 두 개는
///   고정 상수가 아니라 marker 히스토그램에서 "사용되지 않은 값"을 골라 쓴다. 따라서 255 를
///   포함한 어떤 라벨 값도 그대로 쓸 수 있다. 단 서로 다른 라벨이 너무 많아 비어 있는 슬롯이
///   2개 미만이면(=instance 분할처럼 254종 이상) 예외를 던진다.
/// - 서로 다른 라벨의 seed 가 여러 개면 각 seed 가 자기 영역으로 확장하며, 두 영역이
///   만나는 화소는 충돌로 처리되어 배경(0)이 된다(거리 기반 경계).
/// - @c boundingMask 는 확장 한계 마스크(선택)이다. @c nullptr 이면 영상 전체에서 확장하고,
///   값이 0 인 화소로는 어떤 기준에서도 절대 확장하지 않는다.
/// - 정지 조건은 ① 수용 기준 불만족(경계 도달), ② @c boundingMask 경계, ③ @c maxIterations
///   도달 또는 수렴, 이 세 가지이다.
/// - 입력 이미지의 memType(host/GPU)에 따라 host/GPU 경로가 자동 선택된다.
/// - 출력 @c labelImage 는 입력과 크기/메모리타입/디바이스가 같아야 하며, 입력 버퍼와
///   공유(inplace)할 수 없다.

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	ConnectedThreshold Region Growing.
	///
	/// 수용 기준: 화소값이 @c [lower, upper] 범위 안이면 영역에 받아들인다(고정 임계).
	/// 가장 단순하고 빠르지만, 약한 경계에서는 범위가 이어진 곳으로 영역이 새어나갈(leak) 수 있다.
	///
	/// @tparam	TImage	입력 영상 화소 타입(uchar/short/unsigned short/unsigned int/int/float).
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// auto image  = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, pixels);
	/// auto marker = rg::Image<uchar, 2>::New(RgMemHost, rgSize2u(W, H), 0, seeds); // seed = 라벨 1
	///
	/// rg::ImageConnectedThresholdRegionGrowing<uchar, 2>::Param param;
	/// param.lower = 80;
	/// param.upper = 160;
	/// param.connectivity = rg::EightConnected;
	///
	/// // 라벨 영상을 새로 할당해 반환받는다.
	/// auto label = rgImageConnectedThresholdRegionGrowing(image.get(), marker.get(), param);
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageConnectedThresholdRegionGrowing
	{
	public:
		/// @brief ConnectedThreshold 파라미터.
		struct Param
		{
			TImage lower = TImage();				///< 수용 범위 하한(포함).
			TImage upper = TImage();				///< 수용 범위 상한(포함).
			MaskImage<Dim>* boundingMask = nullptr;	///< 확장 한계 마스크(선택). nullptr 이면 영상 전체.
			/// 이웃 정의. FourConnected: 2D 4-/3D 6-이웃, EightConnected: 2D 8-/3D 26-이웃.
			PixelConnectivityType connectivity = EightConnected;
			uint maxIterations = 0;					///< 내부 반복 상한. 0 이면 화소 수로 자동 설정.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	ConnectedThreshold 영역 확장을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	seed 라벨 영상(1..N = seed, 0 = 비-seed).
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar). 입력과 크기/메모리타입/디바이스 일치 필요.
		/// @param 		   	param      	수용 기준 및 확장 파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	NeighborhoodConnected Region Growing.
	///
	/// 수용 기준: 후보 화소뿐 아니라 반경 @c radius 안의 모든(영상 내) 이웃까지 전부
	/// @c [lower, upper] 범위여야 받아들인다. 노이즈나 가는 다리(thin bridge)를 통한 누출을
	/// ConnectedThreshold 보다 강하게 억제한다. 대신 경계 화소는 다소 보수적으로 제외될 수 있다.
	///
	/// @tparam	TImage	입력 영상 화소 타입.
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// rg::ImageNeighborhoodConnectedRegionGrowing<uchar, 2>::Param param;
	/// param.lower  = 80;
	/// param.upper  = 160;
	/// param.radius = 1; // 3x3 이웃이 모두 범위 안일 때만 확장
	///
	/// auto label = rgImageNeighborhoodConnectedRegionGrowing(image.get(), marker.get(), param);
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageNeighborhoodConnectedRegionGrowing
	{
	public:
		/// @brief NeighborhoodConnected 파라미터.
		struct Param
		{
			TImage lower = TImage();				///< 수용 범위 하한(포함).
			TImage upper = TImage();				///< 수용 범위 상한(포함).
			uint radius = 1;						///< 등방 이웃 반경. 이웃이 모두 범위 안이어야 확장.
			MaskImage<Dim>* boundingMask = nullptr;	///< 확장 한계 마스크(선택).
			PixelConnectivityType connectivity = EightConnected;	///< 이웃 정의.
			uint maxIterations = 0;					///< 내부 반복 상한. 0 이면 화소 수로 자동 설정.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	NeighborhoodConnected 영역 확장을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	seed 라벨 영상.
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar).
		/// @param 		   	param      	수용 기준 및 확장 파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	ConfidenceConnected Region Growing.
	///
	/// 수용 기준: 현재 영역의 평균 @c m 과 표준편차 @c s 를 구해 @c [m - k*s, m + k*s] 범위를
	/// 수용 구간으로 삼는다(@c k = @c multiplier). 확장 후 영역 통계를 다시 계산해 구간을
	/// 갱신하는 과정을 @c numberOfIterations 회 반복하는 적응형 기준이다. 초기 통계는 seed 주변
	/// 반경 @c initialNeighborhoodRadius 이웃에서 모은다. 고정 임계를 정하기 어려운, 비교적
	/// 균질한 영역에 적합하다.
	///
	/// @tparam	TImage	입력 영상 화소 타입.
	/// @tparam	Dim   	영상 차원(2 또는 3).
	///
	/// @par 예제
	/// @code
	/// rg::ImageConfidenceConnectedRegionGrowing<uchar, 2>::Param param;
	/// param.multiplier               = 2.5; // 허용 표준편차 배수 k
	/// param.numberOfIterations       = 4;   // 통계 갱신 + 재확장 반복
	/// param.initialNeighborhoodRadius = 1;  // 초기 통계 수집 반경
	///
	/// auto label = rgImageConfidenceConnectedRegionGrowing(image.get(), marker.get(), param);
	/// @endcode
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageConfidenceConnectedRegionGrowing
	{
	public:
		/// @brief ConfidenceConnected 파라미터.
		struct Param
		{
			double multiplier = 2.5;				///< 허용 표준편차 배수 k. 클수록 더 넓게 수용.
			uint numberOfIterations = 4;			///< 통계 갱신 + 재확장 반복 횟수.
			uint initialNeighborhoodRadius = 1;		///< 초기 통계를 모으는 seed 이웃 반경.
			MaskImage<Dim>* boundingMask = nullptr;	///< 확장 한계 마스크(선택).
			PixelConnectivityType connectivity = EightConnected;	///< 이웃 정의.
			uint maxIterations = 0;					///< 내부(전파) 반복 상한. 0 이면 화소 수로 자동 설정.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	ConfidenceConnected 영역 확장을 수행한다.
		///
		/// @param 		   	image      	입력 영상.
		/// @param 		   	markerImage	seed 라벨 영상.
		/// @param [in,out]	labelImage 	출력 라벨 영상(uchar).
		/// @param 		   	param      	수용 기준 및 확장 파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* markerImage,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};
}

/// @ingroup AnalFunction
/// @brief ConnectedThreshold 를 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageConnectedThresholdRegionGrowing
template <typename TImage, uint Dim>
inline void rgImageConnectedThresholdRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageConnectedThresholdRegionGrowing<TImage, Dim>::Param& param)
{
	rg::ImageConnectedThresholdRegionGrowing<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief ConnectedThreshold 를 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageConnectedThresholdRegionGrowing
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageConnectedThresholdRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageConnectedThresholdRegionGrowing<TImage, Dim>::Param& param)
{
	if (image == nullptr || markerImage == nullptr)
		throw std::invalid_argument("rgImageConnectedThresholdRegionGrowing input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageConnectedThresholdRegionGrowing<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}

/// @ingroup AnalFunction
/// @brief NeighborhoodConnected 를 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageNeighborhoodConnectedRegionGrowing
template <typename TImage, uint Dim>
inline void rgImageNeighborhoodConnectedRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageNeighborhoodConnectedRegionGrowing<TImage, Dim>::Param& param)
{
	rg::ImageNeighborhoodConnectedRegionGrowing<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief NeighborhoodConnected 를 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageNeighborhoodConnectedRegionGrowing
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageNeighborhoodConnectedRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageNeighborhoodConnectedRegionGrowing<TImage, Dim>::Param& param)
{
	if (image == nullptr || markerImage == nullptr)
		throw std::invalid_argument("rgImageNeighborhoodConnectedRegionGrowing input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageNeighborhoodConnectedRegionGrowing<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}

/// @ingroup AnalFunction
/// @brief ConfidenceConnected 를 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageConfidenceConnectedRegionGrowing
template <typename TImage, uint Dim>
inline void rgImageConfidenceConnectedRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageConfidenceConnectedRegionGrowing<TImage, Dim>::Param& param)
{
	rg::ImageConfidenceConnectedRegionGrowing<TImage, Dim>::execute(image, markerImage, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief ConfidenceConnected 를 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageConfidenceConnectedRegionGrowing
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageConfidenceConnectedRegionGrowing(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* markerImage,
	const typename rg::ImageConfidenceConnectedRegionGrowing<TImage, Dim>::Param& param)
{
	if (image == nullptr || markerImage == nullptr)
		throw std::invalid_argument("rgImageConfidenceConnectedRegionGrowing input image is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageConfidenceConnectedRegionGrowing<TImage, Dim>::execute(image, markerImage, output.get(), param);
	return output;
}
