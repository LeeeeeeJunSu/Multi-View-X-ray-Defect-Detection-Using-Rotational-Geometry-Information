#pragma once
#include "RigelRadEx/RgEBHCDef.h"
#include "RigelRadEx/RgBhcParameter.h"
#include "RigelRad/RgStreakCorrectionMonomial.h"
#include "RigelCore/RgVectorX.h"
#include <vector>
#include <memory>

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
			// EBHC/sfEBHC 보정(apply) 파라미터 — 구동에 필요한 최소 계약. (MdBHCParameter 와 대칭)
			// 변환(q̂ 생성) 설정 + monomial 항/계수만 담는다. 탐색/Preview 설정은 PreviewEBHC 가 보유한다.
			// 보정 적용은 EBHCFilter(대용량) / EBHCVolumeTransform(코어 op)가 수행한다.
			struct EBHCParameter : public BhcParameter
			{
				BhcAlgorithm algorithm() const override { return BhcAlgorithm::EBHC; }

				// --- 변환(q̂ 생성) ---
				EBHCTransformMethod TransformMethod = EBHCTransformMethod::SoftThreshold;
				float ThresholdMu = 0.0f;
				float EtaMuInv = 0.0f;
				float SoftThresholdLowRatio = 0.9f;       // SoftThreshold 하한비 / SoftMembership 완화 노브(↓일수록 상단 확장↑)

				// --- 보정(monomial) ---
				// 기본 항: c11={1,1}, c02={0,2}. (c01 폐기)
				std::vector<StreakCorrectionMonomialTerm> MonomialTerms = { { 1, 1 }, { 0, 2 } };
				VectorXf Coefficient;   // MonomialTerms 와 동일 길이의 적용 계수

				virtual ~EBHCParameter() {}
			};

			using EBHCParameterPtr = std::shared_ptr<EBHCParameter>;
		}
	}
}
