#pragma once
#include "RgInternalAlignmentEngine.h"                 // Config/ThreeDGeometry/Win32Event/rg::String/uint
#include <vector>
#include <functional>
#include <cmath>
#include <algorithm>

// =================================================================================================
// InternalAReconSeed — AutoJitterCorrection 의 **A-recon 저주파 시드** 단계(#537).
//
//   왜 필요한가: Mayo 재투영 정렬(InternalMayoAlign)은 뷰별 독립 정합이라 출발점(basin)에 갇힌다.
//   12Layer High(고배율·대진폭)에서 같은 알고리즘이 공칭 출발에서는 X NRMSE 0.952(1.0 = 무보정)로
//   실패하고, 저주파 시드를 먼저 넣으면 0.246 까지 내려간다. 목적함수가 아니라 basin 이 문제라는
//   뜻이고, 그래서 "먼저 저주파를 잡아 올바른 골짜기에서 출발시키는" 단계를 앞에 둔다.
//
//   무엇이 다른가(제품 Mayo 와의 유일한 차별점): **앵커 3D 를 전 뷰와 동시에 푸는 BA 층**이다.
//   재구성 볼륨에서 고역통과 점수 상위 3D 앵커를 뽑고, 앵커마다 전 뷰의 창을 모델(볼륨 z-슬라이스
//   gather 합성)과 대역통과 masked NCC 로 맞춘 뒤, δ_{a,v} ≈ s_v + G_{a,v}·ΔX_a 를 교대 LS 로 푼다.
//   s_v(뷰 오프셋)는 앵커에 대한 robust median, ΔX_a(앵커 3D 보정)는 전 뷰에 대한 3x3 정규방정식이라
//   광각 일관성이 강제된다 — 뷰별 독립 정합이 빠지는 국소 고정점을 이 층이 깬다.
//
//   산출물은 **X 전용 저주파 곡선**이다(Y 는 이번 범위 밖). 라운드마다 조화 k=2..8 로 사영하고
//   게이지(DC + 1-cycle)를 제거하므로, 시드는 정의상 zero-DC 이고 정련 단계의 DC anchor 와 충돌하지
//   않는다. 시드가 활성이면 InternalMayoAlign 이 정련 **증분**에서 조화 k<=8 을 제거해(Params::deltaLfCut)
//   시드가 쥔 대역을 정련이 되끌지 못하게 한다 — 보호 대역과 사영 대역이 일치할 때만 성립하므로
//   두 값은 한 지점에서 함께 결선한다(K=4 는 0.457 로 악화 — 실측).
//
//   **볼륨 박스는 명시 입력이다(미해결 영역).** 시더 품질은 재구성 박스(z 중심·z 반폭·XY 확장)에
//   이례적으로 민감하다 — 12high 에서 zHalf 를 2.9% 만 바꿔도 |sv|med 가 1.05 → 2.47 로 뛴다.
//   e2e 실측에서 자동 검출 박스는 **진폭은 맞지만 모양이 틀린 시드**를 만들어 X NRMSE 1.065(무보정
//   1.0 보다 나쁨)로 기각됐고, 검증된 명시 박스는 0.246 을 냈다. 시드 LF 보호가 시드를 지켜 주므로
//   틀린 시드는 틀린 채로 고정된다 — 그래서 박스가 없으면 **시드를 만들지 않는다**(applied=false).
//   자동 검출기는 제안값 생성기로 남겨 두었다. **|sv| 민감도의 기전 규명이 자동화의 선행 조건이다.**
//
//   설계 — Params(값 복사) / State(참조 묶음, 멤버로 저장하지 않음) 규약은 InternalMayoAlign 과 같다.
//   env 는 **디버그 override 전용**이고 제품 동작은 Params 필드로 결정한다. 활성화는 opt-in
//   (JITTER_ARECON_SEED=1) — 꺼져 있으면 이 클래스에 진입하지 않는다.
//
//   InternalGpuDef.hpp 는 헤더에 포함하지 않는다(RigelRadEx.Tests 컴파일 표면 보호). 순수 헬퍼
//   (projectHarmonics / pickAnchorIndices / solveAnchorDelta / satRateOf / expandedSearchRadius)는
//   헤더 inline + plain STL 시그니처로 노출해 단위테스트가 링크할 수 있게 한다(내부 클래스는
//   export 되지 않아 .cpp 정의 멤버는 테스트에서 부를 수 없다).
// =================================================================================================

namespace rg
{
	namespace rad
	{
		class InternalJitterDiagSink;   // [진단] 수집 sink (null = off) — include 는 .cpp

