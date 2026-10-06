///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWindowFunction.h

#pragma once
#include "RigelCore/RgImage.h"		// rg::Image, RgMemType
#include "RigelCore/RgMath.hpp"
#include <vector>
#include <cmath>




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Generates a separable Hann (raised-cosine) window image.
	/// 		Each axis contributes a 1D Hann taper w_d[i] = 0.5 * (1 - cos(2*pi*i / (N_d - 1))),
	/// 		and the window value at a pixel is the product of the per-axis tapers. Axes of size 1
	/// 		contribute a constant 1. The window rises from 0 at the borders to 1 at the center and
	/// 		is used to suppress the spectral leakage caused by the implicit periodicity assumption of
	/// 		the FFT before phase correlation. The result is computed on the host and uploaded to the
	/// 		requested memory type, so it is inexpensive to cache and reuse.
	///
	/// @tparam	Dim  	Dimension of the window image.
	/// @param 	size    	The window size. Should match the original (pre-padding) image size.
	/// @param 	memType 	(Optional) The memory type of the result image. Default is RgMemHost.
	/// @param 	deviceID	(Optional) The device identifier for GPU memory. Default is 0.
	///
	/// @return	A rg::Image&lt;float,Dim&gt; window image.

	template <uint Dim>
	inline typename rg::Image<float, Dim>::Pointer rgHannWindow(const rg::Size<uint, Dim>& size, RgMemType memType = RgMemHost, int deviceID = 0)
	{
		std::vector<std::vector<float>> axisWindow(Dim);
		size_t total = 1;
		for (uint d = 0; d < Dim; d++)
		{
			const uint n = size[d];
			axisWindow[d].resize(n <= 0 ? 1 : n);
			if (n <= 1)
			{
				axisWindow[d][0] = 1.0f;
			}
			else
			{
				for (uint i = 0; i < n; i++)
					axisWindow[d][i] = 0.5f * (1.0f - std::cos(rg::twopi * (float)i / (float)(n - 1)));
			}
			total *= (n <= 0 ? 1 : n);
		}

		std::vector<float> buffer(total);
		for (size_t idx = 0; idx < total; idx++)
		{
			size_t rem = idx;
			float value = 1.0f;
			for (uint d = 0; d < Dim; d++)
			{
				const uint n = size[d] <= 0 ? 1 : size[d];
				const uint coord = (uint)(rem % n);
				rem /= n;
				value *= axisWindow[d][coord];
			}
			buffer[idx] = value;
		}

		return rg::Image<float, Dim>::New(memType, size, deviceID, buffer.data());
	}
}
