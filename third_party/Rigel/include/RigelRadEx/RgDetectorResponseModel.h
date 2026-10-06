#pragma once
#include <vector>




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DetectorResponseModel);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MBIR 검출기(신틸레이터) PSF forward model (MBIR Optics Phase D).
		///
		/// 측정 presampling MTF 또는 가우시안 FWHM 직접 지정으로부터 분리형 1D blur 커널(u/v)을
		/// 만든다. MBIR 는 이 커널로 강도 도메인 conv (ŷ = PSF ⊛ (b·t) + r) 를 수행한다.
		///
		/// build() 절차:
		///   1. (측정 MTF 경로, apertureDeconvolution=true) 개구 sinc(π·f·pitch) 분리 — DD/SF
		///      projector 가 검출기 개구를 footprint 로 이미 적분하므로 신틸레이터 성분만 PSF 화.
		///      |sinc| > 0.01 가드로 Nyquist 근방 증폭을 차단.
		///   2. 가우시안 MTF exp(−2π²σ²f²) 로그-선형 닫힌형 최소자승 → σ_mm (등방).
		///   3. σ_mm 을 pitchU/pitchV 로 각각 픽셀 환산해 1D 커널 u/v 생성(합=1, 반경 ≤ 31).
		///
		/// @note 측정 MTF 곡선은 1개(등방 가정)이며 개구 분리 sinc 에는 pitchU 를 쓴다.
		///       이방성 blur 는 setGaussianFwhmMm(u,v) 직접 지정 경로만 지원한다.
		/// @note RgMtfAnalyzer 의 apply_sinc_compensation 은 oversampled-bin 보정으로 이 모델의
		///       개구 분리와 별개다 — 혼동 금지.
		class RIGELRADEX_API DetectorResponseModel : public Object
		{
		public:
			using Self = DetectorResponseModel;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DetectorResponseModel);
			rgNewMacro(Self);

		public:
			virtual ~DetectorResponseModel();

		public:
			/// @brief 측정 presampling MTF 곡선 (freq [lp/mm], MTF [0..1]). 호출 시 FWHM 직접 지정 모드는 해제된다.
			/// @note 입력은 apply_sinc_compensation=true(presampling) 곡선이어야 하며, sinc 미보정 곡선을
			///       넣으면 oversampled-bin sinc² 가 신틸레이터 성분으로 오인돼 PSF 가 과대해진다.
			void setMeasuredMtf(const std::vector<float>& freqLpMm, const std::vector<float>& mtf);
			/// @brief 검출기 픽셀 pitch [mm]. MBIR 진입 검증에서 projection Spacing 과 대조된다
			///        (Spacing[0]↔pitchU(가로), Spacing[1]↔pitchV).
			void setDetectorPitchMm(float pitchU, float pitchV);
			/// @brief 가우시안 FWHM [mm] 직접 지정(이방 허용). 호출 시 측정 MTF 적합 모드는 해제된다.
			void setGaussianFwhmMm(float fwhmU, float fwhmV);
			/// @brief 개구 sinc 분리 여부(기본 true). 측정 MTF 경로에서만 의미가 있다.
			/// @note false + DD/SF projector 조합은 개구가 footprint 와 PSF 양쪽에 이중 계상된다.
			///       Siddon(ExactRayDriven) projector 사용 시에만 false 로 두는 것이 물리적으로 올바르다.
			void setApertureDeconvolutionEnabled(bool val);
			bool apertureDeconvolutionEnabled() const;	///< @copydoc setApertureDeconvolutionEnabled

			/// @brief 모델 준비(개구 분리 → σ 적합 → 1D 커널 u/v 생성). 실패 시 예외.
			void build();
			bool isBuilt() const;
			/// @brief σ≈0 퇴화(사실상 blur 없음). true 면 MBIR 는 기존 경로를 그대로 쓴다(비트 동일).
			bool isIdentity() const;

		public:
			// --- 커널/진단 getter (build() 이후 유효) ---
			const std::vector<float>& kernelU() const;	///< 1D 커널 u (크기 2·radiusU+1, 합=1)
			const std::vector<float>& kernelV() const;	///< 1D 커널 v (크기 2·radiusV+1, 합=1)
			int   radiusU() const;						///< u 커널 반경 (≤ 31)
			int   radiusV() const;						///< v 커널 반경 (≤ 31)
			float pitchMmU() const;						///< 설정된 pitchU [mm]
			float pitchMmV() const;						///< 설정된 pitchV [mm]
			float fittedSigmaMm() const;				///< 적합/지정된 σ [mm] (FWHM 직접 지정 시 U 축 값)

		protected:
			DetectorResponseModel();
			DetectorResponseModel(const DetectorResponseModel&) = delete;
			DetectorResponseModel& operator=(const DetectorResponseModel&) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