		class InternalAReconSeed
		{
		public:
			// ---- 기본 상수 (Params 기본값이자 단위테스트가 참조하는 값) ----
			// Params 를 기본 생성해 읽으면 export 되지 않은 InternalAlignmentEngine::defaultFdkParameter
			// 를 링크하게 되어 RigelRadEx.Tests 에서 링크가 깨진다 — 그래서 상수로 따로 노출한다.
			static constexpr double kDefaultSatExpandRate = 0.35;   ///< 포화 기각률 확장 임계
			static constexpr int    kDefaultLfKLo = 2;              ///< 시드 조화 사영 대역 하단
			static constexpr int    kDefaultLfKHi = 8;              ///< 시드 조화 사영 대역 상단(정련 보호 K 와 짝)

			// ---- impl 옵션 언팩(READ-only 값/차용 포인터). 시더 cfg 는 전부 여기 노출한다. ----
			struct Params
			{
				// cfgFull 은 execute 에서 viewStride=1 + 무평활 변이가 **적용된 후** 값 복사된다.
				// 무평활이 필수다 — 평활 스택은 sub-pixel 정합 감도를 깎는다(Mayo full stack 규약).
				InternalAlignmentEngine::Config cfgFull;
				ComputationDevicesPtr devs;
				ThreeDGeometry* geometry = nullptr;
				uint  nOrig = 0;
				std::vector<float> unwrapped;   // per-view unwrapped GantryAngle [**deg**]

				// =========================================================================
				// ---- 시더 볼륨 박스 (**명시 입력**) ----
				//
				// 박스는 자동으로 정하지 않는다. 12high e2e 실측이 자동 검출을 기각했다:
				//
				//   구성                     시드 std      X NRMSE   Y NRMSE
				//   명시 박스(zc .075/zHalf .4/xy 7)  0.9605mm   **0.2460**  0.3487
				//   자동 박스 + VOL 노브              0.8925mm     1.0662   0.9781
				//   자동 박스, 제품 기본              0.8744mm     1.0647   1.1099
				//   (이전 자동 박스)                     —         1.3550      —
				//   * GT std = 0.9497mm (무보정 = 1.0)
				//
				// 자동 박스는 **진폭은 맞는데 모양이 틀린 시드**를 만든다
				// (delta/GT X = 1.091 인데 corr(delta,GT) X = 0.483). 그리고 시드 LF 보호(deltaLfCut)가
				// 그 시드를 지켜 주므로 **틀린 시드는 틀린 채로 고정**되고 정련이 오히려 키운다.
				// 즉 시드 품질이 단일 실패점이고 박스가 그 품질을 좌우한다.
				//
				// 박스 민감도(12high, 시더 1라운드, XY·zc 고정):
				//   zHalf 0.400 -> 0.4116 (**+2.9%**)  =>  |sv|med 1.05 -> 2.47 (2.4배)
				//   + zc 0.075 -> 0.0498               =>  |sv|med 2.89
				//   + xyScale 7 -> 8.26                =>  |sv|med 3.35   (승자 1.05)
				// 이 정도 민감도면 자동 검출이 데이터마다 맞출 것이라 기대할 근거가 없다.
				// **박스 자동화는 미해결이며, |sv| 민감도의 기전 규명이 선행되어야 한다.**
				//
				// 그래서 규약은: 박스가 주어지지 않으면 **시드를 만들지 않는다**(applied=false).
				// 실패 모드가 "잘못된 시드" 가 아니라 "시드 없음" 이어야 do-no-harm 이 성립한다.
				// 자동 검출은 계속 수행하되 결과는 **제안값으로 로그에만** 남긴다.
				bool   boxSpecified = false;
				double boxZc = 0.0;          // 박스 z 중심 [mm]
				double boxZHalfMm = 0.0;     // 박스 z 반폭 [mm]
				double boxXyScale = 0.0;     // 기준 FOV 반폭 대비 XY 확장 배수
				// =========================================================================

