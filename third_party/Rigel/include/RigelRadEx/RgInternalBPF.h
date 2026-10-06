#pragma once
#include "RgRecon.h"
#include "RigelRad/RgConebeamDifferentiatedBackprojection.h"


namespace rg
{
	namespace rad
	{
		/// @ingroup RadClass
		/// @brief InternalBPF의 원형 cone-beam DBP 설정입니다.
		struct BPFParameter
		{
			/// @brief DBP 적분 방식입니다. 기본값은 Standard입니다.
			ConebeamDBPMode Mode = ConebeamDBPMode::Standard;
		};

		/// @ingroup RadClass
		/// @brief projection source와 volume sink를 연결하는 float 전용 원형 cone-beam BPF입니다.
		///
		/// 단일 GPU에서 projection을 순차 처리합니다. 출력 volume이 GPU memory에 한 번에 들어가지
		/// 않으면 z-slab multi-pass로 실행하며, 각 pass마다 projection source를 다시 순회합니다.
		/// 360도 원형 scan만 지원하고 short scan, offset/tilted detector, helical scan은 지원하지
		/// 않습니다. 정지 요청과 진행률 및 @c ReconReport 수명은 @c Recon<float> 규약을 따릅니다.
		/// Projection source의 slice metadata는 그대로 보존합니다. U index축은 physical +U,
		/// detector 중심은 physical (0,0)이어야 하며 V index축의 부호 반전은 허용합니다.
		///
		/// @code{.cpp}
		/// void reconstruct(rg::rad::ThreeDGeometry* geometry,
		///     rg::rad::IProjectionSource<float>::Pointer source,
		///     rg::rad::IVolumeSink<float>::Pointer sink,
		///     rg::ComputationDevicesPtr devices, rg::Win32Event& stopEvent)
		/// {
		///     auto bpf = rg::rad::InternalBPF::New();
		///     bpf->setGeometry(geometry);
		///     bpf->setProjectionSource(source);
		///     bpf->setVolumeSink(sink);
		///     bpf->setComputationDevices(devices);
		///     bpf->execute(stopEvent);
		///     auto report = bpf->getReport();
		/// }
		/// @endcode
		class RIGELRADEX_API InternalBPF : public Recon<float>
		{
		public:
			using Self = InternalBPF;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(InternalBPF);
			rgNewMacro(Self);

			/// @brief 객체가 소유한 BPF 실행 자원을 해제합니다.
			~InternalBPF() override;

			/// @brief 전체 BPF 설정을 지정합니다.
			/// @param parameter DBP mode를 포함하는 설정
			void setBPFParameter(const BPFParameter& parameter);

			/// @brief 현재 BPF 설정을 반환합니다.
			/// @return 현재 @c BPFParameter 값
			BPFParameter getBPFParameter() const;

			/// @brief DBP 적분 방식을 지정합니다.
			/// @param mode Standard 또는 Weighted mode
			void setDBPMode(ConebeamDBPMode mode);

			/// @brief 현재 DBP 적분 방식을 반환합니다.
			/// @return 현재 @c ConebeamDBPMode 값
			ConebeamDBPMode getDBPMode() const;

		protected:
			/// @brief Standard mode의 BPF 객체를 생성합니다.
			InternalBPF();

			/// @brief 설정된 source와 sink로 BPF pass를 실행합니다.
			/// @param stopEvent 실행 중단 여부를 전달하는 event
			/// @return pass, projection, device 및 시간을 기록한 reconstruction report
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
