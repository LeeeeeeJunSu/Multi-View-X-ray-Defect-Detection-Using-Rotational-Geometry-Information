#pragma once
#include "RigelRadEx/RgBhcParameter.h"

namespace rg
{
	namespace rad
	{
		class ThreeDGeometry;

		// EBHC/MdBHC 공통 facade. 파라미터의 공통 인터페이스(bhc::BhcParameter)를 받아
		// 실타입(algorithm())에 따라 내부에서 EBHCFilter 또는 MdBHCFilter 로 위임한다.
		// 사용성은 두 필터와 동일하므로, 상위에서 알고리즘만 바꿔 동일 흐름으로 호출할 수 있다.
		// 필터를 base/파생으로 묶지 않고, 파라미터 다형성으로 런타임 분기한다.
		template <typename T>
		class RIGELRADEX_API BHCFilter : public Object
		{
		public:
			using Self = BHCFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(BHCFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~BHCFilter();

		public:
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);

			Image3DPtr getVolume() const;
			void setVolume(Image3DPtr val);                 // f0 (원본 재구성 볼륨)

			Image3DPtr getWorkVolume() const;
			void setWorkVolume(Image3DPtr val);             // 변환/채널 스크래치 볼륨(외부 풀)

			Image3DPtr getWorkProjection() const;
			void setWorkProjection(Image3DPtr val);         // MdBHC 전용 base 채널 projection 스크래치(EBHC 는 무시)

			bhc::BhcParameterPtr getParameter() const;
			void setParameter(bhc::BhcParameterPtr val);    // EBHCParameter 또는 MdBHCParameter(공통 인터페이스)

		public:
			void setComputationDevices(ComputationDevicesPtr val) { m_devices = val; }
			const ComputationDevicesPtr getComputationDevices() const { return m_devices; }
			RgSignal<void(const rg::String& step, const float&)>& progressEvent() { return m_progressEvent; }

			void execute(Win32Event& stopEvent);

		protected:
			BHCFilter();
			BHCFilter(const BHCFilter& rhs) = delete;
			BHCFilter& operator=(const BHCFilter& rhs) = delete;

		protected:
			ComputationDevicesPtr m_devices;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
