#pragma once
#include "RigelRadEx/RgEBHC.h"

namespace rg
{
	namespace rad
	{
		// EBHC/sfEBHC 의 q̂ 생성용 볼륨 변환을 슬라이스 단위 멀티 GPU 스트리밍 처리한다.
		// 입력 볼륨이 Host 든 GPU 든, 슬라이스를 GPU 로 올려 EBHCVolumeTransform 후 출력 볼륨으로 되돌린다.
		// 알고리즘 파라미터는 setParameter(EBHCParameter) 로 일괄 설정한다(MdBHCVolumeTransformFilter 대칭).
		// 커널은 RigelRadAC::EBHCVolumeTransform 을 사용한다.
		template <typename T>
		class RIGELRADEX_API EBHCVolumeTransformFilter : public Object
		{
		public:
			using Self = EBHCVolumeTransformFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(EBHCVolumeTransformFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~EBHCVolumeTransformFilter();

		public:
			const bhc::EBHCParameter& getParameter() const;
			void setParameter(const bhc::EBHCParameter& val);   // TransformMethod / ThresholdMu / EtaMuInv / SoftThresholdLowRatio

			Image3DPtr getInputVolume() const;
			void setInputVolume(Image3DPtr val);                // f0 (재구성 볼륨)

			Image3DPtr getOutputVolume() const;
			void setOutputVolume(Image3DPtr val);               // q̂ 생성용 변환 볼륨(in/out 동일 크기)

		public:
			void setComputationDevices(ComputationDevicesPtr val) { m_devices = val; }
			const ComputationDevicesPtr getComputationDevices() const { return m_devices; }
			RgSignal<void(const rg::String& step, const float&)>& progressEvent() { return m_progressEvent; }

			void execute(Win32Event& stopEvent);

		protected:
			EBHCVolumeTransformFilter();
			EBHCVolumeTransformFilter(const EBHCVolumeTransformFilter& rhs) = delete;
			EBHCVolumeTransformFilter& operator=(const EBHCVolumeTransformFilter& rhs) = delete;

		private:
			ComputationDevicesPtr m_devices;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