				// ---- 볼륨/격자 ----
				uint  volXY = 0;                // 0 = cfgFull.volXY. 기준 FOV 를 이 개수로 나눈 것이 voxel.
				// z 샘플 간격 **목표**. 실제 dz = 2·zHalf/nz 이고, **박스(zHalf)는 절대 건드리지 않는다** —
				// 명시 박스는 실험의 독립변수라 코드가 스스로 바꾸면 재현성이 무너진다. nz 만 이 목표에
				// 맞춘다(프로토타입 규약: nz = round(2·zHalf/dzTarget), 33..257 클램프).
				//
				// [사고 기록] 한때 반대로 했다 — dz 를 고정값으로 두고 zHalf 를 그 정수배로 올림 스냅.
				// float 리터럴 0.0242424f = 0.0242423992… 가 정확한 0.8/33 = 0.0242424242… 보다 **작아서**
				// 2·0.4/dz = 33.000034 로 33 을 3.4e-5 초과했고, 절대 epsilon 1e-9 로는 못 흡수해
				// nz 가 34 가 되면서 **명시 박스 zHalf 0.4 가 0.41212(+3.03%)로 조용히 늘어났다**.
				// 하필 |sv| 민감도 표의 그 지점이라(0.400→0.4116 ⇒ |sv|med 1.05→2.47) 승자 재현이 깨졌다.
				// 교훈: dz 표류를 없애려면 고정할 대상은 **박스가 아니라 nz** 다.
				//
				// 기본값은 승자 구성이 실제로 쓴 간격이다(0.8mm / 33 슬라이스). 유효숫자를 잃지 않도록
				// float 리터럴이 아니라 나눗셈으로 적는다.
				double dzTargetMm = 0.8 / 33.0;
				int   nzMin = 33, nzMax = 257;  // z 슬라이스 수 클램프
				float zProbeScale = 3.f;        // 박스 자동화 1패스의 z 확장 배수(기본 FOV z 반폭 대비)
				uint  probeVolXY = 192;         // 1패스 프로브 볼륨 XY(싸게 — z 프로파일만 본다)
				// 내용물 z 대역 = (피크 대비 문턱 대역) ∪ (누적 분위 대역). 두 기준을 합치는 이유는
				// .cpp 검출부 주석 참고 — 12high 실측에서 누적만으로는 어깨가 잘리고(→ [-0.04,+0.24],
				// 실제 내용물 [-0.28,+0.40]), 피크 문턱만으로는 이상 스파이크에 취약하다.
				double zBandPeakFrac = 0.0005;  // 피크의 0.05% 이상인 구간을 내용물로 본다
				double zBandLoFrac = 0.05;      // 누적 분위 하한
				double zBandHiFrac = 0.95;      // 누적 분위 상한
				// 검출 대역에 붙이는 여유 = max(반폭 × 비율, 절대값). **검출 대역을 그대로 쓰면 안 된다** —
				// 12high e2e 로 확정된 결함이다: 여유 10% 로 만든 박스 [-0.271,+0.410] 는 내용물
				// [-0.29,+0.44](WorkReport 실측)의 양 끝을 잘랐고, 잘린 면이 만든 절단 아티팩트가 합성
				// 창을 밀어 |sv|med 가 0.99 → 3.33 으로 뛰고 수렴이 멎었다(X NRMSE 1.355 = 무보정보다 나쁨).
				// 승자 박스 [-0.325,+0.475] 는 내용물을 ±0.035mm 여유로 **감싼다** — 검출 반폭 대비로는
				// 25% 다. 실측 프로파일에 대입하면 peakFrac 0.05% + 여유 25% → [-0.339,+0.459](반폭 0.399)
				// 로 내용물을 완전히 포함하고 승자 반폭 0.400 과 사실상 같다.
				float zBandMarginFrac = 0.25f;
				float zBandMarginMinMm = 0.05f;   // 절대 하한(대역이 아주 좁게 잡힌 경우의 안전판)
				// 프로브 프로파일의 양 끝에서 판정 제외할 슬라이스 비율. 프로브는 기준 FOV z 를
				// zProbeScale 배로 늘린 박스라 축 극단은 순수 외삽 구간이고, 거기 깔리는 재구성
				// 아티팩트가 분위 계산을 지배한다. 0.15 면 중앙 70%(= 기준 FOV z 의 ±2.1배)만 본다.
				float zEdgeTrimFrac = 0.15f;
				// 최종 z 반폭 상한(기준 FOV z 반폭 대비). 12high 승자가 0.4 / 기준 0.216 = 1.85배라
				// 검증된 최대 확장이 그 수준이다. z 가 넓어지면 reach 가 부풀어 XY 해상도를 깎는다.
				float zHalfMaxScale = 2.0f;
				// XY 반폭은 **직접 측정**한다(아래 planVolumeBox 주석) — 아래 둘은 그 측정에 붙는 여유와
				// 폭주 상한일 뿐, 확장량을 유도하는 값이 아니다.
				float xySpreadMarginFrac = 0.10f;   // 측정된 도달 반경에 붙이는 여유
				// 도달 반경은 **최댓값이 아니라 이 분위**를 쓴다. 이 격자가 재는 것은 "최악의 앵커 배치"
				// 라 실제보다 보수적이고(앵커 z 를 박스 양 끝까지 잡지만 실제 앵커는 안쪽에서만 뽑힌다),
				// 최댓값을 쓰면 박스가 필요량의 두 배로 뜬다(첫 실측에서 상한 16 에 붙었다).
				// **XY 를 필요 이상 넓히는 것은 공짜가 아니다** — 12high 실측에서 확장 배수 11.4 는
				// syn(var) 실패 6,492 건과 앵커 z 분포 왜곡(+0.22mm)을 만들었고, 승자 값 7 로 되돌리자
				// 둘 다 사라졌다(syn 0/0). 승자 박스 1.079mm 는 이 분포의 **p88~89** 에 있고 그 실행의
				// 커버리지 실패는 0 이었다 — 그래서 그 바로 위인 p90 을 기본값으로 둔다.
				// 안전 조건은 로그의 **syn(cov)=0** 이다. 분포도 매 실행 로그에 남는다.
				double reachPercentile = 0.90;
				float xyScaleCap = 16.f;            // 기준 FOV 대비 XY 확장 배수 상한(폭주 방지)
				double stackBudgetGb = 4.0;     // host 스택 예산 — 초과면 시드 미적용 폴백
				double volumeBudgetGb = 1.5;    // 볼륨 1본 예산 — 초과면 XY 격자를 줄인다(voxel 확대)

