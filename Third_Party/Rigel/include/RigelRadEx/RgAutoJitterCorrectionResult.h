#pragma once
#include "RigelCore/RgObject.h"
#include "RigelRad/RgThreeDGeometry.h"   // GeometryParameter, ThreeDGeometryPtr, RgVec2f
#include <vector>

namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	AutoJitterCorrection 결과 — 각도 의존(per-view) ProjectionOffset 잔차.
		///
		///			AutoAlignment 가 뷰 공통 상수(정적) 오프셋을 추정하는 것과 달리, AutoJitterCorrection 은
		///			뷰마다 다른 drift(mechanical instability / focal spot drift / 열변형)의 X/Y 잔차를
		///			per-view 배열(getPerViewOffsetsX/Y)로 담는다. delta 는 base geometry 의 per-view 값
		///			위에 더해진다(ADD — 기지 오프셋 보존, getViewOffset/createGeometry 가 합산).
		class RIGELRADEX_API AutoJitterCorrectionResult : public Object
		{
		public:
			using Self = AutoJitterCorrectionResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoJitterCorrectionResult);
			rgNewMacro(Self);

		public:
			virtual ~AutoJitterCorrectionResult();

			// ---- 최종 산출물: 보정이 반영된 geometry ----
			/// @brief 보정된 per-view geometry — 전체 원본 뷰에 base 값 + per-view delta ADD.
			ThreeDGeometryPtr createGeometry() const;
			/// @brief 보정된 특정 뷰의 GeometryParameter.
			GeometryParameter getGeometryParameter(uint viewIdx) const;

			/// @brief 특정 원본 뷰의 (offX, offY) 잔차 delta(mm) — 검사/플롯용.
			RgVec2f getViewOffset(uint viewIdx) const;

			/// @brief 재투영 정렬로 추정된 per-view X 잔차(mm, 원본 전 뷰).
			const std::vector<float>& getPerViewOffsetsX() const;

			/// @brief Mayo XY 동시추정(reprojXY)의 per-view Y 잔차(mm, 원본 전 뷰). 측정에서
			///        DC(볼륨 z-이동 등가) + 1-cycle(회전축 tilt 등가) 게이지 성분이 제거된 값이다.
			///        게이트가 기각하면 zero-fill — 최종 뷰별 Y 보정량 = perViewY[i](getViewOffset).
			const std::vector<float>& getPerViewOffsetsY() const;

			// ---- 진단 ----
			/// @brief do-no-harm 게이트에서 보정(X+Y 한 몸, 2-way)이 채택됐는지. false 면
			///        전역 검증에서 개선이 없어 무보정으로 기각된 것.
			///        (구 isTrajectoryAccepted/isPerViewXAccepted — 게이트 2-way 화(#412) 이후
			///         항상 동일값이라 #480 에서 하나로 병합.)
			bool   isAccepted() const;
			/// @brief 재투영 등록의 창(reject window) 기각 뷰 수 — 최종 iteration 기준.
			///        큰 값은 등록이 발산 방향으로 끌렸다는 신호(데이터 품질 진단용).
			int    getNumRejectedViews() const;
			/// @brief 게이트 판단 근거: 전체-뷰 coarse recon 의 전역 focus.
			///        Base = 입력 geometry, Candidate = 추정 보정 후보 f(+XY),
			///        Corrected = 최종 채택 상태(채택 시 Candidate, 기각 시 Base 와 동일).
			///        이 값은 게이트 시점의 focus 다 — 이후 적응형 스무딩 후처리(#416)는 미반영.
			double getGlobalFocusBase() const;
			double getGlobalFocusCandidate() const;
			double getGlobalFocusCorrected() const;
			/// @brief [#577] 저주파 시드(setLowFreqSeedSearch 또는 setLowFreqSeed 주입)가 최종 결과에
			///        실제로 적용됐는지. 옵션 off·시드 미산출·게이트 전면 기각(시드도 함께 소멸)이면
			///        false. UI 표시·진단용이며 기본 경로에서는 항상 false.
			bool   isLowFreqSeedApplied() const;


			// (per-feature 매치 진단은 AutoJitterDiagnostics 로 이동 —
			//  AutoJitterCorrection::setDiagnosticLevel / getDiagnostics 참조.)

			// ---- setter (AutoJitterCorrection 내부에서 채운다) ----
			void setBaseGeometry(ThreeDGeometryPtr val);
			/// @brief 재투영 per-view X 잔차. 크기는 base geometry 뷰 수와 일치해야 한다(불일치 시 예외).
			void setPerViewOffsetsX(const std::vector<float>& val);
			/// @brief 재투영 per-view Y 잔차. 크기는 base geometry 뷰 수와 일치해야 한다(불일치 시 예외).
			void setPerViewOffsetsY(const std::vector<float>& val);
			void setAccepted(bool val);
			void setLowFreqSeedApplied(bool val);
			void setNumRejectedViews(int val);
			void setGlobalFocus(double base, double candidate, double corrected);

		protected:
			AutoJitterCorrectionResult();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		using AutoJitterCorrectionResultPtr = AutoJitterCorrectionResult::Pointer;
	}
}
