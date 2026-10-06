#pragma once
#include "RigelCore/RgObject.h"

namespace rg
{
	namespace rad
	{
		/// @brief	CoR 사전 추정 방법. PairwiseRedundancy = 팬빔 ray 중복성 P(β,γ)=P(β+180°+2γ,−γ)
		///			쌍별 잔차 최소화(Meng2019 의 360° 적분식을 short scan 까지 일반화). 추후 ECC 확장 슬롯.
		enum class SinogramCorMethod { PairwiseRedundancy };

		/// @brief	검출기 가로(u) 방향 truncation 감지 결과.
		enum class SinogramCorTruncation { None, Left, Right, Both };

		/// @brief	valid=false 사유. None 은 valid=true.
		enum class SinogramCorInvalidReason
		{
			None,
			NoInput,            ///< geometry/stack 미설정 또는 뷰 수 불일치
			GpuStack,           ///< host 스택 전제 위반
			Cancelled,          ///< stopEvent 로 중단
			TiltedTrajectory,   ///< |OutOfPlaneAngle| 이 임계 초과 — 평면 팬빔 중복성 모델 밖
			BandOutOfDetector,  ///< mid-plane 밴드가 검출기 세로 범위를 절반 이상 벗어남
			InsufficientSpan,   ///< 각도 스팬 < 180° + 2γ_m − margin
			BothSideTruncation, ///< 양측 truncation — 보수적으로 무효 처리
			LowPairCoverage,    ///< 확보 쌍 수 / 이론 가능 쌍 수 가 하한 미달
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	SinogramCorCalibration 결과.
		///			ProjectionOffsetX 추정값(geometry 규약, mm)과 신뢰도 진단(잔차 RMS, 각도 스팬,
		///			쌍 커버리지, truncation, 사용 밴드)을 담는다. valid=false 이면 invalidReason 을 확인한다.
		class RIGELRADEX_API SinogramCorCalibrationResult : public Object
		{
		public:
			using Self = SinogramCorCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(SinogramCorCalibrationResult);
			rgNewMacro(Self);

		public:
			virtual ~SinogramCorCalibrationResult();

			bool   isValid() const;
			float  getProjOffsetX() const;        ///< 검출기평면 mm, geometry ProjectionOffsetX 규약
			float  getResidualRms() const;        ///< 최적 후보의 쌍 잔차 RMS (attenuation 단위)
			float  getAngularSpanDeg() const;
			float  getPairCoverage() const;       ///< 확보 쌍 수 / 이론 가능 쌍 수 (0..1)
			SinogramCorTruncation   getTruncation() const;
			SinogramCorMethod       getMethod() const;
			SinogramCorInvalidReason getInvalidReason() const;
			int    getBandCenterRow() const;      ///< 사용한 mid-plane 밴드 중심 행
			int    getBandRows() const;           ///< 사용한 밴드 행 수
			double getElapsedSeconds() const;     ///< 추정 소요 시간. invalid 로 끝난 경우도 채워진다

			void setValid(bool val);
			void setProjOffsetX(float val);
			void setResidualRms(float val);
			void setAngularSpanDeg(float val);
			void setPairCoverage(float val);
			void setTruncation(SinogramCorTruncation val);
			void setMethod(SinogramCorMethod val);
			void setInvalidReason(SinogramCorInvalidReason val);
			void setBandCenterRow(int val);
			void setBandRows(int val);
			void setElapsedSeconds(double val);

		protected:
			SinogramCorCalibrationResult();

		private:
			bool  m_valid = false;
			float m_projOffsetX = 0.f;
			float m_residualRms = 0.f;
			float m_angularSpanDeg = 0.f;
			float m_pairCoverage = 0.f;
			SinogramCorTruncation    m_truncation = SinogramCorTruncation::None;
			SinogramCorMethod        m_method = SinogramCorMethod::PairwiseRedundancy;
			SinogramCorInvalidReason m_invalidReason = SinogramCorInvalidReason::None;
			int   m_bandCenterRow = 0;
			int   m_bandRows = 0;
			double m_elapsedSeconds = 0.0;
		};

		using SinogramCorCalibrationResultPtr = SinogramCorCalibrationResult::Pointer;
	}
}
