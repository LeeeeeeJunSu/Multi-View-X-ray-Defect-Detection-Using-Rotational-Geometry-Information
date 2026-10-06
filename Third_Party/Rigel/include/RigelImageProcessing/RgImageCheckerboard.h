///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageCheckerboard.h

#pragma once
#include "RigelCore/RgImage.h"		// rg::Image, RgMemType
#include "RigelCore/RgException.h"	// rgGenericExceptionMacro
#include <vector>




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Composes two same-geometry images into a checkerboard image.
	/// 		Square tiles of tileSize pixels alternate between img1 and img2 based on the parity of the
	/// 		sum of the per-axis tile indices (floor(coord / tileSize)). A pixel takes img1 when the parity
	/// 		is even and img2 when it is odd, so tiles form the familiar checkerboard pattern; along a single
	/// 		axis the tiles alternate every tileSize pixels. It is mainly used to overlay a fixed and a warped
	/// 		moving image after registration so that misalignment shows up as broken edges at the tile
	/// 		boundaries. The result is computed on the host, so both inputs must be host images (a GPU kernel
	/// 		is a follow-up); the output shares the geometry of img1.
	///
	/// @tparam	T  	Pixel type of the images.
	/// @tparam	Dim	Dimension of the images.
	/// @param 	img1    	The first image (used on even-parity tiles). Must be a host image.
	/// @param 	img2    	The second image (used on odd-parity tiles). Must be a host image of the same size.
	/// @param 	tileSize	The tile edge length in pixels. Must be positive.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; checkerboard image sharing img1's geometry.

	template <typename T, uint Dim>
	inline typename rg::Image<T, Dim>::Pointer rgImageCheckerboard(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, uint tileSize)
	{
		if (nullptr == img1 || nullptr == img2)
			rgGenericExceptionMacro(InvalidArgument, L"Checkerboard inputs must not be null.");
		if (RgMemHost != img1->getMemType() || RgMemHost != img2->getMemType())
			rgGenericExceptionMacro(InvalidArgument, L"Checkerboard is a host computation; both inputs must be host images.");
		if (0 == tileSize)
			rgGenericExceptionMacro(InvalidArgument, L"Checkerboard tile size must be positive.");

		const rg::Size<uint, Dim>& size = img1->getSize();
		for (uint d = 0; d < Dim; d++)
		{
			if (size[d] != img2->getSize()[d])
				rgGenericExceptionMacro(InvalidArgument, L"Checkerboard inputs must have the same size.");
		}

		typename rg::Image<T, Dim>::Pointer output = img1->copy(RgCopyNoPixels);

		// ROI/비연속 이미지 대응: StrideTable(축별 바이트 오프셋) 기반으로 픽셀 주소를 계산한다.
		const uchar* base1 = (const uchar*)img1->getDataPtr();
		const uchar* base2 = (const uchar*)img2->getDataPtr();
		uchar* baseDst = (uchar*)output->getDataPtr();
		const auto& stride1 = img1->getStrideTable();
		const auto& stride2 = img2->getStrideTable();
		const auto& strideDst = output->getStrideTable();

		size_t total = 1;
		for (uint d = 0; d < Dim; d++)
			total *= size[d];

		for (size_t idx = 0; idx < total; idx++)
		{
			size_t rem = idx;
			uint parity = 0;
			size_t off1 = 0, off2 = 0, offDst = 0;
			for (uint d = 0; d < Dim; d++)
			{
				const uint n = size[d];
				const uint coord = (uint)(rem % n);
				rem /= n;
				parity += coord / tileSize;
				off1 += (size_t)coord * stride1[d];
				off2 += (size_t)coord * stride2[d];
				offDst += (size_t)coord * strideDst[d];
			}
			*(T*)(baseDst + offDst) = (0 == (parity % 2))
				? *(const T*)(base1 + off1)
				: *(const T*)(base2 + off2);
		}

		return output;
	}
}
