#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgStream.h"
#include "RgAutoJitterCorrectionResult.h"
#include "RgAutoJitterDiagnostics.h"
#include <vector>

// =================================================================================================
// AutoJitterCorrection — 각도 의존(동적) 궤적 보정
//
//   목적: 스캔 중 설비의 미세한 흔들림(기계적 불안정·초점 이동·열변형)으로 뷰(투영 각도)마다
//   달라지는 ProjectionOffsetX/Y 잔차를 추정해 보정 geometry 를 만든다.
//
//   기본 동작(무설정 사용 전제 — 기본값만으로 권장 구성):
//     - 재구성과 뷰별 재투영 정합을 반복해 per-view X/Y 잔차를 직접 추정한다.
//     - 저주파 성분 재탐색으로 정밀화한다(기본 on).
//     - 채택 게이트: 보정이 화질을 개선할 때만 반영하고, 아니면 원본 geometry 를 그대로
//       돌려준다(최소한 나빠지지 않음을 보장).
//
//   사용 예시:
//     auto jc = rg::rad::AutoJitterCorrection<float>::New();
//     jc->setComputationDevices(devs);
//     jc->setGeometry(geometry);            // 정적 보정(AutoAlignment)이 반영된 geometry 권장
//     jc->setTransmittanceStack(stack);
//     auto result = jc->execute(stopEvent);
//     auto corrected = result->createGeometry();   // 게이트 기각 시 base 와 동일(무손상)
//
//   AutoAlignment(정적, 뷰 공통 ProjectionOffsetX + InplaneRotation)와의 관계:
//     정적 보정은 전 뷰 공통 오프셋을, 동적 보정은 뷰마다 달라지는 잔차를 다룬다.
//     Y 의 전 뷰 평균 성분은 볼륨 z-이동과 등가라 관측 불가여서 zero-mean 으로 고정한다.
//
//   [#480] 실측으로 기본값 최적이 확정된 튜닝 노브(fine bin/고역통과/기각 창/측정 스트라이드/
//   viewStride 등)는 공개 인터페이스에서 제거했다 — 내부(impl/InternalMayoAlign::Params)에는
//   옵션으로 보존되며 기본값으로 고정 실행된다. 값과 근거는 .cpp 의 impl 구조체 주석 참조.
//
//   [#537 실험 표면 — **임시**] 아래 "실험 조합" 절(setFeaturePatchRadius / setLowFreqSeed /
//   setAReconSeed*)은 위 #480 공개 표면 최소화 규약의 **명시적 예외**다. 저주파 시드와 패치 반경의
//   조합을 외부에서 바꿔 가며 실측하기 위한 것이며, **실험이 끝나고 제품화 판단이 서면 정리(제거
//   또는 내부 고정) 대상**이다. 제품 기본 경로는 이 setter 를 하나도 부르지 않은 상태이고, 그때
//   동작·로그가 종전과 완전히 같다.
// =================================================================================================

namespace rg
{
	namespace rad
	{
		struct FDKParameter;   // RgInternalFDK.h

		/// @brief [#537 실험 표면] 특징점 patch 반경의 **검증된 값**(단위: 정합 입력 영상 픽셀).
		///        0 = 미설정(매처 기본 8 그대로). 이 셋 밖의 값은 실측에서 확인된 적이 없다 —
		///        특히 24 는 볼 피치를 넘겨 이웃 볼이 한 패치에 들어오면서 악화됐다.
		enum : uint
		{
			kJitterPatchRadiusDefault = 0,
			kJitterPatchRadius8 = 8,
			kJitterPatchRadius12 = 12,
			kJitterPatchRadius16 = 16,
		};

