#pragma once
#include "RigelAnalysis/RgBlobMap.h"



namespace rg
{
	template <typename T, uint Dim>
	class RIGELANALYSIS_API BlobMapToBinaryImageFilter
	{
	public:
		static void execute(BlobMap<Dim>* bmap, T foregroundVal, rg::Image<T, Dim>* binaryImage);
	};
}

template <typename T, uint Dim>
void rgBlobMapToBinaryImageFilter(rg::BlobMap<Dim>* bmap, T foregroundVal, rg::Image<T, Dim>* binaryImage)
{
	rg::BlobMapToBinaryImageFilter<T, Dim>::execute(bmap, foregroundVal, binaryImage);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgBlobMapToBinaryImageFilter(rg::BlobMap<Dim>* bmap, T foregroundVal, RgMemType memType, int DevID = 0)
{
	typename rg::Image<T, Dim>::Pointer binaryImage = rg::Image<T, Dim>::New(memType, bmap->Size, DevID);
	rgBlobMapToBinaryImageFilter<T, Dim>(bmap, foregroundVal, binaryImage.get());
	return binaryImage;
}