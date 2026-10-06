#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgStream.h"
#include "RgMiReprojectionCalibrationResult.h"

namespace rg
{
	namespace rad
	{
		struct FDKParameter;   // RgInternalFDK.h

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MI 재투영 기반 CoR(ProjectionOffsetX) 추정 (Muders & Hesser, IEEE TNS 2014).
		///			후보 오프셋마다 (1) 후보 geometry 로 coarse 볼륨을 새로 재구성(연속 볼륨 업데이트 —
		///			고정 볼륨은 오답 수렴, 원논문 실증), (2) 서브샘플 뷰를 재투영, (3) 원본 attenuation
		///			투영과의 pooled MI(전 뷰 결합 히스토그램 단일값)를 계산해 MI 최대 오프셋을 찾는다.
		///			재구성-재투영 정합 기반이라 궤적 형태 무관 — oblique(OOP 큰) 데이터에서
		///			SinogramCorCalibration 이 침묵하는 영역을 커버한다(18종 서베이 실증, #437).
		///
		///			landscape 품질 가드(EdgePeak/FlatLandscape/JaggedLandscape)가 스퍼리어스 peak 를
		///			거른다 — 미달 시 valid=false + 사유 반환(호출측은 기존 경로 유지).
		///
		///			후보 geometry 는 전 뷰 ProjectionOffsetX 를 후보값으로 교체(replace)한다 — 절대 X
		///			추정 계약(SinogramCorCalibration 동일). per-view 비균일 offX 입력(jitter 보정 후 등)은
		///			지원 범위 밖이다.
		class RIGELRADEX_API MiReprojectionCalibration : public Object
		{
		public:
			using Self = MiReprojectionCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MiReprojectionCalibration);
			rgNewMacro(Self);

		public:
			virtual ~MiReprojectionCalibration();

			void setComputationDevices(ComputationDevicesPtr val);   ///< GPU 필수(재구성·재투영)
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setTransmittanceStack(rg::Image<ushort, 3>* val);   ///< host 스택 전제(GPU 면 invalid)

			void setSearchRange(float mn, float mx, float coarseStep);   ///< 패스1 범위(검출기 mm). 기본 [-8,8]/1.0
			void setViewSamples(uint val);                               ///< 재투영·MI 표본 뷰 수. 기본 24
			void setFdkParameter(const FDKParameter& val);               ///< shortScan/offsetScan 반영(호출측과 동일값 필수)

			/// @brief	후보 재구성의 뷰 서브샘플 간격. 0(기본) = 자동(재구성 뷰 수를 내부 목표로 축소),
			///			1 = 전 뷰(종전 동작). 재투영·MI 표본 뷰는 영향받지 않는다.
			void setReconViewStride(uint val);

		public:
			MiReprojectionCalibrationResultPtr execute(Win32Event& stopEvent);

		protected:
			MiReprojectionCalibration();
			MiReprojectionCalibration(const MiReprojectionCalibration& rhs) = delete;
			MiReprojectionCalibration& operator=(const MiReprojectionCalibration& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
