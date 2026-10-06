#pragma once
#include <cassert>
#include <functional>

namespace rg
{
	namespace rad
	{
		class ThreeDGeometry;   // 포인터만 보관 — 전방선언으로 충분(Tests 컴파일 표면 최소화)

		// =========================================================================================
		// InternalJitterAcceptanceGate — AutoJitterCorrection [G] do-no-harm 게이트.
		//
		// 재투영 XY 는 등록 오정합 가능성이 있으므로 최종 사용 조건(전체 뷰, stride 1)에서
		// 전역 focus 를 채점해 개선이 있을 때만 채택한다 — "최소한 나빠지지 않음"을 구조적으로
		// 보장하는 장치다. [#412] X/Y 가 한 몸(XY 동시추정, accYPV)인 목표 구조에 맞춰 결정은
		// 2-way(전체 채택 / 전면 기각)다 — 구 5-케이스 프리픽스 사다리(z-grad/cascade/staticX)는
		// #408 에서 해당 경로들이 제거되어 도달 불가였고, 이 클래스에서도 정리했다.
		//
		// [#532] 채택 조건은 "동률 이상"이 아니라 상대 최소 개선 초과다. 무지터 데이터에서 정합의
		// 자기일관성이 매끈한 가짜 곡선을 만들고, 그 곡선이 전역 focus 를 재현되는 수준으로 아주
		// 조금 끌어올려 동률 규약을 통과하는 오채택이 실측됐다. 진폭은 판별축이 못 된다 — 가짜
		// 진폭이 실지터 최소 사례와 같은 크기다. 근거는 kMinRelativeImprovement 주석 참조.
		//
		// 두 단계로 나눈다.
		//   score()  — geometry 를 recon+focus 로 채점(비용 지배: recon 2회).
		//   decide() — 채점 결과만으로 채택을 정하는 **순수 함수**(테스트 가능).
		//
		// [#412] lfx 재채점도 게이트 소관이다(acceptRefine) — lfx(저주파 재탐색)는 게이트 결정
		// **이후** 실행되는 후처리라 score/decide 가 산출물을 보지 못하고, lfx 내부 타일 채점은
		// 게이밍될 수 있다(H3 실측 #411: 내부 mean +8% ↔ 전역 focus 하락·GT gap −39%). 호출부는
		// lfx 적용 후 geometry 를 같은 전역 focus 로 재채점해 acceptRefine 으로 판정한다.
		//
		// 상태 변이는 이 클래스가 하지 않는다. accX/accYPV 클리어와 Result 채널
		// (setAccepted/setGlobalFocus) 반영은 전부 호출부(execute)가 Decision 을 보고 한다.
		//
		// recon 호출 계약: mayoX 가 아니면 xGeom 은 nullptr — score() 진입 시 assert 로 강제해,
		// 리팩터링 중 recon 이 몰래 늘어나는 것을 막는다.
		// =========================================================================================
		class InternalJitterAcceptanceGate
		{
		public:
			struct Flags
			{
				bool gateEnabled = true;   // p->acceptGate
				bool mayoX = false;        // 재투영(Mayo) XY 단계 존재 — 없으면 f(+XY) 는 무의미
			};

			struct ScoreInputs
			{
				ThreeDGeometry* inputGeom = nullptr;   // f(입력)
				ThreeDGeometry* xGeom = nullptr;       // f(+XY) — mayoX 일 때만 (accYPV 포함 rebase)

				// f(입력)을 이미 갖고 있으면 전달해 recon 1회를 아낀다.
				bool   hasBaseFocus = false;
				double baseFocus = 0.0;
			};

			struct Scores
			{
				double gBase = 0, gX = 0;
			};

			struct Decision
			{
				bool   accept = true;   // 보정(X+Y 한 몸) 채택 — 기각 시 호출부가 zero-fill
				double gFinal = 0.0;    // 최종 채택 상태의 focus (게이트 off 는 0)
			};

			/// @brief [#532] 채택에 요구하는 **상대 최소 개선**: (gX − gBase) / gBase 가 이 값을
			///        초과해야 채택한다. 절대 focus 는 데이터마다 스케일이 달라(실측 0.077~0.48)
			///        상대값이 유일하게 비교 가능한 양이다.
			///
			///        값 0.001(0.1%)의 근거 — 현행 기본 구성으로 10 데이터셋 실측(#532):
			///          무지터 오채택 사례(PTI)          0.0198%   ← 막아야 하는 쪽
			///          실지터 최소 사례(BGA, 소진폭)    0.2936%   ← 살려야 하는 쪽
			///        두 군 사이가 15배로 벌어져 있고, 그 창의 기하평균(0.076%)에 가까운 라운드
			///        값을 골랐다(PTI 대비 5배·BGA 대비 2.9배 여유). 나머지 실지터 7종은
			///        1.55~10.48% 로 임계에서 한참 위다.
			///
			///        진폭 하한이 아니라 마진 하한인 이유: PTI 의 가짜 진폭(X 0.058 / Y 0.063mm)이
			///        실지터인 H3 의 진폭(0.055 / 0.061mm)과 사실상 같아 진폭으로는 두 군을 가를 수
			///        없다. 저주파/고주파 비도 같은 이유로 실패한다(가짜 곡선도 저주파 지배).
			///
			///        오채택 마진은 잡음이 아니라 재현된다(PTI 2회 실측 0.01958% / 0.01979%,
			///        BGA 는 비트 동일) — 임계는 잡음 폭이 아니라 두 군의 분리 창이 정한다.
			static constexpr double kMinRelativeImprovement = 0.001;

