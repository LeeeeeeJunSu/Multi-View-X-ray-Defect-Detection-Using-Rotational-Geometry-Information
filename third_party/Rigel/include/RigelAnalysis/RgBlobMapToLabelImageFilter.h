#pragma once
#include "RigelAnalysis/RgBlobMap.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Writes each blob's label into a label image (0 elsewhere).
	///
	/// 각 blob 의 run 픽셀에 그 blob 의 label 값을 기록한다. BlobMap 을 @c ordering 으로 만들면
	/// label 이 1..N 으로 압축/정렬되므로, 임의의(비연속) label 영상을 연속 label 영상으로 정규화하거나
	/// uint label 영상을 unsigned char 등 더 작은 타입으로 옮길 때 사용한다.
	/// 출력 영상의 background(0)는 호출자가 미리 0 으로 채워 두어야 한다(in-place 버전).

	template <typename T, uint Dim>
	class RIGELANALYSIS_API BlobMapToLabelImageFilter
	{
	public:
		static void execute(BlobMap<Dim>* bmap, rg::Image<T, Dim>* labelImage);
	};
}

/// @ingroup AnalFunction
/// @brief BlobMap 의 label 을 @p labelImage 에 기록한다. @see rg::BlobMapToLabelImageFilter
template <typename T, uint Dim>
void rgBlobMapToLabelImageFilter(rg::BlobMap<Dim>* bmap, rg::Image<T, Dim>* labelImage)
{
	rg::BlobMapToLabelImageFilter<T, Dim>::execute(bmap, labelImage);
}

/// @ingroup AnalFunction
/// @brief label 영상을 새로 할당해 반환한다(0 으로 초기화 후 blob label 기록).
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgBlobMapToLabelImageFilter(rg::BlobMap<Dim>* bmap, RgMemType memType, int DevID = 0)
{
	typename rg::Image<T, Dim>::Pointer labelImage = rg::Image<T, Dim>::New(memType, bmap->Size, DevID);
	rgBlobMapToLabelImageFilter<T, Dim>(bmap, labelImage.get());
	return labelImage;
}
