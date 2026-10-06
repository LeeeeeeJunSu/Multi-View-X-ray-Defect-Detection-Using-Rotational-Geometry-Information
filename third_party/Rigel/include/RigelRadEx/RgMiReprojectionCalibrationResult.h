#pragma once
#include "RigelCore/RgObject.h"
#include <vector>

namespace rg
{
	namespace rad
	{
		/// @brief	valid=false 사유. None 은 valid=true.
		enum class MiReprojectionInvalidReason
		{
			None,
			NoInput,            ///< devs/geometry/stack 미설정 또는 뷰 수 불일치
			GpuStack,           ///< host 스택 전제 위반
			Cancelled,          ///< stopEvent 로 중단
			InsufficientViews,  ///< 재투영·MI 표본 뷰 수 부족
			EdgePeak,           ///< MI 최대가 탐색 경계 — landscape 미신뢰
			FlatLandscape,      ///< MI 곡선 절대 range 하한 미달 — 후보 간 구분력 없음
			JaggedLandscape,    ///< 곡선 들쭉/다봉 — 스퍼리어스 peak 위험 (STL 실측 패턴)
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MiReprojectionCalibration 결과.
		///			ProjectionOffsetX 추정값(geometry 규약, mm)과 landscape 품질 진단
		///			(prominence/jaggedness/localMaxCount/절대 range)·패스1 MI 곡선을 담는다.
		///			valid=false 이면 invalidReason 을 확인한다. 곡선은 무효 판정 시에도
		///			가능한 범위까지 기록된다(현장 triage·비교 리포트용).
		class RIGELRADEX_API MiReprojectionCalibrationResult : public Object
		{
		public:
			using Self = MiReprojectionCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MiReprojectionCalibrationResult);
			rgNewMacro(Self);

		public:
			virtual ~MiReprojectionCalibrationResult();

			bool   isValid() const;
			float  getProjOffsetX() const;      ///< 검출기평면 mm, geometry ProjectionOffsetX 규약
			float  getMiPeak() const;           ///< 채택 peak 의 pooled MI 값
			float  getProminence() const;       ///< (max−median)/(max−min) — 패스1 곡선
			float  getJaggedness() const;       ///< 이동평균 잔차 std/(max−min) — 패스1 곡선
			int    getLocalMaxCount() const;    ///< 스무딩 후 국소 최대 수 — 패스1 곡선
			float  getMiAbsRange() const;       ///< 패스1 곡선 절대 range (max−min)
			double getElapsedSeconds() const;
			MiReprojectionInvalidReason getInvalidReason() const;
			const std::vector<float>& getCandidates() const;   ///< 패스1 후보 offX
			const std::vector<float>& getMiValues() const;     ///< 패스1 pooled MI

			void setValid(bool val);
			void setProjOffsetX(float val);
			void setMiPeak(float val);
			void setProminence(float val);
			void setJaggedness(float val);
			void setLocalMaxCount(int val);
			void setMiAbsRange(float val);
			void setElapsedSeconds(double val);
			void setInvalidReason(MiReprojectionInvalidReason val);
			void setCurve(const std::vector<float>& candidates, const std::vector<float>& miValues);

		protected:
			MiReprojectionCalibrationResult();

		private:
			bool   m_valid = false;
			float  m_projOffsetX = 0.f;
			float  m_miPeak = 0.f;
			float  m_prominence = 0.f;
			float  m_jaggedness = 0.f;
			int    m_localMaxCount = 0;
			float  m_miAbsRange = 0.f;
			double m_elapsedSeconds = 0.0;
			MiReprojectionInvalidReason m_invalidReason = MiReprojectionInvalidReason::None;
			std::vector<float> m_candidates;
			std::vector<float> m_miValues;
		};

		using MiReprojectionCalibrationResultPtr = MiReprojectionCalibrationResult::Pointer;
	}
}
