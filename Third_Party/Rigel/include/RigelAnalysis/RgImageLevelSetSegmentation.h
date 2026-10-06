#pragma once
#include "RgAnalysisDef.h"
#include "RigelCore/RgMaskImage.h"
#include <stdexcept>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgImageLevelSetSegmentation.h
/// @brief	Level Set 기반 반자동 분할: Geodesic Active Contour(GAC) + Chan-Vese.
///
/// 초기 마스크(거친 분할)를 signed distance 함수 φ 로 변환한 뒤, 영상 특징에 따라 φ 의 0-등위면
/// (분할 경계)을 진화시켜 정밀 경계를 찾는다. Dim 템플릿으로 2D/3D 를 지원하고 입력 memType 에
/// 따라 Host/GPU 경로가 자동 선택된다.
///
/// ### 공통 부호 규약 (design.md 참조)
/// - φ 는 내부(전경) 음수, 외부 양수(ITK 관례). 내부 지시 = H(-φ).
/// - 초기 마스크(@c uchar, 0 이 아니면 전경)를 @c ImageSignedDistanceTransform 으로 φ 초기화.
/// - 출력 @c labelImage 는 @c uchar 0/1: φ<0 인 화소가 1(전경).
/// - 선택적으로 최종 φ 를 @c Param::outputPhi 로 받는다(@c nullptr 허용).
///
/// ### 반복/재초기화/밴드 규약
/// - @c timeStep=0 이면 CFL 자동 시간스텝(반복마다 재계산, 반복당 변위 ≤ ~0.4 voxel).
///   @c timeStep>0(수동)일 때는 반복당 변위가 0.5 voxel 을 넘지 않도록 사용자가 보장해야 한다.
/// - @c reinitInterval 회마다 φ 를 재초기화한다. 방식은 @c reinitMethod 로 선택:
///   - @c ReinitSdt (기본, 현행): φ 를 부호로 이진화 후 SignedDistanceTransform.
///   - @c ReinitPdeBand (opt-in): Sussman PDE 를 밴드 국소(게이트 |φ₀|≤1.5×밴드폭)로 짝수 회
///     sweep(Jacobi 2-패스, sweep 수 = 짝수화(reinitInterval+2)) 하여 |∇φ|≈1 을 복원한다.
///     이진화를 거치지 않아 zero-crossing 서브복셀 위치가 보존되지만, 밴드 밖 φ 는 동결(stale)
///     되므로 **재초기화 5회마다 1회는 full-SDT 로 폴백**하는 하이브리드로 동작한다(이진화
///     빈도가 1/5 로 감소). @c ReinitPdeBand && @c reinitInterval=0 은 자기모순 → 예외.
///     @c narrowBandWidth=0(자동 밴드)과의 조합은 정상 동작이다.
/// - narrow band: @c narrowBandWidth voxel 폭 안(|φ| ≤ band)만 갱신한다. 0 이면 자동
///   (@c ceil(0.5·reinitInterval)+3). @c reinitInterval=0 이고 @c narrowBandWidth=0 이면 순수
///   dense 진화(장기 실행 시 φ 왜곡 가능 — 경고. 단 @c distanceRegWeight>0(DRLSE)을 켜면
///   재초기화 없이도 계면 근처 |∇φ|≈1 이 유지되어 이 왜곡이 해소된다).
/// - **DRLSE 거리 정칙화** (@c distanceRegWeight = μ_r, 0=off): Li(2010) double-well 포텐셜의
///   정칙화 항 μ_r·div(d_p(|∇φ|)∇φ) 를 δ 게이팅과 무관하게 전역 가산해, 재초기화 없이 φ 를
///   SDF 근처로 유지한다(dense 전용 — 재초기화 대체). @c distanceRegWeight>0 과
///   @c reinitInterval>0 의 조합은 **미지원** → 예외: DRLSE 는 계면에서 먼 곳의 |φ| 를
///   평탄화(d_p 의 원거리 확산)하므로 |φ| 기반 밴드 게이트가 무의미해진다.
///   안정성: auto-dt(@c timeStep=0)는 μ_r 상한 @c dt ≤ 1/(2·μ_r·Σᵢ1/hᵢ²) 을 자동 적용한다.
///   수동 @c timeStep>0 은 사용자가 μ_r·Δt ≤ 1/(2·Σᵢ1/hᵢ²) 을 보장해야 한다.
///   권장 μ_r = 0.04~0.2 (auto-dt 전제, **정규화 영상 기준**). Chan-Vese 에서는 데이터 항이
///   (I−c)² 스케일이므로 @c mu 와 동일하게 μ_r ≈ (0.04~0.2)×(강도범위)² 로 키워야 실효
///   (예: 강도 0~200 영상이면 μ_r ≈ 수백~수천. design.md 5.4 스윕 실측 참조).
///   자기모순 방지 검증: (1) @c reinitInterval=0 && @c narrowBandWidth>0 → 예외,
///   (2) 사용자 지정 밴드 < 0.5·reinitInterval+2 → 예외.
/// - 소멸/포화: 전경(φ<0) 화소 수가 0 또는 전체가 되면 조기 종료하고 그 상태를 정상 반환한다.
///   초기 마스크가 비었거나(전경 0) 전체 전경이면 예외 없이 **즉시 종료**하며, 그 상태 그대로
///   labelImage(전부 0 / 전부 1)를 기록해 정상 반환한다.
/// - @c rmsThreshold 의 단위는 **voxel/iteration**(밴드 내 RMS(Δt·dφ)를 최소 spacing 으로
///   정규화한 무차원 값)이다. spacing 과 무관하게 같은 의미를 갖는다.
///
/// ### GPU 경로의 판정 주기·오류 보고 (성능 구조)
/// - GPU 경로는 반복 커널을 비동기로 배치하고, 수렴(RMS)·무동작·소멸/포화 판정과
///   동기화/판독을 **@c reinitInterval 동주기**(dense 모드는 16 반복 폴백)로만 수행한다.
///   따라서 @c rmsThreshold>0 의 수렴 감지가 최대 주기−1 반복 지연될 수 있다(추가 반복은
///   평형 부근의 미세 진동으로, 최종 결과는 host 와 동등 — parity 테스트 기준).
/// - 같은 이유로 GPU 커널의 비동기 오류는 발생 반복이 아니라 **다음 주기 판독 시점**의
///   동기화에서 예외로 보고된다(보고 지연 최대 주기 반복, 예외 형태는 동일).
///
/// ### 입출력 제약
/// - 모든 영상은 크기/메모리타입/디바이스가 일치해야 하고, 입력 버퍼와 출력을 공유(inplace)할 수 없다.

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalEnum
	/// @brief	Level Set φ 재초기화 방식.
	enum LevelSetReinitMethod
	{
		ReinitSdt,		///< 이진화 + SignedDistanceTransform (기본, 현행).
		ReinitPdeBand,	///< Sussman PDE 밴드 국소 재초기화 + 주기적(5회마다) full-SDT 하이브리드.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Geodesic Active Contour(Caselles 1997) Level Set 분할.
	///
	/// 에지 기반. 속도영상 @c g (에지에서 0 에 가까운 [0,1] 영상)와 초기 마스크를 받아, 경계를
	/// 에지로 끌어당긴다. 갱신식:
	/// @code
	/// dφ/dt = -g·prop·|∇φ|_godunov + g·curv·κ·|∇φ|_central + adv·(∇g·∇φ)_upwind
	/// @endcode
	/// @c prop>0 은 팽창, curvature 는 정칙화(경계를 매끄럽게/수축), advection 은 −∇g 방향으로 에지에
	/// 잠근다. ∇g 는 커널/루프 내에서 g 의 중앙차분(spacing 반영)으로 즉석 계산한다(3D gradient 영상
	/// 3배 메모리 회피).
	///
	/// ### @c g 생성 레시피 (권장 — ITK 비교 테스트가 이 레시피 그대로 사용)
	/// @code
	/// auto blurred = rgImageGaussianBlur(image.get(), sigma);            // GaussianBlur(σ)
	/// auto gm      = rgImageGradientMagnitude(blurred.get());            // GradientMagnitude
	/// // Sigmoid 감소 매핑(outputMin=1, outputMax=0): GM ∈ [gmMin, gmMax] → g ∈ [1..0]
	/// auto g       = rgImageSigmoid(gm.get(), gmMin, gmMax, 1.0f, 0.0f);
	/// @endcode
	///
	/// @tparam	Dim	영상 차원(2 또는 3).
	template <uint Dim>
	class RIGELANALYSIS_API ImageGeodesicActiveContourLevelSet
	{
	public:
		/// @brief GAC 파라미터.
		struct Param
		{
			uint maxIterations = 500;					///< 최대 반복 수. 0 이면 φ 초기화만 수행.
			float rmsThreshold = 0.02f;					///< RMS 수렴 임계(voxel/iteration, spacing 정규화). 0 이면 수렴 판정 생략.
			float timeStep = 0.0f;						///< 시간 스텝. 0 이면 CFL 자동.
			uint reinitInterval = 10;					///< 재초기화 주기(반복). 0 이면 재초기화 없음.
			LevelSetReinitMethod reinitMethod = ReinitSdt;	///< 재초기화 방식(파일 상단 규약 참조). PdeBand 는 reinitInterval>0 필요.
			uint narrowBandWidth = 0;					///< narrow band 폭(voxel). 0 이면 자동.
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);	///< voxel 간격.
			float propagationWeight = 1.0f;				///< 팽창(balloon) 가중. >0 팽창, <0 수축.
			float curvatureWeight = 1.0f;				///< 곡률(정칙화) 가중.
			float advectionWeight = 1.0f;				///< advection(에지 잠금) 가중.
			Image<float, Dim>* outputPhi = nullptr;		///< (선택) 최종 φ 출력. nullptr 허용.
			/// DRLSE 거리 정칙화 μ_r(0=off). dense(reinitInterval=0) 전용 — 파일 상단 규약 참조.
			/// 주의: 현 GAC 정식화(전역 작용, δ 게이팅 없음)는 dense 모드 자체가 부적합해
			/// GAC+DRLSE 조합의 실효가 제한적이다(design.md 5.4, δ 게이팅 재정식화는 후속).
			float distanceRegWeight = 0.0f;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	GAC level set 분할을 수행한다.
		/// @param 		   	featureImage	속도영상 g(@c float, 에지에서 낮은 [0,1] 권장).
		/// @param 		   	initialMask 	초기 마스크(@c uchar, 0 이 아니면 전경).
		/// @param [in,out]	labelImage  	출력 라벨(@c uchar 0/1). 크기/메모리타입/디바이스 일치 필요.
		/// @param 		   	param       	파라미터.
		static void execute(
			Image<float, Dim>* featureImage,
			Image<uchar, Dim>* initialMask,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Chan-Vese(2001) region 기반 Level Set 분할.
	///
	/// 영역 기반(에지 불필요). 내부/외부 평균 c1/c2 로 piecewise-constant 근사 오차를 최소화한다.
	/// 약한 경계·노이즈에 강하다. 갱신식:
	/// @code
	/// dφ/dt = δ_eps(φ)·[ μ·κ + ν + λ1(I-c1)² − λ2(I-c2)² ]
	/// @endcode
	/// c1(내부=H(-φ) 가중 평균) / c2(외부) 는 매 반복 전체 영상을 스캔해 갱신한다.
	///
	/// @note @c mu(길이 항)는 fidelity 항 @c (I-c)² 의 강도² 스케일과 균형을 이루어야 한다. 기본값
	///       0.2 는 화소값 범위가 대략 [0,1]~[0,수백] 인 경우를 가정한다. 큰 강도범위(예: 12bit CT)
	///       에서는 @c mu 를 강도² 스케일에 맞게 키워야 곡률 정칙화가 유효하다. design.md 각주 참조.
	///
	/// @tparam	TImage	입력 영상 화소 타입(uchar/short/unsigned short/unsigned int/int/float).
	/// @tparam	Dim   	영상 차원(2 또는 3).
	template <typename TImage, uint Dim>
	class RIGELANALYSIS_API ImageChanVeseLevelSet
	{
	public:
		/// @brief Chan-Vese 파라미터.
		struct Param
		{
			uint maxIterations = 500;					///< 최대 반복 수. 0 이면 φ 초기화만 수행.
			float rmsThreshold = 0.02f;					///< RMS 수렴 임계(voxel/iteration, spacing 정규화). 0 이면 수렴 판정 생략.
			float timeStep = 0.0f;						///< 시간 스텝. 0 이면 CFL 자동.
			uint reinitInterval = 10;					///< 재초기화 주기(반복). 0 이면 재초기화 없음.
			LevelSetReinitMethod reinitMethod = ReinitSdt;	///< 재초기화 방식(파일 상단 규약 참조). PdeBand 는 reinitInterval>0 필요.
			uint narrowBandWidth = 0;					///< narrow band 폭(voxel). 0 이면 자동.
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);	///< voxel 간격.
			float lambda1 = 1.0f;						///< 내부 fidelity 가중.
			float lambda2 = 1.0f;						///< 외부 fidelity 가중.
			float mu = 0.2f;							///< 길이(곡률 정칙화) 가중. 강도² 스케일 균형값.
			float nu = 0.0f;							///< 면적 가중.
			float epsilon = 1.5f;						///< smoothed Heaviside/Dirac 폭(voxel).
			Image<float, Dim>* outputPhi = nullptr;		///< (선택) 최종 φ 출력. nullptr 허용.
			float distanceRegWeight = 0.0f;				///< DRLSE 거리 정칙화 μ_r(0=off). dense(reinitInterval=0) 전용 — 파일 상단 규약 참조.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Chan-Vese level set 분할을 수행한다.
		/// @param 		   	image      	원 영상.
		/// @param 		   	initialMask	초기 마스크(@c uchar, 0 이 아니면 전경).
		/// @param [in,out]	labelImage 	출력 라벨(@c uchar 0/1).
		/// @param 		   	param      	파라미터.
		static void execute(
			Image<TImage, Dim>* image,
			Image<uchar, Dim>* initialMask,
			Image<uchar, Dim>* labelImage,
			const Param& param);
	};
}

/// @ingroup AnalFunction
/// @brief GAC level set 을 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageGeodesicActiveContourLevelSet
template <uint Dim>
inline void rgImageGeodesicActiveContourLevelSet(
	rg::Image<float, Dim>* featureImage,
	rg::Image<uchar, Dim>* initialMask,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageGeodesicActiveContourLevelSet<Dim>::Param& param)
{
	rg::ImageGeodesicActiveContourLevelSet<Dim>::execute(featureImage, initialMask, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief GAC level set 을 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageGeodesicActiveContourLevelSet
template <uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageGeodesicActiveContourLevelSet(
	rg::Image<float, Dim>* featureImage,
	rg::Image<uchar, Dim>* initialMask,
	const typename rg::ImageGeodesicActiveContourLevelSet<Dim>::Param& param)
{
	if (featureImage == nullptr || initialMask == nullptr)
		throw std::invalid_argument("rgImageGeodesicActiveContourLevelSet input is null.");

	auto output = rg::Image<uchar, Dim>::New(featureImage->getMemType(), featureImage->getImageInfo(), featureImage->getDeviceID());
	rg::ImageGeodesicActiveContourLevelSet<Dim>::execute(featureImage, initialMask, output.get(), param);
	return output;
}

/// @ingroup AnalFunction
/// @brief Chan-Vese level set 을 수행해 결과를 @p labelImage 에 기록한다. @see rg::ImageChanVeseLevelSet
template <typename TImage, uint Dim>
inline void rgImageChanVeseLevelSet(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* initialMask,
	rg::Image<uchar, Dim>* labelImage,
	const typename rg::ImageChanVeseLevelSet<TImage, Dim>::Param& param)
{
	rg::ImageChanVeseLevelSet<TImage, Dim>::execute(image, initialMask, labelImage, param);
}

/// @ingroup AnalFunction
/// @brief Chan-Vese level set 을 수행해 라벨 영상을 새로 할당해 반환한다. @see rg::ImageChanVeseLevelSet
template <typename TImage, uint Dim>
inline typename rg::Image<uchar, Dim>::Pointer rgImageChanVeseLevelSet(
	rg::Image<TImage, Dim>* image,
	rg::Image<uchar, Dim>* initialMask,
	const typename rg::ImageChanVeseLevelSet<TImage, Dim>::Param& param)
{
	if (image == nullptr || initialMask == nullptr)
		throw std::invalid_argument("rgImageChanVeseLevelSet input is null.");

	auto output = rg::Image<uchar, Dim>::New(image->getMemType(), image->getImageInfo(), image->getDeviceID());
	rg::ImageChanVeseLevelSet<TImage, Dim>::execute(image, initialMask, output.get(), param);
	return output;
}
