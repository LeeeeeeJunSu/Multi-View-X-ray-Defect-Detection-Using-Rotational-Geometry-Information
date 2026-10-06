#pragma once





namespace rg
{
	/**
	 * @ingroup IPClass
	 * @class ImageEstimateTiltFromVolume
	 * @brief 3D 볼륨에서 첫 슬라이스와 마지막 슬라이스를 비교하여 슬라이스 간 tilt(기울기)를 추정하는 클래스
	 *
	 *  반환되는 tilt 값은 첫 슬라이스와 마지막 슬라이스 간의 총 옵셋이 아니라,
	 * **한 슬라이스 간 이동되어야 할 평균적인 2D 픽셀 단위의 2D 이동량(offset per slice)** 을 의미한다.
	 */
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageEstimateTiltFromVolume
	{
	public:
		/**
		 * @brief 3D 볼륨에서 슬라이스 간 tilt 값을 추정한다.
		 *
		 * @param volume			입력 3D 이미지 볼륨
		 * @param maximumOffset		탐색할 최대 옵셋 범위 (픽셀 단위)
		 * @param exhaustiveSearch	true이면 모든 가능한 옵셋에 대해 완전 탐색 수행, false이면 빠른 추정 방식 사용
		 *
		 * @return RgVec2f			슬라이스 간의 평균적인 2D 픽셀 단위의 이동량 (tilt)
		 */
		static RgVec2f execute(rg::Image<T, 3>* volume, const RgVec2f& maximumOffset, bool exhaustiveSearch);
	};


	/**
	 * @ingroup IPClass
	 * @class ImageProjectionWithTiltCorrection
	 * @brief 주어진 tilt 값을 이용하여 3D 볼륨을 보정하고, 보정된 볼륨을 2D로 투영하는 클래스
	 */
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageProjectionWithTiltCorrection
	{
	public:
		/**
		 * @brief 슬라이스 간 tilt를 보정하여 볼륨을 정렬한 뒤, 이를 2D 이미지로 투영한다.
		 *
		 * @param volume  입력 3D 이미지 볼륨
		 * @param tilt    슬라이스 간 이동되어야 할 평균적인 2D 옵셋
		 * @param output  보정 및 투영된 결과를 저장할 2D 이미지
		 */
		static void execute(rg::Image<T, 3>* volume, const RgVec2f& tilt, rg::Image<T, 2>* output);
	};
}


/**
 * @ingroup IPFunction
 * @brief 3D 볼륨으로부터 슬라이스 간 tilt(기울기)를 추정한다.
 *
 * @tparam T				볼륨 이미지의 픽셀 타입
 * @param volume			입력 3D 이미지 볼륨
 * @param maximumOffset		탐색할 최대 옵셋 범위 (픽셀 단위)
 * @param exhaustiveSearch	true이면 완전 탐색 방식 사용 (기본값: false)
 *
 * @return RgVec2f			슬라이스 간의 평균적인 픽셀 단위의 2D 이동량 (tilt)
 */
template <typename T>
RgVec2f rgImageEstimateTiltFromVolume(rg::Image<T, 3>* volume, const RgVec2f& maximumOffset, bool exhaustiveSearch = false)
{
	return rg::ImageEstimateTiltFromVolume<T>::execute(volume, maximumOffset, exhaustiveSearch);
}


/**
 * @ingroup IPFunction
 * @brief 주어진 tilt 값을 이용하여 볼륨을 보정한 뒤, 2D 이미지로 투영한다.
 *
 * @tparam T		볼륨 이미지의 픽셀 타입
 * @param volume	입력 3D 이미지 볼륨
 * @param offset	슬라이스 간 픽셀 단위의 이동량 (tilt)
 * @param output	보정 및 투영 결과를 저장할 2D 이미지
 */
template <typename T>
void rgImageProjectionWithTiltCorrection(rg::Image<T, 3>* volume, const RgVec2f& offset, rg::Image<T, 2>* output)
{
	rg::ImageProjectionWithTiltCorrection<T>::execute(volume, offset, output);
}


/**
 * @ingroup IPFunction
 * @brief 주어진 tilt 값을 이용하여 볼륨을 보정하고, 새롭게 2D 투영 이미지를 생성하여 반환한다.
 *
 * @tparam T		볼륨 이미지의 픽셀 타입
 * @param volume	입력 3D 이미지 볼륨
 * @param offset	슬라이스 간 이동량 (tilt)
 *
 * @return rg::Image<T, 2>::Pointer   보정 및 투영된 새로운 2D 이미지
 */
template <typename T>
typename rg::Image<T, 2>::Pointer rgImageProjectionWithTiltCorrection(rg::Image<T, 3>* volume, const RgVec2f& offset)
{
	typename rg::Image<T, 2>::Pointer output = volume->createSlice(0)->copy(RgCopyNoPixels);
	rg::ImageProjectionWithTiltCorrection<T>::execute(volume, offset, output.get());
	return output;
}