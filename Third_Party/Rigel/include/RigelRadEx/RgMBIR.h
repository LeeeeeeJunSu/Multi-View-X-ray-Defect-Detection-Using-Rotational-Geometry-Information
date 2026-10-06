#pragma once
#include "RigelRadEx/RgRecon.h"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(PolychromaticAcquisitionModel);
		rgPointerDeclaration(DetectorResponseModel);
		rgPointerDeclaration(FocalSpotModel);

		struct GantryMotionModel;
		using GantryMotionModelPtr = std::shared_ptr<GantryMotionModel>;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	focal spot raylet 의 adjoint(BP) 계산 방식. 물리 모델(FocalSpotModel)과 직교한다.
		enum class RayletAdjointMode
		{
			/// raylet 별 shifted geometry 로 BP 를 R회(poly 2R) 수행 — 기울기의 정확한 전치(기본).
			Matched,
			/// 중심 geometry 로 BP 1회(poly 2회) — 가중 합산 후 중심선 근사(빠르나 바이어스 가능).
			Centerline
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Poly-MBIR 수렴 후 볼륨 출력 도메인.
		enum class PolyOutputMode
		{
			/// 밀도 ρ 를 지정 단색 에너지의 감쇠계수 μ [1/mm] 로 변환해 출력(기본, 기존 VolumeSink 호환).
			MonochromaticMu,
			/// 밀도 ρ [g/cm³] 를 그대로 출력.
			Density
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	통계적 반복 재구성(SPS)의 데이터 항(통계 모델) 종류.
		///
		/// 두 모델 모두 동일한 OS-SPS(ordered subset - separable paraboloidal surrogate) 골격을 쓰며,
		/// 입력 데이터의 통계를 얼마나 정확히 반영하는지가 다르다.
		enum class SirDataTerm
		{
			/// post-log 가우시안 가중 최소제곱(PWLS). 입력을 감쇠(attenuation) 도메인에서 처리하며
			/// 모든 ProjectionSource(Raw/Transmission/Attenuation)를 쓸 수 있다. Poisson 통계의 2차 근사이므로
			/// 일반 선량에서 충분히 정확하고, 기존 감쇠 기반 파이프라인에 바로 연결된다.
			PWLS,

			/// Poisson transmission 우도(OSTR). raw 광자 계수(y), air(b), offset(r)에 직접 접근하므로
			/// 통계적으로 가장 정확하다(특히 극저선량/고감쇠 영역에서 우위). **RawProjectionSource 필수** —
			/// 다른 소스를 주면 execute() 시 예외가 발생한다.
			TransmissionLikelihood
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @tparam	T	재구성 픽셀 타입 (float 만 지원. RgHalf 는 분모 near-0 정밀도 리스크로 미지원)
		///
		/// @brief	MBIR — Model-Based Iterative Reconstruction. 통계적 반복 재구성기(OS-SPS)로, 멀티GPU/멀티패스를 지원한다.
		///
		/// 물리(다색 스펙트럼)·광학(검출기 PSF·focal spot)·통계 우도(PWLS/TL)를 모두 갖춘 완전한 MBIR 이다.
		/// 통계적 데이터 우도 (PWLS/TL) 항과 (선택적) 정규화 항을 ordered-subset 단위로 함께 최적화하는 추정기이다 —
		/// emission 계열 OS-EM 곱셈형(@ref SIR, @ref StatisticalReconstruction)과 대비되는 가산형 OS-SPS
		/// (ordered subset - separable paraboloidal surrogate) 계열이다.
		///
		/// @note 히스토리: 본 클래스는 OS-SPS(구 POSIR = **P**enalized **O**rdered-**S**ubset **I**terative
		///       **R**econstruction)로 출발했으며, 물리·광학·통계 우도를 모두 갖춰 완전한 MBIR 이 되면서 RgMBIR 로 개명되었다.
		///
		/// @note 계층상 통계적 IR(GE ASIR 티어)이 기본이나, 선택적 forward model 확장으로 MBIR 축을 지원한다:
		///       X선 스펙트럼(다색)은 @ref setPolychromaticModel, 검출기 응답(신틸레이터 PSF blur)은
		///       @ref setDetectorResponseModel, focal spot 크기(소스면 raylet)는 @ref setFocalSpotModel 로
		///       모델링할 수 있다(모두 TL 전용이며 서로 조합 가능). 완전한 MBIR(예: Veo)와의 남은 간극은
		///       측정 focal spot 프로파일 적합·anode heel·뷰 내 shift-variant 등 고차 광학 모델이다.
		///
		/// 데이터 충실도 항과 (선택적) 에지 보존 정규화 항을 함께 최적화한다. 갱신식(비음수 제약 [·]+):
		/// - PWLS: @f$ x \leftarrow [\, x - (M\,B[w(l-p)] + \beta\,\nabla R) / (M\,B[w L] + \beta\,\text{denom}R) \,]_+ @f$, @f$ w = e^{-p} @f$
		/// - TL:   @f$ x \leftarrow [\, x + (M\,B[\dot h] - \beta\,\nabla R) / (M\,B[c L] + \beta\,\text{denom}R) \,]_+ @f$,
		///         @f$ \dot h = (1 - y/\bar y)\,b\,e^{-l},\; c = [(y-r)]_+^2/y @f$
		/// (M = subset 수, B = backprojection, R = 정규화 함수, l = Ax)
		///
		/// @par 데이터 항(PWLS vs TL) 선택
		/// - @ref SirDataTerm::PWLS "PWLS" (기본): 감쇠 도메인. 어떤 소스든 연결 가능. 일반 선량이면 이걸로 충분.
		/// - @ref SirDataTerm::TransmissionLikelihood "TL": raw 계수 기반의 정확 우도. 저선량 화질이 중요하고
		///   raw 데이터에 접근 가능할 때. RawProjectionSource 필수.
		///
		/// @par 소스별 지원 데이터 항
		/// | ProjectionSource            | PWLS | TL |
		/// |-----------------------------|:----:|:--:|
		/// | RawProjectionSource         |  O   | O  |
		/// | TransmissionProjectionSource|  O   | X  |
		/// | AttenuationProjectionSource |  O   | X  |
		///
		/// @par 사용 예 (PWLS, 감쇠 소스 + HU 출력)
		/// @code
		/// auto sir = MBIR<float>::New();
		/// sir->setComputationDevices(devs);
		/// sir->setProjectionSource(attenuationSource);   // 또는 Raw/Transmission
		/// sir->setVolumeSink(huVolumeSink);              // 또는 AttenuationVolumeSink
		/// sir->setGeometry(geometry);
		/// sir->setNumberOfIteration(10);
		/// sir->setNumberOfSubset(10);
		/// sir->setRegularizationType(RegularizationType::Huber);
		/// sir->setDelta(0.001f);                         // Huber 에지 임계 (감쇠 μ 단위)
		/// sir->setLambda(0.3f);                          // 정규화 강도 [0,1]
		/// sir->execute(stopEvent);
		/// @endcode
		///
		/// @par 사용 예 (TL, raw 소스)
		/// @code
		/// auto sir = MBIR<float>::New();
		/// sir->setProjectionSource(rawProjectionSource); // RawProjectionSource 필수
		/// sir->setDataTerm(SirDataTerm::TransmissionLikelihood);
		/// sir->setRegularizationType(RegularizationType::TotalVariation);
		/// sir->setLambda(0.5f);
		/// sir->execute(stopEvent);
		/// @endcode
		///
		/// @sa RawProjectionSource, TransmissionProjectionSource, AttenuationProjectionSource, HUVolumeSink, AttenuationVolumeSink
		template <typename T>
		class RIGELRADEX_API MBIR : public Recon<T>
		{
		public:
			using Self = MBIR;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MBIR);
			rgNewMacro(Self);

		public:
			virtual ~MBIR();

		public:
			/// @brief	전체 반복 횟수(iteration). 각 iteration 은 모든 subset 을 1회씩 처리한다.
			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);	///< @copydoc getNumberOfIteration

			/// @brief	Ordered subset 개수. 클수록 iteration 당 수렴이 빠르나 잡음/불안정이 커질 수 있다.
			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);		///< @copydoc getNumberOfSubset

			/// projector 선택 (기본 ExactRayDriven=Siddon + PixelDriven BP)
			rg::rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;
			void	setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);
			/// matched(전치) BP 옵션 (기본 false, FP=DistanceDriven 에서만 유효)
			bool	getMatchedBackprojectionEnabled() const;
			void	setMatchedBackprojectionEnabled(bool val);

			/// @brief	정규화 함수 종류. NoRegularization / Quadratic / Huber / TotalVariation.
			///
			/// - NoRegularization: 데이터 항만 최적화(정규화 없음). lambda 무시.
			/// - Quadratic: @f$ R = \tfrac12 \Delta^2 @f$. 전역 평활(에지도 함께 흐려짐). delta 무시.
			/// - Huber: @f$ |\Delta| \le \delta @f$ 는 2차(평활), 초과는 1차(에지 보존). @ref setDelta 로 임계 지정.
			/// - TotalVariation: 강한 에지 보존(계단식). 내부적으로 delta≈1e-6 을 쓰므로 @ref setDelta 무시.
			RegularizationType getRegularizationType() const;
			void setRegularizationType(RegularizationType val);	///< @copydoc getRegularizationType

			/// @brief	데이터 항(통계 모델) 선택. 기본 @ref SirDataTerm::PWLS "PWLS".
			///			@ref SirDataTerm::TransmissionLikelihood "TL" 은 RawProjectionSource 를 요구한다.
			/// @sa SirDataTerm
			SirDataTerm getDataTerm() const;
			void setDataTerm(SirDataTerm val);		///< @copydoc getDataTerm

			/// @brief	ROI/절단(targeted) 다중해상도 재구성 사용 여부. 기본 false.
			///
			/// true 로 두면 fine(출력) 볼륨과 함께 확장 FOV coarse 볼륨 1개(Dang 2016)를 동시에
			/// 최적화하여, 물체가 SFOV 를 벗어난 경우(truncation) 발생하는 컵핑/시프트 아티팩트를 완화한다.
			/// false 경로는 기존과 비트 동일하다.
			bool getRoiReconstruction() const;
			void setRoiReconstruction(bool val);	///< @copydoc getRoiReconstruction

			/// @brief	초기 볼륨을 FDK 재구성으로 warm-start 할지 여부. 기본 false(균일값 0.01 로 시작).
			///
			/// true 로 두면 반복 시작 전에 FDK 로 초기 볼륨을 만들어 수렴을 가속한다(대용량·저 iteration 에서 특히 유용).
			/// FDK 가 ProjectionSource 를 1회 추가로 실행하므로, 내부 상태가 있는 소스(예: PSC)의 재실행 안전성은
			/// 제품 파이프라인에서 확인이 필요하다.
			bool getInitializeWithFDK() const;
			void setInitializeWithFDK(bool val);	///< @copydoc getInitializeWithFDK

			/// @brief	정규화 강도. **[0, 1] 범위**로 노출되며 범위 밖 값은 clamp 된다. 기본 0.
			///
			/// 내부에서 데이터 스케일에 맞춰 @f$ \lambda_{eff} = \lambda \times f_{max}(\text{reg}) \times \text{denMean} @f$
			/// 로 환산된다(denMean = @ref getDataTermDenominatorMean). denMean 이 선량·기하·subset 수를 흡수하므로
			/// 같은 lambda 값이 프로토콜과 무관하게 유사한 정규화 세기를 낸다.
			/// 스윕 기준 권장값: **TotalVariation 0.5, Huber 0.3** 근방. lambda=0 이면 정규화 없음(순수 데이터 항).
			float	getLambda() const;
			void 	setLambda(float val);			///< @copydoc getLambda

			/// @brief	Huber 정규화의 에지 임계 δ. **재구성 값(감쇠 계수 μ)과 같은 단위**이며 기본 0.001.
			///
			/// 이웃 voxel 차이 @f$ |\Delta\mu| @f$ 가 δ 이하이면 잡음으로 보고 평활, 초과이면 에지로 보고 보존한다.
			/// 즉 "지우고 싶은 잡음의 크기 < δ < 지키고 싶은 에지 대비" 가 되도록 잡는다.
			/// 작게(예: 0.0005) 두면 에지를 더 많이 살리고, 크게(예: 0.005) 두면 더 공격적으로 평활한다.
			/// @note Huber 에서만 의미가 있다. Quadratic/TotalVariation/NoRegularization 에서는 무시된다.
			/// @note 기본값 0.001 은 μ 도메인용. Poly(밀도 ρ 도메인)에서는 스케일 비
			///       @f$ 1/(0.1\,m_w) \approx 50 @f$ 에 따라 δ≈0.05 를 권장 시작점으로 잡는다.
			float	getDelta() const;
			void	setDelta(float val);			///< @copydoc getDelta

			///-------------------------------------------------------------------------------------------------
			/// @brief	축별 방향성 TV 가중치 ω=(ωx,ωy,ωz). 기본 (1,1,1)(등방). opt-in.
			///
			/// 의미론: **ω_i↑ = i축 차분 페널티↑ = i축 방향 평활↑**. 내부에서 mean(ω)=1 로 정규화(ω′=3ω/Σω)
			/// 하므로 (1,1,1)은 기존 동작과 비트 동일하다. TotalVariation 뿐 아니라 Huber/Quadratic 차분
			/// 페널티에도 동일하게 적용된다.
			/// @note laminography/limited-angle 의 kz missing wedge 대응이 대표 용도다.
			///       **합성 laminography(원판 팬텀, 틸트 33°, Z축 360° 스윕) 기준 잠정: z-에지 보존에는 ω_z<1**
			///       (예: (1,1,0.25)). ω_z↑ 는 데이터가 결정하지 못하는 z-에지를 더 흐리고, ω_z↓ 는 mean=1
			///       정규화로 in-plane 평활이 함께 강화되어 z-에지/XZ/XY RMSE 가 모두 개선됐다(반대급부:
			///       내부 평탄 uStd 는 ω_z↑ 가 미미하게 우위). 효과 크기는 작다: 합성 λ 상한에서 1~4%,
			///       **실측 BGA(400뷰, 제품 λ)에서는 측정 한계 이하** — wedge 오차가 missing cone 의
			///       결정론적 바이어스로 지배되기 때문. RigelRadEx.Playground CS/DirectionalTVTests.cpp,
			///       CS/DirectionalTVBGATests.cpp 참조.
			/// @note 위 ω_z<1 권장은 **laminography z-에지 보존 목적에 한정**된다. 면내 극결손
			///       (예: ±30° partial arc, Shepp-Logan 데모)처럼 결손 방향 스트릭이 지배 오차인 경우에는
			///       반대로 **결손 축 가중 >1** 이 RMSE 우위였다(스트릭 평활, 2~4%). 지배 오차 유형
			///       (에지 보존 vs 스트릭 억제)에 따라 방향을 선택할 것 — DISABLED_LimitedAngleDemo 참조.
			/// @note ROI 재구성의 coarse 볼륨은 인덱스공간 가중이라 voxel 종횡비가 다르면 물리적 이방성이
			///       달라진다(fine 과 coarse 의 실제 방향 세기가 어긋날 수 있음).
			/// @note 음수는 0 으로 clamp 되고, 셋 다 0 이면 예외.
			void	setDirectionalWeights(float wx, float wy, float wz);
			rg::Vector<float, 3> getDirectionalWeights() const;		///< @copydoc setDirectionalWeights

			/// @brief	full-data 데이터 항 분모의 평균값 (**읽기 전용, 진단·튜닝용**).
			///
			/// 사용자가 설정하는 값이 아니라, execute() 실행 중 iter0/subset0 에서 데이터 항 분모
			/// @f$ M\,B[wL] @f$(PWLS) 또는 @f$ M\,B[cL] @f$(TL) 의 볼륨 평균으로 **자동 계산**된다.
			/// setLambda 의 [0,1] 값을 실제 penalty 세기 @f$ \lambda_{eff} @f$ 로 환산할 때 스케일 기준으로 쓰인다.
			/// 선량(I0)·기하·subset 수에 비례하므로, 서로 다른 조건의 정규화 세기를 비교하거나
			/// 자체 lambda 매핑을 유도할 때 참고한다. **execute() 이후에만 유효**하다.
			double	getDataTermDenominatorMean() const;

			/// @brief	다색(폴리크로매틱) forward model 을 설정한다. nullptr(기본)이면 기존 단색 경로와 비트 동일.
			///
			/// 설정 시 미지수는 밀도 ρ(g/cm³)가 되며 @ref SirDataTerm::TransmissionLikelihood "TL" +
			/// RawProjectionSource 조합만 지원한다(그 외 조합은 execute() 시 예외).
			/// ROI/멀티패스와는 호환되지 않는다. 멀티GPU 를 지원한다(set0 FP 의 엔진 간 합산 포함;
			/// syncGpuProjection 이 copy-all-then-add 방식이어서 3-GPU 이상에서도 부분합이 정확하다).
			/// 엔진 간 합산 경로는 멀티GPU 패리티 테스트(PolyMBIRTests.MultiGpu_*)로 검증하도록
			/// 작성되어 있으나, 물리 멀티GPU 환경에서의 실행 검증은 아직 수행되지 않았다.
			/// 모델은 build() 가 완료된 상태여야 한다.
			void setPolychromaticModel(rg::rad::PolychromaticAcquisitionModelPtr model);
			rg::rad::PolychromaticAcquisitionModelPtr getPolychromaticModel() const;	///< @copydoc setPolychromaticModel

			/// @brief	Poly 재구성 수렴 후 출력 도메인. 기본 @ref PolyOutputMode::MonochromaticMu "MonochromaticMu" @ 70keV.
			/// @param mode			MonochromaticMu(μ 변환) 또는 Density(ρ 그대로, 단위 g/cm³).
			/// @param monoEnergyKeV	MonochromaticMu 변환 기준 에너지(keV). Density 모드에서는 무시.
			void setPolyOutputMode(rg::rad::PolyOutputMode mode, double monoEnergyKeV = 70.0);
			rg::rad::PolyOutputMode getPolyOutputMode() const;	///< @copydoc setPolyOutputMode

			/// @brief	검출기 응답(신틸레이터 PSF blur) forward model 을 설정한다.
			///			nullptr(기본) 또는 isIdentity() 모델이면 기존 경로와 비트 동일.
			///
			/// 유효 blur 모델 설정 시 forward model 이 ŷ = PSF ⊛ (b·t) + r (강도 도메인 conv) 로
			/// 바뀌며 @ref SirDataTerm::TransmissionLikelihood "TL" + RawProjectionSource 조합만
			/// 지원한다(PWLS/ROI/멀티패스는 execute() 시 예외). 모델의 pitchU/V(mm)는 projection
			/// Spacing[0]/[1] 과 상대오차 1e-3 이내로 일치해야 한다. 개구 분리 모델
			/// (apertureDeconvolution=true, 기본)은 개구를 footprint 로 적분하는
			/// DistanceDriven/SeparableFootprint projector 를 요구한다. 다색 모델과 조합 가능하다.
			/// 모델은 build() 가 완료된 상태여야 한다.
			void setDetectorResponseModel(rg::rad::DetectorResponseModelPtr model);
			rg::rad::DetectorResponseModelPtr getDetectorResponseModel() const;	///< @copydoc setDetectorResponseModel

			/// @brief	focal spot(초점 크기) raylet forward model 을 설정한다 (MBIR Optics Phase 2).
			///			nullptr(기본) 또는 isIdentity() 모델이면 기존 경로와 비트 동일.
			///
			/// 유효 모델 설정 시 forward model 이 소스면 N×N raylet 샘플링으로 확장된다:
			/// 각 raylet 을 소스 오프셋 (du,dv) shifted geometry 로 투영하고 투과율 도메인에서 가중
			/// 평균한다(배율 의존 shift-variant blur). @ref SirDataTerm::TransmissionLikelihood "TL" +
			/// RawProjectionSource 조합만 지원한다(PWLS/ROI/멀티패스/helical geometry 는 execute() 시 예외).
			/// 다색·검출기 응답 모델과 조합 가능하다(직교). 모델은 build() 가 완료된 상태여야 한다.
			void setFocalSpotModel(rg::rad::FocalSpotModelPtr model);
			rg::rad::FocalSpotModelPtr getFocalSpotModel() const;	///< @copydoc setFocalSpotModel

			/// @brief	gantry motion(프레임 적분 중 회전) raylet forward model 을 설정한다 (MBIR Optics Phase 3, Tilley 2018).
			///			nullptr(기본) 또는 isIdentity() 모델(subSamples≤1 && MidExposure)이면 기존 경로와 비트 동일.
			///
			/// 유효 모델 설정 시 forward model 이 view 당 J 서브각도 샘플링으로 확장된다: 각 서브각도를
			/// GantryAngle 이 ψ_ij = θ_i + Δθ_i·duty·frac_j 로 이동된 geometry 로 투영하고 투과율 도메인에서
			/// 균일 가중(1/J) 평균한다 (Δθ_i 는 부호 있는 인접 순환 차분 — @ref computeSignedViewAngularGaps).
			/// @ref SirDataTerm::TransmissionLikelihood "TL" + RawProjectionSource 조합만 지원한다
			/// (PWLS/ROI/멀티패스/helical geometry 는 execute() 시 예외). @ref setFocalSpotModel 과 동시 설정
			/// 불가(예외 — v1 조합 raylet 비목표). 다색·검출기 응답 모델과 조합 가능하며, adjoint 는
			/// @ref setRayletAdjointMode 를 그대로 따른다. subSamples ≥ 1, dutyCycle ∈ (0, 1] 이어야 한다.
			/// @note Quadratic 정규화로는 블러 복원이 되지 않으므로(Tilley 2018 Fig.5) Huber/TV 를 권장한다.
			void setGantryMotionModel(rg::rad::GantryMotionModelPtr model);
			rg::rad::GantryMotionModelPtr getGantryMotionModel() const;	///< @copydoc setGantryMotionModel

			/// @brief	focal spot raylet 의 adjoint(BP) 방식. 기본 @ref RayletAdjointMode::Matched "Matched".
			///			물리 모델(setFocalSpotModel)과 독립·직교하며, 기존 setMatchedBackprojectionEnabled
			///			(DD-transpose 선택)와도 독립이다.
			void setRayletAdjointMode(rg::rad::RayletAdjointMode mode);
			rg::rad::RayletAdjointMode getRayletAdjointMode() const;	///< @copydoc setRayletAdjointMode

		/// @brief	ROI 모드 coarse 볼륨의 데이터 항 분모 평균 (**읽기 전용, 진단 전용**).
			///
			/// ROI 재구성일 때만 유효하며, coarse voxel 은 교차 길이가 ~samplingRatio 배 길어
			/// fine(@ref getDataTermDenominatorMean)과 스케일이 다르다(Dang β_F/β_C 의 근거).
			/// ROI OFF 또는 execute() 이전에는 0 을 반환한다.
			double	getCoarseDataTermDenominatorMean() const;

			/// @brief	**진단 전용.** coarse 볼륨에도 fine 의 denMean 을 강제 적용해 볼륨별 스케일링(단계4)을
			///			무효화한다. 기본 false. β_F/β_C 효과를 A/B 로 격리 검증할 때만 true 로 둔다.
			bool	getForceSingleDenMean() const;
			void	setForceSingleDenMean(bool val);	///< @copydoc getForceSingleDenMean

			/// @brief	헬리컬 multi-pass 뷰 윈도우가 스킵한 (pass×뷰) 비율 (**읽기 전용, 진단용**).
			///
			/// 헬리컬 + multi-pass 에서만 0 보다 커진다. 원형 기하·single-pass 는 전체-뷰 퇴화라 0.
			/// **execute() 이후에만 유효**하다(SIR::getViewWindowSkipFraction 규약 동일).
			double	getViewWindowSkipFraction() const;

		protected:
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			MBIR();
			MBIR(const MBIR& rhs) = delete;
			MBIR& operator=(const MBIR& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		/// @deprecated RgMBIR 로 개명됨. 하위 호환용 별칭이며 신규 코드는 MBIR 를 직접 사용한다.
		template <typename T>
		using POSIR = MBIR<T>;

	}
}
