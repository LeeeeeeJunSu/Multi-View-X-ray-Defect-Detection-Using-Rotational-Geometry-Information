#pragma once
#include "RigelRad/RgXraySpectrum.h"
#include "RigelRad/RgMaterial.h"
#include <vector>




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(PolychromaticAcquisitionModel);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Poly-MBIR 다색 forward model (Elbakri-Fessler 2003).
		///
		/// 미지수는 밀도 ρ(g/cm³). 두 물질(base=연조직/물, high-density=뼈/금속)의 유효밀도
		/// 분율 함수와, X선 스펙트럼·필터 감쇠를 반영한 다색 가중 스펙트럼을 준비한다.
		///
		/// 기대 검출 신호:
		///   ŷ_i = b_i·Σ_k w_k·exp(−m̃w_k·s_w,i − m̃b_k·s_b,i) + r_i
		/// 여기서 m̃ = 0.1·(μ/ρ)[cm²/g] (FP 가 mm 단위 line integral 이므로 0.1 흡수),
		/// w_k = 정규화 스펙트럼 가중(에너지 적분 검출기 시 ×E_k).
		///
		/// @note build() 안에서만 xraylib(Material/스펙트럼) 을 사용한다. K ≤ 64.
		class RIGELRADEX_API PolychromaticAcquisitionModel : public Object
		{
		public:
			using Self = PolychromaticAcquisitionModel;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PolychromaticAcquisitionModel);
			rgNewMacro(Self);

		public:
			virtual ~PolychromaticAcquisitionModel();

		public:
			/// @brief 입력 스펙트럼(bin 별 fluence). filterList 의 필터 감쇠는 build() 에서 직접 적용한다.
			void setSpectrum(rg::rad::XraySpectrumPtr spectrum);
			/// @brief base(저밀도) 물질 (예: H2O). 미지수 ρ 의 분율 fw 대상.
			void setBaseMaterial(rg::rad::MaterialPtr material);
			/// @brief high-density(고밀도) 물질 (예: Al/bone). 분율 fb 대상.
			void setHighDensityMaterial(rg::rad::MaterialPtr material);
			/// @brief 검출기 에너지 적분 여부(기본 true). true 면 가중에 ×E_k.
			void setDetectorEnergyIntegrating(bool val = true);

			/// @brief 모델 준비(스펙트럼 감쇠·가중·정규화·m̃·denomScale·분율 곡선 계산).
			void build();
			bool isBuilt() const;

		public:
			// --- 커널/테스트용 getter (build() 이후 유효) ---
			int    getK() const;					///< 스펙트럼 bin 수 (≤ 64)
			double getEnergyKeV(int k) const;		///< bin k 대표 에너지 (keV)
			double getWeight(int k) const;			///< 정규화 가중 w_k (Σ w = 1)
			double getMtW(int k) const;				///< m̃w_k = 0.1·(μ/ρ)_base(E_k)
			double getMtB(int k) const;				///< m̃b_k = 0.1·(μ/ρ)_high(E_k)
			double getEffectiveEnergyKeV() const;	///< Σ w·E / Σ w
			double getDenomScale() const;			///< SPS 분모 스케일 (max φ'·m̃)^2
			double getRhoBase() const;				///< base 물질 밀도 (g/cm³)
			double getRhoHigh() const;				///< high-density 물질 밀도 (g/cm³)
			bool   isDegenerate() const;			///< ρ_high ≤ ρ_base 퇴화 케이스

			/// @brief 단색 μ [1/mm] = 0.1·(μ/ρ)_base(E) (밀도→μ 변환·초기화 스케일용)
			/// @note build() 밖 xraylib 호출이지만 muRhoTotal 은 locale 이슈와 무관하며,
			///       MBIR execute 의 단일 스레드 구간에서만 호출된다.
			double getMonoMuW(double energyKeV) const;
			/// @brief 단색 μ [1/mm] = 0.1·(μ/ρ)_high(E)
			/// @copydetails getMonoMuW
			double getMonoMuB(double energyKeV) const;

		protected:
			PolychromaticAcquisitionModel();
			PolychromaticAcquisitionModel(const PolychromaticAcquisitionModel&) = delete;
			PolychromaticAcquisitionModel& operator=(const PolychromaticAcquisitionModel&) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
