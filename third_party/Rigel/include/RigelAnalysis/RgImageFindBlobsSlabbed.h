#pragma once
#include "RgImageFindBlobsFilter.h"


///-------------------------------------------------------------------------------------------------
/// @ingroup AnalFunction
/// @brief	Z-슬랩 분할 FindBlobs 편의 함수 — rg::ImageFindBlobsFilter 의 얇은 래퍼.
///
/// GPU 메모리를 초과하는 host 상주 3D 볼륨에 대해 비분할 rgImageFindBlobs 와 동일한
/// 결과를 반환한다. devices 에 ComputationDevices 를 넘기면 다중 GPU 로 병렬 처리한다
/// (nullptr 이면 device 0 단독). 중단 이벤트·진행률이 필요하면 Filter 를 직접 사용할 것.
/// @see rg::ImageFindBlobsFilter

template <typename T1, typename T2>
typename rg::BlobMap<3>::Pointer rgImageFindBlobsSlabbed(rg::Image<T1, 3>* featureImage, rg::Image<T2, 3>* binaryImage,
	uint minElementCount, rg::PixelConnectivityType connectivity = rg::FourConnected, uint slabDepth = 0,
	rg::ComputationDevicesPtr devices = nullptr)
{
	auto filter = rg::ImageFindBlobsFilter<T1, T2>::New();
	filter->setFeatureImage(featureImage);
	filter->setBinaryImage(binaryImage);
	filter->setMinElementCount(minElementCount);
	filter->setConnectivity(connectivity);
	filter->setSlabDepth(slabDepth);
	filter->setComputationDevices(devices);

	rg::Win32Event stopEvent;
	filter->execute(stopEvent);
	return filter->getOutput();
}