		/// @brief [#537 실험 표면] 패치 반경 입력 검증. 검증된 집합 {0(미설정), 8, 12, 16} 이 아니면
		///        기본(0 = 매처 기본)으로 클램프하고 outClamped=true 를 돌려준다(호출부가 경고 로그).
		///        헤더 inline 인 이유는 단위테스트가 공개 표면 없이 이 규칙만 고정할 수 있게 하려는 것.
		inline uint clampJitterFeaturePatchRadius(uint val, bool& outClamped)
		{
			outClamped = false;
			if (kJitterPatchRadiusDefault == val || kJitterPatchRadius8 == val
			    || kJitterPatchRadius12 == val || kJitterPatchRadius16 == val)
				return val;
			outClamped = true;
			return kJitterPatchRadiusDefault;
		}

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	T	Internal pixel type (float).
		///
		/// @brief	CT 동적 geometry jitter 보정.
		///			transmittance projection stack + nominal geometry 로부터, 뷰(투영 각도)마다 변하는
		///			ProjectionOffsetX/Y 잔차를 per-view 로 추정한다.
		///			결과는 보정이 반영된 geometry(AutoJitterCorrectionResult)로 반환된다.
		template <typename T>
		class RIGELRADEX_API AutoJitterCorrection : public Object
		{
		public:
			using Self = AutoJitterCorrection;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoJitterCorrection);
			rgNewMacro(Self);

		public:
			virtual ~AutoJitterCorrection();

			// ---- 공통 입력 ----
			void setComputationDevices(ComputationDevicesPtr val);
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setTransmittanceStack(rg::Image<ushort, 3>* val);
			// 재구성 scan 파라미터(ShortScan/OffsetScan/LocalScan/Truncation 등). 기본 LocalScan on + trunc 1.0.
			void setFDKParameter(const FDKParameter& val);

			// ---- 재투영 정렬 ----
			/// @brief coarse 재구성↔등록 반복의 **총 횟수**. **기본 4**. 매 반복은 직전까지의
			///        X/Y 추정을 반영해 재구성하고 잔차를 재측정한다(좌표하강). 정밀도는 반복에
			///        따라 향상되나 비용이 비례하며, 기본값 초과는 자기누설 누적으로 오히려
			///        악화된다(실측 확정). 줄이면 비용 우선(2 = 구 단일 패스 수준).
			///        (구 setReprojectionIterations × setOuterIterations 는 총 곱만 의미가 있음이
			///        전수 실측으로 확정되어 #480 에서 이 하나로 병합.)
			void setNumOfIterations(int val);

			/// @brief 선명도-참조 저주파 X/Y 재탐색 — **기본 on**. 재투영 정합만으로는 회수하기 어려운
			///        저주파·저차 성분을, 파이프라인 종료 후 최종 geometry 위에서 재구성 선명도를
			///        기준으로 추가 탐색해 정밀화한다. 결과 진폭이 물리적으로 타당한 범위를 벗어나면
			///        재탐색 전체를 기각한다(원상 유지). 비용이 커서 비용 우선 시 off 로 둘 수 있다.
			void setLowFreqRefine(bool val);

			/// @brief [진단] Tier-3 영상 덤프 목적지 — 진단 수집(setDiagnosticLevel != Off)과 함께
			///        설정하면 step별 재구성 중앙 슬라이스(+옵션 투영 쌍)를 raw 로 저장한다.
			///        빈 문자열(기본) 또는 level Off 면 무동작. 파일 경로는 진단 데이터
			///        (AutoJitterDiagnostics)에 상대 경로로 기록된다.
			void setDebugDumpDir(const rg::String& val);

			/// @brief [진단] 수집 수준 — 기본 Off(제품 경로 오버헤드 0). Trace = step별 누적 곡선/
			///        focus/뷰별 등록 통계, TraceWithMatches = Trace + per-feature 매치(용량 큼).
			///        산출물은 execute 후 getDiagnostics() 로 받고 rgSerialize 로 XML/JSON 저장한다.
			void setDiagnosticLevel(JitterDiagnosticLevel val);

			/// @brief [진단] Tier-3 투영 쌍(fixed/moving) 덤프 뷰 간격 — 0(기본) = off.
			///        setDebugDumpDir + Trace 이상일 때만 동작한다(뷰마다 host 복사 비용 — opt-in).
			void setDiagnosticProjectionDumpStride(int val);

			/// @brief [진단] 투영 쌍 덤프를 **마지막 재투영 step** 으로 제한한다 — 기본 false(전 step).
			///        촘촘한 stride 로 덤프할 때 용량을 줄이는 opt-in 이다. 재구성 슬라이스 덤프는
			///        step 추세 관찰용이라 이 옵션과 무관하게 계속 남는다. 재투영이 stop 으로 조기
			///        종료되면 투영 쌍이 한 장도 남지 않을 수 있다.
			void setDiagnosticProjectionDumpLastStepOnly(bool val);

