#pragma once

namespace rg
{
	template <typename T, uint Dim>
	struct ScratchBuffer
	{
		using Self = ScratchBuffer;
		template <typename T2>
		static ScratchBuffer<T, Dim> New(rg::Image<T2, Dim>* img)
		{
			ScratchBuffer<T, Dim> ret;
			ret.stagingImage = rg::Image<T, Dim>::New(img->getMemType(), img->getImageInfo(), img->getDeviceID());
			return ret;
		}

		template <typename T2>
		static ScratchBuffer<T, Dim> create(rg::Image<T2, Dim>* img)
		{	return New(img);}

		template <typename T2>
		static bool valid(Self* scratch, rg::Image<T2, Dim>* src)
		{
			if (nullptr == scratch || nullptr == src || false == src->allocated())
				return false;

			if (nullptr == scratch->stagingImage ||
				scratch->stagingImage->MemType != src->MemType ||
				scratch->stagingImage->Size != src->Size ||
				scratch->stagingImage->DeviceID != src->DeviceID)
				return false;
			return true;
		}
		typename rg::Image<T, Dim>::Pointer stagingImage;
	};

	template <typename T, uint Dim, uint NumImgs>
	struct ScratchBufferN
	{
		using Self = ScratchBufferN;
		using ImageType = typename rg::Image<T, Dim>;
		using ImagePointer = typename rg::Image<T, Dim>::Pointer;

		template <typename T2>
		static ScratchBufferN<T, Dim, NumImgs> New(rg::Image<T2, Dim>* img)
		{
			ScratchBufferN<T, Dim, NumImgs> ret;
			for (uint i = 0; i < NumImgs; i++)
				ret.stagingImages[i] = ImageType::New(img->getMemType(), img->getImageInfo(), img->getDeviceID());
			return ret;
		}

		template <typename T2>
		static ScratchBufferN<T, Dim, NumImgs> create(rg::Image<T2, Dim>* img){	return New(img);}

		ScratchBuffer<T, Dim> createSlice(int i) const
		{
			ScratchBuffer<T, Dim> slice;
			slice.stagingImage = stagingImages[i];
			return slice;
		}

		template <typename T2>
		static bool valid(Self* scratch, rg::Image<T2, Dim>* src)
		{
			if (nullptr == scratch || nullptr == src || false == src->allocated())
				return false;

			for (uint i = 0; i < NumImgs; i++)
			{
				ImagePointer scratch_img = scratch->stagingImages[i];
				if (nullptr == scratch_img ||
					scratch_img->getMemType() != src->getMemType() ||
					scratch_img->getSize() != src->getSize() ||
					scratch_img->getDeviceID() != src->getDeviceID())
					return false;
			}
			return true;
		}
		ImagePointer stagingImages[NumImgs];
	};
}
