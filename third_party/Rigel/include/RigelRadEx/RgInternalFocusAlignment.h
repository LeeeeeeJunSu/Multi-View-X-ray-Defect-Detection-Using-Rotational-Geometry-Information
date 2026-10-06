#pragma once
#include "RgInternalAlignmentEngine.h"
#include "RigelCore/RgThreadSync.h"
#include <memory>
#include <vector>

// =================================================================================================
// InternalFocusAlignment — AutoAlignment 의 focus(sharpness) 탐색 전담 내부 클래스 (#436).
//
//   AutoAlignment 가 focus 단독에서 시드 추정기들(SinogramCor, 추후 MI)과의 오케스트레이션
//   구조로 확장되면서, focus 고유의 탐색(coarse 좌표 교대 스윕 + fine 원본 해상도 스트리밍)을
//   이 클래스로 이관했다. AutoAlignment 는 전처리(엔진)·시드·게이트 판정·결과 조립만 담당한다.
//
//   상태 보유 객체인 이유: coarse 탐색 기구(후보 배치 볼륨/label/판별력 통계)를 시드 게이트의
//   inplane 재스윕과 ROI 정렬까지 유지해야 하므로, execute 1회당 인스턴스 1개를 만들어
//   setup → coarseSearch → (게이트 발동 시 lockXToSeedAndResweep) → sortRoisBySensitivity
//   → fineSearch 순으로 사용한다. 호출 순서는 오케스트레이터(AutoAlignment)가 소유한다.
//
//   동작은 #436 리팩터링 이전의 AutoAlignment 인라인 구현과 비트 단위 동일해야 한다 —
//   회귀 앵커: QFP −1.29896/359.835, AutoAlignmentSeed.RScp joint −6.53879/inplane 1.525.
// =================================================================================================

namespace rg
{
	namespace rad
	{
		class InternalFocusAlignment
		{
		public:
			InternalFocusAlignment();
			~InternalFocusAlignment();

			struct AxisRange { float mn, mx, st; };

			// 설정 스냅샷 — AutoAlignment impl 설정에서 파생하며 탐색 중 불변.
			// (search mode enum 대신 additive/coarse step 을 직접 받아 공개 헤더 의존을 피한다)
			struct Config
			{
				ThreeDGeometry*       geomForSearch = nullptr;   // viewStride 반영된 탐색 기준 geometry
				rg::Image<ushort, 3>* transmittance = nullptr;   // fine 스트리밍용 원본 stack (호출자 소유)
				ComputationDevicesPtr devs;                      // fine 밴드 캐시의 GPU 예산 판정용(없으면 캐시 off)
				FDKParameter          fdk;
				int   viewStride = 1;
				bool  additive = false;             // Local 모드: 후보를 anchor 대비 변화량으로 각 뷰에 가산
				bool  estOffX = true;
				bool  estInplane = true;
				float coarseStepX = 0.25f;          // fine step0 유도용 (모드별 coarse X step)
				float coarseStepInplane = 0.5f;
				int   fineMaxRoi = 10;
				uint  fineRoiSize = 64;
			};

			// 프로파일 통계 — 오케스트레이터의 [AutoAlignment prof] 로그 수치 의미를 보존한다.
			struct Stats
			{
				int    nEval = 0;
				double tBp = 0.0, tFocus = 0.0;
				int    nFine = 0;
				double tFineBp = 0.0, tFineFocus = 0.0;
			};

			// filtered: 엔진 filterStack 산출물(coarse, 호출자 소유·수명 보장 필요).
			// rois/weights: 선택된 ROI 와 균등 가중치(소유권 이전 — 판별력 정렬로 재배열된다).
			// baseV/ax: 오케스트레이터가 (시드 재중심 포함) 확정한 시작점과 축 범위.
			void setup(const Config& cfg, rg::Image<float, 3>* filtered,
			           std::vector<AlignmentRoi>&& rois, std::vector<float>&& weights,
			           const RgVec3f& baseV, const AxisRange (&ax)[3]);

			// 좌표 교대 coarse 탐색. false = stopEvent 중단(오케스트레이터는 즉시 결과 반환).
			bool coarseSearch(Win32Event& stopEvent);

			// 시드 게이트 발동 시의 상태 전이를 한 호출로 캡슐화:
			//   bestV[0]=seedX, X 탐색 비활성(activeX=false), 후보 geometry 에 시드 X 반영(pinX=true),
			//   estInplane 이면 bestC 리셋 후 inplane 축 재스윕(오염된 joint 결과 폐기).
			// false = stopEvent 중단.
			bool lockXToSeedAndResweep(float seedX, Win32Event& stopEvent);

			// coarse 실측 판별력(best 대비 평균 focus 향상) 내림차순으로 ROI 정렬.
			// 게이트(재스윕 포함) 이후·fine 이전에 호출해야 리팩터링 전과 동일 수치가 된다.
			void sortRoisBySensitivity();

			// 원본 해상도 fine 탐색. 활성 축이 없으면 no-op(true 반환).
			// false = stopEvent 중단 — 이때 bestV/bestCost 는 coarse 값을 유지한다(기존 계약).
			// coarseVol: ROI 중심 물리좌표 변환용 coarse 재구성 볼륨.
			bool fineSearch(rg::Image<float, 3>* coarseVol, Win32Event& stopEvent);

			const RgVec3f& bestV() const { return m_bestV; }
			float          bestCost() const { return m_bestC; }
			bool           xActive() const { return m_activeX; }   // 게이트 이후 fine 의 X 축 활성 여부
			const Stats&   stats() const { return m_stats; }

		private:
			bool sweepEval(int d, const std::vector<float>& vals, Win32Event& stopEvent);

			Config m_cfg;
			rg::Image<float, 3>* m_filtered = nullptr;
			std::vector<AlignmentRoi> m_rois;
			std::vector<float>        m_weights;
			RgVec3f   m_baseV = rgVec3f(0, 0, 0);
			AxisRange m_ax[3] = {};
			std::vector<float> m_axisVals[3];
			bool m_ea[3] = { false, false, false };   // setup 시점 활성 축 (coarse 교대 루프용)
			int  m_nView = 0;
			int  m_R = 0;
			uint m_P = 0;

			// coarse 탐색 기구 (후보 배치 볼륨/디스크립터/label — GPU 타입은 cpp 내부에 숨긴다)
			struct Gear;
			std::unique_ptr<Gear> m_gear;
			std::vector<double> m_focusSum, m_bestFocus;

			RgVec3f m_bestV = rgVec3f(0, 0, 0);
			float   m_bestC = 0.f;
			bool    m_first = true;
			bool    m_activeX = false;   // X 축 탐색 활성 (게이트가 끌 수 있음)
			bool    m_pinX = false;      // 후보 geometry 에 bestV[0](시드) 강제 반영
			Stats   m_stats;
		};
	}
}