			/// @brief 전역 focus 채점. focusOf 는 recon+focus 콜백(호출부의 게이트 격자).
			///        게이트 off 면 recon 을 한 번도 하지 않고 g* 전부 0 으로 돌려준다(기존 동작).
			static inline Scores score(const ScoreInputs& in, const Flags& fl,
			                           const std::function<double(ThreeDGeometry*)>& focusOf)
			{
				// 조건부 nullptr 규약 — 위반 시 recon 이 추가로 일어난다는 뜻이다.
				assert(fl.mayoX || nullptr == in.xGeom);

				Scores s;
				if (false == fl.gateEnabled)
					return s;

				// f(입력): 탐색 recon 재사용 가능하면 그대로, 그 외 재구성.
				s.gBase = in.hasBaseFocus ? in.baseFocus : focusOf(in.inputGeom);
				// f(+XY): 재투영 XY 단계가 있을 때만 의미 (그 외 0 유지 — Result 헤더 주석 참고).
				if (fl.mayoX)
					s.gX = focusOf(in.xGeom);
				return s;
			}

			/// @brief [#532] f(+XY)가 f(입력)을 **kMinRelativeImprovement 초과로** 개선했는지
			///        (순수 술어). 동률·미미한 개선은 false — 무지터 오채택 방어의 핵심이다.
			///        gBase 가 양수가 아니면 상대값을 정의할 수 없어 절대 비교로 폴백한다
			///        (전역 focus 는 실측상 항상 양수라 도달하지 않는 방어 경로).
			static inline bool exceedsMinImprovement(double gBase, double gX)
			{
				if (false == (gBase > 0.0))
					return gX > gBase;
				return (gX - gBase) / gBase > kMinRelativeImprovement;
			}

			/// @brief 2-way 결정(순수 함수) — 상대 개선이 임계를 넘으면 채택, 아니면 전면 기각.
			///        [#532] 구 규약은 동률(>=) 채택이었으나, 무지터 데이터에서 가짜 보정이 아주
			///        작은 양의 마진으로 통과하는 오채택이 실측돼 최소 개선 초과로 바꿨다.
			///        mayoX 부재(추정 단계 없음)는 비교 대상이 없어 항등 채택(gFinal=gBase).
			///        게이트 off 는 전부 채택 + g* 전부 0(기존 의미론).
			static inline Decision decide(const Scores& s, const Flags& fl)
			{
				Decision d;
				if (fl.gateEnabled && fl.mayoX && false == exceedsMinImprovement(s.gBase, s.gX))
					d.accept = false;
				d.gFinal = (d.accept && fl.mayoX) ? s.gX : s.gBase;
				return d;
			}

			/// @brief [#411] lfx(저주파 재탐색) 산출물의 do-no-harm 재채점(순수 함수).
			///        fBase = 게이트 채택 최종 geometry 의 전역 focus, fCand = lfx 적용 후.
			///        **동률은 기각(엄격 >)** — lfx 는 내부 타일 채점이 게이밍될 수 있는 고비용
			///        후처리라 개선 입증 책임이 refine 쪽에 있다(H3 실측: 내부 +8% 주장 ↔ 전역
			///        focus 하락 → 기각이 정답). 1차 게이트(#532, 상대 0.1% 초과)보다 임계가
			///        느슨한 이유는 여기서 걸러야 할 것이 "무보정 대비 가짜 개선"이 아니라 이미
			///        채택된 보정 위의 추가 손상이기 때문이다.
			static inline bool acceptRefine(double fBase, double fCand)
			{
				return fCand > fBase;
			}

			/// @brief [#416] 바닥-참조 적응형 스무딩 산출물의 do-no-harm 재채점(순수 함수).
			///        fBase = 최종 per-view 곡선 geometry 의 전역 focus, fCand = 스무딩 적용 후.
			///        **동률은 채택(>=)** — acceptRefine(엄격 >)과 규약이 다르다: 뷰단위 잡음을
			///        지우는 이동평균은 화질 중립이 정상이라(SG 후처리 실측: focus 불변) 개선을
			///        요구하지 않고 "나빠지지 않으면" 살린다. 채택 후보들 중 최고 focus 를
			///        고르는 것은 호출부(execute)가 이 술어로 걸러 결정한다.
			static inline bool acceptSmoothing(double fBase, double fCand)
			{
				return fCand >= fBase;
			}
		};
	}
}
