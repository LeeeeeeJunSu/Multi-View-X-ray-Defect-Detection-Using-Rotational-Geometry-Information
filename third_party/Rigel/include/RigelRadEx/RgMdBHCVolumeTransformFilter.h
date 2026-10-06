#pragma once
#include "RigelRadEx/RgMdBHC.h"

namespace rg
{
	namespace rad
	{
		// MdBHC 채널(base/high) 볼륨 변환을 슬라이스 단위로 멀티 GPU 스트리밍 처리한다.
		// 입력 볼륨이 Host 든 GPU 든, 슬라이스를 GPU 로 올려 buildChannel 후 출력 볼륨으로 되돌린다.
		// 알고리즘 파라미터는 set/get 나열 대신 setParameter(bhc::MdBHCParameter) 로 일괄 설정한다.
		// 커널은 RigelRadAC::bhc::MdBHCVolumeTransform 을 사용한다.
		template <typename T>
		class RIGELRADEX_API MdBHCVolumeTransformFilter : public Object
		{
		public:
			using Self = MdBHCVolumeTransformFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MdBHCVolumeTransformFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~MdBHCVolumeTransformFilter();

		public:
			bhc::MdBHCParameterPtr getParameter() const;
			void setParameter(bhc::MdBHCParameterPtr val);       // threshold/density/membership

			bhc::MdBHCChannel getChannel() const;
			void setChannel(bhc::MdBHCChannel val);              // 생성할 채널(Base/HighDensity)

			Image3DPtr getInputVolume() const;
			void setInputVolume(Image3DPtr val);            // f0 (재구성 볼륨)

			Image3DPtr getOutputVolume() const;
			void setOutputVolume(Image3DPtr val);           // 채널 질량두께 밀도장(in/out 동일 크기)

		public:
			void setComputationDevices(ComputationDevicesPtr val) { m_devices = val; }
			const ComputationDevicesPtr getComputationDevices() const { return m_devices; }
			RgSignal<void(const rg::String& step, const float&)>& progressEvent() { return m_progressEvent; }

			void execute(Win32Event& stopEvent);

		protected:
			MdBHCVolumeTransformFilter();
			MdBHCVolumeTransformFilter(const MdBHCVolumeTransformFilter& rhs) = delete;
			MdBHCVolumeTransformFilter& operator=(const MdBHCVolumeTransformFilter& rhs) = delete;

		private:
			ComputationDevicesPtr m_devices;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
