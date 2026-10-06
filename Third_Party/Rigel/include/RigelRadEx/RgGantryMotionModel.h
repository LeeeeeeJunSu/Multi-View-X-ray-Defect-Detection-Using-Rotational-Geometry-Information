#pragma once
#include <memory>
#include <vector>




namespace rg
{
	namespace rad
	{
		class ThreeDGeometry;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	각도 타임스탬프 컨벤션 (기기 의존 — 실측으로 확인해 설정).
		/// 		전처리 필터 rg::GantryAngleStamp(RigelRad/RgGantryMotionDeblur.h)와 동일한 의미이다.
		/// 		- MidExposure : GantryAngle 이 프레임 적분 구간의 중심 각도 (기본값)
		/// 		- StartOfFrame: GantryAngle 이 적분 시작 각도 → 적분 구간은 [θ, θ+Δθ·duty]
		enum class GantryAngleStamp
		{
			MidExposure,
			StartOfFrame,
		};



		struct GantryMotionModel;
		using GantryMotionModelPtr = std::shared_ptr<GantryMotionModel>;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	MBIR gantry motion(프레임 적분 중 회전) raylet forward model (Tilley 2018).
		///
		/// 연속회전 스캔에서 프레임 적분 시간 동안 갠트리가 Δθ_i·dutyCycle 만큼 회전하며 생기는
		/// view 방향 블러를, view 당 J 개 서브각도 FP 의 intensity 평균으로 모델링한다:
		///
		///   ψ_ij = θ_i + Δθ_i·duty·((j+0.5)/J − 0.5)   (MidExposure — 스탬프가 적분 중심)
		///   ψ_ij = θ_i + Δθ_i·duty·(j+0.5)/J           (StartOfFrame — 적분 구간 [θ_i, θ_i+Δθ_i·duty])
		///
		/// Δθ_i 는 부호 있는 인접 GantryAngle 순환 차분(@ref computeSignedViewAngularGaps)이다.
		/// subSamples(J) ≤ 1 이고 MidExposure 이면 identity — MBIR 는 기존 경로를 그대로 쓴다(비트 동일).
		/// (J=1 + StartOfFrame 은 반-적분구간 스탬프 보정이므로 identity 가 아니다.)
		struct RIGELRADEX_API GantryMotionModel
		{
			int					subSamples = 1;								///< view 당 서브각도 수 J (≥ 1)
			double				dutyCycle = 1.0;							///< 적분 duty ∈ (0, 1] (연속 X선 = 1)
			GantryAngleStamp	stamp = GantryAngleStamp::MidExposure;		///< 각도 타임스탬프 컨벤션

			/// subSamples ≤ 1 이고 MidExposure 이면 true — MBIR 는 기존 경로 유지(비트 동일)
			bool isIdentity() const { return subSamples <= 1 && GantryAngleStamp::MidExposure == stamp; }
		};



		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadFunction
		/// @brief	view 별 부호 있는 각도 간격 Δθ_i [deg] 를 계산한다.
		///
		/// 인접 GantryAngle 의 순환 차분을 (−180°, 180°] 로 wrap 하고(360°→0° 이음새에서 부호 반전 방지),
		/// 스캔 전체의 다수 부호로 회전 방향을 확정한 뒤, view 별 간격 크기(내부 view 는 양쪽 평균,
		/// 첫/마지막 view 는 단측)에 부호를 적용해 반환한다. numOfProjections < 2 이면 0 벡터.
		/// @note 다수결 동률은 +1 로 처리한다(pos >= neg). 정확히 절반씩 진동하는 퇴화 기하에서는
		///       부호가 임의(+)가 되지만 크기는 항상 정확하다 — 실스캔에서는 발생하지 않는 경우다.
		RIGELRADEX_API std::vector<float> computeSignedViewAngularGaps(ThreeDGeometry* geometry);
	}
}
