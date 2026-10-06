///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageRoiSelector.h

#pragma once
#include <vector>


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	ROI 선택 기준.
	/// 		patch 별 structure tensor 로부터 파생되며, 추후 Edge(단방향)/Corner(다방향) 등
	/// 		고유값 기반 기준을 확장할 수 있다.
	enum class RoiSelectionCriterion
	{
		HighVariation,   ///< trace(S) 내림차순 — 변화량(gradient 에너지) 큰 영역
		Flat,            ///< trace(S) 오름차순 — 평탄/균일 영역 (노이즈·NPS 측정, 배경 샘플링 등.
		                 ///<                    patch 가 거의 전부 유효하도록 minValidFrac 상향 권장)
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	ImageRoiSelector 파라미터.
	struct RoiSelectorParameter
	{
		uint  patchSize = 24;          ///< patch 한 변 voxel 수. floor 타일링(비중첩, 경계 나머지 버림).
		uint  maxRoi = 20;             ///< 반환 상한. 0 = 유효 patch 전부(criterion 정렬 상태로 반환).
		RoiSelectionCriterion criterion = RoiSelectionCriterion::HighVariation;
		float validMin = 0.0f;         ///< 이 값 미만 voxel 은 무효(공기 등)로 제외.
		float gradPercentile = 0.85f;  ///< HighVariation 전용: |grad| 하위 percentile 을 잡음으로 보고
		                               ///< tensor 누적에서 제외(0 = 미적용). Flat 에서는 무시.
		float minValidFrac = 0.02f;    ///< patch 내 유효 voxel 최소 비율(미만이면 후보 제외).
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	선택된 ROI. idx 범위는 부모 볼륨 index(idxMax 는 exclusive).
	/// 		tensor 는 patch 의 3D structure tensor 6성분 [gx2,gxgy,gxgz,gy2,gygz,gz2] 로,
	/// 		호출자가 고유값 기반의 추가 기준(관측성, 방향성 등)을 얹을 수 있는 원료다.
	struct SelectedRoi
	{
		RgSize3u idxMin;
		RgSize3u idxMax;
		float    score = 0.f;          ///< trace(S) = gradient 총에너지
		float    tensor[6] = { 0, 0, 0, 0, 0, 0 };
		uint     validCount = 0;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	선택된 2D ROI. idx 범위는 부모 이미지 index(idxMax 는 exclusive).
	/// 		tensor 는 patch 의 2D structure tensor 3성분 [gx2,gxgy,gy2] 로,
	/// 		호출자가 고유값 기반의 추가 기준(방향성 등)을 얹을 수 있는 원료다.
	struct SelectedRoi2D
	{
		RgSize2u idxMin;
		RgSize2u idxMax;
		float    score = 0.f;          ///< trace(S) = gradient 총에너지
		float    tensor[3] = { 0, 0, 0 };
		uint     validCount = 0;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	볼륨에서 기준(변화량 큰 영역/평탄 영역)에 맞는 ROI patch 들을 선택한다.
	/// 		Stage: gradient(물리 단위) → [HighVariation] |grad| percentile 잡음 임계 →
	/// 		patch 별 structure tensor/유효 count 리덕션 → criterion 정렬 상위 maxRoi 반환.
	///
	/// @tparam	T	Generic type parameter.

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageRoiSelector
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	ROI 선택.
		///
		/// @param        volume	The input volume (host/GPU).
		/// @param        param 	Selection parameter.
		/// @param [out]  rois  	Selected rois (criterion 정렬 상태).

		static void execute(Image<T, 3>* volume, const RoiSelectorParameter& param, std::vector<SelectedRoi>& rois);

		///-------------------------------------------------------------------------------------------------
		/// @brief	ROI 선택 (2D 이미지).
		///
		/// @param        image	The input 2D image (host/GPU).
		/// @param        param	Selection parameter (patchSize 는 patch 한 변 pixel 수, minValidFrac 은 patchSize^2 기준).
		/// @param [out]  rois 	Selected rois (criterion 정렬 상태).

		static void execute(Image<T, 2>* image, const RoiSelectorParameter& param, std::vector<SelectedRoi2D>& rois);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	볼륨에서 기준(변화량 큰 영역/평탄 영역)에 맞는 ROI patch 들을 선택한다.
///
/// @tparam	T	Generic type parameter.
///
/// @param        volume	The input volume.
/// @param        param 	Selection parameter.
///
/// @return	Selected rois (criterion 정렬 상태).

template <typename T>
std::vector<rg::SelectedRoi> rgImageRoiSelector(rg::Image<T, 3>* volume, const rg::RoiSelectorParameter& param)
{
	std::vector<rg::SelectedRoi> rois;
	rg::ImageRoiSelector<T>::execute(volume, param, rois);
	return rois;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	2D 이미지에서 기준(변화량 큰 영역/평탄 영역)에 맞는 ROI patch 들을 선택한다.
///
/// @tparam	T	Generic type parameter.
///
/// @param        image	The input 2D image.
/// @param        param	Selection parameter.
///
/// @return	Selected rois (criterion 정렬 상태).

template <typename T>
std::vector<rg::SelectedRoi2D> rgImageRoiSelector(rg::Image<T, 2>* image, const rg::RoiSelectorParameter& param)
{
	std::vector<rg::SelectedRoi2D> rois;
	rg::ImageRoiSelector<T>::execute(image, param, rois);
	return rois;
}