				// ---- 앵커/정합 ----
				int   numAnchors = 64;
				int   bandpassRadiusPx = 8;     // 창 대역통과(box high-pass) 반경 — 합성/실측 창에 동일 적용
				int   patchHalfPx = 16;         // 정합 패치 반경 → 창 한 변 2*PH+1
				float nccMin = 0.15f;           // NCC 품질 하한(미달 = 기각)
				double anchorStepClampMm = 0.05;// 앵커 3D 보정 1회 이동 상한(볼 반경 수준 — 폭주 방지)

				// ---- 라운드/탐색 반경 ----
				// [검증값] 승자 구성은 24 라운드다. 4 는 프로토타입 초기 스윕 값이라 검증된 적이 없다.
				// #556 재측정에서 b12~14 부근에 포화가 오는 것은 **품질 지표(NRMSE/corr)** 이고,
				// **진폭은 24 라운드 내내 계속 오른다**(b12 0.492 → b24 0.898). 그래서 아래 수렴
				// 판정은 진폭이 아니라 **라운드 간 곡선 변화량**으로 본다.
				int   rounds = 24;
				int   minRounds = 12;              // 수렴 판정 개시 라운드 — 품질 포화 관측 지점(b12~14) 이전에는 끊지 않는다
				double convergeFrac = 0.01;        // 라운드 간 곡선 변화 RMS 가 진폭의 이 비율 미만이면 수렴
				int   convergeStreak = 2;          // 연속 몇 라운드 만족해야 조기 종료할지
				// [검증값] 1라운드 탐색 반경. GT 없이 고정 시작한다. 8 은 어떤 실측에도 없는 구성이다 —
				// 12high 실측 sat 15~16% 는 확장 임계 0.35 를 넘지 않아 확장이 발동하지 않으므로,
				// R0=8 로 켜면 "검증된 적 없는 반경으로 끝까지 돈다". 프로토타입 승자 실행의 R1 이 10 이었고
				// 성립 수치(시드 X 0.316 / e2e 0.508)가 붙어 있는 유일한 값이라 10 으로 둔다.
				int   searchRadius0 = 10;
				double satExpandRate = kDefaultSatExpandRate;   // 넘으면 R←2R 로 그 라운드 재측정
				int   maxRadiusExpansions = 2;
				int   searchRadiusCap = 32;
				int   lfKLo = kDefaultLfKLo, lfKHi = kDefaultLfKHi;   // 시드 = 조화 k=[lo,hi] 사영(+ DC/1-cycle 제거)

				// [실험 opt-in] 시더 **내부**에서 Y 도 함께 추정한다(기본 false = 현행 X 전용 보존).
				// 가설: 시더가 X 전용이라 v 잔차를 아무도 흡수하지 않는 것이 박스 민감도의 원인이다
				// (승자 박스 |sv|med 1.05 vs 자동 박스 3.35 — v 잔차가 라운드를 거쳐도 줄지 않는다).
				// Y 를 함께 풀면 v 잔차가 "설명되지 않은 오류" 에서 "설명된 신호" 로 바뀌므로,
				// (1) 박스 민감도가 완화되는지 (2) 과거 Y 오라클 실패(NRMSE 1.5)가 메커니즘 한계였는지
				// 당시 박스 부실 탓이었는지가 갈린다.
				// **주의**: 이 스위치는 시더 내부 정합만 바꾼다. 파이프라인 accYPV 로의 Y 시드 주입은
				// 하지 않는다(결과를 보고 별도 판단) — estY 최종 곡선은 debugDir CSV 로만 남긴다.
				bool  estimateY = false;

