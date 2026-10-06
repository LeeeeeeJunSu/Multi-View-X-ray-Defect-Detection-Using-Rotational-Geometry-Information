#pragma once
#include "RigelRadEx/RgBhcParameter.h"
#include "RigelRad/RgFanbeamGeometry.h"
#include "RigelRad/RgThreeDGeometry.h"
#include <vector>




namespace rg
{
	namespace rad
	{
		namespace bhc
		{
		rgPointerDeclaration(MdBHCParameter);

		
		// 보정(apply) 파라미터 — Preview(PreviewMdBHC)가 산출하고 MdBHC::execute 에 전달한다. (EBHCParameter 와 대칭)
		// 채널 생성(threshold/density/membership) + 보정장 C(ts,tb) 함수(eq15) + 강도(alpha)만 담는다.
		class RIGELRADEX_API MdBHCParameter : public BhcParameter
		{
		public:
			using Self = MdBHCParameter;
			rgNewMacro(Self);
			MdBHCParameterPtr copy() const;
			BhcAlgorithm algorithm() const override { return BhcAlgorithm::MdBHC; }

			// --- 채널 분할/생성 ---
			float thresholdBase = 0.0f;
			float thresholdHighDensity = 0.0f;
			bool  softMembership = false;
			float membershipWidthRatio = 0.25f;
			float baseDensity = 0.0f;
			float highDensity = 0.0f;

			// --- 보정장 C(ts,tb) = R_mono - R_poly (eq15) ---
			float effectiveBaseMu = 0.0f;          // R_mono 기울기(base)
			float effectiveHighMu = 0.0f;          // R_mono 기울기(고밀도)
			float baselineOffset = 0.0f;           // R_mono/R_poly 공유 offset k
			std::vector<float> eq15Coefficients;   // [a, b, c, d, e, k] (비어있으면 미적합)

			// --- 강도 ---
			float correctionAlpha = 1.0f;          // R_corr = R_meas + alpha*(R_mono - R_poly)
		};

		// 물질 채널 식별자(MdBHCVolumeTransformFilter 채널 선택용).
		enum class MdBHCChannel { Base, HighDensity };

		// 보정 적용은 MdBHCFilter(대용량) / MdBHCVolumeTransform(코어 op: buildChannel/applyCorrection)가 수행한다.
		}
	}
}