			/// @brief [진단] 마지막 execute 의 진단 데이터 — setDiagnosticLevel 이 Off 면 nullptr.
			///        조기 stop 으로 중단된 실행도 그 시점까지의 완료 step 이 담긴다.
			AutoJitterDiagnosticsPtr getDiagnostics() const;

			/// @brief 채택 게이트(기본 on). 탐색 종료 후 보정 geometry 로 재구성해 전역 화질을 원본과
			///        비교, **의미 있는 개선이 없으면** 보정을 기각하고 무보정으로 반환한다
			///        ("최소한 나빠지지 않음" 보장). 동률이나 무시할 만큼 작은 개선도 기각한다 —
			///        지터가 없는 스캔에서 정합의 자기일관성이 만들어 낸 가짜 보정이 아주 작은
			///        화질 개선으로 통과하는 것을 막기 위한 규약이다.
			void setAcceptanceGate(bool val);

			/// @brief 뷰단위 성분 기반 적응형 처치(스무딩 + fine 반복) — **기본 on**. 추정된 per-view X/Y
			///        곡선의 뷰단위 고주파를 두 방식으로 정제하는 우산 플래그다. 공통 판별식은 축별 고주파
			///        HF = std(곡선 − 15-창 이동평균)이 측정 바닥(0.2px × 검출기 pitch × 유효 fine bin)의
			///        2배를 넘는지이며, 발동 조건(축 결합 방식)과 효과는 처치별로 다르다.
			///        (1) 적응형 fine 반복[#439]: coarse 정렬 종료 후 판별해 late fine 반복을 2 로 승격한다.
			///            **양축 모두** 2배를 넘어야 발동한다(AND) — 잡음은 축을 가리지 않아 양축 동반 상승이
			///            잡음 지문이고, 단축만 상승하면 그 축의 실재 지터라 fine2 가 유해할 수 있어 제외한다.
			///            대상은 저SNR 한정이 아니라 양축에 잡음이 걸친 데이터 전반이다 — 저SNR(H3)에서는 잡음을
			///            정제해 품질을 회수하고, 신호 지배라도 양축 잡음이 크면 함께 발동한다(이때 fine2 는
			///            품질 중립이고 시간 비용만 든다).
			///        (2) 적응형 스무딩[#416]: 초저SNR 한정 처치다. 축별로 독립 판별한다(한 축이라도 넘으면 그
			///            축을 처치). lfx 반영 후 최종 곡선의 발동 축에 창 후보
			///            {61, 121}(뷰가 적으면 축소)의 이동평균을 적용하고, 게이트와 같은 전역 focus 로
			///            채점해 원본 이상(동률 허용)인 최고 focus 후보만 채택한다(화질 손상 방어).
			///        뷰단위 성분이 조용한 데이터는 둘 다 미발동해 비용 0(재구성/추가 반복 없음). 비용 우선
			///        시 off 로 둘 수 있다.
			void setAdaptiveSmoothing(bool val);

			// =========================================================================================
			// ---- [#537] 실험 조합 표면 (**임시 — 제품화 시점에 정리 대상**) ----
			// 클래스 상단 주석의 예외 조항 참조. 아무것도 부르지 않으면 동작·로그가 종전과 같다.
			// =========================================================================================

			/// @brief 특징점 patch 반경 [정합 입력 영상 px]. **기본 0 = 매처 기본(8) — 제품 경로 무변경.**
			///        받는 값은 검증된 {8, 12, 16} 뿐이고, 그 밖(예: 24)은 기본으로 클램프 + 경고 로그다.
			///
			///        실측(왜 승격하지 않는가):
			///          - **공칭 경로(시드 없음)** 에서는 12 가 전 데이터 무회귀 + 소폭 개선이었다
			///            (Oblique 0.168→0.143, tvh0.2 0.272→0.266, hx3 0.474→0.484,
			///             12high 0.952→0.917, 제품 게이트 PASS).
			///          - **그러나 시드 + LF 보호 경로에서는 8 이 이긴다**(12high 0.246 vs 0.377).
			///            패치를 키워 얻던 이득의 정체가 "정련이 저주파를 되끌어가는 것의 완화" 였는데,
			///            LF 보호(deltaLfCut)가 그 병 자체를 없애면 큰 조리개의 부작용(이웃 층 혼합)만 남는다.
			///          - 최적 반경은 지터 진폭이 아니라 **볼 피치**에 종속된다(coarse 42px 기준 0.6~0.8배).
			///            그래서 데이터마다 달라질 수 있고, 지금 기본값을 바꾸지 않는다.
			///        env JITTER_FP_PATCHR 보다 이 setter 가 우선한다(둘 다 있으면 어느 쪽이 이겼는지 로그).
			void setFeaturePatchRadius(uint val);