				// ---- 가드/출력 (시더 자기 진단) ----
				double minCoveredFrac = 0.5;    // 마지막 라운드 커버리지가 이 비율 미만이면 시드 미적용
				// [미사용] 진폭 발산 판정 배수. 판정 자체를 뺐다 — 규칙이 실측 궤적에서 뒤집혔다
				// (근거는 isAmplitudeDiverging 주석). 라운드별 진폭은 계속 수집·기록한다.
				double divergeAmpRatio = 2.0;
				// 절대 하한 [mm]: 최종 진폭이 측정 바닥 이하면 "지터 없음" 으로 보고 시드를 얹지 않는다.
				// 값은 호출부가 제품 규약(0.2px × 검출기 pitch × 유효 fine bin)으로 채운다. 0 = 판정 off.
				double measureFloorMm = 0.0;
				rg::String debugDir;            // 비어있지 않을 때만 파일 IO(프로파일/곡선 CSV)
			};

			// ---- INOUT 상태(execute 스코프와 공유 → 참조). 매 호출 전달(멤버로 저장하지 않는다). ----
			struct State
			{
				std::vector<float>& seedX;   ///< out: per-view X 시드 곡선 [mm] (base 위 잔차 — accX 규약)
				bool&   applied;             ///< out: 시드가 실제로 산출됐는지(가드/폴백이면 false)
				double& elapsedSec;          ///< out: 시더 총 소요 시간 [s] (게이트 기각 시 비용 가시화)
				InternalJitterDiagSink* diag = nullptr;   ///< [진단] null = off
			};

			explicit InternalAReconSeed(const Params& prm);
			~InternalAReconSeed();

			InternalAReconSeed(const InternalAReconSeed&) = delete;
			InternalAReconSeed& operator=(const InternalAReconSeed&) = delete;

			/// @brief 시더 본 루프. 반환 false = stop 요청(호출부는 시드 없이 진행).
			///        내부 가드로 미적용이면 true + State::applied=false. 가드는 다섯이다 —
			///        미지원 cfg / 메모리 예산 / 커버리지 / **진폭 발산** / **측정 바닥 이하 진폭**.
			///        뒤의 둘은 do-no-harm focus 게이트가 막지 못하는 것이 실측으로 확정돼 시더가
			///        직접 본다(Params::divergeAmpRatio / measureFloorMm 주석 참고).
			bool execute(State& st, rg::Win32Event& stopEvent,
			             const std::function<void(const rg::String&, const float&)>& progress);

			/// @brief 시더가 성립하는 cfg 인지 판정. ShortScan/OffsetScan 은 filterStack 이 투영을
			///        확장·가중해 "투영행렬 ↔ 스택 인덱스" 대응이 깨지므로 시드를 만들 수 없다.
			///        false 면 outReason 에 사유(로그용)를 담는다.
			static bool isSupported(const InternalAlignmentEngine::Config& cfg, uint nViews, rg::String& outReason);

			// ---- 순수 헤더-노출 헬퍼(단위테스트 대상, STL 만 사용) ----

			/// @brief per-view 곡선을 조화 부분공간 span{cos kθ, sin kθ : k = kLo..kHi} 로 **치환**한다
			///        (사영 — 여집합은 버린다). 각도 단위는 **deg**(InternalMayoAlign::Params::unwrapped
			///        규약)이며 내부에서 rad 로 변환한다. rad 배열을 그대로 넘기면 조화 기저가 조용히
			///        틀린다. 등간격 풀스캔에서는 조화 기저가 사실상 직교라 축별 독립 LS 로 충분하다
			///        (프로토타입 lfProject 와 같은 규약). n<4 / 인자 퇴화면 no-op.
			static inline void projectHarmonics(std::vector<float>& a, const std::vector<float>& unwrappedDeg,
			                                    int kLo, int kHi)
			{
				const size_t n = a.size();
				if (n < 4 || unwrappedDeg.size() < n || kLo < 1 || kHi < kLo) return;
				constexpr double kPi = 3.14159265358979;
				std::vector<double> out(n, 0.0), basis(n, 0.0);
				for (int k = kLo; k <= kHi; k++)
				{
					for (int c = 0; c < 2; c++)
					{
						double bb = 0.0, bv = 0.0;
						for (size_t i = 0; i < n; i++)
						{
							const double th = (double)unwrappedDeg[i] * kPi / 180.0 * (double)k;
							const double b = (0 == c) ? std::cos(th) : std::sin(th);
							basis[i] = b;
							bb += b * b;
							bv += b * (double)a[i];
						}
						if (bb <= 1e-12) continue;
						const double co = bv / bb;
						for (size_t i = 0; i < n; i++) out[i] += co * basis[i];
					}
				}
				for (size_t i = 0; i < n; i++) a[i] = (float)out[i];
			}

