///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageThinning.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	위상 보존 곡선 thinning (2D/3D 스켈레톤).
	///
	/// 전경(0 이 아닌 픽셀)을 위상을 보존하며 1픽셀 폭 곡선 스켈레톤으로 얇게 만든다.
	/// - simple point(전경/배경 위상수 = 1) 만 삭제하므로 성분 수·홀·공동이 변하지 않는다.
	/// - 끝점(전경 이웃 <= 1)은 보존한다 (곡선 모드).
	/// - 패리티 서브필드(2D 4개, 3D 8개) 병렬 방식이라 host/GPU 결과가 비트 단위로 동일하다.
	/// - 반복 수는 물체 최대 반두께에 비례한다.
	/// - 생존 픽셀은 원본 값을 유지하고 삭제 픽셀은 0 이 된다.
	/// - 스켈레톤 점의 국소 두께가 필요하면 rgImageDistanceTransform 결과를 스켈레톤으로
	///   마스킹해 얻는다. 판상 구조의 중심면(표면) thinning 은 후속 과제.
	///
	/// 기존 RgImageZhangSuenThinning(2D 전용) 대비 3D 지원과 위상 보존 보장이 장점이다.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image (2 or 3).

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageThinning
	{
	public:
		// in-place 미지원 (src != dst).
		// pruneLength: 수렴 후 잎 픽셀 제거를 최대 k 회 반복해 길이 <= k 스퍼(잔가지)를
		// 제거한다. 고립점은 보존해 성분 수는 불변이나, 열린 곡선의 실제 끝도 최대 k 픽셀
		// 짧아진다. 0(기본)이면 순수 위상 스켈레톤.
		static void execute(Image<T, Dim>* src, Image<T, Dim>* dst, int pruneLength = 0);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	위상 보존 곡선 thinning (out-parameter 버전). @see rg::ImageThinning

template <typename T, uint Dim>
void rgImageThinning(rg::Image<T, Dim>* src, rg::Image<T, Dim>* dst, int pruneLength = 0)
{
	rg::ImageThinning<T, Dim>::execute(src, dst, pruneLength);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	위상 보존 곡선 thinning (반환 버전). @see rg::ImageThinning

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThinning(rg::Image<T, Dim>* src, int pruneLength = 0)
{
	typename rg::Image<T, Dim>::Pointer dst = rg::Image<T, Dim>::New(src->getMemType(), src->getSize(), src->getDeviceID());
	rg::ImageThinning<T, Dim>::execute(src, dst.get(), pruneLength);
	return dst;
}
