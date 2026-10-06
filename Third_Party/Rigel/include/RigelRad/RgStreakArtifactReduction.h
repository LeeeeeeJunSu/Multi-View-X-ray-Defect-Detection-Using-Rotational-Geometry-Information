#pragma once
#include "RgPreview.h"
#include "RgProjectionGeometry.hpp"





namespace rg
{
	namespace rad
	{
		class FanbeamGeometry;
		class ThreeDGeometry;

		template <typename T>
		class RIGELRAD_API StreakArtifactReduction
		{
		public:
			// Fan-beam
			static void execute(rg::Image<T, 2>* orgSinogram, rg::Image<T, 2>* metalSegmentedImage, rg::rad::FanbeamGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputSinogram, rg::Stream* s = nullptr);

		public:
			// Conebeam - 1 projection
			static void execute(rg::Image<T, 2>* projection, rg::Image<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);

			// Conebeam - 1 projection (texture accelerated version)
			static void execute(rg::Image<T, 2>* projection, rg::ImageTexture<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);

		public:
			// Conebeam - all projections
			static void execute(rg::Image<T, 3>* projectionStack, rg::Image<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr);

			// Conebeam - all projections(texture accelerated version)
			static void execute(rg::Image<T, 3>* projectionStack, rg::ImageTexture<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr);


		public:
			static void correctMetalIntensifiedVolume(rg::Image<T, 2>* orgVolume, rg::Image<T, 2>* correctedVolume, float threshold, rg::Stream* s = nullptr);

			static void correctMetalIntensifiedVolume(rg::Image<T, 3>* orgVolume, rg::Image<T, 3>* correctedVolume, float threshold, rg::Stream* s = nullptr);

		public:
			// internal use!!
			static void internal_correction(rg::Image<T, 2>* projection, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr);
		};
	}
}


template <typename T>
inline void rgStreakArtifactReduction(rg::Image<T, 2>* orgSinogram, rg::Image<T, 2>* metalSegmentedImage, rg::rad::FanbeamGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputSinogram, rg::Stream* s = nullptr)
{rg::rad::StreakArtifactReduction<T>::execute(orgSinogram, metalSegmentedImage, geometry, coefficient01, coefficient11, coefficient02, outputSinogram, s);}

template <typename T>
inline void rgStreakArtifactReduction(rg::Image<T, 3>* projectionStack, rg::Image<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr)
{rg::rad::StreakArtifactReduction<T>::execute(projectionStack, metalSegmentedImage, geometry, coefficient01, coefficient11, coefficient02, outputProjectionStack, s);}

template <typename T>
inline void rgStreakArtifactReduction(rg::Image<T, 3>* projectionStack, rg::ImageTexture<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 3>* outputProjectionStack, rg::Stream* s = nullptr)
{rg::rad::StreakArtifactReduction<T>::execute(projectionStack, metalSegmentedImage, geometry, coefficient01, coefficient11, coefficient02, outputProjectionStack, s);}


template <typename T>
inline void rgStreakArtifactReduction(rg::Image<T, 2>* projection, rg::Image<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr)
{rg::rad::StreakArtifactReduction<T>::execute(projection, metalSegmentedImage, geometry, coefficient01, coefficient11, coefficient02, outputProjection, s);}

template <typename T>
inline void rgStreakArtifactReduction(rg::Image<T, 2>* projection, rg::ImageTexture<T, 3>* metalSegmentedImage, rg::rad::ThreeDGeometry* geometry, float coefficient01, float coefficient11, float coefficient02, rg::Image<T, 2>* outputProjection, rg::Stream* s = nullptr)
{rg::rad::StreakArtifactReduction<T>::execute(projection, metalSegmentedImage, geometry, coefficient01, coefficient11, coefficient02, outputProjection, s);}