			/// @brief 3D 앵커 후보(볼륨 인덱스) 하나.
			struct AnchorIndex
			{
				int   x = 0, y = 0, z = 0;
				float score = 0.f;   ///< |hp| 점수(선정 기준)
			};

			/// @brief 앵커 선정 파라미터. 후보는 [coreX0,coreX1) × [coreY0,coreY1) × [zMargin, nz-zMargin)
			///        에서 step 간격으로 뽑는다 — 확장된 주변부는 부분각 재구성이라 앵커 품질이 낮아
			///        코어로 제한하고, 모델 창의 gather 는 주변부를 그대로 쓴다.
			struct AnchorPickConfig
			{
				int coreX0 = 0, coreX1 = 0;   // [x0, x1)
				int coreY0 = 0, coreY1 = 0;   // [y0, y1)
				int zMargin = 0;              // z 양끝에서 제외할 슬라이스 수
				int step = 2;                 // xy 후보 샘플 간격
				int nmsXY = 6, nmsZ = 2;      // 3D NMS 억제 반경(체비셰프, 엄격 <)
				int maxCount = 64;
			};

			/// @brief |hp| 상위 + 3D NMS 로 앵커를 고른다. 정렬 비교자에 인덱스 순서(z,y,x)를 2차 키로
			///        넣어 점수 동률에서도 결과가 결정적이다(std::sort 는 불안정 정렬이라 2차 키가
			///        없으면 실행마다 다른 앵커가 나올 수 있다 — 시더 전체의 재현성이 여기 걸린다).
			///        반환은 선정 순서(점수 내림차순).
			static inline std::vector<AnchorIndex> pickAnchorIndices(const std::vector<float>& hp,
			                                                         int nx, int ny, int nz,
			                                                         const AnchorPickConfig& c)
			{
				std::vector<AnchorIndex> picked;
				if (nx <= 0 || ny <= 0 || nz <= 0) return picked;
				if (hp.size() < (size_t)nx * (size_t)ny * (size_t)nz) return picked;
				const int step = (std::max)(1, c.step);
				const int x0 = (std::max)(0, c.coreX0), x1 = (std::min)(nx, c.coreX1);
				const int y0 = (std::max)(0, c.coreY0), y1 = (std::min)(ny, c.coreY1);
				const int z0 = (std::max)(0, c.zMargin), z1 = nz - (std::max)(0, c.zMargin);
				if (x0 >= x1 || y0 >= y1 || z0 >= z1) return picked;

				std::vector<AnchorIndex> cands;
				cands.reserve((size_t)((x1 - x0) / step + 1) * (size_t)((y1 - y0) / step + 1) * (size_t)(z1 - z0));
				for (int z = z0; z < z1; z++)
					for (int y = y0; y < y1; y += step)
						for (int x = x0; x < x1; x += step)
						{
							AnchorIndex a;
							a.x = x; a.y = y; a.z = z;
							a.score = std::fabs(hp[((size_t)z * (size_t)ny + (size_t)y) * (size_t)nx + (size_t)x]);
							cands.push_back(a);
						}
				// 총순서 비교자 — 점수 내림차순, 동률은 (z, y, x) 오름차순(= 후보 순회 순서).
				std::sort(cands.begin(), cands.end(),
					[](const AnchorIndex& p, const AnchorIndex& q)
					{
						if (p.score != q.score) return p.score > q.score;
						if (p.z != q.z) return p.z < q.z;
						if (p.y != q.y) return p.y < q.y;
						return p.x < q.x;
					});

				const int rXY = (std::max)(1, c.nmsXY), rZ = (std::max)(1, c.nmsZ);
				const int want = (std::max)(0, c.maxCount);
				for (const auto& a : cands)
				{
					if ((int)picked.size() >= want) break;
					bool suppressed = false;
					for (const auto& p : picked)
						if (std::abs(p.x - a.x) < rXY && std::abs(p.y - a.y) < rXY && std::abs(p.z - a.z) < rZ)
						{ suppressed = true; break; }
					if (false == suppressed) picked.push_back(a);
				}
				return picked;
			}

