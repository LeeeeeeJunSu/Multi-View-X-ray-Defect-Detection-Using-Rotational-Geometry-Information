#ifndef __RIGELEX_MDBHC_FILTER__
#define __RIGELEX_MDBHC_FILTER__
#include "RigelRadEx/RgMdBHC.h"




namespace rg
{
	namespace rad
	{
		// 대용량 Multi-material(Md) BHC 보정 필터.
		// 확정된 bhc::MdBHCParameter(추정 완료)와 원본 재구성 볼륨 f0(soft membership 위해 grayscale)를 입력받아,
		// base/high 채널을 내부에서 1개 버퍼에 순차 생성하고 멀티 GPU ConebeamProjection 으로 각각 투영한 뒤
		// (ts, tb) 채널 sinogram + R_meas 로 eq15 보정을 적용한다. 채널 볼륨은 버퍼 1개를 재사용한다.
		// 보정 코어는 RigelRadAC::MdBHC 를 사용한다.
		template <typename T>
		class RIGELRADEX_API MdBHCFilter : public Object
		{
		public:
			using Self = MdBHCFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MdBHCFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~MdBHCFilter();

		public:
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);        // R_meas (보정 대상 projection stack)

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);       // 보정 결과(호출자 할당)

			Image3DPtr getVolume() const;
			void setVolume(Image3DPtr val);                 // f0 (원본 재구성 볼륨, grayscale)

			Image3DPtr getWorkVolume() const;
			void setWorkVolume(Image3DPtr val);             // 채널 생성용 스크래치 볼륨(외부 풀 재사용). 미설정 시 내부 할당. f0 와 동일 정보여야 함.

			Image3DPtr getWorkProjection() const;
			void setWorkProjection(Image3DPtr val);         // base 채널 projection 스크래치(외부 풀 재사용). 미설정 시 내부 할당. input projection 과 동일 정보, input/output 과 구별되어야 함.

			void setParameter(bhc::MdBHCParameterPtr val);       // 확정된 보정 파라미터
			bhc::MdBHCParameterPtr getParameter() const;

		public:
			void setComputationDevices(ComputationDevicesPtr val) { m_devices = val; }
			const ComputationDevicesPtr getComputationDevices() const { return m_devices; }
			RgSignal<void(const rg::String& step, const float&)>& progressEvent() { return m_progressEvent; }

			void execute(Win32Event& stopEvent);

		protected:
			MdBHCFilter();
			MdBHCFilter(const MdBHCFilter& rhs) = delete;
			MdBHCFilter& operator=(const MdBHCFilter& rhs) = delete;

		protected:
			ComputationDevicesPtr m_devices;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

#endif
