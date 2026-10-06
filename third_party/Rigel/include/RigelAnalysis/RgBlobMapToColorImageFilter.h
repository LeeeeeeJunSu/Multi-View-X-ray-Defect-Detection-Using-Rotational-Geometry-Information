#pragma once
#include "RigelAnalysis/RgBlobMap.h"



namespace rg
{
	template <typename ColorType, uint Dim>
	class RIGELANALYSIS_API BlobMapToColorImageFilter
	{
	public:
		static void execute(typename BlobMap<Dim>* bmap, rg::Image<ColorType, Dim>* colorImage);
	};
}

template <uint Dim>
void rgBlobMapToRGBImageFilter(typename rg::BlobMap<Dim>* bmap, rg::Image<rg::rgb, Dim>* colorImage)
{
	rg::BlobMapToColorImageFilter<rg::rgb, Dim>::execute(bmap, colorImage);
}

template <uint Dim>
void rgBlobMapToRGBAImageFilter(typename rg::BlobMap<Dim>* bmap, rg::Image<rg::rgba, Dim>* colorImage)
{
	rg::BlobMapToColorImageFilter<rg::rgba, Dim>::execute(bmap, colorImage);
}

template <uint Dim>
typename rg::Image<rg::rgb, Dim>::Pointer rgBlobMapToRGBImageFilter(typename rg::BlobMap<Dim>* bmap, RgMemType memType, int DevID = 0)
{
	typename rg::Image<rg::rgb, Dim>::Pointer colorImage = rg::Image<rg::rgb, Dim>::New(memType, bmap->Size, DevID);
	rgBlobMapToRGBImageFilter(bmap, colorImage.get());
	return colorImage;
}


template <uint Dim>
typename rg::Image<rg::rgba, Dim>::Pointer rgBlobMapToRGBAImageFilter(typename rg::BlobMap<Dim>* bmap, RgMemType memType, int DevID = 0)
{
	typename rg::Image<rg::rgba, Dim>::Pointer colorImage = rg::Image<rg::rgba, Dim>::New(memType, bmap->Size, DevID);
	rgBlobMapToRGBAImageFilter(bmap, colorImage.get());
	return colorImage;
}