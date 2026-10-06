#pragma once
#include "RgInternalAlignmentEngine.h"
#include <functional>

namespace rg
{
	namespace rad
	{
		// =========================================================================================
		// InternalLowFreqRefine — 선명도-참조 저주파 X/Y 재탐색 (AutoJitterCorrection [L] 단계).
		//
		// 재투영 정합이 원리적으로 못 보는 저주파(자기누설 바이어스)·1-cycle(준-게이지) 성분을,
		// 최종 geometry 위에서 조화(cos kθ/sin kθ, k=1..harmonics — 각도 잠금 기계 성분) +
		// Legendre 다항(P1..P3 of t=뷰/N — 시간 잠금 열드리프트; 궤적은 닫힌 곡선이 아님) 병행
		// 기저의 좌표 line search 로 회수한다. 후보 recon 은 뷰 서브샘플(기본 1/3)로 평가한다
		// (탐색 대상이 각도 방향 극저주파라 촘촘한 뷰 불필요).
		//
		// 채점 = 타일 균형 제약(자체 do-no-harm 3겹):
		//   1. 컨텐츠 타일(상위 5%) 개선비 mean 최대화 + 하위 10% 분위 >= q10Floor
		//      (공간 재분배 해 기각 — 단일 스칼라 focus 는 구조 밀집부 과적합)
		//   2. 1-cycle 진폭 가드(amp1Max): 물리적 편심 범위 초과 = 드리프트/지표 게이밍 폭주 기각
		//   3. 최소 개선 임계(meanMin): 지표 잡음 수준 이득 기각 (준무지터 데이터 보호)
		//
		// 실행 위치는 파이프라인의 모든 정합 pass **뒤**가 필수 — 정합(fine 포함)은 저주파 보정을
		// 바이어스 고정점 쪽으로 되돌린다(fine-앞 실행 A/B 실측 기각).
		// =========================================================================================
		class InternalLowFreqRefine
		{
		public:
			struct Params
			{
				uint   viewStride = 3;      // 후보 recon 뷰 서브샘플 간격
				int    harmonics = 6;       // 조화 k=1..N (X/Y 각각 cos/sin)
				int    polyDegree = 3;      // Legendre P1..N (X/Y 각각, DC 제외)
				float  coefMax = 0.6f;      // 계수별 탐색 상한 [mm] (탐색 공간 경계)
				float  amp1Max = 0.5f;      // 1-cycle 진폭 가드 [mm] (사후 물리 타당성)
				double meanMin = 1.005;     // 최소 개선 임계 (타일 mean)
				double q10Floor = 0.97;     // 타일 하위 10% 분위 floor
				uint   tileXY = 32;         // 채점 타일 in-plane 크기 [voxel]
				uint   tileZ = 8;           // 채점 타일 z 청크 [slice]
				float  contentTopFrac = 0.05f;   // 컨텐츠 타일 = baseline 상위 비율
			};

			struct Result
			{
				bool   applied = false;      // 3겹 안전장치 통과 후 보정 채택 여부
				bool   ampGuardFail = false; // 1-cycle 진폭 가드 발동
				bool   stopped = false;      // stop 요청으로 중단
				double mean = 1.0, q10 = 1.0;
				std::vector<float> coef;     // [X 조화 2H | Y 조화 2H | X 다항 P | Y 다항 P]
				std::vector<float> addX;     // per-view X 보정 곡선 [mm] (applied 시 유효)
				std::vector<float> addY;     // per-view Y 보정 곡선 [mm]
			};

			/// @brief baseGeom(최종 상태) 위에서 균형 탐색을 수행해 보정 곡선을 반환한다.
			///        cfg 는 recon 설정(InternalAlignmentEngine::reconVolume 규약), fullStack 은
			///        전체-뷰 attenuation 스택(GPU/host — 서브샘플 스택은 내부에서 동일 상주로
			///        구성), volInfo 는 게이트와 동일한 coarse 평가 격자, unwrappedDeg 는 뷰별
			///        unwrapped GantryAngle[도]. progress 는 진행 콜백(nullable).
			static Result execute(const InternalAlignmentEngine::Config& cfg,
			                      rg::Image<float, 3>* fullStack, rg::ImageInfo<3>* volInfo,
			                      ThreeDGeometry* baseGeom, const std::vector<float>& unwrappedDeg,
			                      rg::Win32Event& stopEvent, const Params& prm = Params());
		};
	}
}
