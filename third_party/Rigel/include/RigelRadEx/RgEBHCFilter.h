#pragma once
#include "RigelRadEx/RgEBHC.h"

namespace rg
{
	namespace rad
	{
		class ThreeDGeometry;

		// 대용량 EBHC/sfEBHC 보정 필터. MdBHCFilter 와 동일한 사용성을 제공한다.
		// 확정된 EBHCParameter(변환 방식/계수)와 원본 재구성 볼륨 f0 를 입력받아,
		// q̂ 생성용 볼륨 변환을 내부에서 슬라이스 스트리밍으로 수행하고(EBHCVolumeTransformFilter),
		// 멀티 GPU ConebeamProjection 으로 q̂ 를 만든 뒤 per-projection 스트리밍으로 보정한다.
		//   output = q + Σ coeff_i · monomial(q, q̂, term_i)
		// SMART/PreviewSAR 에서 사용하는 EBHC 전용 필터이다.
		template <typename T>
		class RIGELRADEX_API EBHCFilter : public Object
		{
		public:
			using Self = EBHCFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(EBHCFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			virtual ~EBHCFilter();

		public:
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);        // q (보정 대상 projection stack)

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);       // 보정 결과(호출자 할당)

			Image3DPtr getVolume() const;
			void setVolume(Image3DPtr val);                 // f0 (원본 재구성 볼륨, 변환은 내부 수행)

			Image3DPtr getWorkVolume() const;
			void setWorkVolume(Image3DPtr val);             // q̂ 변환용 스크래치 볼륨(외부 풀 재사용). 미설정 시 내부 할당. f0 와 동일 정보여야 함.

			const bhc::EBHCParameter& getParameter() const;
			void setParameter(const bhc::EBHCParameter& val);   // 변환 방식/파라미터 + monomial 항/계수

		public:
			void setComputationDevices(ComputationDevicesPtr val) { m_devices = val; }
			const ComputationDevicesPtr getComputationDevices() const { return m_devices; }
			RgSignal<void(const rg::String& step, const float&)>& progressEvent() { return m_progressEvent; }

			void execute(Win32Event& stopEvent);

		protected:
			EBHCFilter();
			EBHCFilter(const EBHCFilter& rhs) = delete;
			EBHCFilter& operator=(const EBHCFilter& rhs) = delete;

		protected:
			ComputationDevicesPtr m_devices;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
