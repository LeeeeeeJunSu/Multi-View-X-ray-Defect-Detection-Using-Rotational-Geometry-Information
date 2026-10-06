#pragma once

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
			// q̂(2차 투영)를 만드는 변환 방식.
			//  Segmentation             : EBHC. 이진 분할 마스크를 forward-projection.
			//  SoftThreshold            : sfEBHC. soft-threshold 변환 볼륨(piecewise-linear).
			//  NonlinearTransform       : sfEBHC. 비선형 변환 볼륨.
			//  SoftMembership           : EBHC. 비대칭 smoothstep 멤버십 q̂=μ·smoothstep([lowEdge,highEdge]·μ_thr).
			//                             하단 경계 고정으로 저밀도 오편입을 막고 상단만 완화(경계 아티팩트/밝기편차 개선).
			enum class EBHCTransformMethod
			{
				Segmentation,
				SoftThreshold,
				NonlinearTransform,
				SoftMembership
			};

			// 탐색 비용. 현재 Entropy 단일(TotalVariation 폐기). 확장 seam 유지.
			enum class EBHCCostMethod
			{
				Entropy
			};

			// 파라미터 탐색기.
			//  GridSearch     : 지정 범위를 격자 전수 탐색 → History(사용자 선택).
			//  Amoeba / Powell: 자동 최적 1점
			//  Sweep          : 단일 계수 1축 전수(중심 ± 반범위 등분) → 계수 오름차순 History(사용자 선택).
			enum class EBHCOptimizerMethod
			{
				GridSearch,
				Amoeba,
				Powell,
				Sweep
			};

			// GridSearch 범위 기준.
			//  Absolute       : 고정 min/max 격자.
			//  RelativeToStart: 시작점(InitialCoefficient) ± span 격자(entropy로 좁힌 뒤 국소 탐색용).
			enum class EBHCGridRangeMode
			{
				Absolute,
				RelativeToStart
			};

			// History 표시 정렬키.
			//  Entropy           : 객관적 best 먼저.
			//  DiffFromOriginalL1: 원본과의 차이(재구성 ROI L1) 오름차순(부드러운 브라우징).
			//  LoadOrder         : 적재 순서 유지(Sweep 전용 — 인덱스가 곧 계수축).
			enum class EBHCSortKey
			{
				Entropy,
				DiffFromOriginalL1,
				LoadOrder
			};
		}
	}
}
