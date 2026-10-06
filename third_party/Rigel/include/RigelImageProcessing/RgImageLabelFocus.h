///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLabelFocus.h

#pragma once
#include <vector>


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Measure the sharpness of each labeled region in one pass.
	/// 		label 이미지(0 = 배경, 1..numLabels = 영역)를 받아 label 별 focus(sharpness)를 한 번에 계산한다.
	/// 		각 label 값은 slice 별 2D gradient magnitude 제곱의 label 영역 평균에 sqrt 를 취한 것으로,
	/// 		동일 영역을 ImageFocus 로 개별 측정한 값과 같은 스케일이다.
	///
	/// @tparam	T	Generic type parameter.
	///
	/// @sa rg::ImageFocus

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageLabelFocus
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Measure the sharpness of each labeled region.
		///
		/// @param        input	   	The input image.
		/// @param        labels   	The label image (0 = background, 1..numLabels = region id).
		/// @param        numLabels	Number of labels.
		/// @param [out]  focus	   	Per-label focus values (size numLabels, label l -> focus[l-1]).
		/// 						Empty labels get 0.

		static void execute(Image<T, 3>* input, Image<uchar, 3>* labels, uint numLabels, std::vector<double>& focus);
	};

	// RgHalf 특수화: GPU 이미지 전용 (host half 는 미지원 — 예외 발생).
	template <>
	RIGELIMAGEPROCESSING_API void ImageLabelFocus<RgHalf>::execute(Image<RgHalf, 3>* input, Image<uchar, 3>* labels, uint numLabels, std::vector<double>& focus);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Measure the sharpness of each labeled region in one pass.
///
/// @tparam	T	Generic type parameter.
///
/// @param        input	   	The input image.
/// @param        labels   	The label image (0 = background, 1..numLabels = region id).
/// @param        numLabels	Number of labels.
///
/// @return	Per-label focus values (size numLabels, label l -> [l-1]).

template <typename T>
std::vector<double> rgImageLabelFocus(rg::Image<T, 3>* input, rg::Image<uchar, 3>* labels, uint numLabels)
{
	std::vector<double> focus;
	rg::ImageLabelFocus<T>::execute(input, labels, numLabels, focus);
	return focus;
}
