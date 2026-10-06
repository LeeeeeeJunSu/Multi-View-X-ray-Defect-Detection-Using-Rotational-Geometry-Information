#pragma once
#include "RigelCore/RgMaskImage.h"
#include "RgBlobMap.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	접해 있는(convex) 블롭들을 거리변환-워터셰드로 분리한다.
	///
	/// 파이프라인: (홀 채움) -> 내부 거리변환 -> extended-maxima 마커 추출 -> 마커 라벨링(FourConnected)
	/// -> 마커 워터셰드 -> BlobMap. box-max 마커가 아니라 grayscale reconstruction 기반의 extended-maxima
	/// 마커를 쓰므로 하나의 볼록 블롭을 과분할하지 않는다. host/GPU, 2D/3D 모두 지원하며 결정적이다.
	/// 반환 BlobMap 은 geometry/run 기반이며 intensity feature 는 채우지 않는다.
	///
	/// @tparam	Dim	Dimension of the image (2 or 3).

	template <uint Dim>
	class RIGELANALYSIS_API ImageSeparateTouchingBlobs
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @param 	binary		 	전경(블롭) 이진 마스크.
		/// @param 	hDepth		 	extended-maxima prominence 임계값. 작을수록 잘게 분리된다.
		/// @param 	connectivity 	워터셰드/홀채움 연결성(마커 라벨링은 항상 FourConnected).
		/// @param 	minElementCount	이 픽셀 수 미만인 블롭은 결과에서 제거(0 이면 제거 안 함).
		/// @param 	spacing		 	거리변환 물리 간격.
		/// @param 	fillHoles	 	true 이면 분리 전 내부 홀을 먼저 채운다.

		static typename BlobMap<Dim>::Pointer execute(
			MaskImage<Dim>* binary,
			float hDepth,
			PixelConnectivityType connectivity = EightConnected,
			uint minElementCount = 0,
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f),
			bool fillHoles = true);
	};
}


template <uint Dim>
typename rg::BlobMap<Dim>::Pointer rgSeparateTouchingBlobs(
	rg::MaskImage<Dim>* binary,
	float hDepth,
	rg::PixelConnectivityType connectivity = rg::EightConnected,
	uint minElementCount = 0,
	rg::Vector<float, Dim> spacing = rg::Vector<float, Dim>(1.0f),
	bool fillHoles = true)
{
	return rg::ImageSeparateTouchingBlobs<Dim>::execute(binary, hDepth, connectivity, minElementCount, spacing, fillHoles);
}
