#pragma once
#include "RgBlobMap.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	GPU 메모리를 초과하는 host 상주 3D 볼륨용 Z-슬랩 분할 FindBlobs (다중 GPU 지원).
	///
	/// 볼륨을 Z 슬랩으로 나눠 슬랩별 GPU CCL + BlobMap + feature 부분합을 계산하고,
	/// 인접 슬랩 경계 슬라이스의 run 겹침으로 union-find 병합한 뒤 feature 를 한 번만
	/// 최종화한다. 병합은 부분합(BlobProperty) 단계에서 수행되므로 정밀도 손실이 없고,
	/// 결과는 비분할 rgImageFindBlobs 와 동일하다.
	///
	/// 다중 GPU: ComputationDevices 를 지정하면 활성 디바이스별 host 스레드가 슬랩을
	/// 라운드로빈 분배받아 병렬 처리한다(슬랩 컴퓨트는 GPU 간 완전 독립, 병합은 host).
	/// 슬랩 순서 기반 병합·재라벨이므로 결과는 디바이스 수·스케줄링과 무관하게 결정적이다.
	/// 미지정(nullptr)이면 device 0 단독으로 동작한다.
	///
	/// - 입력은 host 메모리(RgMemHost) 밀집(stride 비패딩) 볼륨. ROI 뷰 불가.
	/// - minElementCount 필터는 병합 후 전역 픽셀 수 기준.
	/// - 결과 blob 은 첫 run (z,y,x) 오름차순으로 1..N 재라벨.
	/// - fillHoles 미지원 (슬랩-국소 연산이 아님 — 별도 과제).
	/// - slabDepth = 0 이면 사용 디바이스 최소 메모리 기준 자동 산정.
	/// - stopEvent 가 설정되면 처리를 중단하고 출력은 null 이 된다.
	///
	/// 사용 예 (RigelRadEx Filter 관례):
	/// @code
	///   auto filter = rg::ImageFindBlobsFilter<ushort, ushort>::New();
	///   filter->setFeatureImage(feature);
	///   filter->setBinaryImage(binary);
	///   filter->setComputationDevices(devices);   // 다중 GPU
	///   rg::Win32Event stop;
	///   filter->execute(stop);
	///   auto blobMap = filter->getOutput();
	/// @endcode

	template <typename T1, typename T2>
	class RIGELANALYSIS_API ImageFindBlobsFilter : public Object
	{
	public:
		using Self = ImageFindBlobsFilter;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(ImageFindBlobsFilter);

	public:
		virtual ~ImageFindBlobsFilter();

	public:
		void setFeatureImage(Image<T1, 3>* val);
		void setBinaryImage(Image<T2, 3>* val);

		void setMinElementCount(uint val);
		uint getMinElementCount() const;

		void setConnectivity(PixelConnectivityType val);
		PixelConnectivityType getConnectivity() const;

		// 0 = 자동 (사용 디바이스 최소 메모리 기준)
		void setSlabDepth(uint val);
		uint getSlabDepth() const;

		// nullptr = device 0 단독
		void setComputationDevices(ComputationDevicesPtr val);
		const ComputationDevicesPtr getComputationDevices() const;

		typename BlobMap<3>::Pointer getOutput() const;

	public:
		void execute(Win32Event& stopEvent);

	public:
		RgSignal<void(float)> ProgressEvent;

	private:
		ImageFindBlobsFilter();

	private:
		Image<T1, 3>* m_featureImage;
		Image<T2, 3>* m_binaryImage;
		uint m_minElementCount;
		PixelConnectivityType m_connectivity;
		uint m_slabDepth;
		ComputationDevicesPtr m_devices;
		typename BlobMap<3>::Pointer m_output;
	};
}
