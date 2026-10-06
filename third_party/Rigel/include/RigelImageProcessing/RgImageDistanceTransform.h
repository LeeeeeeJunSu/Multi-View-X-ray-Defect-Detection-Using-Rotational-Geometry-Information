///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageDistanceTransform.h

#pragma once

#include "RigelCore/RgDevArray.h"

namespace rg
{
	template <uint Dim>
	struct DistanceTransformScratchBuffer
	{
		using Self = DistanceTransformScratchBuffer;
		using ImagePointer = typename rg::Image<float, Dim>::Pointer;

		template <typename TMask>
		static Self New(rg::Image<TMask, Dim>* img)
		{
			Self ret;
			for (uint i = 0; i < 2; ++i)
				ret.stagingImages[i] = rg::Image<float, Dim>::New(img->getMemType(), img->getImageInfo(), img->getDeviceID());

			const size_t pixelCount = img->getSize().getArea();
			size_t maxLineCount = 1;
			if (Dim == 2)
			{
				maxLineCount = (std::max)(static_cast<size_t>(img->getSize()[0]), static_cast<size_t>(img->getSize()[1]));
			}
			else if (Dim == 3)
			{
				const size_t xy = static_cast<size_t>(img->getSize()[0]) * static_cast<size_t>(img->getSize()[1]);
				const size_t xz = static_cast<size_t>(img->getSize()[0]) * static_cast<size_t>(img->getSize()[2]);
				const size_t yz = static_cast<size_t>(img->getSize()[1]) * static_cast<size_t>(img->getSize()[2]);
				maxLineCount = (std::max)(xy, (std::max)(xz, yz));
			}

			ret.siteIndices = rg::DevArray<int>::New(img->getMemType(), pixelCount, img->getDeviceID(), false);
			ret.intersections = rg::DevArray<float>::New(img->getMemType(), pixelCount + maxLineCount + 1, img->getDeviceID(), false);
			ret.envelopeCounts = rg::DevArray<int>::New(img->getMemType(), maxLineCount, img->getDeviceID(), false);
			return ret;
		}

		template <typename TMask>
		static Self create(rg::Image<TMask, Dim>* img)
		{
			return New(img);
		}

		template <typename TMask>
		static bool valid(Self* scratch, rg::Image<TMask, Dim>* src)
		{
			if (nullptr == scratch || nullptr == src || false == src->allocated())
				return false;

			for (uint i = 0; i < 2; ++i)
			{
				ImagePointer scratchImg = scratch->stagingImages[i];
				if (nullptr == scratchImg ||
					scratchImg->getMemType() != src->getMemType() ||
					scratchImg->getSize() != src->getSize() ||
					scratchImg->getDeviceID() != src->getDeviceID())
					return false;
			}

			const size_t pixelCount = src->getSize().getArea();
			size_t maxLineCount = 1;
			if (Dim == 2)
			{
				maxLineCount = (std::max)(static_cast<size_t>(src->getSize()[0]), static_cast<size_t>(src->getSize()[1]));
			}
			else if (Dim == 3)
			{
				const size_t xy = static_cast<size_t>(src->getSize()[0]) * static_cast<size_t>(src->getSize()[1]);
				const size_t xz = static_cast<size_t>(src->getSize()[0]) * static_cast<size_t>(src->getSize()[2]);
				const size_t yz = static_cast<size_t>(src->getSize()[1]) * static_cast<size_t>(src->getSize()[2]);
				maxLineCount = (std::max)(xy, (std::max)(xz, yz));
			}

			if (nullptr == scratch->siteIndices || nullptr == scratch->intersections || nullptr == scratch->envelopeCounts)
				return false;
			if (scratch->siteIndices->getMemType() != src->getMemType() || scratch->siteIndices->getDeviceID() != src->getDeviceID() || scratch->siteIndices->size() < pixelCount)
				return false;
			if (scratch->intersections->getMemType() != src->getMemType() || scratch->intersections->getDeviceID() != src->getDeviceID() || scratch->intersections->size() < (pixelCount + maxLineCount + 1))
				return false;
			if (scratch->envelopeCounts->getMemType() != src->getMemType() || scratch->envelopeCounts->getDeviceID() != src->getDeviceID() || scratch->envelopeCounts->size() < maxLineCount)
				return false;
			return true;
		}

		ImagePointer stagingImages[2];
		typename rg::DevArray<int>::Pointer siteIndices;
		typename rg::DevArray<float>::Pointer intersections;
		typename rg::DevArray<int>::Pointer envelopeCounts;
	};

	template <typename TMask, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageDistanceTransform
	{
	public:
		struct Param
		{
			bool foregroundIsSite = true;
			bool squaredDistance = false;
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);
		};

		static void execute(
			Image<TMask, Dim>* input,
			Image<float, Dim>* output,
			const Param& param = Param(),
			DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr);
	};

	template <typename TMask, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageSignedDistanceTransform
	{
	public:
		struct Param
		{
			bool foregroundIsSite = true;
			bool squaredDistance = false;
			bool foregroundPositive = false;
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);
		};

		static void execute(
			Image<TMask, Dim>* input,
			Image<float, Dim>* output,
			const Param& param = Param(),
			DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr);
	};
}

template <typename TMask, uint Dim>
inline void rgImageDistanceTransform(
	rg::Image<TMask, Dim>* input,
	rg::Image<float, Dim>* output,
	const typename rg::ImageDistanceTransform<TMask, Dim>::Param& param = typename rg::ImageDistanceTransform<TMask, Dim>::Param(),
	rg::DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	rg::ImageDistanceTransform<TMask, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename TMask, uint Dim>
inline typename rg::Image<float, Dim>::Pointer rgImageDistanceTransform(
	rg::Image<TMask, Dim>* input,
	const typename rg::ImageDistanceTransform<TMask, Dim>::Param& param = typename rg::ImageDistanceTransform<TMask, Dim>::Param(),
	rg::DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	auto output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageDistanceTransform<TMask, Dim>::execute(input, output.get(), param, scratchBuffer);
	return output;
}

template <typename TMask, uint Dim>
inline void rgImageSignedDistanceTransform(
	rg::Image<TMask, Dim>* input,
	rg::Image<float, Dim>* output,
	const typename rg::ImageSignedDistanceTransform<TMask, Dim>::Param& param = typename rg::ImageSignedDistanceTransform<TMask, Dim>::Param(),
	rg::DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	rg::ImageSignedDistanceTransform<TMask, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename TMask, uint Dim>
inline typename rg::Image<float, Dim>::Pointer rgImageSignedDistanceTransform(
	rg::Image<TMask, Dim>* input,
	const typename rg::ImageSignedDistanceTransform<TMask, Dim>::Param& param = typename rg::ImageSignedDistanceTransform<TMask, Dim>::Param(),
	rg::DistanceTransformScratchBuffer<Dim>* scratchBuffer = nullptr)
{
	auto output = rg::Image<float, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageSignedDistanceTransform<TMask, Dim>::execute(input, output.get(), param, scratchBuffer);
	return output;
}
