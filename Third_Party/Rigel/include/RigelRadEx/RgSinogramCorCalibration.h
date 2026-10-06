#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgStream.h"
#include "RgSinogramCorCalibrationResult.h"

namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	사이노그램 중복성 기반 CoR(ProjectionOffsetX) 사전 추정.
		///			재구성/focus 에 의존하지 않고 투영 데이터 자체의 ray 중복성
		///			P(β,γ)=P(β+180°+2γ,−γ) — 같은 물리 ray 를 두 번 잰 것 — 의 쌍별 잔차를
		///			최소화하는 검출기평면 오프셋을 찾는다. 물체 형태 무관, beam hardening/산란 상쇄.
		///
		///			적용 조건(미달 시 결과 valid=false, 사유 반환 — 호출측은 기존 경로 유지):
		///			평면 원궤도(|OutOfPlaneAngle| 작음), 각도 스팬 ≥ 180°+2γ_m, 양측 truncation 아님.
		///			cone 은 mid-plane 중앙 밴드 근사(작은 cone 각 전제). 한쪽 truncation(offset scan)은
		///			쌍 마스크가 자연 처리한다.
		class RIGELRADEX_API SinogramCorCalibration : public Object
		{
		public:
			using Self = SinogramCorCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(SinogramCorCalibration);
			rgNewMacro(Self);

		public:
			virtual ~SinogramCorCalibration();

			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setTransmittanceStack(rg::Image<ushort, 3>* val);   ///< host 스택 전제(GPU 면 invalid)

			/// @brief	후보 열거를 GPU 로 수행할 디바이스. 미설정이면 host 단일 스레드로 계산한다
			///			(결과 동일, 대용량에서 매우 느림 — 설정을 권장).
			void setComputationDevices(ComputationDevicesPtr val);

			void setCentralBandRows(uint val);                       ///< mid-plane 밴드 행 수. 기본 80
			void setSearchRange(float mn, float mx, float step);     ///< 후보 범위(검출기 mm). 기본 [-30,30]/0.5
			void setMethod(SinogramCorMethod val);                   ///< 기본 PairwiseRedundancy

		public:
			SinogramCorCalibrationResultPtr execute(Win32Event& stopEvent);

		protected:
			SinogramCorCalibration();
			SinogramCorCalibration(const SinogramCorCalibration& rhs) = delete;
			SinogramCorCalibration& operator=(const SinogramCorCalibration& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
