#pragma once
#include "RgBlobMap.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	BlobMap 의 각 블롭에 대해 내부 홀(이미지 경계와 연결되지 않은 배경 성분)의
	/// 		개수와 픽셀 수를 계산해 Blob 의 NumOfHoles / HolePixels 에 채운다.
	///
	/// connectivity 는 "전경(블롭)"의 연결성이며 홀 판정에는 그 듀얼이 적용된다
	/// (전경 4-연결 <-> 배경 8-연결). 홀의 소유 블롭은 홀 최상단(래스터 순서 첫) 픽셀의
	/// 바로 위 이웃 라벨로 결정한다 — 중첩 구조에서 홀을 둘러싼 바깥 블롭이 소유자가 된다.
	/// 홀 픽셀 수는 배경 픽셀만 세며, 홀 내부에 중첩된 다른 블롭의 픽셀은 포함하지 않는다.
	/// 계산은 host 에서 수행된다 (BlobMap run 기반, 이미지 memtype 무관).

	template <uint Dim>
	class RIGELANALYSIS_API BlobHoleFeatures
	{
	public:
		static void execute(BlobMap<Dim>* bmap, PixelConnectivityType connectivity);
	};
}

/// @ingroup AnalFunction
/// @brief 블롭별 홀 특징(NumOfHoles/HolePixels)을 계산한다. @see rg::BlobHoleFeatures
template <uint Dim>
void rgBlobHoleFeatures(rg::BlobMap<Dim>* bmap, rg::PixelConnectivityType connectivity = rg::FourConnected)
{
	rg::BlobHoleFeatures<Dim>::execute(bmap, connectivity);
}
