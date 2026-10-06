#pragma once
#include "RgAnalysisDef.h"
#include <stdexcept>
#include <vector>

///-------------------------------------------------------------------------------------------------
/// @file	RigelAnalysis\RgSnakeActiveContour.h
/// @brief	Snake (Kass 1988) parametric active contour — 닫힌 곡선, host 전용.

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Snake(Kass 1988) 파라메트릭 능동 윤곽 — 닫힌 곡선(closed contour), host 전용.
	///
	/// 외력장 @c forceField (GVF 권장 — @see rg::ImageGradientVectorFlow, 또는 ∇(에지맵))을 받아
	/// 초기 폴리곤을 semi-implicit 반복으로 진화시킨다:
	/// @code
	/// (γI + A)·x_new = γ·x_prev + κ·F_ext(x_prev) + balloon·n_out(x_prev)
	/// @endcode
	/// A = 내부 에너지(α 탄성 + β 강성)의 순환 오대각 행렬. (γI+A)⁻¹ 를 시작 시 1회 계산하고
	/// 반복당 O(N²) matvec 로 푼다(Kass 원저 방식 — 재샘플이 점 수 N 을 유지하므로 재사용 가능).
	/// dense 역행렬(구성 O(N³)/메모리 O(N²)) 특성상 **점 수 상한 = 4096**(초과 시 예외).
	///
	/// ### 규약
	/// - **좌표계: 픽셀 공간 전제.** @c forceField 의 벡터는 픽셀 단위 좌표에서의 힘으로
	///   해석된다. **GVF·Snake 조합 시 GVF 를 @c spacing=1(픽셀 단위)로 계산**하라.
	/// - **balloon 규약**: 점 순서(시계/반시계)는 signed area 로 내부 정규화되며,
	///   **@c balloon>0 = 팽창(바깥 방향)** 으로 고정이다.
	/// - 외력 샘플링: bilinear 보간, 영상 경계 밖은 경계 clamp.
	/// - 재샘플: @c resampleInterval 반복마다 호길이 균등 재샘플(N 유지, 0=off).
	///   재샘플 직후 @c x_prev = 재샘플 좌표(관성 항의 연속성 규약).
	/// - 수렴: 반복당 평균 이동(px)이 @c convergenceThreshold 미만이면 조기 종료(0=생략).
	///
	/// @par 예제 (GVF 조합 레시피)
	/// @code
	/// auto force = rgImageGradientVectorFlow(edgeMap.get()); // spacing=1, 에지맵 [0,1]
	/// std::vector<RgPoint2f> init = ...;                     // 초기 폴리곤(≥5점)
	/// std::vector<RgPoint2f> result;
	/// rg::SnakeActiveContour::Param p;
	/// p.alpha = 0.1f; p.beta = 0.1f; p.kappa = 2.0f;
	/// rg::SnakeActiveContour::execute(force.get(), init, result, p);
	/// @endcode
	class RIGELANALYSIS_API SnakeActiveContour
	{
	public:
		/// @brief Snake 파라미터.
		struct Param
		{
			float alpha = 0.1f;					///< 탄성(1차 미분) 가중 — 곡선 수축/균등화.
			float beta = 0.1f;					///< 강성(2차 미분) 가중 — 굽힘 억제.
			float gamma = 1.0f;					///< 시간 스텝 역수(관성). >0 필수.
			float kappa = 1.0f;					///< 외력 가중.
			float balloon = 0.0f;				///< 풍선력. >0 = 팽창(바깥), <0 = 수축. 0 = off.
			uint iterations = 200;				///< 최대 반복.
			float convergenceThreshold = 0.0f;	///< 반복당 평균 이동(px) 수렴 임계. 0 = 생략.
			uint resampleInterval = 10;			///< 호길이 균등 재샘플 주기(반복). 0 = off.
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Snake 를 수행한다.
		/// @param 		forceField	외력장(@c Vector<float,2> 2D, host 메모리 필수).
		/// @param 		initialContour	초기 폴리곤(닫힌 곡선으로 해석, 점 ≥5).
		/// @param [out]	outContour	최종 폴리곤(점 수 = 입력과 동일).
		/// @param 		param     	파라미터.
		static void execute(
			Image<Vector<float, 2>, 2>* forceField,
			const std::vector<RgPoint2f>& initialContour,
			std::vector<RgPoint2f>& outContour,
			const Param& param);
	};
}

/// @ingroup AnalFunction
/// @brief Snake 를 수행해 최종 폴리곤을 반환한다. @see rg::SnakeActiveContour
inline std::vector<RgPoint2f> rgSnakeActiveContour(
	rg::Image<rg::Vector<float, 2>, 2>* forceField,
	const std::vector<RgPoint2f>& initialContour,
	const rg::SnakeActiveContour::Param& param)
{
	std::vector<RgPoint2f> out;
	rg::SnakeActiveContour::execute(forceField, initialContour, out, param);
	return out;
}
