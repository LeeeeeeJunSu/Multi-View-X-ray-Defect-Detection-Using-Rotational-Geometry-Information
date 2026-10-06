#pragma once
#include "RigelCore/RgMaskImage.h"
 

namespace rg
{
	template <uint Dim>
	struct FeaturePoint {
		rg::Point<float, Dim> position; // 검출된 위치
		float scale;                    // sigma 값
		float radius;                   // 물리적 반지름 (sigma * sqrt(Dim))
		float strength;                 // 검출 강도 (response)
	};


	template <typename T, uint Dim>
	class FeatureDetector 
	{
	public:
		using Self = FeatureDetector;
		using Pointer = std::shared_ptr<Self>;

	public:
		virtual ~FeatureDetector() = default;

		struct CommonConfig 
		{
			float minRadius = 3;
			float maxRadius = 8;
			uint  numScales = 3;
			float threshold = 0.0f;	// 최소 보장 임계값
			uint  maxFeatures = 0;	// 0이면 무제한, 0보다 크면 상위 K개만 추출
			bool  findBright = true;	// 밝은 Blob(true) 또는 어두운 Blob(false)
			bool  enableSubpixelRefinement = false;	// response map peak를 서브픽셀 단위로 보정
			uint  subpixelWindowSize = 3;			// 홀수 크기의 local window (3, 5, ...)
		};

		// 하위 클래스들이 각자의 알고리즘으로 구현할 순수 가상 함수
		virtual void detect(rg::Image<T, Dim>* input, std::vector<FeaturePoint<Dim>>& features, rg::MaskImage<Dim>* mask = nullptr) = 0;


		std::vector<FeaturePoint<Dim>> detect(rg::Image<T, Dim>* input, rg::MaskImage<Dim>* mask = nullptr)
		{
			std::vector<FeaturePoint<Dim>> features;
			detect(input, features, mask);
			return features;
		}
	};
}
