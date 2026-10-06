///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFFTCommon.h

#ifndef __RIGEL_IMAGEFFT_COMMON__
#define __RIGEL_IMAGEFFT_COMMON__
#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Gets optimal FFT size
	/// 		Algorithms highly optimized for input sizes that can be written in the form 2^a×3^b×5^c×7^d.
	///			In general the smaller the prime factor, the better the performance, i.e., powers of two are fastest.
	///
	/// @param	sz	The size.
	///
	/// @return	The optimal FFT size.
	RIGELIMAGEPROCESSING_API int getOptimalFFTSize(int sz);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 Gets optimal FFT size
	/// 		 Algorithms highly optimized for input sizes that can be written in the form 2^a×3^b×5^c×7^d.
	///			In general the smaller the prime factor, the better the performance, i.e., powers of two are fastest.
	///
	/// @param	sz	The size.
	///
	/// @return	The optimal FFT size.
	template <uint Dim>
	rg::Size<uint, Dim> getOptimalFFTSize(const rg::Size<uint, Dim>& sz)
	{
		Size<uint, Dim> res;
		for (uint i = 0; i < Dim; i++)
			res[i] = (uint)getOptimalFFTSize((int)sz[i]);
		return res;
	}
}

#endif