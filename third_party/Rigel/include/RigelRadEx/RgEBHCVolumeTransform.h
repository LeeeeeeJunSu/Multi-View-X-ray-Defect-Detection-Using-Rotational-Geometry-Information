#pragma once
#include "RigelRadEx/RgEBHCDef.h"
#include "RigelRad/RgStreakCorrectionMonomial.h"
#include "RigelCore/RgImage.h"
#include "RigelCore/RgVectorX.h"
#include <vector>

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
			// q̂ 생성을 위한 2차 볼륨 변환.
			//   Segmentation             : 항등(입력이 이미 분할 마스크인 EBHC).
			//   SoftThreshold            : soft-threshold (low=thresholdMu*softThresholdLowRatio, high=thresholdMu).
			//   SegmentationFreeNonlinear: v<=thr ? v : v + etaMuInv*(v-thr)^2.
			//   SoftMembership           : μ·smoothstep([0.9, 1+(1-softThresholdLowRatio)]·thresholdMu). 하단 고정·상단 확장.
			// out == src 허용(in-place).
			template <typename T>
			class RIGELRADEX_API EBHCVolumeTransform
			{
			public:
				static void transform(rg::Image<T, 2>* src, EBHCTransformMethod method,
					float thresholdMu, float etaMuInv, float softThresholdLowRatio,
					rg::Image<T, 2>* out, rg::Stream* s = nullptr);

				static void transform(rg::Image<T, 3>* src, EBHCTransformMethod method,
					float thresholdMu, float etaMuInv, float softThresholdLowRatio,
					rg::Image<T, 3>* out, rg::Stream* s = nullptr);

				// projection 보정: output = q + Σ_i coefficient_i · monomial(q, q̂, term_i).
				// q=projection, q̂=transformedProjection(변환 볼륨의 forward projection). out 은 q̂ 를 alias 할 수 있다.
				// (MdBHCVolumeTransform::applyCorrection 과 대칭 — projection 도메인 보정.)
				static void applyMonomialCorrection(rg::Image<T, 2>* projection, rg::Image<T, 2>* transformedProjection,
					const std::vector<StreakCorrectionMonomialTerm>& terms, const VectorXf& coefficients,
					rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);
			};
		}
	}
}
