#pragma once
#include "RigelCore/RgBasicDefs.h"
#include "RigelCore/RgImage.h"
#include "RigelCore/RgPoint.hpp"
#include "RigelCore/RgStream.h"
#include <memory>
#include <cfloat>


namespace rg
{
	namespace rad
	{
		enum class RingArtifactPlane
		{
			XY,
			YZ,
			XZ
		};

		// Prell, Kyriakou, Kalender 2009 (PMB 54:3881) RCP 알고리즘 파라미터.
		//
		// 임계값(thresholdMin/Max/Artifact)은 볼륨의 그레이스케일 단위 절대값이다.
		// HU 기준 시스템이라면 Prell 논문 권장값은 -300 / +300 / 250 HU 상당.
		// 기본값은 임계 미적용(전 범위 보정)이므로 실사용 시 시스템 그레이스케일에 맞게 설정할 것.
		struct RIGELRAD_API PostReconstructionRingArtifactReductionParam
		{
			PostReconstructionRingArtifactReductionParam()
				: plane(RingArtifactPlane::XY)
				, useImageCenter(true)
				, centerInPlane(rgPoint2f(0.0f, 0.0f))
				, strength(1.0f)
				, thresholdMin(-FLT_MAX)
				, thresholdMax(FLT_MAX)
				, thresholdArtifact(0.0f)
				, radialMedianHalfWidth(15)
				, azimuthalMeanWidth(40)
				, ringThickness(1.0f)
				, distanceAdaptive(true)
				, azimuthalArcAdaptive(false)
			{
			}

			RingArtifactPlane plane;
			bool useImageCenter;
			RgPoint2f centerInPlane;		// useImageCenter = false 일 때 평면 내 링 중심 (픽셀)
			float strength;					// 0 ~ 1. 0 이면 입력 복사 후 반환

			float thresholdMin;				// Tmin : 이보다 어두운 픽셀 배제 (공기)
			float thresholdMax;				// Tmax : 이보다 밝은 픽셀 배제 (고흡수/금속)
			float thresholdArtifact;		// TRA : 반경 median 차분 임계 (구조 에지 배제). 0 이면 미적용
			uint radialMedianHalfWidth;		// MRad : 반경 방향 median 반창. 1 ~ 31
			uint azimuthalMeanWidth;		// MAzi : 방위각 방향 mean 창 (극좌표 픽셀)
			float ringThickness;			// dRA : 링 두께(영상 픽셀). 기하식 RF/(RD+RF)·du·b/dx 로 계산해 넣는 것을 권장
			bool distanceAdaptive;			// 내/중/외 3영역 필터 폭 1/3·2/3·3/3 스케일

			// 방위각 창이 최소 azimuthalMeanWidth "영상 픽셀"의 호를 덮도록 반경별로 확장 (원 논문에는 없는 개선).
			// 극좌표 θ 축은 중심부에서 과표본되므로, false(논문 그대로)면 중심 근처에서 노이즈가
			// 아티팩트로 추정·감산되어 방사형 줄무늬가 생길 수 있다. 노이즈가 큰 볼륨에는 true 권장.
			bool azimuthalArcAdaptive;
		};

		class PostReconstructionRingArtifactReductionScratchBuffer;
		using PostReconstructionRingArtifactReductionScratchBufferPtr = std::shared_ptr<PostReconstructionRingArtifactReductionScratchBuffer>;

		template <typename T>
		class RIGELRAD_API PostReconstructionRingArtifactReduction
		{
		public:
			static PostReconstructionRingArtifactReductionScratchBufferPtr createScratchBuffer(
				Image<T, 3>* inputVolume,
				const PostReconstructionRingArtifactReductionParam& param = PostReconstructionRingArtifactReductionParam());

			static void execute(
				Image<T, 3>* inputVolume,
				const PostReconstructionRingArtifactReductionParam& param,
				Image<T, 3>* outputVolume,
				PostReconstructionRingArtifactReductionScratchBufferPtr scratchBuffer = nullptr,
				Stream* s = nullptr);
		};
	}
}


template <typename T>
void rgPostReconstructionRingArtifactReduction(
	rg::Image<T, 3>* inputVolume,
	const rg::rad::PostReconstructionRingArtifactReductionParam& param,
	rg::Image<T, 3>* outputVolume,
	rg::rad::PostReconstructionRingArtifactReductionScratchBufferPtr scratchBuffer = nullptr,
	rg::Stream* s = nullptr)
{
	rg::rad::PostReconstructionRingArtifactReduction<T>::execute(inputVolume, param, outputVolume, scratchBuffer, s);
}


template <typename T>
typename rg::Image<T, 3>::Pointer rgPostReconstructionRingArtifactReduction(
	rg::Image<T, 3>* inputVolume,
	const rg::rad::PostReconstructionRingArtifactReductionParam& param,
	rg::rad::PostReconstructionRingArtifactReductionScratchBufferPtr scratchBuffer = nullptr,
	rg::Stream* s = nullptr)
{
	auto outputVolume = inputVolume->copy(RgCopyNoPixels);
	rg::rad::PostReconstructionRingArtifactReduction<T>::execute(inputVolume, param, outputVolume.get(), scratchBuffer, s);
	return outputVolume;
}