			/// @brief BA 의 앵커 3D 보정 정규방정식 해. 관측 o 마다 자코비안 g6[o] = (du/dX, du/dY, du/dZ,
			///        dv/dX, dv/dY, dv/dZ) 와 잔차 (r0, r1) = (δu − s_u, δv − s_v) 를 받아
			///        (Σ GᵀG) ΔX = Σ Gᵀ r 을 3x3 Cramer 로 푼다. 해는 축별로 ±clampMm 로 클램프한다
			///        (볼 반경 수준 — 폭주와 게이지 흡수 방지). 관측 부족/퇴화면 false + out 은 0.
			static inline bool solveAnchorDelta(const std::vector<double>& g6,
			                                    const std::vector<double>& r0, const std::vector<double>& r1,
			                                    int minObs, double clampMm, double out[3])
			{
				out[0] = out[1] = out[2] = 0.0;
				const size_t m = r0.size();
				if (m < (size_t)(std::max)(1, minObs)) return false;
				if (r1.size() != m || g6.size() != m * 6) return false;
				double A[3][3] = {}, b[3] = {};
				for (size_t o = 0; o < m; o++)
				{
					const double* g = &g6[o * 6];
					for (int i = 0; i < 3; i++)
					{
						b[i] += g[i] * r0[o] + g[3 + i] * r1[o];
						for (int j = 0; j < 3; j++) A[i][j] += g[i] * g[j] + g[3 + i] * g[3 + j];
					}
				}
				auto det3 = [](const double q[3][3]) {
					return q[0][0] * (q[1][1] * q[2][2] - q[1][2] * q[2][1])
					     - q[0][1] * (q[1][0] * q[2][2] - q[1][2] * q[2][0])
					     + q[0][2] * (q[1][0] * q[2][1] - q[1][1] * q[2][0]);
				};
				const double det = det3(A);
				if (std::fabs(det) < 1e-9) return false;
				for (int k = 0; k < 3; k++)
				{
					double M[3][3];
					for (int i = 0; i < 3; i++)
						for (int j = 0; j < 3; j++) M[i][j] = (j == k) ? b[i] : A[i][j];
					const double v = det3(M) / det;
					out[k] = (std::max)(-clampMm, (std::min)(clampMm, v));
				}
				return true;
			}

			/// @brief [**미사용 — 판정에서 제외됨**] 라운드별 진폭 이력의 "단조 증가 + 초기 대비 ratio 배
			///        초과" 판정. 시더 자기 진단의 발산 가드로 넣었다가 **실측 궤적에 대입한 결과
			///        뒤집혀서 뺐다**:
			///          - 승자(12high, run_12high_lf24.log / 최종 corrX 0.9488): 진폭 0.1487 → 0.8978 로
			///            24 라운드 전부 엄격 단조 증가, final/first = 6.04 → 이 규칙은 **발산으로 오검출**한다.
			///            제품 경로 첫 실측도 final/first 5.72 로 같은 오검출이 나 시드가 폐기됐다.
			///          - 실패(12low, arecon_summary.csv: corrX 가 b5 0.391 → b24 0.315 로 쇠퇴, 진폭이
			///            GT 0.2798 의 1.22배로 과대): 중간에 미세 하락이 있어 단조 조건이 깨져 **통과**한다.
			///        전제가 틀렸다 — 시더는 0 에서 출발해 GT 로 올라가므로 **단조 증가와 배수 성장은
			///        정상 수렴의 서명**이다(12high 최종 0.977 / GT 0.9497 ≈ 1.03). 진짜 발산의 서명은
			///        "GT 를 넘어 계속 커지는 것" 인데 그 판별에는 GT 가 필요하고 제품에는 없다.
			///        (근거로 삼았던 "진폭 3.1배" 도 GT 대비 배수였지 초기 라운드 대비가 아니었다 — 단위 불일치.)
			///
			///        GT-free 발산 판별은 **미해결**이다. 규칙을 다시 세울 재료로 라운드별 진폭 이력은
			///        계속 수집·로그·StageDecision 기록하되, 시드 채택 판정에는 쓰지 않는다. 이 헬퍼와
			///        단위테스트는 규칙 재설계 시 대조군으로 쓰려고 남겨 둔다.
			static inline bool isAmplitudeDiverging(const std::vector<double>& ampHist, double ratio)
			{
				if (ampHist.size() < 3) return false;
				if (false == (ampHist.front() > 0.0)) return false;
				for (size_t i = 1; i < ampHist.size(); i++)
					if (ampHist[i] < ampHist[i - 1] * 0.999) return false;
				return ampHist.back() > ratio * ampHist.front();
			}

