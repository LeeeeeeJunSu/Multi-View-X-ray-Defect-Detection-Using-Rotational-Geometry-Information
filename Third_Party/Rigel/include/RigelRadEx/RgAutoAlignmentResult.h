#pragma once
#include "RigelCore/RgObject.h"

namespace rg
{
	namespace rad
	{
		/// @brief	채택된 CoR 시드의 출처. None = 시드 없음(focus 단독 경로).
		enum class AutoAlignmentSeedSource { None, SinogramCor, Mi };

		///-------------------------------------------------------------------------------------------------
		/// @brief	결과를 쓸 수 없게 만든 사유. None = 정상.
		///
		///			호출부가 `isfinite` 한 줄로만 판정하면 "왜"를 알 수 없어 일반 메시지밖에 못 낸다.
		///			사유를 함께 실어 사용자에게 다음 조치를 안내한다.
		enum class AutoAlignmentInvalidReason
		{
			None,            ///< 정상
			NoRoi,           ///< 판별 가능한 ROI 를 하나도 못 찾았다
			NonFiniteFocus,  ///< 재구성 sharpness 가 비유한(inf/NaN) — 투영의 불량 화소가 대표 원인
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	AutoAlignment 결과.
		///			ROI 기반 sharpness 최적화로 추정한 geometry misalignment(projection offset X, in-plane rotation)와
		///			진단 정보(사용 ROI 수, 관측성 condition number, 최종 cost)를 담는다.
		class RIGELRADEX_API AutoAlignmentResult : public Object
		{
		public:
			using Self = AutoAlignmentResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoAlignmentResult);
			rgNewMacro(Self);

		public:
			virtual ~AutoAlignmentResult();

			float  getProjOffsetX() const;
			float  getInplaneRotation() const;
			double getFinalCost() const;
			int    getNumRois() const;
			float  getConditionNumber() const;
			float  getPreEstimatedOffsetX() const;   ///< CoR 사전 추정 시드(mm). preEstimationUsed 일 때 유효
			bool   getPreEstimationUsed() const;     ///< 사전 추정이 유효해 탐색에 반영됐는지
			AutoAlignmentSeedSource getSeedSource() const;   ///< 채택 시드 출처(SinogramCor/Mi/None)
			AutoAlignmentInvalidReason getInvalidReason() const;   ///< 결과 무효 사유(None = 정상)
			const String& getInvalidDetail() const;                ///< 무효 사유의 구체 설명(비어 있을 수 있다)

			void   setProjOffsetX(float val);
			void   setInplaneRotation(float val);
			void   setFinalCost(double val);
			void   setNumRois(int val);
			void   setConditionNumber(float val);
			void   setPreEstimatedOffsetX(float val);
			void   setPreEstimationUsed(bool val);
			void   setSeedSource(AutoAlignmentSeedSource val);
			void   setInvalidReason(AutoAlignmentInvalidReason val);
			void   setInvalidDetail(const String& val);

		protected:
			AutoAlignmentResult();

		private:
			float  m_projOffsetX = 0.f;
			float  m_inplaneRotation = 0.f;
			double m_finalCost = 0.0;
			int    m_numRois = 0;
			float  m_conditionNumber = 0.f;
			float  m_preEstimatedOffsetX = 0.f;
			bool   m_preEstimationUsed = false;
			AutoAlignmentSeedSource m_seedSource = AutoAlignmentSeedSource::None;
			AutoAlignmentInvalidReason m_invalidReason = AutoAlignmentInvalidReason::None;
			String m_invalidDetail;
		};

		using AutoAlignmentResultPtr = AutoAlignmentResult::Pointer;
	}
}
