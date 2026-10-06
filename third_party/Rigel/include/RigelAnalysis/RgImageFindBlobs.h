#pragma once
#include "RgAnalysisDef.h"
#include "RgBlobMap.h"
#include "RigelImageProcessing/RgImageProcessingScratchBuffer.h"


namespace rg
{
	template <typename T1, typename T2, uint Dim>
	class RIGELANALYSIS_API ImageFindBlobs
	{
	public:
		// fillHoles == true 이면 binaryImage 의 내부 홀(이미지 경계와 연결되지 않은 배경)을 먼저 채운 뒤
		// 블롭을 추출한다. 홀 안에 다른 블롭이 중첩된 경우 하나의 블롭으로 병합되며,
		// feature 통계(mean/min/max 등)는 홀 위치의 원본 inputImage 값을 포함해 계산된다.
		static typename BlobMap<Dim>::Pointer execute(Image<T1, Dim>* inputImage, Image<T2, Dim>* binaryImage, uint minElementCount, PixelConnectivityType connectivity, ScratchBuffer<uint, Dim>* scratch, bool fillHoles = false, bool computeShape = true, bool computeStatistics = true, bool computeMedian = false);
	};
}

template <typename T1, typename T2, uint Dim>
typename rg::BlobMap<Dim>::Pointer rgImageFindBlobs(rg::Image<T1, Dim>* inputImage, rg::Image<T2, Dim>* binaryImage, uint minElementCount, rg::PixelConnectivityType connectivity = rg::PixelConnectivityType::FourConnected, rg::ScratchBuffer<uint, Dim>* scratch = nullptr, bool fillHoles = false, bool computeShape = true, bool computeStatistics = true, bool computeMedian = false)
{
	return rg::ImageFindBlobs<T1, T2, Dim>::execute(inputImage, binaryImage, minElementCount, connectivity, scratch, fillHoles, computeShape, computeStatistics, computeMedian);
}