			/// @brief 저주파 시드 곡선을 **외부에서 직접 주입**한다 — per-view ProjectionOffsetX 잔차 [mm],
			///        base geometry 위에 더해지는 델타 규약(추정 결과와 같은 좌표계)이다.
			///        길이가 뷰 수와 다르면 거부하고 경고 로그를 남긴다(무주입으로 진행).
			///        빈 벡터를 주면 주입을 해제한다.
			///
			///        주입된 곡선은 내부 시더 산출물과 **완전히 같은 규약**을 탄다(경로를 공유한다):
			///        accX 에 더해지고, 정련 증분의 저주파 절단(setLowFreqSeedProtectHarmonic)이 자동
			///        결선되며, 적응 스무딩·고주파 판별은 시드를 뺀 곡선으로 하고, 채택 게이트의 기준은
			///        nominal 그대로다(= 시드도 채점 대상이라 기각되면 시드도 함께 사라진다).
			///        내부 시더(setAReconSeedEnabled)와 동시에 지정되면 **이 외부 곡선이 우선**한다.
			void setLowFreqSeed(const std::vector<float>& perViewOffsetXmm);

			/// @brief 시드 보호 대역 K — 정련 증분에서 조화 k<=K 를 제거해 시드가 쥔 저주파를 되끌지
			///        못하게 한다. **기본 8.** 보호 대역과 시드의 대역이 **일치할 때만** 성립한다
			///        (12high 실측: K=8 → 0.246, K=4 → 0.457 로 악화). 내부 시더는 자기 사영 대역을
			///        자동으로 쓰므로 이 값은 **외부 주입 곡선용**이다 — 주입 곡선의 대역을 알 수 없어
			///        내부 시더와 같은 기본값(k=2..8 사영에 대응하는 8)을 쓴다. 1..16 밖은 무시된다.
			void setLowFreqSeedProtectHarmonic(int val);

			/// @brief 내부 A-recon 저주파 시더 사용 여부 — **기본 off**. 켜더라도 아래 볼륨 박스를
			///        지정하지 않으면 시드를 만들지 않는다(자동 검출값은 제안으로 로그만 남긴다).
			///        박스 민감도가 커서 자동화가 미해결이기 때문이다(상세 근거는 내부 헤더).
			///        env JITTER_ARECON_SEED 보다 이 setter 가 우선한다.
			void setAReconSeedEnabled(bool val);

			/// @brief 내부 A-recon 시더의 재구성 볼륨 박스. zHalfMm <= 0 또는 xyScale <= 0 이면
			///        미지정으로 되돌린다(= 시드 미적용).
			///        @param zCenterMm 박스 z 중심 [mm] — **절대 z** 다(FOV z 중심 기준 오프셋이 아니다).
			///        @param zHalfMm   박스 z 반폭 [mm].
			///        @param xyScale   기준 재구성 FOV 반폭 대비 XY 확장 배수.
			///        12Layer High 검증값: (0.075, 0.4, 7).
			///        env JITTER_ARECON_ZC/ZHALF/XYSCALE 보다 이 setter 가 우선한다.
			void setAReconSeedVolumeBox(double zCenterMm, double zHalfMm, double xyScale);

			/// @brief 내부 A-recon 시더가 Y 도 함께 추정할지 — **기본 off**(X 전용). 실험용이며 추정된
			///        Y 는 파이프라인에 주입되지 않는다(내부 정합과 진단 CSV 에만 쓰인다).
			///        env JITTER_ARECON_Y 보다 이 setter 가 우선한다.
			void setAReconSeedEstimateY(bool val);

		public:
			AutoJitterCorrectionResultPtr execute(Win32Event& stopEvent);

			RgSignal<void(const rg::String& step, const float&)>& progressEvent();

		protected:
			AutoJitterCorrection();
			AutoJitterCorrection(const AutoJitterCorrection& rhs) = delete;
			AutoJitterCorrection& operator=(const AutoJitterCorrection& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;
		};
	}
}
