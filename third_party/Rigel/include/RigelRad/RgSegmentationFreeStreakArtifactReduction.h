#pragma once
#include "RgProjectionGeometry.hpp"

namespace rg
{
	namespace rad
	{
		class FanbeamGeometry;
		class ThreeDGeometry;

		template <typename T>
		class RIGELRAD_API SegmentationFreeStreakArtifactReduction
		{
		public:
			static void execute(rg::Image<T, 2>* projection, rg::Image<T, 2>* transformedVolume, rg::rad::FanbeamGeometry* geometry, float c11, float c02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);

			static void execute(rg::Image<T, 2>* projection, rg::Image<T, 3>* transformedVolume, rg::rad::ThreeDGeometry* geometry, float c11, float c02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);

			static void execute(rg::Image<T, 3>* projectionStack, rg::Image<T, 3>* transformedVolume, rg::rad::ThreeDGeometry* geometry, float c11, float c02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr);

		public:
			static void internal_correction(rg::Image<T, 2>* projection, rg::Image<T, 2>* transformedProjection, float c11, float c02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);
		};
	}
}

template <typename T>
inline void rgSegmentationFreeStreakArtifactReduction(rg::Image<T, 2>* projection, rg::Image<T, 2>* transformedVolume, rg::rad::FanbeamGeometry* geometry, float c11, float c02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr)
{
	rg::rad::SegmentationFreeStreakArtifactReduction<T>::execute(projection, transformedVolume, geometry, c11, c02, outputProjection, s);
}

template <typename T>
inline void rgSegmentationFreeStreakArtifactReduction(rg::Image<T, 2>* projection, rg::Image<T, 3>* transformedVolume, rg::rad::ThreeDGeometry* geometry, float c11, float c02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr)
{
	rg::rad::SegmentationFreeStreakArtifactReduction<T>::execute(projection, transformedVolume, geometry, c11, c02, outputProjection, s);
}

template <typename T>
inline void rgSegmentationFreeStreakArtifactReduction(rg::Image<T, 3>* projectionStack, rg::Image<T, 3>* transformedVolume, rg::rad::ThreeDGeometry* geometry, float c11, float c02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr)
{
	rg::rad::SegmentationFreeStreakArtifactReduction<T>::execute(projectionStack, transformedVolume, geometry, c11, c02, outputProjectionStack, s);
}