			/// @brief 뷰 오프셋(검출기 px) → per-view 보정량 (X, Y) [mm]. 2x2 역변환.
			///
			///        계수 규약(buildMotion 이 만드는 값): m?? 는 **오프셋 1mm 당 검출기 이동량**이다.
			///          mxu = ∂u/∂X   myu = ∂u/∂Y
			///          mxv = ∂v/∂X   myv = ∂v/∂Y
			///        즉 순방향은 M·(dX,dY)ᵀ = (su,sv)ᵀ, M = [[mxu, myu], [mxv, myv]] 이고
			///        (toPx 의 Ju = mxu·estX + myu·estY 와 같은 규약이다), det = mxu·myv − myu·mxv.
			///        역변환은 M⁻¹ = (1/det)·[[myv, −myu], [−mxv, mxu]] 이므로
			///          dX = ( myv·su − myu·sv) / det
			///          dY = ( mxu·sv − mxv·su) / det
			///        X 식은 기존 코드와 같고, Y 식은 프로토타입 applyUpdate 의
			///        `(-mxv*sU + mxu*sV)/det` 와 동일하다(두 경로로 교차 확인).
			///        det 이 퇴화면 false + out 은 0 (호출부는 그 뷰를 건너뛴다).
			static inline bool solveViewOffset(double mxu, double myu, double mxv, double myv,
			                                   double su, double sv, double& outDx, double& outDy)
			{
				outDx = 0.0; outDy = 0.0;
				const double det = mxu * myv - myu * mxv;
				if (false == (std::fabs(det) > 1e-12)) return false;
				outDx = (myv * su - myu * sv) / det;
				outDy = (mxu * sv - mxv * su) / det;
				return true;
			}

			/// @brief 포화 기각률 = sat / (총 anchor-view). 총이 0 이면 0.
			static inline double satRateOf(long long sat, long long total)
			{
				return (total > 0) ? (double)sat / (double)total : 0.0;
			}

			/// @brief [GT 대체] 탐색 반경 확장 판정. 프로토타입은 1라운드 반경 R1 을 GT 투영 이동량에서
			///        계산했다 — 제품에는 GT 가 없으므로 **포화 기각률**로 대체한다(nccSearch 가 경계
			///        포화를 이미 기각하므로 |su| 중앙값은 신호가 될 수 없다: 12high 실측 R=10 에서
			///        0.43px 로 구조적으로 R 을 못 넘는다).
			///
			///        임계 근거(_testResult/AutoJitter/ARecon 시더 로그, 1라운드 sat/총 anchor-view):
			///          12high  R=10  15.1~16.4%   (성립 사례 = run_anchordump/seed556_b 의 16.4%)
			///          12low   R= 9  27.5%
			///          hx3     R= 6   0.9~ 6.8%
			///          tvh0.2  R=10   0.05~4.8%
			///          Oblique R= 6   0.0%
			///          합성 진폭 s1.5/s2/s3 (R=14/17/24, 진폭에 맞춘 반경)  8.3~14.9%
			///        즉 **반경이 충분한** 라운드의 실측 상한은 27.5%(12low)다. 반경이 크게 모자란
			///        라운드(합성 s2/s3 를 R=6 으로 강제)는 24.5~25.1% 로 분포가 겹치므로 절대 임계가
			///        두 모집단을 깨끗이 가르지는 못한다 — 그래서 임계는 **오확장을 피하는 쪽**으로
			///        27.5% 보다 충분히 위(기본 35%)에 둔다. 확장은 비용이 (2R+1)² 로 뛰므로 놓치는
			///        쪽이 잘못 넓히는 쪽보다 싸다.
			///
			///        반환: 확장할 새 반경(>0) 또는 0(확장 없음). 상한(cap) 초과 확장은 하지 않는다.
			static inline int expandedSearchRadius(int curR, double satRate, double satThreshold,
			                                       int expansionsUsed, int maxExpansions, int cap)
			{
				if (curR <= 0) return 0;
				if (expansionsUsed >= maxExpansions) return 0;
				if (false == (satRate > satThreshold)) return 0;   // 경계 동률은 비확장(엄격 >)
				const int nr = curR * 2;
				if (nr > cap) return 0;
				return nr;
			}

		private:
			// 실행 스코프 리소스(스택/볼륨/투영행렬)는 execute 안에서 생겼다 사라진다 — 멤버는
			// 값 복사 Params 하나뿐이다(재호출 간 재사용할 지속 리소스가 없다. InternalMayoAlign 은
			// coarse 반복이 스택/격자를 재사용하지만 시더는 execute 당 1회다).
			Params m_prm;
		};
	}
}
